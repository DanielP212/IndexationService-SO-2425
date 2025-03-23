#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include "parser.h"




void solve_query(Operation op, char* argv[]){
    pid_t pid = fork();
    if(pid != 0) return;

    switch(op){
        case ADD:
            break;

        case CONSULT:
            break;

        case REMOVE:
            break;

        case SEARCH:
            break;

        case LIST:
            break;

        default:
            break;

    } 
}
