#include <sys/socket.h>
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXSIZE 1024
#define PORT 8080

int main()
{
    int sd, bv, lv, av;
    socklen_t l;
    char buffer[MAXSIZE];
    struct sockaddr_in myaddr, cliaddr;

    /* Socket creation */
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("Socket Creation Failed");
        exit(1);
    }

    /* Server address */
    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(PORT);
    myaddr.sin_addr.s_addr = INADDR_ANY;

    l = sizeof(myaddr);

    /* Bind */
    bv = bind(sd, (struct sockaddr *)&myaddr, l);
    if (bv == -1) {
        perror("Binding Failed");
        exit(2);
    }

    /* Listen */
    lv = listen(sd, 10);
    if (lv == -1) {
        perror("Listening Failed");
        exit(3);
    }

    while (1) {
        printf("\nWaiting for client's request...\n");

        //l = sizeof(cliaddr);
        av = accept(sd, (struct sockaddr *)&cliaddr, &l);
        if (av == -1) {
            perror("Accepting Failed");
            exit(4);
        }

        memset(buffer, '\0', MAXSIZE);

        /* Read from client */
        read(av, buffer, MAXSIZE);

        int a, b, sum;

        /* Extract two numbers */
        sscanf(buffer, "%d %d", &a, &b);

        sum = a + b;

        /* Convert sum to string */
        sprintf(buffer, "%d", sum);

        /* Send result to client */
        write(av, buffer, strlen(buffer));

        printf("Client sent: %d %d\n", a, b);
        printf("Sum is: %d\n", sum);

        close(av);
    }

    close(sd);
    return 0;
}

