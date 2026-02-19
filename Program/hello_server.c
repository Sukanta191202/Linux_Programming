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
    int sd, new_sd;
    socklen_t len;
    char buffer[MAXSIZE];
    struct sockaddr_in server, client;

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
    server.sin_addr.s_addr = INADDR_ANY;

    /* 3. Bind */
    if (bind(sd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind");
        exit(1);
    }

    /* 4. Listen */
    listen(sd, 5);
    printf("Server waiting on port %d...\n", PORT);

    /* 5. Accept */
    len = sizeof(client);
    new_sd = accept(sd, (struct sockaddr *)&client, &len);
    if (new_sd < 0) {
        perror("Accept");
        exit(1);
    }

    /* 6. Read from client */
    read(new_sd, buffer, MAXSIZE);
    printf("Client sent: %s\n", buffer);

    /* 7. Echo back */
    write(new_sd, "Hello World", strlen("Hello World"));

    close(new_sd);
    close(sd);
    return 0;
}

