#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

// Hash table implementation
typedef struct hash_entry {
    char *key;
    void *value;
    struct hash_entry *next;
} hash_entry_t;

struct hash_table {
    hash_entry_t **buckets;
    int capacity;
};

void* safe_malloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        log_error("Memory allocation failed for size %zu", size);
        exit(1);
    }
    return ptr;
}

void* safe_calloc(size_t count, size_t size) {
    void *ptr = calloc(count, size);
    if (!ptr) {
        log_error("Memory allocation failed for %zu items of size %zu", count, size);
        exit(1);
    }
    return ptr;
}

void safe_free(void **ptr) {
    if (ptr && *ptr) {
        free(*ptr);
        *ptr = NULL;
    }
}

char* string_duplicate(const char *str) {
    if (!str) return NULL;
    size_t len = strlen(str) + 1;
    char *dup = safe_malloc(len);
    memcpy(dup, str, len);
    return dup;
}

static unsigned int hash_function(const char *key, int capacity) {
    unsigned int hash = 5381;
    while (*key) {
        hash = ((hash << 5) + hash) + *key++;
    }
    return hash % capacity;
}

hash_table_t* hash_table_create(int capacity) {
    hash_table_t *table = safe_malloc(sizeof(hash_table_t));
    table->capacity = capacity;
    table->buckets = safe_calloc(capacity, sizeof(hash_entry_t*));
    return table;
}

void hash_table_insert(hash_table_t *table, const char *key, void *value) {
    if (!table || !key) return;
    
    unsigned int index = hash_function(key, table->capacity);
    hash_entry_t *entry = safe_malloc(sizeof(hash_entry_t));
    
    entry->key = string_duplicate(key);
    if (!entry->key) {
        free(entry);
        log_error("Failed to duplicate key in hash table insert");
        return;
    }
    
    entry->value = value;
    entry->next = table->buckets[index];
    table->buckets[index] = entry;
}

void* hash_table_get(hash_table_t *table, const char *key) {
    if (!table || !key) return NULL;
    
    unsigned int index = hash_function(key, table->capacity);
    hash_entry_t *entry = table->buckets[index];
    while (entry) {
        if (strcmp(entry->key, key) == 0) {
            return entry->value;
        }
        entry = entry->next;
    }
    return NULL;
}

void hash_table_free(hash_table_t *table) {
    if (!table) return;
    
    for (int i = 0; i < table->capacity; i++) {
        hash_entry_t *entry = table->buckets[i];
        while (entry) {
            hash_entry_t *next = entry->next;
            free(entry->key);
            free(entry);
            entry = next;
        }
    }
    free(table->buckets);
    free(table);
}

void log_error(const char *format, ...) {
    va_list args;
    va_start(args, format);
    fprintf(stderr, "[ERROR] ");
    vfprintf(stderr, format, args);
    fprintf(stderr, "\n");
    va_end(args);
}

void log_info(const char *format, ...) {
    va_list args;
    va_start(args, format);
    printf("[INFO] ");
    vprintf(format, args);
    printf("\n");
    va_end(args);
}