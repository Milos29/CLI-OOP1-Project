# CLI - OOP1 Project

## Overview
A command-line interpreter developed as part of the Object-Oriented Programming 1 (OOP1) course.

The interpreter supports interactive command execution, batch script execution, piping, and input/output stream redirection.

## Build & Run
Requires a C++14 compiler and CMake 3.16+.

```bash
cmake -S "CLI - OOP1 Project" -B build
cmake --build build
```

Run the interactive CLI:
```bash
./build/cli
```

Run the test suite:
```bash
./build/cli --test
```

## Supported Commands

### 1. `echo`
```text
echo [argument]
```
Passes text from the input stream (file, quoted string, pipe, or console) to the output stream.

### 2. `prompt`
```text
prompt "argument"
```
Changes the command prompt to the specified quoted string.

### 3. `time`
```text
time
```
Prints the current system time (`HH:MM:SS`).

### 4. `date`
```text
date
```
Prints the current system date (`DD.MM.YYYY.`).

### 5. `touch`
```text
touch filename
```
Creates an empty file in the current directory. Reports an error if the file already exists.

### 6. `truncate`
```text
truncate filename
```
Clears the contents of an existing file without deleting it.

### 7. `rm`
```text
rm filename
```
Deletes the specified file from the file system.

### 8. `wc`
```text
wc -opt [argument]
```
Counts words or characters in the input text.
- `-w` : Count whitespace-separated words
- `-c` : Count all characters

### 9. `tr`
```text
tr [argument] "what" ["with"]
```
Replaces all occurrences of `what` with `with` in the input text. If `with` is omitted, occurrences of `what` are removed. `what` cannot be empty.

### 10. `head`
```text
head -ncount [argument]
```
Outputs the first `count` lines from the input text (`count` is a non-negative integer up to 4 digits).

### 11. `batch`
```text
batch [argument]
```
Executes commands line by line from the input stream. Errors are reported without stopping execution of remaining commands.

### 12. `cls`
```text
cls
```
Clears the console screen.

### 13. `exit`
```text
exit
```
Exits the CLI.

## Piping and Redirection
- **Piping (`|`)**: Chains commands, passing the output of one command as the input to the next.
- **Input redirection (`<`)**: Reads input from a file.
- **Output redirection (`>`)**: Writes output to a file (creates or overwrites).
- **Append redirection (`>>`)**: Appends output to an existing file.
- **Console input**: When no input argument or pipe is given to input commands (`echo`, `wc`, `head`, `tr`, `batch`), press `Ctrl+Z` (Windows) or `Ctrl+D` (Unix) on an empty line / EOF to finish input.

## Example Usage
```text
echo "Hello, World!" | tr "World" "CLI"
time > current_time.txt
head -n5 < sample.txt | wc -w
batch commands.txt > errors.txt
```
