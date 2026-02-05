#include <stdio.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[10];
    strcpy(buffer, input);  // VULNERABLE: no bounds checking
    printf("Buffer contents: %s\n", buffer);
}

int main() {
    char large_input[100] = "AAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    vulnerable_function(large_input);
    return 0;
}