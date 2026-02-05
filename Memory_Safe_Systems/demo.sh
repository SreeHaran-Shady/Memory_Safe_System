#!/bin/bash
echo "=== Memory Safety Tool Demo ==="
echo

echo "1. Testing static analysis on buffer overflow:"
./memory-safety-tool --static ../../tests/vulnerable_programs/buffer_overflow.c
echo

echo "2. Testing static analysis on use-after-free:"
./memory-safety-tool --static ../../tests/vulnerable_programs/use_after_free.c
echo

echo "3. Testing static analysis on valid program:"
./memory-safety-tool --static ../../tests/vulnerable_programs/valid_program.c
echo

echo "Demo complete!"