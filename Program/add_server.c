#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sd, av,bv;
    struct sockaddr_in server, client;
    socklen_t len;  
    int a, b, sum;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;
    bv = bind(sd, (struct sockaddr *)&server, sizeof(server));
    if(bv == -1){
       perror("Bind");
       exit(1);
       }
    listen(sd, 5);
    printf("Server waiting for client...\n");
    len = sizeof(client);
    av = accept(sd, (struct sockaddr *)&client, &len);
    read(av, &a, sizeof(a));
    read(av, &b, sizeof(b));
    sum = a + b;
    printf("Received numbers: %d and %d\n", a, b);
    printf("Sum calculated at server = %d\n", sum);
    write(av, &sum, sizeof(sum));
    close(av);
    close(sd);
    return 0;
}

