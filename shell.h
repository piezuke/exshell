#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>

typedef struct command_tokens {
  char *data;
  struct command_tokens *next;
} token;

typedef struct builtincommands {
  char name[15];
  char usage[50];
  void (*func)(void);
} builtin;

// global elements
extern char *cmd;
extern token *cmdll;
extern builtin COMMANDS[];
extern const size_t NUM_BUILTINS;

// helper functions
int isbuiltin(char *name);

// parser funcs
int getcmd(void);
int tokenise(void);
void freetokens(void);

// invalidity handlers
void invalid_cmd(void);
void invalid_arg(char *arg);
void invalid_usage(builtin *bcmd);

// built-ins
void echo(void);
void type(void);
void shellexit(void);

#endif
