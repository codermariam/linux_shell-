# Simple C++ Linux Shell

A professional-grade, custom command-line interpreter (shell) written in C++ for Linux systems. This project demonstrates core operating system concepts, particularly process creation, command execution, and synchronization using POSIX APIs.

## Features

- **REPL Interface:** Implements a robust Read-Eval-Print Loop.
- **Built-in Commands:**
  - `cd <directory>`: Changes the current working directory natively.
  - `help`: Displays information about the shell and available built-ins.
  - `exit`: Safely terminates the shell.
- **External Commands:** Supports executing external system binaries (e.g., `ls -l -a`, `pwd`, `echo Hello`) using environment path resolution, directly hooking into the underlying OS.

## Process Management Logic

The core shell execution loop heavily relies on three fundamental POSIX system calls: `fork()`, `execvp()`, and `waitpid()` (an advanced variation of `wait()`).

### 1. Process Creation: `fork()`
When a non-builtin command is entered, the shell uses `fork()` to create a new process:
```cpp
pid_t pid = fork();
```
`fork()` duplicates the current process. The original process (the parent shell) receives the child's new Process ID (`PID`), while the new process (the child) receives a return value of `0`.

### 2. Command Execution: `execvp()`
Inside the newly branched child process (`pid == 0`), the shell calls `execvp()`:
```cpp
execvp(c_args[0], c_args.data());
```
The `execvp` function replaces the child process's executing memory footprint with a brand new program specified by `c_args[0]`. It searches the `PATH` environment variable to locate standard executables (so you can type `ls` instead of `/bin/ls`). If `execvp()` is successful, it never returns. If it fails (e.g., command not found), we catch the error, alert the user, and exit the child process so it doesn't leak into another shell instance.

### 3. Synchronization: `waitpid()`
Meanwhile, the parent process (the shell) must wait for the child command to finish before printing the next `> ` prompt. It uses `waitpid()` to pause its own execution until the child's state changes:
```cpp
waitpid(pid, &status, WUNTRACED);
```
Using `waitpid` ensures our shell waits explicitly for the exact foreground command we just ran, keeping the interface perfectly in sync with the executed logic.

## Building the Project

This project uses CMake. To compile on a Linux system or WSL (Windows Subsystem for Linux):

```sh
mkdir build
cd build
cmake ..
make
```

## Running the Shell

After compiling, start the shell:

```sh
./linux_shell
```
