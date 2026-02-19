#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 5000

int main()
{
    int sd,cv;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    cv = connect(sd, (struct sockaddr *)&servaddr, sizeof(servaddr));
      if (cv == -1) {
        perror("connect");
        exit(2);
    }
    printf("Enter message: ");
    fgets(buffer, MAXSIZE, stdin);
    write(sd, buffer, strlen(buffer));
    memset(buffer, 0, MAXSIZE);
    read(sd, buffer, MAXSIZE);
    printf("From Server: %s\n", buffer);
    close(sd);
    return 0;
}

