#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd,cv;
    struct sockaddr_in server;
    int a, b, sum;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    cv = connect(sockfd, (struct sockaddr *)&server, sizeof(server));
    if(cv == -1){
       perror("Connection");
       exit(1);
       }
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);
    write(sockfd, &a, sizeof(a));
    write(sockfd, &b, sizeof(b));
    read(sockfd, &sum, sizeof(sum));
    printf("Sum received from server = %d\n", sum);
    close(sockfd);
    return 0;
}

