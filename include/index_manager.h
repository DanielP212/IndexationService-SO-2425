#ifndef INDEX_MANAGER_H
#define INDEX_MANAGER_H
#include "file.h"

typedef struct index_manager Index_manager;

Index_manager* initIndexManager(int maxCacheSize, char* document_folder);

char* get_document_folder(Index_manager* im);

int indexFileTable(Index_manager *manager, File *file);

int removeFileTable(Index_manager *manager, int key);

void destroyTable(Index_manager *manager);

int get_fid_counter(Index_manager* i);

File* getFileByFid(Index_manager* manager, int key);

void printFileTable(Index_manager* manager);

void freeIndexManager(Index_manager* manager);

int addNewFile(Index_manager *manager, File *file);

int deleteFile(Index_manager *manager, int fid);

File* useExistingFile(Index_manager *manager, int key);
File* getExistingFile(int key, char* path);

#endif

