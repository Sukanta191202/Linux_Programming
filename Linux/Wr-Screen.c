#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/fcntl.h>

int main()
{
    ssize_t x;
    char a[100];
    int fd = open("File.txt",O_CREAT | O_WRONLY | O_RDONLY | O_APPEND,0664);
    if(fd == -1){
        perror("File not created");
        exit(1);
    }

    x=read(0,a,100);
    write(fd,a,x);
    printf("Done\n");
    close(fd);
    return 0;
}