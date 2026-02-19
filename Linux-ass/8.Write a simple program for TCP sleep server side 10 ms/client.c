#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXSIZE 1024

int main()
{
    int sd, r;
    char buffer[MAXSIZE];
    struct sockaddr_in server_addr;

    // 1. Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // 2. Server info
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    inet_aton("127.0.0.1", &server_addr.sin_addr);

    // 3. Connect
    if (connect(sd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(2);
    }

    // 4. Send message
    printf("Enter any message: ");
    fgets(buffer, MAXSIZE, stdin);
    write(sd, buffer, strlen(buffer));

    // 5. Receive response
    r = read(sd, buffer, MAXSIZE);
    if (r > 0) {
        buffer[r] = '\0';
        printf("From Server: %s\n", buffer);
    }

    close(sd);
    return 0;
}
