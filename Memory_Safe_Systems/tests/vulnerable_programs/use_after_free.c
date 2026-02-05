#include <stdlib.h>
#include <stdio.h>

int main() {
    int *ptr = (int *)malloc(sizeof(int));
    *ptr = 42;
    printf("Value before free: %d\n", *ptr);
    
    free(ptr);
    
    // VULNERABLE: use-after-free
    printf("Value after free: %d\n", *ptr);
    
    return 0;
}