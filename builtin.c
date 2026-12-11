#include "minishell.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <limits.h>

int handle_builtin(Command *cmd, int *should_exit)
{
    if (!cmd->argv[0])
        return 0;

    if (strcmp(cmd->argv[0], "exit") == 0) {
        *should_exit = 1;
        return 1;
    }

    if (strcmp(cmd->argv[0], "help") == 0) {
        printf("Mini Shell commands:\n");
        printf("  cd [directory]  change current directory\n");
        printf("  pwd             print current directory\n");
        printf("  help            show this help\n");
        printf("  exit            leave the shell\n");
        printf("External commands, redirection, pipes and background '&' are supported.\n");
        return 1;
    }

    if (strcmp(cmd->argv[0], "pwd") == 0) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)))
            puts(cwd);
        else
            perror("pwd");
        return 1;
    }

    if (strcmp(cmd->argv[0], "cd") == 0) {
        const char *path = cmd->argv[1];
        if (!path)
            path = getenv("HOME");
        if (!path) {
            fprintf(stderr, "minishell: cd: HOME is not set\n");
        } else if (chdir(path) < 0) {
            perror("minishell: cd");
        }
        return 1;
    }

    return 0;
}
