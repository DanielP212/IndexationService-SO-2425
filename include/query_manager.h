#ifndef QUERY_MANAGER_H
#define QUERY_MANAGER_H

#include "index_manager.h"
#include "operations.h"

typedef struct query Query;

void solve_query(Query* query, Index_manager* im, int requester_fd);
Query* create_query(char* msg);
void destroy_query(Query* q);

Operation get_query_operation(Query* q);
int get_query_requesterPID(Query* q);
void print_Query(Query* q);
#endif
