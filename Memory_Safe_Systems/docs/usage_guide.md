# Memory Safety Tool Usage Guide

## Installation

### Building from Source
```bash
# Clone or download the project
cd Memory_Safe_Systems

# Compile using GCC
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/*.c
gcc *.o -o memory-safety-tool

# Or use the provided build commands
```

## Command Line Usage

### Basic Syntax
```bash
memory-safety-tool [options] <program.c>
```

### Options
- `--static`: Run static analysis only
- `--runtime`: Run runtime instrumentation only  
- `--all`: Run both static and runtime analysis
- `--help`: Display help message

### Examples

#### Static Analysis
```bash
# Analyze a single file for unsafe patterns
./memory-safety-tool --static vulnerable_program.c
```

#### Runtime Analysis
```bash
# Enable runtime memory tracking
./memory-safety-tool --runtime program.c
```

#### Complete Analysis
```bash
# Run both static and runtime analysis
./memory-safety-tool --all program.c
```

## Understanding Output

### Severity Levels
- **CRITICAL**: Extremely dangerous (e.g., gets() function)
- **HIGH**: High risk vulnerabilities (e.g., strcpy without bounds)
- **MEDIUM**: Moderate risk issues (e.g., potential memory leaks)
- **LOW**: Minor issues or warnings

### Sample Output
```
[INFO] Starting static analysis of: test.c
[HIGH] unsafe-function
Description: Use of unsafe strcpy function - consider strncpy
Location: test.c:15

=== VULNERABILITY REPORT ===
Total issues found: 1

[HIGH] unsafe-function
Description: Use of unsafe strcpy function - consider strncpy
Location: test.c:15

=== ANALYSIS COMPLETE ===
Total issues detected: 1
```

## Detected Vulnerability Types

### 1. Buffer Overflows
- **Detection**: Canary corruption, unsafe function usage
- **Example**: `strcpy()` without bounds checking
- **Recommendation**: Use `strncpy()` or `strlcpy()`

### 2. Use-After-Free
- **Detection**: Shadow memory state tracking
- **Example**: Accessing freed pointer
- **Recommendation**: Set pointers to NULL after free

### 3. Double-Free
- **Detection**: Allocation state monitoring
- **Example**: Calling `free()` twice on same pointer
- **Recommendation**: Check pointer validity before free

### 4. Memory Leaks
- **Detection**: Unfreed allocation tracking
- **Example**: `malloc()` without corresponding `free()`
- **Recommendation**: Ensure all allocations are freed

### 5. Unsafe Functions
- **Detection**: Static pattern matching
- **Examples**: `gets()`, `strcpy()`, `sprintf()`
- **Recommendation**: Use safer alternatives

## Integration with Development Workflow

### During Development
```bash
# Quick check during coding
./memory-safety-tool --static myfile.c
```

### Before Commit
```bash
# Comprehensive analysis
./memory-safety-tool --all *.c
```

### CI/CD Integration
```bash
# Return non-zero exit code if issues found
if ./memory-safety-tool --static src/*.c; then
    echo "No issues found"
else
    echo "Security issues detected - build failed"
    exit 1
fi
```

## Limitations

1. **Static Analysis**: May produce false positives
2. **Runtime Overhead**: 10-15% performance impact
3. **Memory Overhead**: Additional memory for tracking
4. **Coverage**: Limited to instrumented code paths

## Best Practices

1. Run static analysis early and often
2. Use runtime analysis for thorough testing
3. Address CRITICAL and HIGH severity issues first
4. Validate fixes with both analysis modes
5. Integrate into automated testing pipeline