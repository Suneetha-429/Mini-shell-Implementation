# Mini-Shell-Implementation
Mini Shell Implementation is a command-line shell developed using C programming that simulates basic Linux shell functionality. It supports command execution, process creation using fork(), program execution using exec(), and process management using wait(). This project demonstrates Linux system calls and process handling.

## Project Overview
Mini Shell is a command-line interpreter developed using C programming that simulates basic Linux shell functionality. It allows users to enter and execute Linux commands. It uses system calls such as fork(), execvp(), and wait() to create processes, execute commands, and manage process synchronization.

## Features
- Accepts commands from the user.
- Executes Linux commands.
- Creates child processes using fork().
- Executes commands using execvp().
- Manages processes using wait().
- Supports shell termination using the exit command.

## Technologies Used
- Programming Language: C
- Operating System: Linux
- Concepts: System Programming, Process Management, Linux System Calls.

## System Calls Used

| System Call | Description |
|---|---|
| fork() | Creates a child process |
| execvp() | Executes Linux commands |
| wait() | Waits for child process completion |
| exit() | Terminates the shell |



## Compilation
```bash
make
```

## Execution
```bash
./minishell
```

## Clean
```bash
make clean
```

## Learning Outcomes
- Understanding Linux system calls.
- Learning process creation and execution.
- Understanding parent and child processes.
- Gaining practical experience in C system programming.

## Conclusion
This project provides practical experience in developing a basic command-line shell and understanding the internal working of Linux process management and command execution.

## Developed by : 
Talari Suneetha

Project :  Mini Shell Implementation
