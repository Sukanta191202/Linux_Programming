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

    // Create UDP socket
    sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }

    // Server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // User input
    printf("Enter a string: ");
    fgets(buffer, MAXSIZE, stdin);

    // Send string to server
    sendto(sd, buffer, strlen(buffer), 0,
           (struct sockaddr *)&servaddr, sizeof(servaddr));

    close(sd);
    return 0;
}
