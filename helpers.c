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
