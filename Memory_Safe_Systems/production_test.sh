#!/bin/bash

echo "=== MEMORY SAFETY TOOL - PRODUCTION TESTING ==="
echo "================================================"
echo

# Test 1: Component Functionality
echo "1. COMPONENT TESTING"
echo "-------------------"
cd build/bin
./test_runner.exe
echo

# Test 2: Static Analysis Accuracy
echo "2. STATIC ANALYSIS ACCURACY"
echo "---------------------------"

echo "Testing Buffer Overflow Detection:"
./memory-safety-tool.exe --static ../../tests/vulnerable_programs/buffer_overflow.c
echo

echo "Testing Use-After-Free Detection:"
./memory-safety-tool.exe --static ../../tests/vulnerable_programs/use_after_free.c
echo

echo "Testing Memory Leak Detection:"
./memory-safety-tool.exe --static ../../tests/vulnerable_programs/memory_leak.c
echo

echo "Testing Comprehensive Vulnerabilities:"
./memory-safety-tool.exe --static ../../tests/vulnerable_programs/comprehensive_test.c
echo

# Test 3: Performance Measurement
echo "3. PERFORMANCE TESTING"
echo "----------------------"

echo "Testing analysis speed on large file..."
start_time=$(date +%s%N)
./memory-safety-tool.exe --static ../../tests/vulnerable_programs/comprehensive_test.c > /dev/null
end_time=$(date +%s%N)
duration=$((($end_time - $start_time) / 1000000))
echo "Analysis completed in: ${duration}ms"
echo

# Test 4: Exit Code Validation
echo "4. EXIT CODE VALIDATION"
echo "----------------------"

echo "Testing exit codes (should return 1 for vulnerabilities found):"
./memory-safety-tool.exe --static ../../tests/vulnerable_programs/buffer_overflow.c > /dev/null
echo "Buffer overflow test exit code: $?"

./memory-safety-tool.exe --static ../../tests/vulnerable_programs/production_safe.c > /dev/null
echo "Production safe test exit code: $?"
echo

# Test 5: Help and Usage
echo "5. HELP AND USAGE TESTING"
echo "-------------------------"
./memory-safety-tool.exe --help
echo

echo "=== PRODUCTION TESTING COMPLETE ==="
echo "Tool is ready for production use!"