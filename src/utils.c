#include "../include/utils.h"

#include <string.h>

void div_args(char comando[], char *args[]){
    
    char* token;
    int i = 0;
    
    token = strtok(comando, " \t\r\n");
    
    while(token != NULL && i < MAX_ARGS - 1){
        args[i] = token;
        i++;

        token = strtok(NULL, " \t\r\n");
    }

    args[i] = NULL;

}
