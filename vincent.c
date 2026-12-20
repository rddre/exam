#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>

int		ids[1024], lens[1024], next_id;
char	bufs[1024][1000000], wbuf[1000100];
fd_set	afds, rfds, wfds;

void	err(char *msg)
{
	write(2, msg, strlen(msg));
	exit(1);
}

void	say(int author, char *msg)
{
	sprintf(wbuf, msg, ids[author], bufs[author]);
	for (int fd = 0; fd < 1024; fd++)
		if (FD_ISSET(fd, &wfds) && fd != author)
			send(fd, wbuf, strlen(wbuf), MSG_NOSIGNAL);
}

void	add_client(int fd)
{
	if (fd < 0)
		return ;
	FD_SET(fd, &afds);
	FD_SET(fd, &wfds);
	ids[fd] = next_id++;
	lens[fd] = 0;
	say(fd, "server: client %d just arrived\n");
}

void	remove_client(int fd)
{
	FD_CLR(fd, &afds);
	FD_CLR(fd, &wfds);
	close(fd);
	say(fd, "server: client %d just left\n");
}

void	read_client(int fd)
{
	char	rbuf[4096];
	int		n = recv(fd, rbuf, 4096, 0);

	if (n <= 0)
		remove_client(fd);
	for (int i = 0; i < n; i++)
	{
		bufs[fd][lens[fd]++] = rbuf[i];
		if (rbuf[i] == '\n' || lens[fd] == 999999)
		{
			bufs[fd][lens[fd]] = 0;
			lens[fd] = 0;
			say(fd, "client %d: %s");
		}
	}
}

int	main(int ac, char **av)
{
	struct sockaddr_in	addr = {0};
	int					sockfd;

	if (ac != 2)
		err("Wrong number of arguments\n");
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	addr.sin_port = htons(atoi(av[1]));
	if (sockfd < 0 || bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0
		|| listen(sockfd, SOMAXCONN) < 0)
		err("Fatal error\n");
	FD_SET(sockfd, &afds);
	while (1)
	{
		rfds = wfds = afds;
		if (select(1024, &rfds, &wfds, NULL, NULL) < 0)
			continue ;
		for (int fd = 0; fd < 1024; fd++)
		{
			if (!FD_ISSET(fd, &rfds))
				continue ;
			if (fd == sockfd)
				add_client(accept(sockfd, NULL, NULL));
			else
				read_client(fd);
		}
	}
}
