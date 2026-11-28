#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int tokenise(void) {
  cmdll = malloc(sizeof(token));
  if ((cmdll->data = strtok(cmd, " \t\n")) == NULL) {
    free(cmdll);
    cmdll = NULL;
    return 0;
  }
  token *curr = cmdll;
  char *data;
  while ((data = strtok(NULL, " \t\n")) != NULL) {
    curr->next = malloc(sizeof(token));
    curr = curr->next;
    curr->data = data;
  }
  curr->next = NULL;
  return 1;
}

void freetokens(void) {
  token *curr = cmdll;
  token *next;
  while (curr != NULL) {
    next = curr->next;
    free(curr);
    curr = next;
  }
  cmdll = NULL;
}

int getcmd(void) {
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
