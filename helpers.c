#include "shell.h"
#include <string.h>

int isbuiltin(char *name) {
  for (size_t i = 0; i < NUM_BUILTINS; i++) {
    if (strcmp(COMMANDS[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

int isSystemExec(char *name) {
  char *path = getenv("PATH");
  char *paths = strtok(path, ":");
  char fullpath[1024] = {0};
  do {
    strcat(fullpath, paths);
    strcat(fullpath, cmdll->next)
  } while ((paths = strtok(NULL, ":")) != NULL);
}
