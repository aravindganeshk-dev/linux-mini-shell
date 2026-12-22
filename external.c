#include "header.h"

void execute_external_command(char *input)
{
    // Save the original input because strtok will "destroy" the string by adding NULLs
    strcpy(original_cmd, input);

    char *argv[20];
    int i = 0;

    // Split the input string into separate words (tokens)
    char *token = strtok(input, " ");
    while (token != NULL && i < 19)
    {
        argv[i++] = token;
        token = strtok(NULL, " ");
    }
    argv[i] = NULL; // Array must end with NULL for execvp to work

    int background = 0; // If the last word is "&", we run this in the background
    if (i > 0 && strcmp(argv[i - 1], "&") == 0)
    {
        background = 1;
        argv[i - 1] = NULL; // Remove "&" so the command doesn't see it as an argument
    }

    fflush(stdout); // Clear output buffer before forking to avoid duplicate prints
    pid = fork();   // Split into two processes: Parent and Child

    if (pid == 0)
    {
        // Reset signals to default behavior so the command can be interrupted normally
        signal(SIGINT, SIG_DFL);
        signal(SIGTSTP, SIG_DFL);

        // Replace this child process with the actual command (e.g., /bin/ls)
        execvp(argv[0], argv);

        // If execvp returns, it failed
        perror("execvp failed");
        exit(1);
    }
    else if (pid > 0)
    {
        if (background)
        {
            // If background, don't wait. Just print the job ID and PID.
            bg_count++; 
            printf("[%d] %d\n", bg_count, pid);
        }
        else
        {
            // If foreground, wait here until the child finishes or is stopped
            waitpid(pid, &status, WUNTRACED);

            // Store the exit code so "$?" works correctly
            if (WIFEXITED(status))
            {
                status = WEXITSTATUS(status);
            }
        }
        pid = 0; // Reset global PID after the foreground process finishes
    }
    else
    {
        perror("fork failed");
    }
}