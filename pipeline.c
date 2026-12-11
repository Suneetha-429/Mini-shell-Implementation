#include "minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int execute_pipeline(ParsedLine *parsed)
{
    int pipes[MAX_COMMANDS - 1][2];
    pid_t pids[MAX_COMMANDS];

    for (int i = 0; i < parsed->command_count - 1; i++) {
        if (pipe(pipes[i]) < 0) {
            perror("pipe");
            return -1;
        }
    }

    for (int i = 0; i < parsed->command_count; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            for (int j = 0; j < parsed->command_count - 1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }
            return -1;
        }

        if (pid == 0) {
            /* Foreground child should receive Ctrl+C normally. */
            signal(SIGINT, SIG_DFL);
            signal(SIGCHLD, SIG_DFL);

            if (i > 0 && dup2(pipes[i - 1][0], STDIN_FILENO) < 0) {
                perror("dup2 pipe input");
                _exit(1);
            }
            if (i < parsed->command_count - 1 &&
                dup2(pipes[i][1], STDOUT_FILENO) < 0) {
                perror("dup2 pipe output");
                _exit(1);
            }

            for (int j = 0; j < parsed->command_count - 1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            if (apply_redirections(&parsed->commands[i]) < 0)
                _exit(1);

            execvp(parsed->commands[i].argv[0], parsed->commands[i].argv);
            perror(parsed->commands[i].argv[0]);
            _exit(127);
        }

        pids[i] = pid;
    }

    for (int i = 0; i < parsed->command_count - 1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    if (parsed->background) {
        printf("[background pid: %ld]\n", (long)pids[parsed->command_count - 1]);
        return 0;
    }

    for (int i = 0; i < parsed->command_count; i++) {
        int status;
        while (waitpid(pids[i], &status, 0) < 0 && errno == EINTR) {
            /* Retry if interrupted by a signal. */
        }
    }

    return 0;
}
