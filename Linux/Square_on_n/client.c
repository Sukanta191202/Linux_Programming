#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<sys/un.h>

#define MAXSIZE 1024
#define PATH "/tmp/mysock"

int main()
{

    int sd,cv,r,no;
    socklen_t l;
    struct sockaddr_un myaddr;
    char buffer[MAXSIZE];
    sd = socket(AF_UNIX,SOCK_STREAM,0);
    if(sd == -1){
        perror("Socket Creation Failed");
        exit(1);
    }
    myaddr.sun_family = AF_UNIX;
    strncpy(myaddr.sun_path, PATH, sizeof(myaddr.sun_path));
    l = sizeof(myaddr);
    cv = connect(sd,(struct sockaddr*)&myaddr,l);
    if(cv == -1){
        perror("Connection Failed");
        exit(2);
    }
    
    printf("Enter a number: ");
    fflush(stdout); // <--- ADD THIS LINE
    memset(buffer,'\0',MAXSIZE);
    r = read(0,buffer,MAXSIZE);
    write(sd,buffer,r);
    printf("Square of the number is: ");
    memset(buffer,'\0',MAXSIZE);
    r = read(sd,buffer,MAXSIZE);
    no = atoi(buffer);
    printf("%d\n",no);
    
    close(sd); 
    return 0;
}




// sd means -- socket descriptor
// cv means -- connection value
// r means -- read value
// w means -- write value

//argv[1] means -- server ip address
//argv[2] means -- port number
// inet_aton() function converts the Internet host address from the IPv4 numbers-and-dots notation into binary data in network byte order.
// htons() function converts the unsigned short integer hostshort from host byte order to network byte order.
