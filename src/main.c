#include "../include/enterpretador.h"
#include "../include/utils.h"
#include "../include/builtins.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

int main(void){

    char comando[1024];
    char *args[MAX_ARGS];

    builtins_init(); // salva a HOME do usuario

    // o shell ignora Ctrl+C (SIGINT); so o programa em execucao e interrompido
    signal(SIGINT, SIG_IGN);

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