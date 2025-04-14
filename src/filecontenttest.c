#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h> 
#include "index_manager.h"
#include "filecontenttest.h"
#include "file.h"

int runfilecontent(char* argv []){
    File* to_check = getExistingFile(atoi(argv[1]), argv[2]);
    int is_wrong = 0;

    if(strcmp(get_file_title(to_check), argv[3])){
        printf("\tWrong title:\n\t\t Expected: %s, Got: %s\n", argv[3], get_file_title(to_check));
        is_wrong = 1;
    }
    if(strcmp(get_file_author(to_check), argv[4])){
        printf("\tWrong Author:\n\t\t Expected: %s, Got: %s\n", argv[4], get_file_author(to_check));
        is_wrong = 1;
    }
    if(get_file_year(to_check) != atoi(argv[5])){
        printf("\tWrong Year:\n\t\t Expected: %s, Got: %d\n", argv[5], get_file_year(to_check));
        is_wrong = 1;
    }
    if(strcmp(get_file_path(to_check), argv[6])){
        printf("\tWrong Path:\n\t\t Expected: %s, Got: %s\n", argv[6], get_file_path(to_check));
        is_wrong = 1;
    }
    return is_wrong;
}
