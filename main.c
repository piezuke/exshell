#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *cmd = NULL;
token *cmdll = NULL;

void execute_cmd(void) {
  int idx = isbuiltin(cmdll->data);
  if (idx != -1) {
    COMMANDS[idx].func();
  } else {
    invalid_cmd();
  }
}

void exsh(void) {
  printf("()> ");
  if (!getcmd()) {
    invalid_cmd();
    return;
  }
  execute_cmd();
}

int main(void) {
  setbuf(stdout, NULL);
  while (1) {
    exsh();
    free(cmd);
    freetokens();
    cmd = NULL;
  }
  return 0;
}
