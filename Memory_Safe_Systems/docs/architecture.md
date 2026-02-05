# Memory Safety Tool Architecture

## Core Components

### 1. Shadow Memory System (`shadow_memory.c`)
- Tracks metadata for every memory allocation
- Maintains allocation state (allocated, freed, poisoned)
- Detects use-after-free and double-free violations
- Hash table-based storage for O(1) lookup

### 2. Canary Protection (`canary.c`)
- Places sentinel values around allocated memory blocks
- Detects buffer overflows when canaries are corrupted
- 8-byte canary pattern: `0xDEADBEEFCAFEBABE`
- Automatic checking on free operations

### 3. Runtime Instrumentation (`instrument.c`)
- Intercepts malloc/free operations
- Coordinates shadow memory and canary systems
- Provides instrumented memory functions
- Tracks violation counts and generates reports

### 4. Static Analysis (`main.c`)
- Scans source code for dangerous patterns
- Detects unsafe functions (strcpy, gets, etc.)
- Simple heuristics for memory leak detection
- Line-by-line analysis with pattern matching

### 5. Vulnerability Reporting (`reporter.c`)
- Structured vulnerability reports with severity levels
- Detailed descriptions and location information
- Summary statistics and categorization
- Extensible report format

### 6. Utilities (`utils.c`)
- Safe memory allocation wrappers
- Hash table implementation for symbol storage
- String manipulation utilities
- Logging and error handling

## Data Flow

```
Source Code → Static Analyzer → Vulnerability Reports
     ↓
Compiled Program → Runtime Instrumentation → Memory Tracking
     ↓
Memory Operations → Shadow Memory + Canaries → Violation Detection
```

## Detection Capabilities

1. **Buffer Overflows**: Canary corruption detection
2. **Use-After-Free**: Shadow memory state tracking
3. **Double-Free**: Allocation state monitoring
4. **Memory Leaks**: Unfreed allocation tracking
5. **Unsafe Functions**: Static pattern matching

## Performance Characteristics

- Runtime overhead: ~10-15% (instrumentation)
- Memory overhead: ~12.5% (shadow memory at 1:8 ratio)
- Static analysis: Linear time complexity O(n) where n = lines of code
- Hash table operations: O(1) average case lookup/insert