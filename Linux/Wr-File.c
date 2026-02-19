#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/fcntl.h>

int main()
{
    ssize_t x,y;
    char a[100];
    int fd;
    
    // --- PHASE 1: WRITE TO FILE ---
    
    // 1. Open the file strictly for writing (O_WRONLY)
    fd = open("File.txt", O_CREAT | O_WRONLY | O_APPEND, 0644); 
    if(fd == -1)
    {
        perror("File not created for writing");
        exit(1);
    }

    write(1,"Enter Data\n",11);
    x=read(0,a,100);
    write(fd,a,x);
    
    // 2. IMPORTANT: Close the file descriptor after writing
    close(fd); 

    // --- PHASE 2: READ FROM FILE ---
    
    // 3. Open the file again, strictly for reading (O_RDONLY)
    fd = open("File.txt", O_RDONLY); 
    if(fd == -1)
    {
        perror("File not opened for reading");
        exit(2);
    }
    
    write(1,"\nDisplay file content:\n",23);
    
    // 4. Read starts from the beginning automatically
    y=read(fd,a,100);
    write(1,a,y);
    
    // 5. Close the file descriptor
    close(fd);
    
    return 0;
}