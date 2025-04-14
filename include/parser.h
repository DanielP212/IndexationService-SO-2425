#ifndef PARSER_H
#define PARSER_H

#include "operations.h"

Operation whatoperation(char* arg);
Operation parse_msg(char* msg, char* fields[], int* final_counter);

#endif
