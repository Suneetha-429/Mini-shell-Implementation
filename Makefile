CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L -Iinclude
TARGET = minishell
SOURCES = src/main.c src/parser.c src/execute.c src/builtin.c \
          src/redirect.c src/pipeline.c src/jobs.c src/signals.c

all: $(TARGET)

$(TARGET): $(SOURCES) include/minishell.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
