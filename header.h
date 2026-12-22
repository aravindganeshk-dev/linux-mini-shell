#ifndef HEADER_H
#define HEADER_H
#define MAX 100

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define BUILTIN    1
#define EXTERNAL   2
#define NO_COMMAND 3

#define EXTERNAL_CMD_COUNT 200

typedef struct
{
    int pid;
    char cmd[256];
} Stopped_list;

extern Stopped_list s1[25];
extern int stopped_count;

extern int status;
extern pid_t pid;

extern int bg_count;

extern char *external_cmd[EXTERNAL_CMD_COUNT];
extern char *builtins_cmd[];

extern char prompt_string[MAX];
extern char input_string[MAX];

extern char original_cmd[256];

void scan_input(char *ps, char *inp);       
char *get_command(char *inp);                  
int check_command_type(char *command);
void extract_external_commands();
void execute_external_command(char *input);
void execute_internal_commands(char *cmd);     
void handler(int signum);

#endif
