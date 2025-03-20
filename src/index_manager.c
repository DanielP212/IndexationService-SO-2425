#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <glib.h>
#include "file.h"


// Provavelmente tem de ser mudado
// Acredito que simplesmente indexar num array fique uma
// bela porcaria
// :)
typedef struct index_manager{
    int fid_counter;
    File** indexed_files;
    GHashTable *hashtable;
    
}Index_manager;

void initIndexManager(){

    Index_manager index_manager;

    GHashTable *hashtable = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, g_free);
}

int get_fid_counter(Index_manager* i){
    if(i) return i->fid_counter;
    return -1;
}

File* get_file_by_fid(Index_manager* i){
    //FAZER ISTO QUANDO SE PENSAR NUMA FORMA DE INDEXAR
    return NULL;
}

int index_file(Index_manager* i){
    //FAZER ISTO QUANDO SE PENSAR NUMA FORMA DE INDEXAR
    return 1;
}
