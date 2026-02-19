#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000
#define MAXSIZE 1024

int main()
{
    int sd, av, r;
    socklen_t len;
    char buffer[MAXSIZE];
    struct sockaddr_in server, client;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket failed");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sd, (struct sockaddr *)&server, sizeof(server));
    listen(sd, 5);

    printf("Server waiting...\n");

    len = sizeof(client);
    av = accept(sd, (struct sockaddr *)&client, &len);

    while (1) {
        r = read(av, buffer, MAXSIZE);
        if (r <= 0)
            break;

        buffer[r] = '\0';  // Null-terminate

        // ✅ Print client message in server console
        printf("Client typed: %s\n", buffer);

        // Send Hello World back to client
        write(av, "Hello World", strlen("Hello World"));
    }

    close(av);
    close(sd);
    return 0;
}
