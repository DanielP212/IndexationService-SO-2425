#include <unistd.h>
#include <stdlib.h>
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
        int a_result;
        while((read(fifo, &a_result, sizeof(int))) < 0);
        printf("Operção realizada com sucesso! O fihceiro foi indexado com o identificador: %d\n", a_result);
        break;
    
    case CONSULT:
        //receber uma string com toda a informação do ficheiro e fazer parse
        char c_result[MAX_WRITE];
        while((read(fifo, c_result, MAX_WRITE)) < 0);
        char* copy = strdup(c_result);
        char final_results[4][200];
        char* token;
        int i = 0;

        while((token = strsep(&copy, "|"))){
            strcpy(final_results[i], token);
            i++;
        }
        
        printf("Os resultados da consulta são:\n");
        printf("Titulo: %s\n", final_results[0]);
        printf("Autores: %s\n", final_results[1]);
        printf("Ano: %s\n", final_results[2]);
        printf("Caminho: %s\n", final_results[3]);

        if(copy) free(copy);
        break;
    
    case REMOVE:
        int r_result;
        while((read(fifo, &r_result, sizeof(int))) <= 0);
        if(r_result == -1) printf("Ocorreu algum problema na resolução da operação, verifique a informação fornecida e tente novamente.");
        else printf("Operação realizada com sucesso! O fihceiro com id %d foi removido.\n", r_result);
        break;
    
    case LIST:
        int l_result = 0;
        
        //esperar o servidor dar alguma resposta
        while((read(fifo, &l_result, sizeof(int))) <= 0);
        
        //read(fifo, &result, sizeof(int));
        printf("O número de linhas do documento que contêm a palavra chave é: %d\n", l_result);
        break;

    case SEARCH:
            int read_file = 0;

            while((read(fifo, &read_file, sizeof(int))) <= 0);
            printf("Os identificadores dos ficheiros contendo a palavra chave são:\n");
            printf("%d\n", read_file); //dar print do primeiro valor (lido pelo loop anteriror)

            //dar print dos restantes valores
            while((read(fifo, &read_file, sizeof(int))) > 0) printf("%d\n", read_file);
        break;

    default:
        perror("Retorno do resultado tem operação não conhecida");
        break;
    }
}


int main(int argc, char* argv[]){
    char path[22];
    int pid = (int)getpid();
    sprintf(path, "tmp/dclient_%d", pid);
    mkfifo(path, 0666);
    
    
    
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
        snprintf(pipe_send, MAX_WRITE, "%s|%s|%s|%s|%s|%d\n", 
                argv[1], argv[2], argv[3], argv[4], argv[5], pid);

        write_to_pipe(pipe_send);
        //printf("got here\n");
        int fifo = open(path, O_RDONLY);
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
        
        int fifo = open(path, O_RDONLY);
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
        int fifo = open(path, O_RDONLY);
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

    } else if (!strcmp(argv[1], "-f")){
      write_to_pipe(argv[1]);
    }

    return 0;
}
