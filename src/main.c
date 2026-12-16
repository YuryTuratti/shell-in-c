#include "../include/interpretador.h"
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
        printf("\033[32mshell-do-yury\033[0m > ");
        fflush(stdout);

        // fgets retorna NULL no EOF (Ctrl+D) ou em erro: encerra o shell
        if(fgets(comando, sizeof(comando), stdin) == NULL){
            printf("\n");
            break;
        }

        // buffer cheio sem '\n': se ainda sobrar texto na linha, ela e longa demais.
        // descarta o resto ate o '\n' para nao executar o pedaco como outro comando
        size_t tamanho = strlen(comando);
        if(tamanho == sizeof(comando) - 1 && comando[tamanho - 1] != '\n'){
            int c = getchar();
            if(c != '\n' && c != EOF){
                while((c = getchar()) != '\n' && c != EOF);
                fprintf(stderr, "\033[31mlinha muito longa\033[0m\n");
                continue;
            }
        }

        comando[strcspn(comando,"\n")] = '\0';
        
        div_args(comando,args);
        interpretador(args);
    }

    return 0;
}