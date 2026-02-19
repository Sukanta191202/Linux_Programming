#include<sys/socket.h>
#include<sys/types.h>
#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<stdlib.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#define MAXSIZE 1024
#define PORT 8080


int main()
{
    int bv,sd,av,lv,no;
    socklen_t l;
    char buffer[MAXSIZE];
    struct sockaddr_in myaddr,cliaddr;
   
    sd = socket(AF_INET,SOCK_STREAM,0);
    if(sd == -1){
        perror("Socket Creation Failed");
        exit(1);
    }
      myaddr.sin_family = AF_INET;
      myaddr.sin_port = htons(PORT);
      myaddr.sin_addr.s_addr = INADDR_ANY;
      l = sizeof(myaddr);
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
        printf("\nWaiting for client's request...\n");
        av = accept(sd,(struct sockaddr*)&cliaddr,&l);
        if(av == -1){
            perror("Accepting Failed");
            exit(4);
        }
        read(av,buffer,MAXSIZE);
        no = atoi(buffer);
        no = no * no;
        gcvt (no,10,buffer);
        write(av,buffer,10);
        printf("Client sent: %d\n", atoi(buffer));
        printf("Square is: %d\n", no);
        
    }
    close(av);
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

//gcvt full form is -- convert to a string
// gcvt means -- convert number to string
