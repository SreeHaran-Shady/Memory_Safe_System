@echo off
if not exist build\obj mkdir build\obj
if not exist build\bin mkdir build\bin

echo Compiling Source...
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/canary.c -o build/obj/canary.o
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/instrument.c -o build/obj/instrument.o
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/reporter.c -o build/obj/reporter.o
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/shadow_memory.c -o build/obj/shadow_memory.o
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/utils.c -o build/obj/utils.o
gcc -Wall -Wextra -std=c11 -g -O2 -Iinclude -c src/main.c -o build/obj/main.o

echo Linking...
gcc build/obj/canary.o build/obj/instrument.o build/obj/reporter.o build/obj/shadow_memory.o build/obj/utils.o build/obj/main.o -o build/bin/memory-safety-tool.exe

echo Compiling Tests...
for %%f in (tests\vulnerable_programs\*.c) do (
    echo Compiling %%~nf...
    gcc -Wall -Wextra -std=c11 -g -O2 "%%f" -o "build/bin/%%~nf.exe"
)

echo Build Complete.
