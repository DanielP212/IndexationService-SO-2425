#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>
#include "file.h"
#include "index_manager.h"


typedef struct index_manager{
    int fid_counter;
    GHashTable *hashtable;
    int maxCacheSize;
    int cacheSize;
    
}Index_manager;

void free_key(gpointer key) {
    g_free(key); // Free the memory allocated for the key
}


Index_manager* initIndexManager(int maxCacheSize){

    Index_manager *index_manager = malloc(sizeof(Index_manager));

    index_manager->hashtable = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)destroy_file);

    index_manager->cacheSize = 0;

    index_manager->fid_counter = 0;

    index_manager->maxCacheSize = maxCacheSize;

    printf("Index manager initialized.\n");
    
    return index_manager;
}

void find_lowest_value(gpointer key, gpointer value, gpointer user_data) {
    int **lowest_value = (int **)user_data;

    // If it's the first iteration, set the lowest_value to the current value
    if (*lowest_value == NULL || *((int *)value) < **lowest_value) {
        *lowest_value = (int *)value;
    }
}

void removeOldestFileTable(Index_manager *manager){

    int *lowest_value = NULL;

    g_hash_table_foreach(manager->hashtable, find_lowest_value, &lowest_value);

    if (lowest_value != NULL) {
        removeFileTable(manager, *lowest_value);  
    }

}

int indexFileTable(Index_manager *manager, File *file){

    if(manager->cacheSize >= manager->maxCacheSize){
        removeOldestFileTable(manager);
    }

    set_file_fid(file, manager->fid_counter++); 
    int key = get_file_fid(file);
    g_hash_table_insert(manager->hashtable, GINT_TO_POINTER(key), file);
    manager->cacheSize++;//adiciona um no cache size
    printf("File %s inserted on position: %d cache size atual: %d\n", get_file_title(file), get_file_fid(file), manager->cacheSize);

    return key;

}

int removeFileTable(Index_manager *manager, int key){
    //verificar se existe
    File* file = g_hash_table_lookup(manager->hashtable, GINT_TO_POINTER(key));

    if (file == NULL) {
        printf("Error: Can not remove - File with key %d not found\n", key);
        return 0;
    }

    g_hash_table_remove(manager->hashtable, GINT_TO_POINTER(key));
    printf("File removed from position %d\n", key);
    manager->cacheSize--;
    return key;
}

void destroyTable(Index_manager *manager){

    g_hash_table_destroy(manager->hashtable);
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
        printf("Error: File with key %d not found\n", key);
        return NULL;
    }

    return file; //copia depois?
}

void printFileTable(Index_manager* manager){

    g_hash_table_foreach(manager->hashtable, printFileGlib, NULL);
}

