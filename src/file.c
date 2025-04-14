#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>

#define TITLE_SIZE 200
#define AUTHOR_SIZE 200
#define PATH_SIZE 64

char* strdup(const char* s);

typedef struct file{
    int fid;
    char title[200];
    char authors[200];
    int year;
    char path[64];
}File;

int get_file_fid(File* f){
    if(f) return f->fid;
    return -1;
}

void set_file_fid(File* f, int fid){
    f->fid = fid;
}

char* get_file_title(File* f){
    if(f){
        char* ret = strdup(f->title);
        return ret;
    }
    return NULL;
}

char* get_file_author(File* f){
    if(f){
        char* ret = strdup(f->authors);
        return ret;
    }
    return NULL;
}

int get_file_year(File* f){
    if(f) return f->year;
    return -1;
}

char* get_file_path(File* f){
    if(f) return strdup(f->path);
    return NULL;
}

File* create_file(char* argv[]){
    int arg_counter = 0;
    File* new_f = malloc(sizeof(File));
    new_f->fid = -1;
    strncpy(new_f->title, (argv[arg_counter++]), sizeof(new_f->title)-1);
    strncpy(new_f->authors, (argv[arg_counter++]), sizeof(new_f->authors)-1);
    new_f->year = atoi(argv[arg_counter++]);
    strncpy(new_f->path, (argv[arg_counter++]), sizeof(new_f->path)-1);
    
    return new_f;
}

File* create_copyFile(File * file){
    
    File* new_f = malloc(sizeof(File));
    new_f->fid = -1;
    strncpy(new_f->path, file->path, sizeof(new_f->path)-1);
    strncpy(new_f->authors, file->authors, sizeof(new_f->authors)-1);
    new_f->year = file->year;
    strncpy(new_f->title, file->title, sizeof(new_f->title)-1);
    
    return new_f;
}

void destroy_file(File* f){
    if(!f) return;
    free(f);
    // :) 
}

void printFileGlib(gpointer key, gpointer value, gpointer user_data) {
    File *file = (File *)value;
    // Dereference key to get the integer value
    printf("Key: %d, Title: %s, Fid: %d, Authors: %s, Year: %d, Path: %s \n", 
           file->fid, file->title, file->fid, file->authors, file->year, file->path);
}

void printFile(File* file) {

    if(file == NULL) return;
    
    printf("Key: %d, Title: %s, Fid: %d, Authors: %s, Year: %d, Path: %s \n", 
           file->fid, file->title, file->fid, file->authors, file->year, file->path);
}

size_t getFileStructSize(){
    return sizeof(File);
}



