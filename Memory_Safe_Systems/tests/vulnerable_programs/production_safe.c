#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Safe string copy function
void safe_string_copy(char *dest, const char *src, size_t dest_size) {
    strncpy(dest, src, dest_size - 1);
    dest[dest_size - 1] = '\0';
}

// Safe memory allocation with error checking
void* safe_malloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

// Test proper memory management
void test_proper_memory_management() {
    // Safe allocation
    int *numbers = (int*)safe_malloc(sizeof(int) * 10);
    
    // Initialize array
    for (int i = 0; i < 10; i++) {
        numbers[i] = i * i;
    }
    
    // Use the data
    printf("Squares: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    
    // Proper cleanup
    free(numbers);
    numbers = NULL;
}

// Test safe string operations
void test_safe_string_operations() {
    char buffer[50];
    const char *source = "This is a safe string operation";
    
    // Safe string copy
    safe_string_copy(buffer, source, sizeof(buffer));
    printf("Safe string: %s\n", buffer);
    
    // Safe formatted output
    char formatted[100];
    snprintf(formatted, sizeof(formatted), "Formatted: %s", buffer);
    printf("%s\n", formatted);
}

// Test input validation
void test_input_validation() {
    char input[256];
    printf("Enter some text (max 255 chars): ");
    
    if (fgets(input, sizeof(input), stdin)) {
        // Remove newline if present
        size_t len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        }
        
        printf("You entered: %s\n", input);
    }
}

int main() {
    printf("Production-ready C program with safe practices\n");
    printf("=============================================\n");
    
    test_proper_memory_management();
    test_safe_string_operations();
    test_input_validation();
    
    printf("All operations completed safely\n");
    return 0;
}