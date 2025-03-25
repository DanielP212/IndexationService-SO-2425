#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include "file.h"
#include "index_manager.h"
#include "parser.h"



int solve_add_query(Index_manager* im, char* argv[]){
    File* f = create_file(argv);
    int added_at = indexFileTable(im, f);
    return added_at;
}

int solve_remove_query(Index_manager* im, char* argv[]){
    int key = atoi(argv[1]);
    if(key <= 0) return -1;
    int removed_from = removeFileTable(im, key);
    return removed_from;
}

void solve_query(char* query, Index_manager* im){
    if(!query) return;

    //pid_t pid = fork();
    //if(pid != 0) return;
    
    char* fields[10];
    Operation op = parse_msg(query, fields);

    switch(op){
        case ADD:
            solve_add_query(im, fields);
            break;

        case CONSULT:
            break;

        case REMOVE:
            solve_remove_query(im, fields);
            break;

        case SEARCH:
            break;

        case LIST:
            break;

        default:
            break;

    } 
}

