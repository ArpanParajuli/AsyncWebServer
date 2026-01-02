#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h> // for internet domain
#include <string.h>
#include <errno.h>

#define PORT 3001
#define MAXCONNECTIONS 100

int main()
{
    struct sockaddr_in serveraddr, clientaddr;
    memset(&serveraddr, 0, sizeof(serveraddr));

    int pid = getpid();
    printf("Process Pid = %d \n", pid);

    /// socket creation
    // | SOCK_NONBLOCK
    int socket_fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0); // non blocking socket
    // better than using fnctl

    printf("Socket_fd = %d \n", socket_fd);

    if (socket_fd < 0)
    {
        perror("Socket creation failed! \n");
    }

    // setting sockaddr

    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY); /* IPv4 address */
    serveraddr.sin_family = AF_INET;                /* AF_INET */
    serveraddr.sin_port = htons(PORT);              /* Port number */

    if (bind(socket_fd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0)
    {
        perror("socket binding failed! \n");
    }

    if (listen(socket_fd, MAXCONNECTIONS) < 0)
    {
        perror("Listen failed! \n");
    }

    socklen_t cliaddrlen = sizeof(clientaddr);

    while (1)
    {

        int accept_fd = accept(socket_fd, (struct sockaddr *)&clientaddr, &cliaddrlen);

        if (accept_fd < 0)
        {
            perror("Accept failed! \n");

            if (errno == EAGAIN || errno == EWOULDBLOCK) // handle resource temporaily unavailable
            {
                sleep(1);
                continue;
            }

            continue;
        }

        printf("Client request! accepted \n");

        char buffer[1024];

        size_t clientbytes = recv(accept_fd, buffer, sizeof(buffer), 0);

        if (clientbytes < 0)
            continue;

        buffer[clientbytes] = '\0';
        printf("%s\n", buffer);

        char response[] = "HTTP/1.1 200 OK\r\nContent-Length: 13\r\n\r\nHello, world!";
        send(accept_fd, response, sizeof(response) - 1, 0);

        close(accept_fd);
    }

    close(socket_fd);

    return 0;
}