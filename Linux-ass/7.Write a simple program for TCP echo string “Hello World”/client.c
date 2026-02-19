#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXSIZE 1024

int main(int argc, char *argv[])
{
    int sd, r;
    char buffer[MAXSIZE];
    struct sockaddr_in server;

    sd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    inet_aton("127.0.0.1", &server.sin_addr);

    connect(sd, (struct sockaddr *)&server, sizeof(server));

    printf("Enter any message: ");
    fgets(buffer, MAXSIZE, stdin);

    write(sd, buffer, strlen(buffer));

    r = read(sd, buffer, MAXSIZE);
    buffer[r] = '\0';

    printf("From Server: %s\n", buffer);

    close(sd);
    return 0;
}
