#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Test case 1: Buffer overflow with strcpy
void test_buffer_overflow() {
    char buffer[10];
    char *input = "This string is way too long for the buffer";
    strcpy(buffer, input); // VULNERABLE: buffer overflow
}

// Test case 2: Use of dangerous gets function
void test_gets_vulnerability() {
    char buffer[100];
    printf("Enter input: ");
    gets(buffer); // VULNERABLE: extremely unsafe
}

// Test case 3: sprintf vulnerability
void test_sprintf_vulnerability() {
    char buffer[50];
    char *user_input = "Some very long user input that could overflow";
    sprintf(buffer, "User said: %s", user_input); // VULNERABLE: no bounds check
}

// Test case 4: Memory leak
void test_memory_leak() {
    int *ptr = malloc(sizeof(int) * 100);
    *ptr = 42;
    printf("Allocated memory: %d\n", *ptr);
    // VULNERABLE: no free() call
}

// Test case 5: Use after free
void test_use_after_free() {
    int *ptr = malloc(sizeof(int));
    *ptr = 100;
    free(ptr);
    printf("Value: %d\n", *ptr); // VULNERABLE: use after free
}

// Test case 6: Double free
void test_double_free() {
    int *ptr = malloc(sizeof(int));
    *ptr = 200;
    free(ptr);
    free(ptr); // VULNERABLE: double free
}

int main() {
    printf("Running vulnerability test cases...\n");
    
    test_buffer_overflow();
    test_gets_vulnerability();
    test_sprintf_vulnerability();
    test_memory_leak();
    test_use_after_free();
    test_double_free();
    
    return 0;
}