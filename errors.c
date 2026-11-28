#include "shell.h"
#include <stdio.h>

void invalid_cmd(void) { printf("%s: command not found\n", cmd); }

void invalid_arg(char *arg) { printf("%s: invalid argument\n", arg); }

void invalid_usage(builtin *bcmd) {
  printf("Invalid arguments.\ndid you mean => \"%s\" ?\n", bcmd->usage);
}
