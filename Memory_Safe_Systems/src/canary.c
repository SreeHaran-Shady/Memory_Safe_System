#include "canary.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

static hash_table_t *canary_table = NULL;
static int corruption_count = 0;

bool canary_init(void) {
    if (canary_table) return true;
    canary_table = hash_table_create(512);
    return canary_table != NULL;
}

void* canary_malloc(size_t size) {
    if (!canary_table) {
        if (!canary_init()) {
            log_error("Failed to initialize canary system");
            return NULL;
        }
    }
    
    if (size == 0) {
        log_error("Cannot allocate zero bytes");
        return NULL;
    }
    
    // Allocate extra space for canaries
    size_t total_size = size + 2 * CANARY_SIZE;
    void *raw_ptr = malloc(total_size);
    if (!raw_ptr) return NULL;
    
    // Set up canaries
    uint64_t *left_canary = (uint64_t*)raw_ptr;
    void *user_ptr = (char*)raw_ptr + CANARY_SIZE;
    uint64_t *right_canary = (uint64_t*)((char*)user_ptr + size);
    
    *left_canary = CANARY_PATTERN;
    *right_canary = CANARY_PATTERN;
    
    // Store canary info
    canary_block_t *block = safe_malloc(sizeof(canary_block_t));
    block->ptr = user_ptr;
    block->original_size = size;
    block->canary_left = left_canary;
    block->canary_right = right_canary;
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", user_ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for canary block");
        free(raw_ptr);
        free(block);
        return NULL;
    }
    
    hash_table_insert(canary_table, key, block);
    
    return user_ptr;
}

void canary_free(void *ptr) {
    if (!ptr || !canary_table) return;
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for canary free");
        return;
    }
    
    canary_block_t *block = (canary_block_t*)hash_table_get(canary_table, key);
    
    if (!block) {
        log_error("Attempt to free non-canary-protected memory at %p", ptr);
        return;
    }
    
    // Check canaries before freeing
    if (!canary_check_block(ptr)) {
        corruption_count++;
        log_error("Buffer overflow detected at %p before free", ptr);
    }
    
    // Free the original allocation (including canaries)
    void *raw_ptr = (char*)ptr - CANARY_SIZE;
    free(raw_ptr);
    free(block);
}

bool canary_check_block(void *ptr) {
    if (!ptr || !canary_table) return false;
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for canary check");
        return false;
    }
    
    canary_block_t *block = (canary_block_t*)hash_table_get(canary_table, key);
    
    if (!block) return false;
    
    return (*block->canary_left == CANARY_PATTERN) && 
           (*block->canary_right == CANARY_PATTERN);
}

bool canary_check_all(void) {
    // This would require iterating through all blocks
    // Simplified implementation
    return corruption_count == 0;
}

int canary_get_corruption_count(void) {
    return corruption_count;
}

void canary_print_violations(void) {
    if (corruption_count > 0) {
        log_error("Buffer overflow violations detected: %d", corruption_count);
    } else {
        log_info("No buffer overflow violations detected");
    }
}