#include<sys/socket.h>
#include<netinet/in.h>
#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<stdlib.h>
#include<fcntl.h>
#include<arpa/inet.h>
#define MAXSIZE 1024
#define PORT 5000
#define ADDR "127.0.0.1"

int main()
{
    int bv,sd,av,lv,r,w;
    socklen_t l;
    char buffer[MAXSIZE];
    struct sockaddr_in myaddr;
    sd = socket(AF_INET,SOCK_STREAM,0);
    if(sd == -1){
        perror("Socket Creation Failed");
        exit(1);
    }
    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(PORT);
    inet_aton(ADDR,&(myaddr.sin_addr));
    l=sizeof(myaddr);
    bv = bind(sd,(struct sockaddr*)&myaddr,l);
    if(bv == -1){
        perror("Binding Failed");
        exit(2);
    }
    lv = listen(sd,10);
    if(lv == -1){
        perror("Listening Failed");
        exit(3);
    }
    while(1){
        printf("Waiting for client's request...\n");
        av = accept(sd,(struct sockaddr*)&myaddr,&l);
        if(av == -1){
            perror("Accepting Failed");
            exit(4);
        }
        while(1){
            printf("From Client \n");
            memset(buffer,'\0',MAXSIZE);
            r= read(av,buffer,MAXSIZE);
            if(r == -1 ){
                perror("Reading Failed");
                exit(5);
            }
            if(r==0){
                printf("Client Disconnected\n");
                break;
            }
            write(1,buffer,r);
            printf("To Client \n");
            memset(buffer,'\0',MAXSIZE);
            r = read(0,buffer,MAXSIZE);
            if(r == 0) {
                 printf("Server input finished. Closing connection.\n");
                 break;
            }
            w = write(av,buffer,r);
            if(w == -1){
                perror("Writing Failed");
                exit(6);
            }
        }
        close(av);
    }
    close(sd);
    return 0;
}



// sd means -- socket descriptor
// bv means -- bind value
// av means -- accept value
// lv means -- listen value
// r means -- read value
// w means -- write value
// l means -- length
// ad means -- address descriptor
// myaddr means -- my address
// buffer means -- data buffer
// MAXSIZE means -- maximum size
// PORT means -- port number
// ADDR means -- address
// inet_aton means -- internet address to network address
// htons means -- host to network short
// AF_INET means -- address family internet
// SOCK_STREAM means -- socket stream
// struct means -- structure
// sockaddr_in means -- socket address internet
// perror means -- print error
// exit means -- exit program

// write(1,buffer,r) means -- write to standard output
// read(0,buffer,MAXSIZE) means -- read from standard input

