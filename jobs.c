#include "minishell.h"
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>

/* Called at the prompt as an extra opportunity to collect finished children. */
void reap_background_jobs(void)
{
    int status;
    while (waitpid(-1, &status, WNOHANG) > 0) {
        /* Child has been collected; no further action is required. */
    }
}
