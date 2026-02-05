#include "reporter.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

static vulnerability_report_t **reports = NULL;
static int report_count = 0;
static int report_capacity = 0;

vulnerability_report_t* reporter_create_report(
    severity_t severity, const char *type, const char *desc,
    int line, const char *file) {
    
    if (report_count >= report_capacity) {
        report_capacity = report_capacity ? report_capacity * 2 : 10;
        reports = realloc(reports, report_capacity * sizeof(vulnerability_report_t*));
    }
    
    vulnerability_report_t *report = safe_malloc(sizeof(vulnerability_report_t));
    report->severity = severity;
    report->type = string_duplicate(type);
    report->description = string_duplicate(desc);
    report->line_number = line;
    report->file_name = file ? string_duplicate(file) : NULL;
    
    reports[report_count++] = report;
    return report;
}

static const char* severity_to_string(severity_t severity) {
    switch (severity) {
        case SEVERITY_CRITICAL: return "CRITICAL";
        case SEVERITY_HIGH: return "HIGH";
        case SEVERITY_MEDIUM: return "MEDIUM";
        case SEVERITY_LOW: return "LOW";
        default: return "UNKNOWN";
    }
}

void reporter_print_summary(void) {
    printf("\n=== VULNERABILITY REPORT ===\n");
    printf("Total issues found: %d\n\n", report_count);
    
    for (int i = 0; i < report_count; i++) {
        vulnerability_report_t *report = reports[i];
        printf("[%s] %s\n", severity_to_string(report->severity), report->type);
        printf("Description: %s\n", report->description);
        if (report->file_name) {
            printf("Location: %s:%d\n", report->file_name, report->line_number);
        }
        printf("\n");
    }
}

int reporter_get_count_by_severity(severity_t severity) {
    int count = 0;
    for (int i = 0; i < report_count; i++) {
        if (reports[i]->severity == severity) {
            count++;
        }
    }
    return count;
}