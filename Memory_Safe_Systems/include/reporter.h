#ifndef REPORTER_H
#define REPORTER_H

#include <stdio.h>

typedef enum {
    SEVERITY_CRITICAL,
    SEVERITY_HIGH,
    SEVERITY_MEDIUM,
    SEVERITY_LOW
} severity_t;

typedef struct {
    severity_t severity;
    char *type;
    char *description;
    int line_number;
    char *file_name;
} vulnerability_report_t;

// Create and manage reports
vulnerability_report_t* reporter_create_report(
    severity_t severity, const char *type, const char *desc,
    int line, const char *file
);

// Output reports
void reporter_print_summary(void);
int reporter_get_count_by_severity(severity_t severity);

#endif // REPORTER_H