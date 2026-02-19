#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define MAXSIZE 100
#define PATH "/tmp/mysock"

int main()
{
    int sd, av, bv;
    char buffer[MAXSIZE];
    struct sockaddr_un myaddr;
    sd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }
    unlink(PATH);
    myaddr.sun_family = AF_UNIX;
    strcpy(myaddr.sun_path, PATH);
    bv = bind(sd, (struct sockaddr *)&myaddr, sizeof(myaddr));
    if (bv == -1) {
        perror("bind");
        exit(2);
    }
    listen(sd, 5);
    printf("Server waiting for connection...\n");
    av= accept(sd, NULL, NULL);
    if (av == -1) {
        perror("accept");
        exit(3);
    }
    memset(buffer, 0, MAXSIZE);
    read(av, buffer, MAXSIZE);
    printf("Received number: %s\n", buffer);
    close(av);
    close(sd);
    unlink(PATH);
    return 0;
}

