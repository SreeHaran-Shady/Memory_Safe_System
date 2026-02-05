#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    INSTR_ALLOC,
    INSTR_FREE,
    INSTR_READ,
    INSTR_WRITE
} instr_operation_t;

// Initialize instrumentation
bool instrumentation_init(void);
void instrumentation_enable(void);
void instrumentation_disable(void);

// Instrumented memory functions
void* __instrumented_malloc(size_t size);
void __instrumented_free(void *ptr);

// Access checking
bool instrumentation_check_access(void *ptr, size_t size, int is_write);

// Reporting
void instrumentation_print_report(void);
int instrumentation_get_violation_count(void);

#endif // INSTRUMENT_H