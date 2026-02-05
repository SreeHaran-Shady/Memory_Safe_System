#include "shadow_memory.h"
#include "utils.h"
#include <stdlib.h>
#include <time.h>

static hash_table_t *shadow_table = NULL;
static int total_allocations = 0;
static int active_allocations = 0;

bool shadow_memory_init(void) {
    if (shadow_table) return true;
    shadow_table = hash_table_create(1024);
    return shadow_table != NULL;
}

void shadow_memory_cleanup(void) {
    if (shadow_table) {
        // Free all shadow blocks before freeing the table
        for (int i = 0; i < 1024; i++) {
            // This is a simplified cleanup - in a full implementation
            // we'd iterate through hash table entries and free shadow blocks
        }
        hash_table_free(shadow_table);
        shadow_table = NULL;
        total_allocations = 0;
        active_allocations = 0;
    }
}

void shadow_record_allocation(void *ptr, size_t size) {
    if (!shadow_table || !ptr) return;
    
    shadow_block_t *block = safe_malloc(sizeof(shadow_block_t));
    block->real_addr = ptr;
    block->size = size;
    block->state = SM_ALLOCATED;
    block->alloc_time = (uint64_t)time(NULL);
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for pointer %p", ptr);
        free(block);
        return;
    }
    
    hash_table_insert(shadow_table, key, block);
    
    total_allocations++;
    active_allocations++;
}

void shadow_record_deallocation(void *ptr) {
    if (!shadow_table || !ptr) return;
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for pointer %p", ptr);
        return;
    }
    
    shadow_block_t *block = (shadow_block_t*)hash_table_get(shadow_table, key);
    
    if (block) {
        if (block->state == SM_FREED) {
            log_error("Double-free detected at %p", ptr);
        } else {
            block->state = SM_FREED;
            active_allocations--;
        }
    } else {
        log_error("Free of unallocated memory at %p", ptr);
    }
}

shadow_state_t shadow_check_address(void *ptr) {
    if (!shadow_table || !ptr) return SM_UNALLOCATED;
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for pointer %p", ptr);
        return SM_UNALLOCATED;
    }
    
    shadow_block_t *block = (shadow_block_t*)hash_table_get(shadow_table, key);
    
    return block ? block->state : SM_UNALLOCATED;
}

shadow_block_t* shadow_get_block_info(void *ptr) {
    if (!shadow_table || !ptr) return NULL;
    
    char key[32];
    int ret = snprintf(key, sizeof(key), "%p", ptr);
    if (ret < 0 || ret >= (int)sizeof(key)) {
        log_error("Key generation failed for pointer %p", ptr);
        return NULL;
    }
    
    return (shadow_block_t*)hash_table_get(shadow_table, key);
}

void shadow_print_report(void) {
    log_info("Shadow Memory Report:");
    log_info("Total allocations: %d", total_allocations);
    log_info("Active allocations: %d", active_allocations);
    if (active_allocations > 0) {
        log_error("Memory leaks detected: %d blocks not freed", active_allocations);
    }
}