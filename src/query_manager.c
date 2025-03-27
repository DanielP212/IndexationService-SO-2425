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



int solve_add_query(Index_manager* im, char* argv[]){
    File* f = create_file(argv);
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
            int search_type = (strcmp(query,"-l") == 0 ? 1 : 2);
            solve_search_query(im, fields, search_type);

            break;

        case LIST:
            break;

        default:
            break;

    } 
}

