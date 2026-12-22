#include "header.h"

void handler(int signum)
{
    if(signum == SIGINT) // User pressed Ctrl+C
    {
        if(pid > 0) // If a child command is running in foreground
        {
            kill(pid, SIGINT); // Kill the child, NOT the shell
        }
        // Use write() instead of printf() because write is "signal-safe"
        write(1, "\n", 1);
        write(1, prompt_string, strlen(prompt_string));
    }
    else if (signum == SIGTSTP) // User pressed Ctrl+Z
    {
        if (pid > 0) // If a child is running
        {
            // Add the child to our "Stopped Jobs" list
            s1[stopped_count].pid = pid;
            strcpy(s1[stopped_count].cmd, original_cmd);
            stopped_count++;

            char msg[256];
            int len = snprintf(msg, sizeof(msg), "\n[%d] Stopped  %s\n", stopped_count, original_cmd);
            write(1, msg, len);
            kill(pid, SIGTSTP); // Tell the child to pause
            pid = 0; // Clear foreground PID
        }
        else
        {
            write(1, "\n", 1);
            write(1, prompt_string, strlen(prompt_string));
        }
    }
    else if (signum == SIGCHLD) // A background child finished
    {
        int child_pid;
        // Clean up the "Zombie" process using WNOHANG (don't wait/block)
        while ((child_pid = waitpid(-1, &status, WNOHANG)) > 0)
        {
            pid = 0;
        }
    }
}