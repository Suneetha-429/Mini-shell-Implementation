#ifndef MINISHELL_H
#define MINISHELL_H

#include <stdbool.h>
#include <sys/types.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
#define MAX_COMMANDS 16

typedef struct {
    char *argv[MAX_ARGS];
    char *input_file;
    char *output_file;
    int append_output;
} Command;

typedef struct {
    Command commands[MAX_COMMANDS];
    int command_count;
    int background;
} ParsedLine;

int parse_line(char *line, ParsedLine *parsed);
int handle_builtin(Command *cmd, int *should_exit);
int execute_pipeline(ParsedLine *parsed);
int apply_redirections(Command *cmd);
void install_signal_handlers(void);
void reap_background_jobs(void);

#endif
