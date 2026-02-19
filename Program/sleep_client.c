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
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    inet_aton("127.0.0.1", &server_addr.sin_addr);
    if (connect(sd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(2);
    }
    printf("Enter any message: ");
    fgets(buffer, MAXSIZE, stdin);
    write(sd, buffer, strlen(buffer));
    r = read(sd, buffer, MAXSIZE);
    if (r > 0) {
        buffer[r] = '\0';
        printf("From Server: %s\n", buffer);
    }
    close(sd);
    return 0;
}

