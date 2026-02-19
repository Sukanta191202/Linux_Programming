#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5000
#define MAXSIZE 100

int main()
{
    int sd, nsd;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr;

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(sd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Listen
    listen(sd, 5);
    printf("Server waiting for client...\n");

    // Accept
    nsd = accept(sd, NULL, NULL);
    if (nsd < 0) {
        perror("accept");
        exit(2);
    }

    // Receive data from client
    memset(buffer, 0, MAXSIZE);
    read(nsd, buffer, MAXSIZE);

    printf("Client Provided Details:\n");
    printf("%s\n", buffer);

    close(nsd);
    close(sd);
    return 0;
}
