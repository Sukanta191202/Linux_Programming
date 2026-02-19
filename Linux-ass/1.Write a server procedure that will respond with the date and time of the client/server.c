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
    int sd, nsd;
    char buffer[MAXSIZE];
    struct sockaddr_un myaddr;

    // Create socket
    sd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    unlink(PATH);   // remove old socket file

    myaddr.sun_family = AF_UNIX;
    strcpy(myaddr.sun_path, PATH);

    // Bind
    if (bind(sd, (struct sockaddr *)&myaddr, sizeof(myaddr)) == -1) {
        perror("bind");
        exit(2);
    }

    // Listen
    listen(sd, 5);
    printf("Server waiting for connection...\n");

    // Accept
    nsd = accept(sd, NULL, NULL);
    if (nsd == -1) {
        perror("accept");
        exit(3);
    }

    // Read number from client
    memset(buffer, 0, MAXSIZE);
    read(nsd, buffer, MAXSIZE);
    printf("Received number: %s\n", buffer);

    close(nsd);
    close(sd);
    unlink(PATH);

    return 0;
}
