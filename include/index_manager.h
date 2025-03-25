#include "file.h"

typedef struct index_manager Index_manager;

Index_manager *initIndexManager();

int indexFileTable(Index_manager *manager, File *file);

void removeFileTable(Index_manager *manager, int key);

void destroyTable(Index_manager *manager);

int get_fid_counter(Index_manager* i);

File* getFileByFid(Index_manager* manager, int key);

void freeIndexManager(Index_manager* manager);

