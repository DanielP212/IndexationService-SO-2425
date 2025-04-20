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
#define PATHSIZE 22 //tamanho de tmp/dclient_ + 10 char(maximo do inteiro) 

//nao tirem isto nao consigo usar o make
//gcc src/dserver.c src/index_manager.c src/file.c src/query_manager.c src/parser.c $(pkg-config --cflags --libs glib-2.0) -Iinclude
// ./a.out 

int main(int argc, char* argv[]){
    if(argc < 2) perror("Insuficient arguments on server launch.");
    char document_folder[64];
    strncpy(document_folder, argv[1], sizeof(document_folder) - 1);
    int cache_size = atoi(argv[2]);


    //TESTES
    /*
    char* args[] = {"Title", "skibidi", "2024", "/path" };
    char* args2[] = {"Title2", "skibidi2", "2025", "/path2" };
    char* args3[] = {"Title3", "skibidi2", "2025", "/path" };
    char* args4[] = {"Title4", "skibidi2", "2025", "/path" };
    char* args5[] = {"Title5", "skibidi2", "2025", "/path" };
    char* args6[] = {"Title6", "skibidi2", "2025", "/path" };

    File* f = create_file(args);
    File* f2 = create_file(args2);
    File* f3 = create_file(args3);
    File* f4 = create_file(args4);
    File* f5 = create_file(args5);
    File* f6 = create_file(args6);

    Index_manager* index_manager = initIndexManager(cache_size);
    
    addNewFile(index_manager, f, document_folder);
    addNewFile(index_manager, f2, document_folder);
    addNewFile(index_manager, f3, document_folder);
    addNewFile(index_manager, f4, document_folder);
    addNewFile(index_manager, f5, document_folder);
    addNewFile(index_manager, f6, document_folder);

    printFileTable(index_manager);

    removeFileTable(index_manager, 1);

    printFileTable(index_manager);

    useExistingFile(index_manager, 1, document_folder);

    //deleteFile(index_manager, 0, document_folder);

    printFileTable(index_manager);
    */
    /*
    indexFileTable(index_manager, f);
    indexFileTable(index_manager, f2);
    indexFileTable(index_manager, f3);

    printFileTable(index_manager);

    indexFileTable(index_manager, f4);

    printFileTable(index_manager);

    //printFile(getFileByFid(index_manager, 0));

    removeFileTable(index_manager, 1);

    printFileTable(index_manager);

    indexFileTable(index_manager, f5);
    indexFileTable(index_manager, f6);

    printFileTable(index_manager);
    
    destroyTable(index_manager);
    freeIndexManager(index_manager);
    */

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
        dfifo = open(FIFO, O_RDONLY);
        while(1){
            memset(fifo_in, 0, MAX_READ);
            ssize_t bytes_read;

            if((bytes_read = read(dfifo, fifo_in, MAX_READ - 1)) > 0){
                fifo_in[bytes_read] = '\0';
                if(!strcmp(fifo_in, "-f")){
                  close(dfifo);
                  return 0;
                }

                printf("[ CHILD ] CHILD READS %s\n", fifo_in);
                write(fildes[1], fifo_in, MAX_READ);
            }
            else if (bytes_read == 0){
                usleep(1000);
                continue;
            } else {
              perror("read\n");
            }
        }
        close(dfifo);
    } else {
        // Pai
        Index_manager* index_manager = initIndexManager(cache_size, document_folder);
        close(fildes[1]);
        char res[MAX_READ];
        //O read n retorna 0 enquanto houver algum processo com o pipe aberto em modo write
        while(read(fildes[0], res, MAX_READ) > 0){
            printf("[ PARENT ] PARENT RECEIVES: %s\n", res);
            Query* q = create_query(res);
            //print_Query(q);
            //q = NULL;
            
            int requester_pid = get_query_requesterPID(q);
            char path_to_requester[PATHSIZE]; //tamanho de tmp/dclient_ + 10 char(maximo do inteiro) 
            sprintf(path_to_requester, "tmp/dclient_%d", requester_pid);
            int requester_fifo = open(path_to_requester, O_WRONLY);

            solve_query(q, index_manager, requester_fifo);
            destroy_query(q); 
            close(requester_fifo);
            //printFileTable(index_manager);
        }
    }
    
    printf("[ SERVER ] STOPPING\n");
    return 0;
}
