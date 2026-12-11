#include "minishell.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(void)
{
    char line[MAX_LINE];
    int should_exit = 0;

    install_signal_handlers();

    while (!should_exit) {
        reap_background_jobs();

        printf("minishell> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        if (line[0] == '\0')
            continue;

        ParsedLine parsed;
        if (parse_line(line, &parsed) < 0) {
            fprintf(stderr, "minishell: invalid command syntax\n");
            continue;
        }

        if (parsed.command_count == 1 && !parsed.background) {
            if (handle_builtin(&parsed.commands[0], &should_exit))
                continue;
        }

        execute_pipeline(&parsed);
    }

    return 0;
}
