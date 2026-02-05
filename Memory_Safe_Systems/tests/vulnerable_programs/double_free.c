#include <stdlib.h>
#include <stdio.h>

int main() {
    int *ptr = (int *)malloc(sizeof(int));
    *ptr = 100;
    
    printf("Allocated and set value: %d\n", *ptr);
    
    free(ptr);
    printf("First free completed\n");
    
    // VULNERABLE: double-free
    free(ptr);
    printf("Second free completed\n");
    
    return 0;
}