#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<sys/stat.h>
#include<netinet/in.h>
#include<netinet/ip.h>
#include<arpa/inet.h>
#define MAXSIZE 1024
#define PORT 5000
#define ADDR "127.0.0.1"

int main(int argc,char *argv[])
{

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <Server_IP> <Port_Number>\n", argv[0]);
        exit(1);
    }

    int sd,cv,r,w;
    socklen_t l;
    struct sockaddr_in myaddr;
    char buffer[MAXSIZE];
    sd = socket(AF_INET,SOCK_STREAM,0);
    if(sd == -1){
        perror("Socket Creation Failed");
        exit(1);
    }
    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(atoi(argv[2]));
    inet_aton(argv[1],&(myaddr.sin_addr));
    l = sizeof(myaddr);
    cv = connect(sd,(struct sockaddr*)&myaddr,l);
    if(cv == -1){
        perror("Connection Failed");
        exit(2);
    }
    while(1){
        printf("To Server \n");
        memset(buffer,'\0',MAXSIZE);
        r = read(0,buffer,MAXSIZE);
        w = write(sd,buffer,r);
        if(w == -1){
            perror("Writing Failed");
            exit(3);
        }
        printf("From Server \n");
        memset(buffer,'\0',MAXSIZE);
        r = read(sd,buffer,MAXSIZE);
        if(r == -1){
            perror("Reading Failed");
            exit(4);
        }
        if(r == 0) { 
                printf("Client disconnected.\n");
                break;
            }
         write(1, buffer, r);
    }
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
