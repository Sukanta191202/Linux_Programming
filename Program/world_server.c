#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define MAXSIZE 1024

int main() {
    int sd, av, r, opt = 1;
    socklen_t len;
    char buffer[MAXSIZE];
    struct sockaddr_in server, client;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }

    setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sd, 5);
    printf("Server listening on port %d...\n", PORT);

    len = sizeof(client);
    av = accept(sd, (struct sockaddr *)&client, &len);

    r = read(av, buffer, MAXSIZE - 1);
    buffer[r] = '\0';  

    printf("Client: %s\n", buffer);

    write(av, "Hello World", strlen("Hello World"));

    close(av);
    close(sd);
    return 0;
}

