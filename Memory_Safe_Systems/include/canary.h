#ifndef CANARY_H
#define CANARY_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define CANARY_SIZE 8
#define CANARY_PATTERN 0xDEADBEEFCAFEBABEULL

typedef struct {
    void *ptr;
    size_t original_size;
    uint64_t *canary_left;
    uint64_t *canary_right;
} canary_block_t;

// Initialize canary system
bool canary_init(void);

// Canary-protected allocation
void* canary_malloc(size_t size);
void canary_free(void *ptr);

// Check for corruption
bool canary_check_all(void);
bool canary_check_block(void *ptr);

// Reporting
int canary_get_corruption_count(void);
void canary_print_violations(void);

#endif // CANARY_H