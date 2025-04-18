#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h> 
#include "index_manager.h"
#include "file.h"
#include "filecontenttest.h"

int main(int argc, char* argv[]){
    int testtype = atoi(argv[1]);
    if(testtype == 0) return 1;
    if(testtype == 1) {
        return runfilecontent(&argv[1]);
    }
    if(testtype == 2){
      File* f = getExistingFile(atoi(argv[1]), argv[2]);
      printf("%s\n", get_file_path(f));
      return 0;
    }
    return 0;
}

