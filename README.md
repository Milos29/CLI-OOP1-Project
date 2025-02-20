# CLI - OOP1 project

## Overview
This CLI utility provides various commands that can be executed interactively or via batch processing. It supports piping and stream redirection, allowing flexible command execution.

## Supported Commands
### 1. `echo`
**Format:**
```
echo [argument]
```
**Description:**
Passes characters from the input stream to the output stream without modification.

### 2. `prompt`
**Format:**
```
prompt argument
```
**Description:**
Changes the command prompt to the specified argument enclosed in quotes.

### 3. `time`
**Format:**
```
time
```
**Description:**
Prints the current system time.

### 4. `date`
**Format:**
```
date
```
**Description:**
Prints the current system date.

### 5. `touch`
**Format:**
```
touch filename
```
**Description:**
Creates an empty file with the given filename in the current directory. If the file already exists, an error message is displayed.

### 6. `truncate`
**Format:**
```
truncate filename
```
**Description:**
Clears the content of the specified file without deleting it.

### 7. `rm`
**Format:**
```
rm filename
```
**Description:**
Removes the specified file from the file system.

### 8. `wc`
**Format:**
```
wc -opt [argument]
```
**Description:**
Counts words or characters in the input text.

**Options:**
- `-w` : Count words (sequences of characters separated by spaces)
- `-c` : Count all characters

### 9. `tr`
**Format:**
```
tr [argument] what [with]
```
**Description:**
Replaces occurrences of `what` with `with` in the input text. If `with` is not provided, occurrences of `what` are removed.

### 10. `head`
**Format:**
```
head -ncount [argument]
```
**Description:**
Outputs the first `count` lines from the input text.

**Options:**
- `-ncount` : Specifies the number of lines to display (up to 5 digits)

### 11. `batch`
**Format:**
```
batch [argument]
```
**Description:**
Executes a batch of commands read from the input stream, processing each command sequentially. Errors are displayed, but execution continues.

### 12. `cls`
**Format:**
```
cls
```
**Description:**
Clears the console screen.

## Piping and Redirection
This CLI supports:
- **Piping (`|`)**: Allows chaining commands, passing output of one as input to another.
- **Redirection (`>`, `<`)**: Supports input and output redirection to/from files.

## Example Usage
```
echo "Hello, World!" | tr "World" "CLI"
time > current_time.txt
head -n5 < sample.txt | wc -w
```

