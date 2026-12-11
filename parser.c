#include "minishell.h"
#include <string.h>
#include <stdio.h>

int parse_line(char *line, ParsedLine *parsed)
{
    char *save_pipe = NULL;
    char *segment;

    memset(parsed, 0, sizeof(*parsed));

    /* A trailing & means run the complete command line in background. */
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t'))
        line[--len] = '\0';

    if (len > 0 && line[len - 1] == '&') {
        parsed->background = 1;
        line[--len] = '\0';
    }

    segment = strtok_r(line, "|", &save_pipe);
    while (segment != NULL) {
        if (parsed->command_count >= MAX_COMMANDS)
            return -1;

        Command *cmd = &parsed->commands[parsed->command_count];
        char *save_token = NULL;
        char *token = strtok_r(segment, " \t", &save_token);
        int argc = 0;

        while (token != NULL) {
            if (strcmp(token, "<") == 0) {
                token = strtok_r(NULL, " \t", &save_token);
                if (!token || cmd->input_file)
                    return -1;
                cmd->input_file = token;
            } else if (strcmp(token, ">") == 0) {
                token = strtok_r(NULL, " \t", &save_token);
                if (!token || cmd->output_file)
                    return -1;
                cmd->output_file = token;
                cmd->append_output = 0;
            } else if (strcmp(token, ">>") == 0) {
                token = strtok_r(NULL, " \t", &save_token);
                if (!token || cmd->output_file)
                    return -1;
                cmd->output_file = token;
                cmd->append_output = 1;
            } else {
                if (argc >= MAX_ARGS - 1)
                    return -1;
                cmd->argv[argc++] = token;
            }
            token = strtok_r(NULL, " \t", &save_token);
        }

        if (argc == 0)
            return -1;

        cmd->argv[argc] = NULL;
        parsed->command_count++;
        segment = strtok_r(NULL, "|", &save_pipe);
    }

    return parsed->command_count > 0 ? 0 : -1;
}
