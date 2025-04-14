#ifndef FILE_H
#define FILE_H
#include <glib.h>
typedef struct file File;


int get_file_fid(File* f);
char* get_file_title(File* f);
void set_file_fid(File* f, int fid);
char* get_file_author(File* f);
int get_file_year(File* f);
char* get_file_path(File* f);
File* create_file(char* argv[]);
void destroy_file(File* f);

void printFileGlib(gpointer key, gpointer value, gpointer user_data);
void printFile(File* file);

size_t getFileStructSize();

File* create_copyFile(File * file);

#endif
