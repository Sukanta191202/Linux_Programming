#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 5000

int main()
{
    int sd, bv , av;
    char buffer[MAXSIZE];
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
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
    printf("TCP Iterative Server waiting for client...\n");
    while (1) {
        len = sizeof(cliaddr);
        av = accept(sd, (struct sockaddr *)&cliaddr, &len);
        if (av < 0) {
            perror("accept");
            continue;
        }
        printf("Client connected.\n");
        memset(buffer, 0, MAXSIZE);
        read(av, buffer, MAXSIZE);
        printf("From Client: %s\n", buffer);
        strcpy(buffer, "Hello from TCP Iterative Server");
        write(av, buffer, strlen(buffer));
        close(av);   
        printf("Client disconnected.\n\n");
    }
    close(sd);
    return 0;
}

