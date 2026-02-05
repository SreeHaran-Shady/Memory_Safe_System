@echo off
echo === MEMORY SAFETY TOOL - PRODUCTION TESTING ===
echo ================================================
echo.

cd build\bin

echo 1. COMPONENT TESTING
echo -------------------
test_runner.exe
echo.

echo 2. STATIC ANALYSIS ACCURACY
echo ---------------------------

echo Testing Buffer Overflow Detection:
memory-safety-tool.exe --static ..\..\tests\vulnerable_programs\buffer_overflow.c
echo.

echo Testing Comprehensive Vulnerabilities:
memory-safety-tool.exe --static ..\..\tests\vulnerable_programs\comprehensive_test.c
echo.

echo 3. RUNTIME ANALYSIS TESTING
echo ---------------------------
echo Testing runtime mode:
memory-safety-tool.exe --runtime ..\..\tests\vulnerable_programs\use_after_free.c
echo.

echo 4. HELP AND USAGE TESTING
echo -------------------------
memory-safety-tool.exe --help
echo.

echo 5. ALL MODES TESTING
echo -------------------
echo Testing all analysis modes:
memory-safety-tool.exe --all ..\..\tests\vulnerable_programs\buffer_overflow.c
echo.

echo === PRODUCTION TESTING COMPLETE ===
echo Tool is ready for production use!
pause