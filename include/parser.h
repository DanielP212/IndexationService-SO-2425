
typedef enum operation{
    ADD,
    CONSULT,
    REMOVE,
    SEARCH,
    LIST,
    INVALID
}Operation;

Operation whatoperation(char* arg);
Operation parse_msg(char* msg, char* fields[]);
