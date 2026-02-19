#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 5000

int main()
{
    int sd,bv;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;
    sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd < 0) {
        perror("socket");
        exit(1);
    }
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;
    bv = bind(sd, (struct sockaddr *)&servaddr, sizeof(servaddr));
     if(bv == -1){
    	perror("Blind error");
    	exit(1);
    	}
    printf("UDP Iterative Server waiting for client...\n");
    while (1) {
        len = sizeof(cliaddr);
        memset(buffer, 0, MAXSIZE);
        recvfrom(sd, buffer, MAXSIZE, 0,
                 (struct sockaddr *)&cliaddr, &len);
        printf("Received from client: %s\n", buffer);
    }
    close(sd);
    return 0;
}

