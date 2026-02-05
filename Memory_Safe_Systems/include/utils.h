#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

// Memory utilities
void* safe_malloc(size_t size);
void* safe_calloc(size_t count, size_t size);
void safe_free(void **ptr);

// String utilities
char* string_duplicate(const char *str);

// Hash table for symbol tables
typedef struct hash_table hash_table_t;
hash_table_t* hash_table_create(int capacity);
void hash_table_insert(hash_table_t *table, const char *key, void *value);
void* hash_table_get(hash_table_t *table, const char *key);
void hash_table_free(hash_table_t *table);

// Logging
void log_error(const char *format, ...);
void log_info(const char *format, ...);

#endif // UTILS_H