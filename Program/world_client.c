#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define MAXSIZE 1024

int main() {
    int sd, r;
    char buffer[MAXSIZE];
    struct sockaddr_in server;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    write(sd, "Hello Server", strlen("Hello Server"));

    r = read(sd, buffer, MAXSIZE - 1);
    buffer[r] = '\0'; 

    printf("From Server: %s\n", buffer);

    close(sd);
    return 0;
}

