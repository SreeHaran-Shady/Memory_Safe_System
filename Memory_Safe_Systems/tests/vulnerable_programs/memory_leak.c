#include <stdlib.h>
#include <stdio.h>

void leak_memory() {
    int *ptr = (int *)malloc(sizeof(int) * 100);
    *ptr = 42;
    printf("Allocated memory, value: %d\n", *ptr);
    // VULNERABLE: memory leak - no free()
}

int main() {
    for (int i = 0; i < 5; i++) {
        leak_memory();
    }
    
    printf("Program completed with memory leaks\n");
    return 0;
}