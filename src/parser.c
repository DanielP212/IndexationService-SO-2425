#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef enum operation{
    ADD,
    CONSULT,
    REMOVE,
    SEARCH,
    LIST,
    INVALID
}Operation;

Operation whatoperation(char* arg){
    char* oparr[] = {"-a", "-c", "-d", "-s", "-l"};
    for(int i = 0; i < 5; i++){
        if(!strcmp(arg, oparr[i])) return i;
    }
    return INVALID;
}


Operation parse_msg(char* msg, char* fields[]){
    int counter = 0;
    char* aux = malloc(strlen(msg)+1);
    strcpy(aux,msg);

    // parse operation
    char* op;
    op = strsep(&aux, "<>");
    Operation optype = whatoperation(op);
    if(optype != INVALID){
        while(aux != NULL){
            fields[counter++] = strsep(&aux, "<>");
        }
    }
    if(aux) free(aux); // nao lembro se necessario
    return optype;
}
