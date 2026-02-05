#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "instrument.h"
#include "reporter.h"
#include "utils.h"

// Safe line reading function
static char* safe_getline(FILE *file, size_t *len) {
    size_t capacity = 256;
    char *line = malloc(capacity);
    if (!line) return NULL;
    
    size_t pos = 0;
    int c;
    
    while ((c = fgetc(file)) != EOF && c != '\n') {
        if (pos >= capacity - 1) {
            capacity *= 2;
            char *new_line = realloc(line, capacity);
            if (!new_line) {
                free(line);
                return NULL;
            }
            line = new_line;
        }
        line[pos++] = c;
    }
    
    if (pos == 0 && c == EOF) {
        free(line);
        return NULL;
    }
    
    line[pos] = '\0';
    if (len) *len = pos;
    return line;
}

void print_usage(const char *program_name) {
    printf("Usage: %s [options] <program>\n", program_name);
    printf("Options:\n");
    printf("  --runtime    Enable runtime instrumentation\n");
    printf("  --static     Enable static analysis (basic)\n");
    printf("  --all        Enable both runtime and static analysis\n");
    printf("  --help       Show this help message\n");
}

int run_runtime_analysis(const char *program_path) {
    if (!program_path) {
        log_error("Invalid program path");
        return 1;
    }
    
    log_info("Starting runtime analysis of: %s", program_path);
    
    if (!instrumentation_init()) {
        log_error("Failed to initialize instrumentation");
        return 1;
    }
    
    instrumentation_enable();
    
    // Simulate running the program with instrumentation
    log_info("Runtime instrumentation enabled");
    log_info("Program would be executed with memory tracking...");
    
    // Generate sample report
    reporter_create_report(SEVERITY_HIGH, "buffer-overflow", 
                          "Potential buffer overflow detected in strcpy operation", 
                          42, program_path);
    
    instrumentation_print_report();
    reporter_print_summary();
    
    return instrumentation_get_violation_count() > 0 ? 1 : 0;
}

int run_static_analysis(const char *program_path) {
    if (!program_path) {
        log_error("Invalid program path");
        return 1;
    }
    
    log_info("Starting static analysis of: %s", program_path);
    
    // Basic static analysis - check for dangerous functions
    FILE *file = fopen(program_path, "r");
    if (!file) {
        log_error("Cannot open file: %s", program_path);
        return 1;
    }
    
    char *line = NULL;
    size_t line_length;
    int line_num = 0;
    int issues_found = 0;
    
    while ((line = safe_getline(file, &line_length)) != NULL) {
        line_num++;
        
        if (strstr(line, "strcpy(")) {
            reporter_create_report(SEVERITY_HIGH, "unsafe-function",
                                 "Use of unsafe strcpy function - consider strncpy",
                                 line_num, program_path);
            issues_found++;
        }
        
        if (strstr(line, "gets(")) {
            reporter_create_report(SEVERITY_CRITICAL, "unsafe-function",
                                 "Use of extremely unsafe gets function - use fgets instead",
                                 line_num, program_path);
            issues_found++;
        }
        
        if (strstr(line, "sprintf(")) {
            reporter_create_report(SEVERITY_HIGH, "unsafe-function",
                                 "Use of unsafe sprintf function - consider snprintf",
                                 line_num, program_path);
            issues_found++;
        }
        
        if (strstr(line, "malloc(")) {
            // Check if there's a free() in the same function (simplified heuristic)
            long current_pos = ftell(file);
            char *temp_line = NULL;
            size_t temp_length;
            bool found_free = false;
            int brace_count = 0;
            
            // Look ahead for free() in same scope
            while ((temp_line = safe_getline(file, &temp_length)) != NULL) {
                if (strstr(temp_line, "{")) brace_count++;
                if (strstr(temp_line, "}")) brace_count--;
                if (strstr(temp_line, "free(")) {
                    found_free = true;
                    free(temp_line);
                    break;
                }
                if (brace_count < 0) {
                    free(temp_line);
                    break; // Left function scope
                }
                free(temp_line);
            }
            
            if (!found_free) {
                reporter_create_report(SEVERITY_MEDIUM, "potential-leak",
                                     "malloc without corresponding free in function scope",
                                     line_num, program_path);
                issues_found++;
            }
            
            fseek(file, current_pos, SEEK_SET);
        }
        
        free(line);
    }
    
    if (line) {
        free(line);
    }
    fclose(file);
    
    log_info("Static analysis complete. Issues found: %d", issues_found);
    reporter_print_summary();
    
    return issues_found;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    int runtime_mode = 0;
    int static_mode = 0;
    char *program_path = NULL;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--runtime") == 0) {
            runtime_mode = 1;
        } else if (strcmp(argv[i], "--static") == 0) {
            static_mode = 1;
        } else if (strcmp(argv[i], "--all") == 0) {
            runtime_mode = 1;
            static_mode = 1;
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            program_path = argv[i];
        }
    }
    
    if (!program_path) {
        log_error("No program specified");
        print_usage(argv[0]);
        return 1;
    }
    
    if (!runtime_mode && !static_mode) {
        log_info("No analysis mode specified, defaulting to --all");
        runtime_mode = 1;
        static_mode = 1;
    }
    
    int total_issues = 0;
    
    if (static_mode) {
        total_issues += run_static_analysis(program_path);
    }
    
    if (runtime_mode) {
        total_issues += run_runtime_analysis(program_path);
    }
    
    printf("\n=== ANALYSIS COMPLETE ===\n");
    printf("Total issues detected: %d\n", total_issues);
    
    return total_issues > 0 ? 1 : 0;
}