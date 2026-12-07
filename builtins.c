#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

builtin COMMANDS[] = {
    {"echo", "echo [OPTION-1] [OPTION-2] ...", echo},
    {"type", "type [OPTION-1] [OPTION-2] ...", type},
    {"exit", "exit [exitcode(0-255)](optional, default 0)", shellexit},
};

const size_t NUM_BUILTINS = sizeof(COMMANDS) / sizeof(builtin);

void echo(void) {
  if (cmdll->next == NULL) {
    invalid_usage(&COMMANDS[0]);
    return;
  }
  token *curr = cmdll->next;
  printf("%s", curr->data);
  curr = curr->next;
  while (curr != NULL) {
    printf(" %s", curr->data);
    curr = curr->next;
  }
  printf("\n");
}

void type(void) {
  token *curr = cmdll->next;
  if (curr == NULL) {
    invalid_usage(&COMMANDS[1]);
    return;
  }
  while (curr != NULL) {
    if (isbuiltin(curr->data) != -1)
      printf("%s is shell builtin\n", curr->data);
    else if (isSystemeExec(curr->data) != -1)
      printf("%s is a system command", cmd->data);
    else
      printf("%s is not a shell builtin\n", curr->data);
    curr = curr->next;
  }
}

void shellexit(void) {
  int code = 0;
  if (cmdll->next != NULL) {
    char *data = cmdll->next->data;
    int n = 0;
    if ((data[0] == '-' || data[0] == '+') && strlen(data) > 1)
      n++;
    while (data[n] != 0) {
      if (data[n] < '0' || data[n] > '9') {
        invalid_arg(data);
        return;
      }
      n++;
    }
    code = atoi(data);
  }
  free(cmd);
  freetokens();
  exit(code);
}
