#include "../include/interpretador.h"
#include "../include/builtins.h"
#include "../include/process.h"
#include <stddef.h>

void interpretador(char *args[]){
    
    if(args[0] == NULL)
        return;
    
    if(executar_builtins(args)){
        return;
    }

    cmd_externo(args);
}