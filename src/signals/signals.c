#include <signal.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// #include "../../includes/minishell.h"

void    ft_handle_signal(int sig)
{
    if (sig == SIGINT)
    {
        write(1, "SIGINT catched ! Byeee", 22);
        exit(0);
    }
    if (sig == SIGQUIT)
    {
        write(1, "SIGQUIT catched ! Byeee", 23);
        exit(0);
    }
}

void    ft_init_sa_struct(struct sigaction sa_struct)
{
    sa_struct.sa_handler = ft_handle_signal;
    sigemptyset(&sa_struct.sa_mask);
    sa_struct.sa_flags = 0;
    sigaction(SIGINT, &sa_struct, NULL);
    sigaction(SIGQUIT, &sa_struct, NULL);
}

int main(void)
{
    struct sigaction    sa_struct;

    ft_init_sa_struct(sa_struct);
    pause();
    return(0);
}