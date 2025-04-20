#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h> 
#include "file.h"
#include "index_manager.h"

typedef struct index_manager{
    int fid_counter;
    GHashTable *hashtable;
    int maxCacheSize;
    int cacheSize;
    char* document_folder;
    GQueue* usage_order;
}Index_manager;




void free_key(gpointer key) {
    g_free(key); // Free the memory allocated for the key
}


Index_manager* initIndexManager(int maxCacheSize, char* document_folder){

    Index_manager *index_manager = malloc(sizeof(Index_manager));

    index_manager->hashtable = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, NULL);
    //index_manager->hashtable = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)destroy_file);

    index_manager->cacheSize = 0;

    index_manager->fid_counter = 0;
    index_manager->document_folder = strdup(document_folder);

    index_manager->maxCacheSize = maxCacheSize;
    index_manager->usage_order = g_queue_new();

    //int fd = open("metaInfo.txt", O_WRONLY);

    char str[64];
    int index = 0;
    sprintf(str,"%s/%d", document_folder, index++);
    printf("Loading Existing Files on folder %s\n", str);
    while(access(str, F_OK) != -1){
       sprintf(str,"%s/%d", document_folder, index++);
    }
    printf("Loaded %d Files!\n", index - 1);
    if(index != 1) index_manager->fid_counter = index;

    printf("\nIndex manager initialized.\n");
    return index_manager;
}

gboolean match_key(gconstpointer a, gconstpointer b){
  File* fa = (File*) a;
  File* fb = (File*) b;
  return !(get_file_fid(fa) == get_file_fid(fb));
}


// Touch a file on the cache, pushes it to the top of the queue
void cache_touch(Index_manager* index_manager, File* file){
    GList* node = g_queue_find_custom(index_manager->usage_order, file, match_key);
    if(node){
      // Is in cache. Push to head
      printf("[ CACHE QUEUE ] Pushing file %d to head\n", get_file_fid(file));
      g_queue_unlink(index_manager->usage_order, node);
      g_queue_push_head_link(index_manager->usage_order, node);
    } else {
      // Is not in cache, promote to cache
      if (index_manager->cacheSize >= index_manager->maxCacheSize){
        File* lru = g_queue_pop_tail(index_manager->usage_order);
        g_hash_table_remove(index_manager->hashtable, GINT_TO_POINTER(get_file_fid(lru)));
        index_manager->cacheSize--;
        free(lru);
        // free file???
      }
      // Push to queue head
      g_queue_push_head(index_manager->usage_order, file);
    }

}


char* get_document_folder(Index_manager* im){
    return strdup(im->document_folder);
}


void find_lowest_value(gpointer key, gpointer value, gpointer user_data) {
    int **lowest_value = (int **)user_data;

    // If it's the first iteration, set the lowest_value to the current value
    if (*lowest_value == NULL || *((int *)value) < **lowest_value) {
        *lowest_value = (int *)value;
    }
}

/*
//Remove o ficheiro com o a key mais baixa
void removeOldestFileTable(Index_manager *manager){

    int *lowest_value = NULL;

    g_hash_table_foreach(manager->hashtable, find_lowest_value, &lowest_value);

    if (lowest_value != NULL) {
        removeFileTable(manager, *lowest_value);  
    }

}
*/

//Delete de um ficheiro tanto da tabela como da memoria
//Remove o ficheiro com o a key mais baixa (possivel mudanca futuramente)
int deleteFile(Index_manager *manager, int fid){
    char* path = manager->document_folder;

    char filename_to_find[20];
    sprintf(filename_to_find,"%s/%d", path, fid);
    
    removeFileTable(manager, fid);//ja tem a verificacao se existe ou nao

    pid_t pid;

    if ((pid = fork()) == 0) {
        // Child 
        //remover o ficheiro no caminho
        execlp("rm", "rm", filename_to_find, (char *)NULL);

        //se falhar erro
        printf("Error executing rm");
        return 1;
    } else {
        // Parent
        
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            printf("Removed file with key: %d\n", fid);
            
            return fid;  // Success, rm executed successfully
        } else {
            return -1;  // Failure, rm did not execute successfully
        }

    }

   return -1;
}


//Adiciona um File novo tanto a hashtable como a memoria
int addNewFile(Index_manager *manager, File *file){
    char* path = manager->document_folder;

    if(get_file_fid(file) == -1)set_file_fid(file, manager->fid_counter++);

    char str[64];
    sprintf(str,"%s/%d", path, get_file_fid(file));
    int fd = open(str, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd == -1){
        printf("open");
        return -1;
    }

    ssize_t b = write(fd, file, getFileStructSize());
    printf("%d", (int)b);
    if (b == -1){
        printf("write");
        close(fd);
        return -1;
    }else {
        printf("Escreveu com sucesso\n");
        indexFileTable(manager, file);
    }

    close(fd);

    return get_file_fid(file);
}


int indexFileTable(Index_manager *manager, File *file){

    if(get_file_fid(file) == -1)set_file_fid(file, manager->fid_counter++);
    
    /*
    if(manager->cacheSize >= manager->maxCacheSize){
        removeOldestFileTable(manager);
    }
    */
    

    int key = get_file_fid(file);
    gboolean flag = g_hash_table_insert(manager->hashtable, GINT_TO_POINTER(key), file);
    if(flag == FALSE) return 0;
    cache_touch(manager, file);
    manager->cacheSize++;//adiciona um no cache size
    printf("[ CACHE ] File %s inserted on Table (fid %d) cache size atual: %d\n", get_file_title(file), get_file_fid(file), manager->cacheSize);

    return key;

}

//Quando se quer usar um ficheiro esta funcao procura na hashtable se nao estiver procura em memoria, adiciona na hashtable e retorna
//o ficheiro mantem o seu fid antigo como chave (NULL - se der erro)
File* useExistingFile(Index_manager *manager, int key){
    char* path = manager->document_folder; 
    File* file;

    file = getFileByFid(manager, key);
    if(file == NULL){//se nao estiver na hashtable

        file = getExistingFile(key, path);
        if(file == NULL){
            printf("Erro ao carregar ficheiro:");
            return NULL;
        }
        if(indexFileTable(manager, file) == -1) return NULL;
        return file;
    }
    // Push file to cache head
    cache_touch(manager, file);
    return file;
}

//funcao para ir aos ficheiros buscar uma struct File especifica (NULL- se der erro)
File* getExistingFile(int key, char* path){

    char str[64];
    sprintf(str,"%s/%d", path, key);
    if(access(str, F_OK) == -1){//F_OK ou 0 checks if the file exists
        printf("[ ERROR ] O ficheiro nao existe em memoria.\n");
        return NULL;
    }

    int fd = open(str, O_RDONLY);
    if(fd == -1){//Verificar se abriu
        printf("falha ao abrir o ficheiro");
        return NULL;
    }
    
    File * file = malloc(getFileStructSize());//alocar memoria para um novo ficheiro

    size_t r = read(fd, file, getFileStructSize());
    if(r == -1){
        printf("read");
        close(fd);
        return NULL;
    }
        

    close(fd);
    return file;

}





int removeFileTable(Index_manager *manager, int key){
    //verificar se existe
    File* file = g_hash_table_lookup(manager->hashtable, GINT_TO_POINTER(key));

    if (file == NULL) {
        printf("[ CACHE ]File to remove (key %d) not found in CACHE!\n", key);
        return 0;
    }
    
    // Remove from cache queue
    GList* node = g_queue_find_custom(manager->usage_order, file, match_key);
    if(node) g_queue_delete_link(manager->usage_order, node);


    g_hash_table_remove(manager->hashtable, GINT_TO_POINTER(key));
    printf("[ CACHE ] File removed from position %d\n", get_file_fid(file));
    manager->cacheSize--;
    free(file);
    return key;
}

void destroyTable(Index_manager *manager){

    g_hash_table_destroy(manager->hashtable);
    g_queue_free(manager->usage_order);
    printf("HashTable destroyed.\n");
}

void freeIndexManager(Index_manager* manager){
    free(manager);
}

int get_fid_counter(Index_manager* i){

    if(i) return i->fid_counter;
    return -1;
}

File* getFileByFid(Index_manager* manager, int key){
    
    File* file = g_hash_table_lookup(manager->hashtable, GINT_TO_POINTER(key));

    if (file == NULL) {
        printf("[ CACHE ]: File with key %d not found on cache table\n", key);
        return NULL;
    }

    return file; //copia depois?
}

void printFileTable(Index_manager* manager){

    g_hash_table_foreach(manager->hashtable, printFileGlib, NULL);
}

