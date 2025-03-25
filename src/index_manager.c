#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>
#include "file.h"
#include "index_manager.h"


typedef struct index_manager{
    int fid_counter;
    GHashTable *hashtable;
    
}Index_manager;

Index_manager* initIndexManager(){

    Index_manager *index_manager = malloc(sizeof(Index_manager));

    index_manager->hashtable = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, NULL);
    index_manager->fid_counter = 0;

    printf("Index manager initialized.\n");
    
    return index_manager;
}

int indexFileTable(Index_manager *manager, File *file){
    set_file_fid(file, manager->fid_counter++); 
    g_hash_table_insert(manager->hashtable, GINT_TO_POINTER(get_file_fid(file)), file);
    printf("File %s inserted on position: %d\n", get_file_title(file), get_file_fid(file));
    return get_file_fid(file);

}

int removeFileTable(Index_manager *manager, int key){

    g_hash_table_remove(manager->hashtable, GINT_TO_POINTER(key));
    printf("File removed from position %d\n", key);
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
    return file; //copia depois?
}

