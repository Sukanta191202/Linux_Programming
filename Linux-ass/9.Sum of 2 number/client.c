#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXSIZE 1024

int main(int argc, char *argv[])
{
    int sd, cv, r;
    socklen_t l;
    struct sockaddr_in myaddr;
    char buffer[MAXSIZE];

    if (argc < 3) {
        printf("Usage: %s <Server_IP> <Port>\n", argv[0]);
        exit(1);
    }

    /* Socket creation */
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("Socket Creation Failed");
        exit(2);
    }

    /* Server address */
    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(atoi(argv[2]));
    inet_aton(argv[1], &myaddr.sin_addr);

    l = sizeof(myaddr);

    /* Connect */
    cv = connect(sd, (struct sockaddr *)&myaddr, l);
    if (cv == -1) {
        perror("Connection Failed");
        exit(3);
    }

    printf("Enter two numbers: ");
    fflush(stdout);

    memset(buffer, '\0', MAXSIZE);
    r = read(0, buffer, MAXSIZE);     // example: 10 20

    /* Send data to server */
    write(sd, buffer, r);

    /* Receive result */
    memset(buffer, '\0', MAXSIZE);
    r = read(sd, buffer, MAXSIZE);

    printf("Sum of two numbers is: %s\n", buffer);

    close(sd);
    return 0;
}

