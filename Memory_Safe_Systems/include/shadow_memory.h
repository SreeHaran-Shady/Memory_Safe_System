#ifndef SHADOW_MEMORY_H
#define SHADOW_MEMORY_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    SM_UNALLOCATED = 0,
    SM_ALLOCATED = 1,
    SM_FREED = 2,
    SM_POISONED = 3
} shadow_state_t;

typedef struct {
    void *real_addr;
    size_t size;
    shadow_state_t state;
    uint64_t alloc_time;
} shadow_block_t;

// Initialize shadow memory system
bool shadow_memory_init(void);
void shadow_memory_cleanup(void);

// Record allocation/deallocation
void shadow_record_allocation(void *ptr, size_t size);
void shadow_record_deallocation(void *ptr);

// Check address validity
shadow_state_t shadow_check_address(void *ptr);
shadow_block_t* shadow_get_block_info(void *ptr);

// Reporting
void shadow_print_report(void);

#endif // SHADOW_MEMORY_H