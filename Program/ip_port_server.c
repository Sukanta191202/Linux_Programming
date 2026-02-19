#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5000
#define MAXSIZE 100

int main()
{
    int sd, av,bv;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;
    bv = bind(sd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if(bv == -1){
       perror("Connection");
       exit(2);
       }
    listen(sd, 5);
    printf("Server waiting for client...\n");
    av = accept(sd, NULL, NULL);
    if (av < 0) {
        perror("accept");
        exit(2);
    }
    memset(buffer, 0, MAXSIZE);
    read(av, buffer, MAXSIZE);
    printf("Client Provided Details:\n");
    printf("%s\n", buffer);
    close(av);
    close(sd);
    return 0;
}

