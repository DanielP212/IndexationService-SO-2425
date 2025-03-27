#ifndef QUERY_MANAGER_H
#define QUERY_MANAGER_H

#include "index_manager.h"
#include "operations.h"

typedef struct query Query;

void solve_query(Query* query, Index_manager* im);

#endif
