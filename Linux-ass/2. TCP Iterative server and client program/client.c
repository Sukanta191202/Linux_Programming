#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 5000

int main()
{
    int sd;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr;

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    // Server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(sd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Send message
    printf("Enter message: ");
    fgets(buffer, MAXSIZE, stdin);
    write(sd, buffer, strlen(buffer));

    // Receive reply
    memset(buffer, 0, MAXSIZE);
    read(sd, buffer, MAXSIZE);
    printf("From Server: %s\n", buffer);

    close(sd);
    return 0;
}
