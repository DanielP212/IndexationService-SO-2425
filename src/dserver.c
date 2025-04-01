#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include "index_manager.h"
#include "query_manager.h"

#define FIFO "tmp/dfifo"
#define MAX_READ 512
#define MAXFILENUMBER 1000 //usado no search para um array de resultados(pode ser no maximo o numero de ficheiros), posso alterar pra ser dinamico mas n sei se e muito util?

//nao tirem isto nao consigo usar o make
//gcc src/dserver.c src/index_manager.c src/file.c src/query_manager.c src/parser.c $(pkg-config --cflags --libs glib-2.0) -Iinclude

int main(int argc, char* argv[]){
    //if(argc < 2) perror("Insuficient arguments on server launch.");
    //char document_folder[64] = argv[1];
    //int cache_size = atoi(argv[2]);

    //TESTES
    
    char* args[] = {"Title", "skibidi", "2024", "/path" };
    char* args2[] = {"Title2", "skibidi2", "2025", "/path" };

    File* f = create_file(args);

    Index_manager* index_manager = initIndexManager();


    indexFileTable(index_manager, f);

    printFileTable(index_manager);

    printFile(getFileByFid(index_manager, 0));

    removeFileTable(index_manager, 0);
    
    destroy_file(f);

    destroyTable(index_manager);
    freeIndexManager(index_manager);


    // Execucao normal do programa em cima disto são testes
    //
    int fildes[2];
    pipe(fildes);

    pid_t pid = fork();
    
    if(pid == 0){
        // Filho
        close(fildes[0]);

        //open named pipe
        mkfifo(FIFO, 0666);
        char fifo_in[MAX_READ];
        int dfifo; //fifo pipe descriptor
        //write(fildes[1])
        while(1){

            dfifo = open(FIFO, O_RDONLY);
            if(read(dfifo, fifo_in, MAX_READ) < 0) continue;
            write(fildes[1], fifo_in, MAX_READ);
            printf("CHILD READS %s\n", fifo_in);
            //solve_query(fifo_in, index_manager);
            close(dfifo);
        }
    } else {
        // Pai
        close(fildes[1]);
        char res[MAX_READ];
        while(read(fildes[0], res, MAX_READ) > 0){
            //printf("PARENT RECEIVES: %s\n", res);
            Query* q = create_query(res);
            print_Query(q);
            q = NULL;
        }
    }
    
    return 0;
}
