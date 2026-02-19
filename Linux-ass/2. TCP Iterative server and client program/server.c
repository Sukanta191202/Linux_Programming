#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 5000

int main()
{
    int sd, nsd;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    // Server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(sd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Listen
    listen(sd, 5);
    printf("TCP Iterative Server waiting for client...\n");

    while (1) {
        len = sizeof(cliaddr);

        // Accept client
        nsd = accept(sd, (struct sockaddr *)&cliaddr, &len);
        if (nsd < 0) {
            perror("accept");
            continue;
        }

        printf("Client connected.\n");

        // Read message from client
        memset(buffer, 0, MAXSIZE);
        read(nsd, buffer, MAXSIZE);
        printf("From Client: %s\n", buffer);

        // Send reply
        strcpy(buffer, "Hello from TCP Iterative Server");
        write(nsd, buffer, strlen(buffer));

        close(nsd);   // close client connection (ITERATIVE)
        printf("Client disconnected.\n\n");
    }

    close(sd);
    return 0;
}
