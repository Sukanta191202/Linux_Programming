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
    if (sd < 0) {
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
    printf("TCP Concurrent Server waiting for clients...\n");

    while (1) {
        len = sizeof(cliaddr);

        // Accept client
        nsd = accept(sd, (struct sockaddr *)&cliaddr, &len);
        if (nsd < 0) {
            perror("accept");
            continue;
        }

        // Create child process
        if (fork() == 0) {
            // Child process
            close(sd);

            memset(buffer, 0, MAXSIZE);
            read(nsd, buffer, MAXSIZE);
            printf("From Client: %s\n", buffer);

            strcpy(buffer, "Hello from TCP Concurrent Server");
            write(nsd, buffer, strlen(buffer));

            close(nsd);
            exit(0);
        }

        // Parent process
        close(nsd);
    }

    close(sd);
    return 0;
}
