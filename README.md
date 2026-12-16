# Shell do Yury

Um shell desenvolvido em **C**, criado do zero para estudar conceitos de sistemas operacionais, manipulação de processos, parsing de comandos, gerenciamento de diretórios e desenvolvimento multiplataforma.

<!-- TODO: adicionar GIF/print do shell rodando -->

> 🚧 **Projeto em desenvolvimento**

## Sobre o projeto

O **Shell do Yury** é um shell de terminal desenvolvido do zero utilizando a linguagem C.

O objetivo é entender, na prática, como um shell funciona internamente: como comandos são recebidos, separados, interpretados e executados pelo sistema operacional.

O projeto também busca oferecer suporte a diferentes sistemas operacionais, abstraindo diferenças entre **Windows, Linux e macOS**.

## Funcionalidades

Atualmente, o Shell do Yury possui:

* [x] Parser de argumentos utilizando `strtok()`
* [x] `cd`
* [x] `cd ~`
* [x] `pwd`
* [x] `clear`
* [x] `help`
* [x] `delete`
* [x] `exit`
* [x] Execução de comandos externos do sistema (`ls`, `mkdir`, `rm`, etc.)
* [x] Ctrl+C interrompe o programa em execução sem fechar o shell
* [x] Identificação do sistema operacional
* [x] Abstração de operações específicas do sistema operacional
* [x] Busca automática da pasta `HOME`
* [x] Arquivo externo para documentação dos comandos

## Comandos disponíveis

### `cd`

Altera o diretório atual.

```bash
cd diretorio
```

Exemplo:

```bash
cd projetos
```

### `cd ~` ou `cd`

Vai para a pasta `HOME` do usuário.

```bash
cd ~
cd
```

### `pwd`

Mostra o diretório atual.

```bash
pwd
```

### `delete`

Remove um diretório **vazio**. Para apagar arquivos, use o `rm` do sistema.

```bash
delete nome
```

### `clear`

Limpa o terminal.

```bash
clear
```

O comando utilizado internamente é adaptado de acordo com o sistema operacional.

### `help`

Mostra os comandos disponíveis no Shell do Yury.

```bash
help
```

A documentação é carregada a partir de um arquivo externo.

### `exit`

Encerra o Shell do Yury.

```bash
exit
```

### Comandos do sistema

Qualquer comando que não seja interno é executado pelo sistema operacional (`fork` + `execvp` + `waitpid`), com todos os seus argumentos:

```bash
ls -la
mkdir -p pasta/subpasta
rm arquivo.txt
sleep 10
```

Ctrl+C interrompe o comando em execução, mas o shell continua aberto.

## Arquitetura

O projeto possui uma camada de abstração para lidar com diferenças entre sistemas operacionais.

Por exemplo:

```c
#ifdef _WIN32

#define CHANGE_DIR(path) _chdir(path)
#define DELETE_DIR(path) _rmdir(path)
#define CLEAR_SHELL "cls"

#else

#define CHANGE_DIR(path) chdir(path)
#define DELETE_DIR(path) rmdir(path)
#define CLEAR_SHELL "clear"

#endif
```

Assim, o restante do shell pode utilizar:

```c
CHANGE_DIR(path);
```

sem precisar conhecer diretamente a implementação específica de cada sistema operacional.

### Fluxo atual

```text
                  Usuário
                     │
                     ▼
              Comando digitado
                     │
                     ▼
                 div_args()
                     │
                     ▼
             Array de argumentos
                     │
                     ▼
              interpretador()
                     │
          ┌──────────┴──────────┐
          │                     │
          ▼                     ▼
   Comandos internos      Comandos externos
          │              (fork + execvp + waitpid)
          ▼                     │
   cd / pwd / delete            ▼
   clear / help / exit   ls / mkdir / rm ...
```

## Tecnologias

* C
* GCC
* APIs POSIX
* Manipulação de arquivos
* Manipulação de diretórios
* Parsing de strings
* Variáveis de ambiente

## Estrutura do projeto

```text
shell-in-c/
├── include/
│   ├── builtins.h
│   ├── interpretador.h
│   ├── process.h
│   └── utils.h
├── src/
│   ├── main.c           # loop principal (prompt + leitura)
│   ├── utils.c          # div_args(): separa o comando em argumentos
│   ├── interpretador.c  # decide entre builtin e comando externo
│   ├── builtins.c       # cd, pwd, delete, clear, help, exit
│   └── process.c        # comandos externos com fork/execvp/waitpid
├── docs/
│   └── help.txt
├── LICENSE
├── Makefile
└── README.md
```

## Compilação

### Linux / macOS

```bash
make          # compila e gera o executável ./shell
make run      # compila e executa
make debug    # compila com -g e AddressSanitizer
make clean    # remove build/ e o executável
```

> O caminho do `help.txt` é definido em tempo de compilação, então o comando `help` funciona de qualquer diretório.

### Windows

O suporte a Windows ainda não está funcional: a execução de comandos externos usa `fork()`, que não existe no Windows. Por enquanto, compile no Linux, no macOS ou no WSL.

## Roadmap

O objetivo é evoluir o Shell do Yury para um shell mais completo.

### Execução de processos

* [x] Executar comandos externos
* [x] `fork()`
* [x] `execvp()`
* [x] `waitpid()`
* [x] Gerenciamento de processos
* [x] Tratamento de `SIGINT` (Ctrl+C não fecha o shell)
* [ ] Tratamento dos demais sinais

### Parsing

* [ ] Suporte a argumentos com espaços
* [ ] Aspas duplas
* [ ] Aspas simples
* [ ] Variáveis de ambiente
* [ ] Melhor tratamento de erros

### Redirecionamento

* [ ] `>`
* [ ] `>>`
* [ ] `<`

### Pipes

* [ ] `|`
* [ ] Múltiplos pipes

### Recursos do Shell

* [ ] Histórico de comandos
* [ ] Aliases
* [ ] Sistema de configuração
* [ ] Autocomplete
* [ ] Melhor suporte multiplataforma

## Objetivo

O projeto está sendo desenvolvido principalmente como estudo prático de:

* Sistemas Operacionais
* Linguagem C
* Gerenciamento de processos
* Manipulação de memória
* Manipulação de arquivos
* Parsing
* APIs de sistemas operacionais
* Desenvolvimento multiplataforma

A implementação está sendo construída gradualmente, buscando compreender o funcionamento de cada componente do shell em vez de utilizar uma implementação pronta.

## Autor

**Yury Turatti**

## Formação em andamento

**Sistemas de Informação - UFU**

Projeto desenvolvido para estudos de C, Sistemas Operacionais e desenvolvimento de software multiplataforma.

## Licença

Este projeto está sob a licença MIT. Veja o arquivo [LICENSE](LICENSE).
