#include "header.h"

pid_t pid;    
int status;
int bg_count = 0;  

Stopped_list s1[25];
int stopped_count = 0;

char *external_cmd[EXTERNAL_CMD_COUNT];

char *builtins_cmd[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval","set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source","exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", "fg", "bg", "jobs", NULL};

char prompt_string[100] = "minishell$~: ";
char input_string[100];

char original_cmd[256];

int main()
{
    system("clear"); 

    signal(SIGINT, handler);  //to handle ctrl c
    signal(SIGTSTP, handler); //to handle ctrl z
    signal(SIGCHLD, handler); //to handle child exit

    extract_external_commands();

    scan_input(prompt_string, input_string);

    return 0;
}
