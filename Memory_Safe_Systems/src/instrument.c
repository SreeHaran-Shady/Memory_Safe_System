#include "instrument.h"
#include "shadow_memory.h"
#include "canary.h"
#include "utils.h"
#include <stdlib.h>

static bool instrumentation_enabled = false;
static int violation_count = 0;

bool instrumentation_init(void) {
    if (!shadow_memory_init()) return false;
    if (!canary_init()) return false;
    instrumentation_enabled = true;
    return true;
}

void instrumentation_enable(void) {
    instrumentation_enabled = true;
}

void instrumentation_disable(void) {
    instrumentation_enabled = false;
}

void* __instrumented_malloc(size_t size) {
    if (!instrumentation_enabled) return malloc(size);
    
    void *ptr = canary_malloc(size);
    if (ptr) {
        shadow_record_allocation(ptr, size);
        log_info("Allocated %zu bytes at %p", size, ptr);
    }
    return ptr;
}

void __instrumented_free(void *ptr) {
    if (!instrumentation_enabled) {
        free(ptr);
        return;
    }
    
    if (!ptr) return;
    
    shadow_state_t state = shadow_check_address(ptr);
    if (state == SM_UNALLOCATED) {
        violation_count++;
        log_error("Free of unallocated memory at %p", ptr);
        return;
    } else if (state == SM_FREED) {
        violation_count++;
        log_error("Double-free detected at %p", ptr);
        return;
    }
    
    shadow_record_deallocation(ptr);
    canary_free(ptr);
    log_info("Freed memory at %p", ptr);
}

bool instrumentation_check_access(void *ptr, size_t size, int is_write) {
    if (!instrumentation_enabled || !ptr) return false;
    
    shadow_state_t state = shadow_check_address(ptr);
    if (state == SM_FREED) {
        violation_count++;
        log_error("Use-after-free detected at %p (%s)", ptr, 
                 is_write ? "write" : "read");
        return false;
    } else if (state == SM_UNALLOCATED) {
        violation_count++;
        log_error("Access to unallocated memory at %p (%s)", ptr,
                 is_write ? "write" : "read");
        return false;
    }
    
    return true;
}

void instrumentation_print_report(void) {
    log_info("Instrumentation Report:");
    log_info("Total violations detected: %d", violation_count);
    shadow_print_report();
    canary_print_violations();
}

int instrumentation_get_violation_count(void) {
    return violation_count + canary_get_corruption_count();
}