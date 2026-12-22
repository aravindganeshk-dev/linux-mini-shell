#include "header.h"


void execute_internal_commands(char *cmd)
{
    /* -------- CD COMMAND -------- */

    if (strncmp(cmd, "cd", 2) == 0)
    {
        if (strlen(cmd) <= 3)
        {
            chdir(getenv("HOME"));
        }
        else
        {
            if (chdir(cmd + 3) != 0)
            {
                perror("cd");
            }
        }
    }

    /* -------- PWD COMMAND -------- */

    else if (strcmp(cmd, "pwd") == 0)
    {
        char buf[100];

        getcwd(buf, sizeof(buf));

        printf("%s\n", buf);
    }

    /* -------- ECHO COMMAND -------- */

    else if (strncmp(cmd, "echo", 4) == 0)
    {
        char *token = strtok(cmd, " ");
        token = strtok(NULL, " ");

        if (token == NULL)
        {
            printf("\n");
            return;
        }

        while (token != NULL)
        {
            if (strcmp(token, "$$") == 0)
                printf("%d ", getpid());

            else if (strcmp(token, "$?") == 0)
                printf("%d ", status);

            else if (strcmp(token, "$SHELL") == 0)
                printf("%s ", getenv("SHELL"));

            else
                printf("%s ", token);

            token = strtok(NULL, " ");
        }

        printf("\n");
    }

    /* -------- EXIT COMMAND -------- */

    else if (strcmp(cmd, "exit") == 0)
    {
        printf("Bye!\n");
        exit(0);
    }

    /* -------- JOBS COMMAND -------- */

    else if (strcmp(cmd, "jobs") == 0)
    {
        if (stopped_count == 0)
        {
            printf("No stopped jobs\n");
            return;
        }

        for (int i = 0; i < stopped_count; i++)
        {
            printf("[%d] pid=%d %s\n", i + 1, s1[i].pid, s1[i].cmd);
        }
    }

    /* -------- FG COMMAND -------- */

    else if (strcmp(cmd, "fg") == 0)
    {
        if (stopped_count == 0)
        {
            printf("No stopped jobs\n");
            return;
        }

        kill(s1[stopped_count - 1].pid, SIGCONT);

        waitpid(s1[stopped_count - 1].pid, &status, WUNTRACED);

        if (WIFEXITED(status))
        {
            status = WEXITSTATUS(status);
        }

        stopped_count--;
    }

    /* -------- BG COMMAND -------- */

    else if (strcmp(cmd, "bg") == 0)
    {
        if (stopped_count == 0)
        {
            printf("No stopped jobs\n");
            return;
        }

        kill(s1[stopped_count - 1].pid, SIGCONT);

        printf("[%d] %d %s\n",
               stopped_count,
               s1[stopped_count - 1].pid,
               s1[stopped_count - 1].cmd);

        stopped_count--;
    }

    /* -------- HELP COMMAND -------- */

    else if (strcmp(cmd, "help") == 0)
    {
        printf("\n========== MINI SHELL HELP ==========\n");

        printf("Built-in Commands:\n");
        printf("  cd <dir>      : Change directory\n");
        printf("  pwd           : Print current directory\n");
        printf("  echo <text>   : Print text or variables\n");
        printf("  exit          : Exit the shell\n");

        printf("\nSpecial Variables:\n");
        printf("  $$            : Print shell PID\n");
        printf("  $?            : Last command exit status\n");
        printf("  $SHELL        : Path of shell\n");

        printf("\nJob Control:\n");
        printf("  jobs          : List stopped jobs\n");
        printf("  fg            : Resume job in foreground\n");
        printf("  bg            : Resume job in background\n");

        printf("\nOther Features:\n");
        printf("  PS1=<prompt>  : Change shell prompt\n");
        printf("  Ctrl+C        : Terminate running process\n");
        printf("  Ctrl+Z        : Stop running process\n");

        printf("=====================================\n\n");
    }
}
