#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 5000

int main()
{
    int sd, av,bv;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;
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
    	perror("Blind error");
    	exit(1);
    	}
    listen(sd, 5);
    printf("TCP Concurrent Server waiting for clients...\n");
    while (1) {
        len = sizeof(cliaddr);
        av = accept(sd, (struct sockaddr *)&cliaddr, &len);
        if (av < 0) {
            perror("accept");
            continue;
        }
        if (fork() == 0) {
            close(sd);
            memset(buffer, 0, MAXSIZE);
            read(av, buffer, MAXSIZE);
            printf("From Client: %s\n", buffer);
            strcpy(buffer, "Hello from TCP Concurrent Server");
            write(av, buffer, strlen(buffer));
            close(av);
            exit(0);
        }
        close(av);
    }
    close(sd);
    return 0;
}

