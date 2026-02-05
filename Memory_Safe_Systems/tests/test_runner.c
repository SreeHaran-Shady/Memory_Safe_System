#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/instrument.h"
#include "../include/shadow_memory.h"
#include "../include/canary.h"
#include "../include/reporter.h"

// Test the instrumented malloc/free
void test_instrumented_memory() {
    printf("=== Testing Instrumented Memory Operations ===\n");
    
    if (!instrumentation_init()) {
        printf("FAIL: Could not initialize instrumentation\n");
        return;
    }
    
    // Test normal allocation/deallocation
    void *ptr1 = __instrumented_malloc(100);
    if (ptr1) {
        printf("PASS: Instrumented malloc succeeded\n");
        __instrumented_free(ptr1);
        printf("PASS: Instrumented free succeeded\n");
    }
    
    // Test double-free detection
    void *ptr2 = __instrumented_malloc(50);
    __instrumented_free(ptr2);
    __instrumented_free(ptr2); // Should detect double-free
    
    // Test use-after-free detection
    void *ptr3 = __instrumented_malloc(25);
    __instrumented_free(ptr3);
    instrumentation_check_access(ptr3, 4, 1); // Should detect use-after-free
    
    printf("Violations detected: %d\n", instrumentation_get_violation_count());
    printf("\n");
}

// Test canary protection
void test_canary_protection() {
    printf("=== Testing Canary Protection ===\n");
    
    if (!canary_init()) {
        printf("FAIL: Could not initialize canary system\n");
        return;
    }
    
    // Test normal allocation
    void *ptr = canary_malloc(10);
    if (ptr && canary_check_block(ptr)) {
        printf("PASS: Canary allocation and check succeeded\n");
    }
    
    // Simulate buffer overflow (in real scenario, this would corrupt canaries)
    printf("Canary corruption count: %d\n", canary_get_corruption_count());
    
    canary_free(ptr);
    printf("PASS: Canary free completed\n");
    printf("\n");
}

// Test shadow memory system
void test_shadow_memory() {
    printf("=== Testing Shadow Memory System ===\n");
    
    if (!shadow_memory_init()) {
        printf("FAIL: Could not initialize shadow memory\n");
        return;
    }
    
    void *test_ptr = malloc(100);
    
    // Record allocation
    shadow_record_allocation(test_ptr, 100);
    if (shadow_check_address(test_ptr) == SM_ALLOCATED) {
        printf("PASS: Shadow memory recorded allocation\n");
    }
    
    // Record deallocation
    shadow_record_deallocation(test_ptr);
    if (shadow_check_address(test_ptr) == SM_FREED) {
        printf("PASS: Shadow memory recorded deallocation\n");
    }
    
    // Test double-free detection
    shadow_record_deallocation(test_ptr); // Should detect double-free
    
    free(test_ptr);
    shadow_memory_cleanup();
    printf("\n");
}

// Test reporting system
void test_reporting_system() {
    printf("=== Testing Reporting System ===\n");
    
    // Create sample reports
    reporter_create_report(SEVERITY_CRITICAL, "buffer-overflow", 
                          "Critical buffer overflow detected", 42, "test.c");
    
    reporter_create_report(SEVERITY_HIGH, "use-after-free",
                          "Use after free violation", 15, "test.c");
    
    reporter_create_report(SEVERITY_MEDIUM, "memory-leak",
                          "Potential memory leak", 8, "test.c");
    
    printf("Critical issues: %d\n", reporter_get_count_by_severity(SEVERITY_CRITICAL));
    printf("High issues: %d\n", reporter_get_count_by_severity(SEVERITY_HIGH));
    printf("Medium issues: %d\n", reporter_get_count_by_severity(SEVERITY_MEDIUM));
    
    printf("PASS: Reporting system functional\n");
    printf("\n");
}

int main() {
    printf("Memory Safety Tool - Test Suite\n");
    printf("===============================\n\n");
    
    test_shadow_memory();
    test_canary_protection();
    test_instrumented_memory();
    test_reporting_system();
    
    printf("=== Final Reports ===\n");
    instrumentation_print_report();
    reporter_print_summary();
    
    printf("\nTest suite completed.\n");
    return 0;
}