# Memory Safety Tool - Presentation Guide

## 1. Preparation
Before your presentation, ensure the tool is built and ready.

1.  Open your terminal (PowerShell or Command Prompt).
2.  Navigate to the project folder.
3.  Run the build script:
    ```cmd
    build.bat
    ```
    *(This compiles the tool and test programs into the `build\bin` folder)*

---

## 2. The "How It Works" (Elevator Pitch)
**"This tool prevents memory corruption using two complementary approaches:"**

1.  **Static Analysis:** (Speed)
    *   Like a spell-checker for code.
    *   Scans source files *before* they run to find unsafe functions (like `strcpy`) and potential memory leaks.
    *   Uses pattern matching to flag dangerous coding practices immediately.

2.  **Runtime Instrumentation:** (Security)
    *   **Shadow Memory:** We maintain a parallel "shadow" map of every byte of memory. If the program tries to access memory it shouldn't (like after freeing it), we catch it instantly.
    *   **Canaries:** We place secret values (canaries) around valid memory buffers. If a buffer overflow occurs, the canary is killed (overwritten), triggering an alarm before the program crashes or gets hacked.

---

## 3. Live Demo Script

### Demo A: Catching Issues Before They Run (Static Analysis)
*Run this to show how the tool finds bugs in source code.*

**Command:**
```powershell
.\build\bin\memory-safety-tool.exe --static tests\vulnerable_programs\buffer_overflow.c
```

**What to point out:**
*   Show the report output.
*   Highlight that it identified `strcpy` as "High Severity".
*   Explain: "It caught the unsafe function usage without even running the program."

### Demo B: Catching Invisible Bugs (Runtime Analysis)
*Run this to show how the tool catches bugs that happen while the program runs.*

**Command:**
```powershell
.\build\bin\memory-safety-tool.exe --runtime tests\vulnerable_programs\use_after_free.c
```

**What to point out:**
*   The program prints "Value before free: 42".
*   Then it tries to print "Value after free".
*   **The Tool Intercepts It!**
*   Look for the `[CRITICAL] USE-AFTER-FREE DETECTED` message.
*   Explain: "The standard crash would be messy or silent. Our tool intercepted the invalid access and stopped it safely."

### Demo C: Full Security Scan
*Show the comprehensive mode.*

**Command:**
```powershell
.\build\bin\memory-safety-tool.exe --all tests\vulnerable_programs\comprehensive_test.c
```

---

## 4. Q&A Cheat Sheet

*   **Q: Does it slow down the program?**
    *   A: Slightly (~10-15%). This is the cost of managing the Shadow Memory, but it's much cheaper than a security breach.
*   **Q: Can it detect all bugs?**
    *   A: It detects the most common and dangerous ones: Buffer Overflows, Use-After-Free, Double-Frees, and Memory Leaks.
*   **Q: Is it portable?**
    *   A: Yes, it is written in standard C11 and runs on Windows and Linux.
