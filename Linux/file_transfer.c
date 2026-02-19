#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h> 
#define SOURCE_FILE "source.txt"
#define DESTINATION_FILE "destination.txt"

int main()
{
    int source_fd, dest_fd;
    ssize_t bytes_read, bytes_written;
    char buffer[100]; 
    // --- PHASE 1: COPY DATA (Source to Destination) ---
    
    // Open source file for reading
    source_fd = open(SOURCE_FILE, O_RDONLY);
    if (source_fd == -1) {
        perror("Error: Failed to open source.txt for reading");
        fprintf(stderr, "HINT: Ensure '%s' exists and has content.\n", SOURCE_FILE);
        exit(1);
    }

    // Open destination file for writing, creating it if needed, and truncating it
    dest_fd = open(DESTINATION_FILE, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (dest_fd == -1) {
        perror("Error: Failed to open destination.txt for writing");
        close(source_fd);
        exit(2);
    }

    write(1, "1. Transferring data...\n", 24);
    
    // Copy Loop: Reads data in chunks and writes it out
    while ((bytes_read = read(source_fd, buffer,100)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        
        if (bytes_written != bytes_read) {
            perror("Error: Failed to write all data to destination");
            close(source_fd);
            close(dest_fd);
            exit(3);
        }
    }         //end of while
    
    if (bytes_read == -1) {
        perror("Error: Failed to read from source file");
        close(source_fd);
        close(dest_fd);
        exit(4);
    }
    
    // Cleanup for Phase 1
    close(source_fd);
    close(dest_fd);
    write(1, "Data transfer complete.\n", 24);



    // --- PHASE 2: DISPLAY CONTENT (Destination to Screen) ---
    
    
    dest_fd = open(DESTINATION_FILE, O_RDONLY);
    if (dest_fd == -1) {
        perror("Error: Failed to reopen destination.txt for display");
        exit(5);
    }
    
    write(1, "\n2. Content of destination.txt:\n", 31);

    
    while ((bytes_read = read(dest_fd, buffer,100)) > 0) {
        write(1, buffer, bytes_read); // Write to standard output (fd 1)
    }  //end of while
    
    if (bytes_read == -1) {
        perror("Error: Failed to read from destination file for display");
        close(dest_fd);
        exit(6);
    }

    write(1, "\n----------------------------------\n", 36);
    
    close(dest_fd);
    return 0;
}