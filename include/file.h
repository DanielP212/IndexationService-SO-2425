#ifndef FILE_H
#define FILE_H

typedef struct file File;


int get_file_fid(File* f);
char* get_file_title(File* f);
void set_file_fid(File* f, int fid);
char* get_file_author(File* f);
int get_file_year(File* f);
char* get_file_path(File* f);
File* create_file(char* argv[]);
void destroy_file(File* f);

#endif
