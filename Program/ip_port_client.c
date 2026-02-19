#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5000
#define MAXSIZE 100

int main()
{
    int sd,cv;
    char buffer[MAXSIZE];
    char ip[50];
    int port;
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
    if(cv == -1){
       perror("Connection");
       exit(2);
       }
    printf("Enter IP Address: ");
    scanf("%s", ip);
    printf("Enter Port Number: ");
    scanf("%d", &port);
    snprintf(buffer, MAXSIZE,
             "IP Address : %s\nPort Number: %d",
             ip, port);
    write(sd, buffer, strlen(buffer));
    close(sd);
    return 0;
}

