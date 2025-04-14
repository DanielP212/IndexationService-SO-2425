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
    if(atoi(argv[1]) == 0) {
        return runfilecontent(*argv[1]);
        
    }
    
}

