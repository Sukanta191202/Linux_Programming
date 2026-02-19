#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>       // for close() and usleep()
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000
#define MAXSIZE 1024

int main()
{
    int sd, client_sd, r;
    socklen_t addr_len;
    char buffer[MAXSIZE];
    struct sockaddr_in server_addr, client_addr;

    // 1. Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // 2. Bind
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(2);
    }

    // 3. Listen
    if (listen(sd, 5) < 0) {
        perror("Listen failed");
        exit(3);
    }

    printf("Server waiting for client on port %d...\n", PORT);

    addr_len = sizeof(client_addr);
    client_sd = accept(sd, (struct sockaddr *)&client_addr, &addr_len);
    if (client_sd < 0) {
        perror("Accept failed");
        exit(4);
    }

    printf("Client connected!\n");

    // 4. Communication loop
    while (1) {
        memset(buffer, 0, MAXSIZE);

        r = read(client_sd, buffer, MAXSIZE);
        if (r <= 0) {
            printf("Client disconnected\n");
            break;
        }

        buffer[r] = '\0';
        printf("Received from client: %s\n", buffer);

        // 5. Sleep 10 ms
        usleep(10 * 1000);  // 10 ms = 10,000 microseconds

        // 6. Send response
        char *response = "Hello World";
        write(client_sd, response, strlen(response));
    }

    close(client_sd);
    close(sd);
    return 0;
}
