#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<fcntl.h>

int main()
{
    int i,j,k,l,n,fd;
    char buffer[100];
    int tube[2];
    n=pipe(tube);
    if(n==-1){
        perror("pipe_erroe");
        exit(1);
    }
    memset(buffer,'\0',100);
    fd=open("pipe.txt",O_RDONLY);
    if(fd==-1){
        perror("Open");
        exit(2);
    }
    i=read(fd,buffer,100);
    j=write(tube[1],buffer,i);
    memset(buffer,'\0',100);
    k=read(tube[0],buffer,j);
    if(k==-1){
        perror("Read2");
        exit(3);
    }
    l=write(1,buffer,k);
    if(l==-1){
        perror("Write2");
        exit(4);
    }
    return 0;
}
