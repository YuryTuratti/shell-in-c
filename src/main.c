#include "../include/enterpretador.h"
#include "../include/utils.h"
#include "../include/builtins.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 64

int main(void){

    char comando[1024];
    char *args[MAX_ARGS];

    builtins_init(); // salva a HOME do usuario

    while(1){
        printf("\033[32mshell-do-yury\033[0m >");

        // fgets retorna NULL no EOF (Ctrl+D) ou em erro: encerra o shell
        if(fgets(comando, sizeof(comando), stdin) == NULL){
            printf("\n");
            break;
        }
        comando[strcspn(comando,"\n")] = '\0';
        
        div_args(comando,args);
        enterpretador(args);
    }

    return 0;
}