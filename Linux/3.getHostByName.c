#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netdb.h>
#include<arpa/inet.h>
#include<netinet/in.h>

int main(int argc,char *argv[])
{
    struct hostent *my;
    char *address;
    char temp[4];
    int first;

    if(argc == -1){
        printf("You should passs ip address");
        exit(1);
    }

    my=gethostbyname(argv[1]);
    address = inet_ntoa(*(struct in_addr*)my->h_addr_list[0]);
    printf("host name: %s\n",my->h_name);
    printf("host address: %s\n",address);
    strcpy(temp,strtok(address,"."));
    first=atoi(temp);
    if(first >= 1 && first < 127)
    {
        printf("Class A address\n");
        printf("Default mask is : 255.0.0.0\n");
    }
    else if(first == 127)
    {
        printf("Loopback address\n");
    }
    else if(first > 127 && first < 192)
    {
        printf("Class B address\n");
        printf("Default mask is : 255.255.0.0 \n");
    }
    else if(first > 192 && first < 224)
    {
        printf("Class C address\n");
        printf("Default mask is : 255.255.255.0 \n");
    }
    else if(first > 224 && first < 240)
    {
        printf("Class D address\n");
    }
    else
    {
        printf("Class E address\n");
    }
    return 0;
}