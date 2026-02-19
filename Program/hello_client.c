#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define MAXSIZE 1024

int main()
{
    int sd;
    char buffer[MAXSIZE];
    struct sockaddr_in server;

    /* 1. Create socket */
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket");
        exit(1);
    }

    /* 2. Initialize server structure */
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    /* 3. Connect */
    if (connect(sd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect");
        exit(1);
    }

    /* 4. Send message */
    write(sd, "Hello Server", strlen("Hello Server"));

    /* 5. Receive echo */
    read(sd, buffer, MAXSIZE);
    printf("From Server: %s\n", buffer);

    close(sd);
    return 0;
}

