#include "header.h"

void extract_external_commands()
{
    FILE *fp = fopen("external.txt", "r");

    if (fp == NULL)
    {
        perror("external.txt not found");
        return;
    }

    char buffer[100];
    int i = 0;

    while (fscanf(fp, "%s", buffer) != EOF)
    {
        if (i >= EXTERNAL_CMD_COUNT - 1)
        {
            break;
        }

        external_cmd[i] = malloc(strlen(buffer) + 1);
        strcpy(external_cmd[i], buffer);
        i++;
    }

    external_cmd[i] = NULL;

    fclose(fp);
}

void scan_input(char *ps, char *inp)
{
    while (1)
    {
        printf("%s", ps);
        fflush(stdout);

        if (fgets(inp, MAX, stdin) == NULL)
        {
            printf("Bye!\n");
            exit(0);
        }

        inp[strcspn(inp, "\n")] = '\0';

        if (strlen(inp) == 0)
        {
            continue;
        }

        if (strncmp(inp, "PS1=", 4) == 0)
        {
            char *value = inp + 4;

            if (*value == '\0')
            {
                printf("Error: prompt cannot be empty\n");
                continue;
            }

            int i = 0;
            while (value[i] == ' ')
                i++;

            if (value[i] == '\0')
            {
                printf("Error: prompt cannot be empty\n");
                continue;
            }

            if (strchr(value, ' ') != NULL)
            {
                printf("Space not allowed\n");
                continue;
            }

            
            strncpy(ps, value, MAX - 2);   // -2 to leave room for ' ' and '\0'
            ps[MAX - 2] = '\0';            // ensure null termination
            strcat(ps, " ");
        }

        else
        {
            char *cmd = get_command(inp);

            int type = check_command_type(cmd);

            switch (type)
            {
                case BUILTIN:
                    execute_internal_commands(inp);
                    break;

                case EXTERNAL:
                    execute_external_command(inp);
                    break;

                case NO_COMMAND:
                    printf("Command not found\n");
                    break;
            }

            free(cmd);
        }
    }
}

char *get_command(char *inp)
{
    char *cmd = strdup(inp);        // copy full input

    char *space = strchr(cmd, ' '); // find first space

    if (space != NULL)
    {
        *space = '\0';              // terminate string at space
    }

    return cmd;
}

int check_command_type(char *command)
{
    /* check builtin commands */

    for (int i = 0; builtins_cmd[i] != NULL; i++)
    {
        if (strcmp(command, builtins_cmd[i]) == 0)
        {
            return BUILTIN;
        }
    }

    /* check external commands */

    for (int i = 0; i < EXTERNAL_CMD_COUNT; i++)
    {
        if (external_cmd[i] == NULL)
        {
            break;
        }

        if (strcmp(command, external_cmd[i]) == 0)
        {
            return EXTERNAL;
        }
    }

    return NO_COMMAND;
}
