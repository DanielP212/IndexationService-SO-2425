#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "query_manager.h"
#include "operations.h"
#include "parser.h"

//File path do comando default de sistemas Unix based "grep"
#define GREP_FILE_PATH "/usr/bin/grep"

//Numero de caracters maximo que o comando grep -c pode retornar como resultado
#define MAX_OUTPUT_RESULT 11 

//Opcoes para o comando grep
#define GREP_OPTIONS "grep -c"

//Tamanho máximo para retornar o resultado da query de consulta
#define CONSULT_OUTPUT_SIZE 512

typedef struct query{
    int argc;
    char** argv;
    Operation op_type;
    int requester_pid;
} Query;


int solve_add_query(Index_manager* im, Query* q){
    File* f = create_file(q->argv);
    int added_at = addNewFile(im, f);
    printf("[ QUERY ] Added file at %d\n", added_at);
    return added_at;
}

int solve_remove_query(Index_manager* im, Query* q){
    int key = atoi(q->argv[0]);
    printf("Key to remove: %d\n", key);
    if(key <= 0){
        printf("Attemped a remove to an invalid key! Are you sure this behaviour is intended?\n");
        return -1;
    }
    int removed_from = deleteFile(im, key);
    return removed_from;
}

Query* create_query(char* msg){

    if(!msg){
        printf("Attempted to initialize Query with NULL message. Are you sure this behaviour is intended?\n");
        return NULL;
    }

    Query* new_query = malloc(sizeof(Query));
    char** fields = malloc(sizeof(char*) * 10);
    for(int i = 0; i < 10; i++) fields[i] = NULL;
    int counter = 0;
    new_query->argc = 10;
    new_query->op_type = parse_msg(msg, fields, &counter);
    new_query->argv = fields;
    //printf("COUNTER %s\n", fields[counter]);
    new_query->requester_pid = atoi(fields[counter - 1]);
    return new_query;
}

void destroy_query(Query* q){
    if(!q){
        printf("Attemped to destroy NULL query. Are you sure this behaviour is intended?\n");
        return;
    }

    for(int i = 0; i < q->argc; i++) free(q->argv[i]);
    free(q->argv);
    free(q);
}

Operation get_query_operation(Query* q){
    return q->op_type;
}

int get_query_requesterPID(Query* q){
    return q->requester_pid;
}

// FUNCTION TO SOLVE A QUERY

void print_Query(Query* q){
    printf("Query:");
    for(int i = 0; i < q->argc; i++){
        if(!q->argv[i]) break;
        printf(" %d:%s", i,q->argv[i]);
    }
    printf("\n");
}

int number_of_lines_with_keyword_in_file(Index_manager* im, char* keyword, int file_key){
    int final_result = -1;
    int pipe_fds[2];
    pid_t pid;
    File* target_file = useExistingFile(im, file_key);
    assert(target_file); 
    char* file_path = get_file_path(target_file);
    int status;

    if(pipe(pipe_fds) < 0){
        printf("Erro ao abrir o pipe na query de procura do numero de linhas com palavra-chave!!!");
    }
    

    if ((pid = fork()) < 0) printf("Erro ao criar processo filho para execução do grep na query de procura!!!");
    
    if(pid == 0){
        dup2(pipe_fds[1], 1); //usado para alterar o standard output do processo filho para o ficheiro pretendido neste caso write end do pipe
        
        //Confimar como é o file path pois o comando grep precisa de um path absoluto
        //ou relativo a diretoria presente para funcionar corretamente

        execl(GREP_FILE_PATH, "grep", "-c",keyword, file_path, NULL);
        //perror("Erro ao executar o comando grep dentro da função de search!!!");
        _exit(1);
    }else{
        close(pipe_fds[1]);
        waitpid(pid, &status, 0);
        if(WIFEXITED(status)){
            char result[MAX_OUTPUT_RESULT];
            int count = read(pipe_fds[0], result, sizeof(result) - 1);
            result[count] = '\0';
            final_result = atoi(result);
        }
        
    }
    close(pipe_fds[0]);
    free(file_path);
    return final_result;
}

//alterar pra processos pai de execl esperarem n sei se e possivel
void list_files_with_keyword(Index_manager* im, char* keyword, int* results, int nr_procs){
    int remaining_files = 0;
    int file_number = get_fid_counter(im);
    int proc_number = nr_procs;
    int files_per_proc = file_number / proc_number;
    pid_t pid = 0;
    pid_t pids[proc_number];
    int status;
    int final_pipe_fds[2];
    
    
    
    if(file_number % proc_number != 0) remaining_files = file_number - (files_per_proc * proc_number);
    if(file_number <= proc_number){ 
        proc_number = file_number;
        files_per_proc = 1;
        remaining_files = 0;
    }
    

    if(pipe(final_pipe_fds) < 0){
        printf("Erro ao abrir o pipe na query de procura com varios processos!!!");
    }

    for(int i = 0; i < proc_number; i++){

        if((pid = fork()) == 0){
            int start_fid = i * files_per_proc;
            int end_fid = start_fid + files_per_proc;

            if(remaining_files != 0 && (i+1 == proc_number)) end_fid += remaining_files;

            int l = 0;
            for(int k = start_fid; k < end_fid; k++){
                int fid_to_search = l + start_fid;
                l++;
                int pipe_fds[2];

                //printf("[ SEARCH QUERY ] Grabbing file %d\n", fid_to_search);
                File* file = useExistingFile(im, fid_to_search);
                if(!file) _exit(-1);
                char* path = get_file_path(file);

                
                if(pipe(pipe_fds) < 0) perror("[ SEARCH QUERY ] pipe auxiliar não abriu.\n");
                
                pid_t tmpPid;
                int status;
                if((tmpPid = fork()) == 0){
                    dup2(pipe_fds[1], 1);
                    execl(GREP_FILE_PATH, "grep", "-c" ,keyword, path, NULL);
                    _exit(-1);
                }
                else{
                    waitpid(tmpPid, &status, 0);
                    if(WIFEXITED(status)){
                        char result[MAX_OUTPUT_RESULT];
                        ssize_t count = read(pipe_fds[0], result, sizeof(result) - 1);
                        if (count > 0){
                            result[count] = '\0';
                            int final_result = atoi(result);
                            if(final_result) write(final_pipe_fds[1], &fid_to_search, sizeof(fid_to_search));
                        } 
                    }
                }
                
                if(path)free(path);
                close(pipe_fds[0]);
                close(pipe_fds[1]);
            }
            _exit(0);
        }
        else pids[i] = pid;
    }
    close(final_pipe_fds[1]);
    

    //espera ordenada pra receber os resultados de forma ordenada (nao obrigatorio)
    for(int j = 0; j < proc_number; j++){
        waitpid(pids[j], &status, 0);
        if(!WIFEXITED(status)) printf("O processo filho com pid %d não executou corretamente!!!", pids[j]);
    }
    
    printf("[ SEARCH QUERY ] Files per proc: %d, N of proc: %d\n", files_per_proc, nr_procs);
    printf("[ SEARCH QUERY ] Rem files: %d, Total files: %d\n", remaining_files, files_per_proc * nr_procs + remaining_files);
    printf("[ SEARCH QUERY ] Done waiting for children!\n");

    int result_index = 0;
    int fid;
    ssize_t bytes_read;
    char* ptr = (char *)&fid;
    while((bytes_read = read(final_pipe_fds[0], &fid, sizeof(fid))) > 0){
        ssize_t bytes_left = sizeof(fid) - bytes_read;
        while(bytes_left > 0) {
            ssize_t n = read(final_pipe_fds[0], ptr + bytes_read, bytes_left);
            if(n <= 0) break;
            bytes_read += n;
            bytes_left -= n;
        }
        if(bytes_read == sizeof(fid))
            results[result_index++] = fid;
    }
    printf("[ SEARCH QUERY ] Found %d files with keyword!\n", result_index);

    results[result_index] = -1;
    close(final_pipe_fds[0]);
    
}



int solve_search_query_l(Index_manager* im, char* argv[]){
    int result = 0;
    result = number_of_lines_with_keyword_in_file(im, argv[1], atoi(argv[0]));//keyword, key
    return result;
}


int* solve_search_query_s(Index_manager* im, char* argv[]){
    
    int* results = calloc(get_fid_counter(im),sizeof(int));//preenche tudo com 0s 
    if(argv[2] != NULL){
        int nr_procs = atoi(argv[1]);
        list_files_with_keyword(im, argv[0], results, nr_procs);
    }
    else{
        printf("[ SEARCH QUERY ] No number of processes received, using default 1.\n");
        list_files_with_keyword(im, argv[0], results, 1);
    }
    return results;
    
}

void send_Search_Query_Results_To_RequesterFIFO(int* results, int requester_fd){
    int tmp;
    for(int i = 0; results[i] != -1; i++){
        tmp = results[i];
        write(requester_fd, &tmp, sizeof(int));
    }
}

char* solve_consult_query(Index_manager* im, int key){
    File* file = useExistingFile(im, key);
    char* result = calloc(CONSULT_OUTPUT_SIZE, sizeof(char));
    snprintf(result,CONSULT_OUTPUT_SIZE, "%s|%s|%d|%s", get_file_title(file), get_file_author(file), get_file_year(file), get_file_path(file));  
    result[strlen(result)] = '\0';
    return result;
}




// FUNCTION TO SOLVE A QUERY
void solve_query(Query* query, Index_manager* im, int req_fd){
    if(!query) return;

    Operation op = query->op_type;

    switch(op){
        case ADD:
            int add_result = solve_add_query(im, query);
            write(req_fd, &add_result, sizeof(int));
            break;

        case CONSULT:
            int key = atoi(query->argv[0]);
            char* c_result = solve_consult_query(im, key);
            write(req_fd, c_result, strlen(c_result));
            if(c_result) free(c_result);
            break;

        case REMOVE:
            //-1 se falhou, o fid se funcionou
            int rm_result = solve_remove_query(im, query);
            write(req_fd, &rm_result, sizeof(int));
            break;

        case SEARCH:
            int* results = solve_search_query_s(im, query->argv);
            printf("[ SEARCH QUERY ] Finished query! Sending Results...\n");
            send_Search_Query_Results_To_RequesterFIFO(results, req_fd);
            printf("[ SEARCH QUERY ] Query DONE! Good job Wilson\n");
            free(results);
            
            break;

        case LIST:
            printf("VOU FAZER UMA LISTAGEM\n");
            int result = solve_search_query_l(im, query->argv);
            write(req_fd, &result, sizeof(int));
           
            break;

        default:
            break;

    } 
}

/* Versao da função corrigida pra numero de procs menor q numero de files indexados, e utilizando so exec
void list_files_with_keyword(Index_manager* im, char* keyword, int* results, int nr_procs){
    int remaining_files = 0;
    int file_number = get_fid_counter(im);
    int files_per_proc = file_number / nr_procs;
    pid_t pid = 0;
    pid_t pids[nr_procs] = {0};
    pid_t waiting_pid = 0;
    int status;
    char* command[COMMANDSIZE] = {0};
    int final_pipe_fds[2];
    
    
    
    if(file_number % nr_procs != 0) remaining_files = file_number - (files_per_proc * nr_procs);
    if(file_number <= nr_procs){ 
        nr_procs = file_number;
        files_per_proc = 1;
    }

    if(pipe(final_pipe_fds) < 0){
        printf("Erro ao abrir o pipe na query de procura com varios processos!!!");
    }

    //estou a assumir q os fids comecam no 1 e n no 0
    for(int i = 0; i < nr_procs; i++){
        if((pid = fork()) == 0){
            int start_fid = i * files_per_proc + 1;
            int end_fid = start_fid + files_per_proc - 1;

            if(remaining_files != 0 && i+1 == nr_procs) end_fid += remaining_files;

            for(int k = 0; k < end_fid; k++){
                int fid_to_search = k + start_fid;
                int pipe_fds[2];
                int system_result;

                File* file = getFileByFid(im, fid_to_search);
                char* path = strdup(get_file_path(file));

                
                if(pipe(pipe_fds) < 0) continue; //talvez meter mensagem de erro
                dup2(pipe_fds[1], 1);
                
                pid_t tmpPid;
                int status;
                if((tmpPid = fork()) == 0){
                    execl(GREP_FILE_PATH, GREP_OPTIONS, keyword, path, NULL);
                    printf("Problema ao execuatar grep nas pesquisa concorrente!!!");
                    _exit(-1);
                }
                else{
                    waitpid(tmpPid, &status, 0);
                    if(WIFEXITED(status)){
                        int count = read(pipe_fds[0], result, sizeof(result) - 1);
                        result[count] = '\0';
                        int final_result = atoi(result);
                        if(final_result) write(final_pipe_fds[1], &fid_to_search, sizeof(fid_to_search));
                    }
                }
                
                free(path);
                close(pipe_fds[0]);
                close(pipe_fds[1]);
            }
        }
        else pids[i] = pid;
    }
    
    //espera ordenada pra receber os resultados de forma ordenada (nao obrigatorio)
    for(int j = 0; j < nr_procs; j++){
        waiting_pid = waitPID(pids[j], &status, 0);
        if(WIFEXITED(status)){
            for(int l = 0; l<) 
        }
        else printf("O processo filho com pid %d não executou corretamente!!!", pids[j]);
    }
    
}






void list_files_with_keyword(Index_manager* im, char* keyword, int* results, int nr_procs){
    int remaining_files = 0;
    int file_number = get_fid_counter(im);
    int files_per_proc = file_number / nr_procs;
    pid_t pid = 0;
    pid_t pids[nr_procs];
    int status;
    char command[COMMANDSIZE] = {0};
    int final_pipe_fds[2];
    
    

    if(file_number % nr_procs != 0) remaining_files = file_number - (files_per_proc * nr_procs);


    if(pipe(final_pipe_fds) < 0){
        printf("Erro ao abrir o pipe na query de procura com varios processos!!!");
    }

    //estou a assumir q os fids comecam no 1 e n no 0
    for(int i = 0; i < nr_procs; i++){
        if((pid = fork()) == 0){
            int start_fid = i * files_per_proc + 1;
            int end_fid = start_fid + files_per_proc - 1;

            if(remaining_files != 0 && i+1 == nr_procs) end_fid += remaining_files;

            for(int k = 0; k < end_fid; k++){
                int fid_to_search = k + start_fid;

                File* file = getFileByFid(im, fid_to_search);
                if(!file){
                    return;
                }
                char* path = strdup(get_file_path(file));
                sprintf(command, "grep -c %s", path);
                free(path);

                FILE* fp = popen(command, "r");
                int fd = fileno(fp);
                
                
                char result[MAX_OUTPUT_RESULT] = {0};
                read(fd, result, sizeof(result) - 1);
                result[MAX_OUTPUT_RESULT] = '\0';
                int final_result = atoi(result);
                
                //escreve o real valor binario logo o pai pode ler diretamente
                if(final_result) write(final_pipe_fds[1], &fid_to_search, sizeof(fid_to_search));

                pclose(fp);
                
            }
            
            _exit(0);
        }
        else pids[i] = pid;
    }
    
    //espera que todos os processos filhos tenham acabado o trabalho
    for(int j = 0; j < nr_procs; j++){
        waitpid(pids[j], &status, 0);
        if(!WIFEXITED(status)) printf("O processo filho com pid %d não executou corretamente!!!", pids[j]);
    }

    int result_index = 0;
    int fid;
    while(read(final_pipe_fds[0], &fid, sizeof(fid)) > 0)
        results[result_index++] = fid;

    results[result_index] = -1;
    close(final_pipe_fds[0]);
    close(final_pipe_fds[1]);

    return;
}

*/
