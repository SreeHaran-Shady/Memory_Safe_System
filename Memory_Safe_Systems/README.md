# Memory-Safe Systems Programming Tool

A dual-approach memory safety tool that detects vulnerabilities through both static analysis and runtime instrumentation.

## Features

- **Runtime Instrumentation**: Shadow memory tracking, canary-based buffer overflow detection
- **Static Analysis**: Detection of unsafe functions and potential memory leaks
- **Comprehensive Reporting**: Detailed vulnerability reports with severity levels
- **Multiple Vulnerability Types**: Buffer overflows, use-after-free, double-free, memory leaks

## Building

### Using Make
```bash
make all
```

### Using CMake
```bash
mkdir build && cd build
cmake ..
make
```

## Usage

```bash
# Static analysis only
./build/bin/memory-safety-tool --static program.c

# Runtime analysis only  
./build/bin/memory-safety-tool --runtime program.c

# Both static and runtime analysis
./build/bin/memory-safety-tool --all program.c
```

## Testing

Run the test suite on vulnerable programs:
```bash
make test
```

## Example Output

```
[INFO] Starting static analysis of: tests/vulnerable_programs/buffer_overflow.c
[HIGH] unsafe-function
Description: Use of unsafe strcpy function - consider strncpy
Location: tests/vulnerable_programs/buffer_overflow.c:6

=== ANALYSIS COMPLETE ===
Total issues detected: 1
```

## Supported Vulnerability Types

1. **Buffer Overflows**: Detected via canary values and static analysis
2. **Use-After-Free**: Tracked through shadow memory system
3. **Double-Free**: Detected by monitoring allocation state
4. **Memory Leaks**: Identified through allocation tracking
5. **Unsafe Functions**: Static detection of dangerous C functions

## Architecture

- `shadow_memory.c`: Tracks memory allocation metadata
- `canary.c`: Buffer overflow detection using sentinel values
- `instrument.c`: Runtime memory operation interception
- `reporter.c`: Vulnerability reporting system
- `utils.c`: Common utilities and data structures

## License

MIT License - See LICENSE file for details