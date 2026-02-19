#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <time.h>

#define MAXSIZE 100
#define PATH "/tmp/mysock"

int main()
{
    int sd;
    char buffer[MAXSIZE];
    struct sockaddr_un myaddr;

    // Create socket
    sd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(1);
    }

    myaddr.sun_family = AF_UNIX;
    strcpy(myaddr.sun_path, PATH);

    // Connect
    if (connect(sd, (struct sockaddr *)&myaddr, sizeof(myaddr)) == -1) {
        perror("connect");
        exit(2);
    }

    // User input
    printf("Enter a number: ");
    fflush(stdout);

    memset(buffer, 0, MAXSIZE);
    read(0, buffer, MAXSIZE);

    // Send number to server
    write(sd, buffer, strlen(buffer));

    // ---- Client Date & Time (IST) ----
    time_t t;
    struct tm *tm_info;
    char timestr[128];

    setenv("TZ", "Asia/Kolkata", 1);  // force IST
    tzset();

    time(&t);
    tm_info = localtime(&t);

    strftime(timestr, sizeof(timestr),
             "Current Date and Time:\n%a %b %d %H:%M:%S IST %Y\n",
             tm_info);

    printf("%s", timestr);

    close(sd);
    return 0;
}
