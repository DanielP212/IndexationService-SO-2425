#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include "query_manager.h"
#include "operations.h"

//File path do comando default de sistemas Unix based "grep"
#define GREP_FILE_PATH "usr/bin/grep"
#define MAXFILENUMBER 10
//Numero de caracters maximo que o comando grep -c pode retornar como resultado
#define MAX_OUTPUT_RESULT 11 

typedef struct query{
    int argc;
    char** argv;
    Operation op_type;
} Query;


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



int number_of_lines_with_keyword_in_file(Index_manager* im, char* keyword, int file_key){
    int final_result = -1;
    int pipe_fds[2];
    pid_t pid;
    char* file_path = get_file_path(getFileByFid(im, file_key));
    int status;

    if(pipe(pipe_fds) < 0){
        printf("Erro ao abrir o pipe na query de procura do numero de linhas com palavra-chave!!!");
    }
    

    if ((pid = fork()) < 0) printf("Erro ao criar processo filho para execução do grep na query de procura!!!");
    
    if(pid == 0){
        dup2(pipe_fds[1], 1); //usado para alterar o standard output do processo filho para o ficheiro pretendido neste caso write end do pipe
        
          //Confimar como é o file path pois o comando grep precisa de um path absoluto
         //ou relativo a diretoria presente para funcionar corretamente

        execl(GREP_FILE_PATH, "-c", keyword, file_path,NULL);
        //perror("Erro ao executar o comando grep dentro da função de search!!!");
        _exit(1);
    }else{
        pid_t status_pid = wait(&status);
        if(WIFEXITED(status)){
            char result[MAX_OUTPUT_RESULT];
            int count = read(pipe_fds[0], result, sizeof(result) - 1);
            result[count] = '\0';
            final_result = atoi(result);
        }
        
    }

    return final_result;
}


int solve_search_query_l(Index_manager* im, char* argv[]){
    int result = 0;
    result = number_of_lines_with_keyword_in_file(im, argv[2], atoi(argv[1]));//keyword, key
    return result;
}


int* solve_search_query_s(Index_manager* im, char* argv[]){
    
    int* results = calloc(get_fid_counter(im),sizeof(int));//preenche tudo com 0s 
    //list_files_with_keyword(im, argv[2], result);
    return results;
    
}



// FUNCTION TO SOLVE A QUERY
void solve_query(Query* query, Index_manager* im){
    if(!query) return;

    Operation op = query->op_type;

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
            int search_type = (query->op_type == LIST ? 1 : 2);
            if(search_type==1) solve_search_query_l(im,query->argv);
            if(search_type==2) solve_search_query_s(im,query->argv);
        
            break;

        case LIST:
            break;

        default:
            break;

    } 
}

