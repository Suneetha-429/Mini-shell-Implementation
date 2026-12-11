#include "minishell.h"
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>

static void child_handler(int signo)
{
    int saved_errno = errno;
    int status;
    (void)signo;

    while (waitpid(-1, &status, WNOHANG) > 0) {
        /* Reap completed background children. */
    }

    errno = saved_errno;
}

void install_signal_handlers(void)
{
    struct sigaction sa;

    /* Keep Ctrl+C from terminating the shell prompt. */
    struct sigaction ignore_int;
    ignore_int.sa_handler = SIG_IGN;
    sigemptyset(&ignore_int.sa_mask);
    ignore_int.sa_flags = 0;
    sigaction(SIGINT, &ignore_int, NULL);

    sa.sa_handler = child_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);
}
