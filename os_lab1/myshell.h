#ifndef MYSHELL_H
#define MYSHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <dirent.h>
#include <limits.h>

#define MAX_BUFFER 1024
#define MAX_ARGS 100

extern char **environ;

void cmd_cd(char **args);
void cmd_clr();
void cmd_dir(char **args);
void cmd_environ();
void cmd_echo(char **args);
void cmd_help();
void cmd_pause();

void parse_and_execute(char *input);
int handle_redirection(char **args, int *bg);
int execute_internal(char **args);

#endif
