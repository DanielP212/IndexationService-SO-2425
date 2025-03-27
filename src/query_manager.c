#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include "file.h"
#include "parser.h"
#include "query_manager.h"

typedef struct query {
    Operation op_type;
    char** argv;
    int argc;

} Query;


Query* create_query(char* msg){
    if(!msg){
        printf("Attempted to initialize Query with NULL message. Are you sure this behaviour is intended?\n");
        return NULL;
    }
    Query* new_query = malloc(sizeof(Query));
    char** fields = malloc(sizeof(char*) * 10);
    for(int i = 0; i < 10; i++) fields[i] = NULL;

    new_query->argc = 10;
    new_query->op_type = parse_msg(msg, fields);
    new_query->argv = fields;
    return new_query;
}

void destroy_query(Query* q){
    if(!q){
        printf("Attemped to destroy NULL query. Are you sure this behaviour is intended?\n");
    }

    for(int i = 0; i < q->argc; i++) free(q->argv[i]);
    free(q->argv);
    free(q); 
}

Operation get_query_operation(Query* q){
    return q->op_type;
}


int solve_add_query(Index_manager* im, Query* q){
    File* f = create_file(q->argv);
    int added_at = indexFileTable(im, f);
    return added_at;
}

int solve_remove_query(Index_manager* im, Query* q){
    int key = atoi(q->argv[1]);
    if(key <= 0){
        printf("Attemped a remove to an invalid key! Are you sure this behaviour is intended?\n");
        return -1;
    }
    int removed_from = removeFileTable(im, key);
    return removed_from;
}


// FUNCTION TO SOLVE A QUERY

void solve_query(Query* query, Index_manager* im){
    if(!query) return;

    Operation op = get_query_operation(query);

    switch(op){
        case ADD:
            solve_add_query(im, query);
            break;

        case CONSULT:
            break;

        case REMOVE:
            solve_remove_query(im, query);
            break;

        case SEARCH:
            break;

        case LIST:
            break;

        default:
            break;

    } 
}

