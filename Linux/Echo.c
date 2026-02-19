#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main()
{
    ssize_t x;
    char a[100];
    write(1,"Enter data",10);
    x=read(0,a,100);
    write(1,a,x);
    return 0;
}