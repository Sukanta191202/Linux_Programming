#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[])
{
    struct hostent *my;
    char *address;
    
    // FIX 1: Increased buffer size to prevent Buffer Overflow (4 is too small)
    char temp[16]; 
    int first;

    // FIX 2: Correctly check if an argument was provided (argc must be at least 2)
    if (argc < 2) {
        printf("Usage: %s <hostname or IP address>\n", argv[0]);
        exit(1);
    }

    // FIX 3: Added error check for DNS resolution
    my = gethostbyname(argv[1]);
    if (my == NULL) {
        // herror prints the function name and the specific network error (h_errno)
        herror("DNS Lookup Failed"); 
        exit(1);
    }
    
    // Convert the first address to a string format
    address = inet_ntoa(*(struct in_addr*)my->h_addr_list[0]);
    
    printf("host name: %s\n", my->h_name);
    printf("host address: %s\n", address);
    
    // Safely copy the first octet string into the larger temp buffer
    char *token = strtok(address, ".");
    if (token == NULL) {
        printf("Error: Invalid IP address format.\n");
        exit(1);
    }
    strcpy(temp, token);
    
    first = atoi(temp);
    
    // --- IP Class Classification Logic ---
    if (first >= 1 && first <= 126) // Class A: 1.0.0.0 to 126.255.255.255
    {
        printf("Class A address\n");
        printf("Default mask is : 255.0.0.0\n");
    }
    else if (first == 127) // Loopback: 127.0.0.0/8
    {
        printf("Loopback address (Class A Reserved)\n");
    }
    else if (first >= 128 && first <= 191) // Class B: 128.0.0.0 to 191.255.255.255
    {
        printf("Class B address\n");
        printf("Default mask is : 255.255.0.0 \n");
    }
    else if (first >= 192 && first <= 223) // Class C: 192.0.0.0 to 223.255.255.255
    {
        printf("Class C address\n");
        printf("Default mask is : 255.255.255.0 \n");
    }
    else if (first >= 224 && first <= 239) // Class D (Multicast): 224.0.0.0 to 239.255.255.255
    {
        printf("Class D address (Multicast)\n");
    }
    else // Class E (Reserved): 240.0.0.0 to 255.255.255.255
    {
        printf("Class E address (Reserved)\n");
    }

    return 0;
}
