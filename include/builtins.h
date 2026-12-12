#ifndef BUILTINS_H
#define BUILTINS_H

void builtins_init(void);
int executar_builtins(char *args[]);
void cmd_cd(char *args[]);
void cmd_pwd(char *args[]);
void cmd_clear(char *args[]);
void cmd_help(char *args[]);
void cmd_mkdir(char *args[]);
void cmd_exit(char *args[]);
void cmd_delete(char *args[]);
void cmd_ls(char *args[]);

#endif
