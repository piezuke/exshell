#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct command_tokens {
  char *data;
  struct command_tokens *next;
} token;

typedef struct builtincommands {
  char name[15];
  char usage[50];
  void (*func)();
} builtin;

char *cmd;
token *cmdll;
builtin *bcmds; // builtin array pointer. will connect during runtime setup

//=====invalidity handlers==========================
void invalid_cmd() { printf("%s: command not found\n", cmd); }
void invalid_arg(char *arg) { printf("%s: invalid argument\n", arg); }
void invalid_usage(builtin *cmd) { printf("%s\n", cmd->usage); };
//=======================built-in commands=====

void echo() {
  if (cmdll->next == NULL) {
    invalid_usage(&bcmds[0]);
    return;
  }
  token *curr = cmdll->next;
  printf("%s", curr->data);
  curr = curr->next;
  while (curr != NULL) {
    printf(" ");
    printf("%s", curr->data);
    curr = curr->next;
  }
  printf("\n");
}

void type() {
  if (cmdll->next == NULL) {
    invalid_usage(&bcmds[0]);
    return;
  }
  token *curr = cmdll->next;
}

void shellexit() {
  if (cmdll->next != 0) {
    char *data = cmdll->next->data;
    int n = 0;
    if ((data[0] == '-' || data[0] == '+') && strlen(data) > 1)
      n++;
    while (1) {
      if (data[n] == 0)
        exit(atoi(data));
      if (data[n] < 48 || data[n++] > 57) {
        invalid_arg(data);
        return;
      }
    }
  }
  exit(0);
}

//============builtin array===================================
builtin COMMANDS[] = {
    {"echo", "echo [OPTION-1] [OPTION-2] ...", echo},                   // 0
    {"type", "type [OPTION-1] [OPTION-2] ...", type},                   // 1
    {"exit", "exit [exitcode(0-255)](optional, default 0)", shellexit}, // 2
};
//============================================================

int tokenise() {
  cmdll = malloc(sizeof(token));
  if ((cmdll->data = strtok(cmd, " \t\n")) == NULL) {
    free(cmdll);
    cmdll = 0;
    return 0;
  }
  token *curr = cmdll;
  char *data;
  while ((data = strtok(NULL, " \t\n")) != NULL) {
    curr->next = malloc(sizeof(token));
    curr = curr->next;
    curr->data = data;
  }
  curr->next = 0;
  return 1;
}

void freetokens() {
  token *curr = cmdll;
  token *next;
  while (curr != NULL) {
    next = curr->next;
    free(curr);
    curr = next;
  }
}

int getcmd() {
  int c;
  cmd = malloc(1024);
  int cnt = 0;
  int alloclen = 1024;
  while ((c = getc(stdin)) != EOF && c != '\n') {
    if ((cnt + 1) >= alloclen)
      cmd = realloc(cmd, alloclen *= 2);
    cmd[cnt++] = c;
  }
  cmd[cnt] = 0;
  if (!tokenise())
    return 0;
  return 1;
}

void execute_cmd() {
  if (strcmp("exit", cmdll->data) == 0) {
    shellexit();
    return;
  }
  if (strcmp("echo", cmdll->data) == 0) {
    echo();
    return;
  }
  invalid_cmd();
}

void exsh() {
  printf(">> ");
  if (!getcmd()) {
    invalid_cmd();
    return;
  }
  execute_cmd();
}

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);
  while (1) {
    exsh();
    free(cmd);
    freetokens();
    cmd = NULL;
  }
  return 0;
}
__attribute__((constructor)) void setup() { bcmds = COMMANDS; }
