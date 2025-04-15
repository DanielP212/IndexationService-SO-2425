#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "parser.h"
#include "operations.h"

Operation whatoperation(char* arg){
    char* oparr[] = {"-a", "-c", "-d", "-s", "-l"};
    for(int i = 0; i < 5; i++){
        if(!strcmp(arg, oparr[i])) return i;
    }
    return INVALID;
}


Operation parse_msg(char* msg, char* fields[], int* final_counter){
    int counter = 0;
    char* aux = malloc(strlen(msg)+1);
    strcpy(aux,msg);

    // parse operation
    char* op;
    op = strsep(&aux, "|");
    Operation optype = whatoperation(op);
    if(optype != INVALID){
        while(aux != NULL){
            fields[counter++] = strdup(strsep(&aux, "|"));
            //printf("[ PARSER ] FIELD %d : %s\n", counter - 1,fields[counter - 1]);
        }
        (*final_counter) = counter;
    }
    if(aux) free(aux); // nao lembro se necessario
    //printf("[ PARSER ] OPERATION: %d\n", optype);
    return optype;
}
