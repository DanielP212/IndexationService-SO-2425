#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h> 
#include "index_manager.h"
#include "file.h"
#include "filecontenttest.h"

int time_to_float(char* time){
  int minutes = atoi(strsep(&time, "m")); 
  int seconds = atoi(strsep(&time, "."));
  int mili = atoi(strsep(&time, "s"));
  return ((minutes * 60) + seconds) * 1000 + mili;
}

void draw_bar(int mili, int max_size){
  int bar_num = mili / max_size;
  if(bar_num == 0) bar_num = 1;
  for(int i = 0; i < bar_num; i++){
    printf("#");
  }
  printf("\n");
}

int main(int argc, char* argv[]){
    int testtype = atoi(argv[1]);
    if(testtype == 0) return 1;
    if(testtype == 1) {
        return runfilecontent(&argv[1]);
    }
    if(testtype == 2){
      File* f = getExistingFile(atoi(argv[2]), argv[3]);
      printf("%s\n", get_file_path(f));
      return 0;
    }
    if(testtype == 3){
      char* times[argc-2];
      int militimes[argc-2];
      for(int i = 2; i < argc - 1; i++){
        times[i-2] = argv[i]; 
        militimes[i-2] = time_to_float(times[i-2]);
      }
      printf("%s | %.05d ms | ", argv[3], militimes[0]);
      draw_bar(militimes[0], 100);
    }
    return 0;
}

