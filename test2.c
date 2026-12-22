#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

// struct client 2
typedef struct s_client {
    int id, len;
    char msg[1000000];
} t_client;

// 7 var glob 4 lign
t_client client[1024];
fd_set active, readfd, writefd;
int nextid = 0, sockfd;
char buf[1000100];


void send_all(int exept, char *msg, int len) // 3
{
    for (int fd = 0; fd < 1024; fd++)
        if (fd != exept && fd != sockfd && FD_ISSET(fd, &writefd))
            send(fd, msg, len, MSG_NOSIGNAL);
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
    int len = sprintf(msg, "server: client %d just arrived\n", client[fd].id);
    send_all(fd, msg, len);
}

void remove_client(int fd)
{
    // 1 var + 4
    char msg[64];
    FD_CLR(fd, &active);
    int len = sprintf(msg, "server: client %d just left\n", client[fd].id);
    send_all(fd, msg, len);
    close(fd);
}

void read_client(int fd)
{
    // 2 var
    char tmp[4096];
    int r = recv(fd, tmp, 4096, 0);

    // 1 protec
    if (r <= 0)
    {
        remove_client(fd);
        return;
    }

    // boucle 10
    for (int i = 0; i < r; i++)
    {
        client[fd].msg[client[fd].len++] = tmp[i];
        if (tmp[i] == '\n' || client[fd].len == 999999)
        {
            client[fd].msg[client[fd].len] = 0;
            int len = sprintf(buf, "client %d: %s", client[fd].id, client[fd].msg);
            send_all(fd, buf, len);
            client[fd].len = 0;
        }
    }
}

int main(int ac, char **av)
{
    struct sockaddr_in servaddr = {0};

    // 1 protec ac
    if (ac != 2)
    {
        write(2, "Wrong number of arguments\n", 26);
        exit(1);
    }

    // 4 var
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    servaddr.sin_family = AF_INET; 
	servaddr.sin_addr.s_addr = htonl(2130706433); //127.0.0.1
	servaddr.sin_port = htons(atoi(av[1])); 

    // 1 protec
    if (sockfd < 0 || bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0
        || listen(sockfd, 128) < 0)
    {
        write(2, "Fatal error\n", 12);
        exit(1);
    }

    // 1 fd_set
    FD_SET(sockfd, &active);

    while(1) // 3 + 8
    {
        readfd = writefd = active;
        if (select(1024, &readfd, &writefd, NULL, NULL) < 0)
            continue;
        
        for (int fd = 0; fd <1024; fd++)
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

