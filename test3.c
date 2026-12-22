#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

// struct 3 var
typedef struct s_client {
    int id, len;
    char msg[1000000];
} t_client;

// 7 var 4 lign
t_client client[1024];
fd_set active, readfd, writefd;
int nextid = 0, sockfd;
char buf[1000100];

void send_all(int exept, char *msg, int len)
{ //3 ligne
}

void new_client()
{
    // 2 var
    int fd = accept(sockfd, NULL, NULL);
    char msg[64];

    // 2 protec
    if (fd < 0)
        return;
    if (fd >= 1024)
    {
        close(fd);
        return;
    }

    // 3 init
    FD_SET(fd, &active);
    client[fd].id = nextid++;
    client[fd].len = 0;

    // 2 msg
    int len 
}

void remove_client(int fd)
{
    // 1 var + 4
}

void read_client(int fd)
{
    // 2 var

    // 1 protec

    // 10 boucle
}

int main(int ac, char **av)
{
    struct sockaddr_in servaddr = {0};

    //1 protec
    if (ac != 2)
    {
        write(2, "...", 3);
        return;
    }

    //4 var
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET; 
	servaddr.sin_addr.s_addr = htonl(2130706433); //127.0.0.1
	servaddr.sin_port = htons(atoi(av[1]));

    // 1 protec
    if (sockfd < 0 || bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) != 0 || listen(sockfd, 128 < 0))
    {
        write(2, "fatal", 5);
        exit(1);
    }

    // 1 fd_set
    FD_SET(sockfd, &active);

    while (1) // 3 + 8
    {
        readfd = writefd = active;
        if (select(1024, &readfd, &writefd, NULL, NULL) < 0)
            continue;
        
        for (int fd = 0; fd < 1024; fd++)
        {
            if (!FD_ISSET(fd, &readfd))
                continue;
            if (fd == sockfd)
                new_client();
            else
                read_client(fd);
        }
    }
}