#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main() {
    // Safe memory allocation
    int *ptr = (int *)malloc(sizeof(int));
    if (!ptr) {
        printf("Memory allocation failed\n");
        return 1;
    }
    
    *ptr = 42;
    printf("Allocated value: %d\n", *ptr);
    
    // Proper cleanup
    free(ptr);
    ptr = NULL;
    
    // Safe string operations
    char buffer[20];
    const char *source = "Hello, World!";
    strncpy(buffer, source, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    
    printf("Safe string: %s\n", buffer);
    
    return 0;
}