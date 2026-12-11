#!/bin/sh
# Run these manually inside ./minishell; this script is a checklist.
printf '%s\n' \
'pwd' \
'help' \
'echo Hello Linux' \
'cd /tmp' \
'pwd' \
'cd /invalid' \
'ls > files.txt' \
'echo Linux >> log.txt' \
'cat < files.txt' \
'ls -l | grep .c' \
'cat files.txt | grep Linux | wc -l' \
'sleep 2 &' \
'invalidcommand' \
'exit'
