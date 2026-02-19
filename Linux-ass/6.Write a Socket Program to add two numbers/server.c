#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server, client;
    int len;
    int a, b, sum;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server, sizeof(server));
    listen(sockfd, 5);

    printf("Server waiting for client...\n");

    len = sizeof(client);
    newsockfd = accept(sockfd, (struct sockaddr *)&client, &len);

    read(newsockfd, &a, sizeof(a));
    read(newsockfd, &b, sizeof(b));

    sum = a + b;

    // 👉 Print result on SERVER side
    printf("Received numbers: %d and %d\n", a, b);
    printf("Sum calculated at server = %d\n", sum);

    write(newsockfd, &sum, sizeof(sum));

    close(newsockfd);
    close(sockfd);

    return 0;
}
