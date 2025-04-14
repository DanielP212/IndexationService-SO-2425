#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include "operations.h"

#define FIFO "tmp/dfifo"
#define MAX_WRITE 512


int is_fifo_open(){
    int dfifo = open(FIFO, O_WRONLY | O_NONBLOCK);
    if(dfifo == -1){
        return 1;
    }
    close(dfifo);
    return 0;
}


void write_to_pipe(char* message){
    int dfifo;
    dfifo = open(FIFO, O_WRONLY);
    write(dfifo, message, strlen(message)+1);
    close(dfifo);
}

void display_Query_Results(int fifo, Operation op_type){
    switch (op_type){

    case ADD:


        break;
    
    case CONSULT:


        break;
    
    case REMOVE:


        break;
    
    case LIST:
        int result = 0;
        read(fifo, &result, sizeof(int));
        printf("O número de linhas do documento que contêm a palavra chave é: %d\n", result);
        break;

    case SEARCH:
            int read_file = 0;
            printf("Os identificadores dos ficheiros contendo a palavra chave são:\n");
            //ta errado pq o pai pode demorar a escrever os resultados.
            while((read(fifo, &read_file, sizeof(int))) > 0) printf(("%d\n", read_file));
        break;

    default:
        perror("Retorno do resultado tem operação não conhecida")
        break;
    }
}


int main(int argc, char* argv[]){
    char path[22];
    int pid = (int)getpid();
    sprintf(path, "tmp/dclient_%d", pid);
    mkfifo(path, 0666);
    int fifo = open(path, O_RDONLY);
    
    
    if(argc < 2) {
        printf("Sem argumentos! Usa -h\n");
        return 0;
    }
    
    if(!strcmp(argv[1], "-a")){
        if(argc < 6){
            perror("Insuficientes argumentos para adicionar ficheiro!");
            return -1;
        }

        char pipe_send[MAX_WRITE];
        //separador bem fancy porque sim
        //bite me
        // :)
        snprintf(pipe_send, MAX_WRITE, "%s|%s|%s|%s|%s|%d", 
                argv[1], argv[2], argv[3], argv[4], argv[5], pid);

        write_to_pipe(pipe_send);
        display_Query_Results(fifo, ADD);
        return 0;
    
    } else if(!strcmp(argv[1], "-c") || !strcmp(argv[1], "-d") || (!strcmp(argv[1], "-s") && argc == 3)){
        if(argc < 3){
            perror("Insuficientes argumentos para realizar a operacao!");
            return -1;
        }
        char pipe_send[MAX_WRITE];

        snprintf(pipe_send, MAX_WRITE, "%s|%s|%d",
                argv[1], argv[2], pid);

        write_to_pipe(pipe_send);
        if(!strcmp(argv[1], "-c")) display_Query_Results(fifo, CONSULT);
        if(!strcmp(argv[1], "-d")) display_Query_Results(fifo, REMOVE);
        if(!strcmp(argv[1], "-s")) display_Query_Results(fifo, SEARCH);
        return 0;
    } else if (!strcmp(argv[1], "-l") ||  (!strcmp(argv[1], "-s") && argc == 4)){
        if(argc < 4){
            perror("Insuficientes argumentos para a operacao!");
            return -1;
        }
        char pipe_send[MAX_WRITE];
        
        snprintf(pipe_send, MAX_WRITE, "%s|%s|%s|%d",
                argv[1], argv[2], argv[3], pid);

        write_to_pipe(pipe_send);

        if(!strcmp(argv[1], "-l")) display_Query_Results(fifo, LIST);
        if(!strcmp(argv[1], "-s")) display_Query_Results(fifo, SEARCH);
        return 0;
     
    }else if(!strcmp(argv[1], "-h")){
        printf("Para anexar um fichero\n    -> dclient -a 'title' 'authors' 'year' 'path'\n");
        printf("Para consultar um fichero\n    -> dclient -c 'key'\n");
        printf("Para remover um fichero\n    -> dclient -d 'key'\n");
        printf("Para listar um fichero\n    -> dclient -l 'key' 'keyword'\n");
        printf("Para listar ficheros\n    -> dclient -s 'keyword'\n");
        return 0;

    }

    return 0;
}
