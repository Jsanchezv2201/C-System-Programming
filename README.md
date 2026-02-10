# C System Programming

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Standard: C11](https://img.shields.io/badge/Standard-C11-brightgreen.svg)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![URJC](https://img.shields.io/badge/University-URJC-red.svg)](https://www.urjc.es/)

A collection of system programming exercises and utilities written in C, demonstrating core operating system concepts, process management, file I/O, and text processing.

## 📁 Project Structure

```
C-System-Programming/
├── file-processing/        # File manipulation and analysis utilities
│   └── maxtab.c           # Find line with most leading tabs
├── process-management/     # Process creation and IPC
│   ├── pspid.c            # Check if PID exists using pipes
│   └── searchstr.c        # Concurrent grep execution
└── text-utilities/         # Text processing tools
    ├── necho.c            # Print last N words truncated to L chars
    └── pathmlen.c         # Find longest/shortest PATH entry
```

## 🚀 Programs Overview

### File Processing

#### maxtab
Find the line with the most leading tab characters in a file.

```bash
make maxtab
./maxtab file.txt
# Output: 5:		indented line
```

**Concepts**: File I/O, string processing, line parsing

### Process Management

#### pspid
Check if a process ID exists by executing `ps aux` and parsing output using pipes and child processes.

```bash
make pspid
./pspid 1234
echo $?  # 0 if exists, 1 if not
```

**Concepts**: `fork()`, `pipe()`, `dup2()`, process communication

#### searchstr
Execute grep concurrently on multiple file/pattern pairs.

```bash
make searchstr
./searchstr file1.txt pattern1 file2.txt pattern2
```

**Concepts**: Concurrent process execution, `fork()`, `exec()`

### Text Utilities

#### necho
Print the last N words from arguments, each truncated to maximum L characters.

```bash
make necho
./necho 3 5 one two three four five
# Output:
# three
# four
# five
```

**Concepts**: Argument parsing, string manipulation, validation

#### pathmlen
Find the longest or shortest entry in the PATH environment variable.

```bash
make pathmlen
./pathmlen      # Longest path
./pathmlen -s   # Shortest path
```

**Concepts**: Environment variables, string tokenization, `strtok_r()`

## 🔧 Building

### Build All Programs

```bash
make all
```

### Build Individual Programs

```bash
make maxtab
make pspid
make necho
make pathmlen
make searchstr
```

### Clean Build Artifacts

```bash
make clean
```

## 💡 Usage Examples

### File Processing

```bash
# Create test file with tabs
printf "\tline1\n\t\tline2\n\t\t\tline3\n" > test.txt

# Find line with most tabs
./maxtab test.txt
# Output: 3:			line3
```

### Process Management

```bash
# Check if init process (PID 1) exists
./pspid 1
echo $?  # Should output 0 (exists)

# Check non-existent process
./pspid 999999
echo $?  # Should output 1 (doesn't exist)

# Search for patterns in multiple files
echo "hello world" > file1.txt
echo "goodbye world" > file2.txt
./searchstr file1.txt hello file2.txt goodbye
```

### Text Utilities

```bash
# Print last 3 words, max 10 chars each
./necho 3 10 this is a very long test message
# Output:
# long
# test
# message

# Find longest PATH entry
./pathmlen

# Find shortest PATH entry
./pathmlen -s
```

## 📚 Educational Context

These programs were developed as part of the **Operating Systems** course at Universidad Rey Juan Carlos (URJC), demonstrating:

### Core Concepts

- **Process Management**: `fork()`, `exec()`, `wait()`
- **Inter-Process Communication**: pipes, file descriptors
- **File I/O**: `fopen()`, `fgets()`, `fread()`, `fwrite()`
- **String Processing**: tokenization, parsing, validation
- **Memory Management**: dynamic allocation, proper cleanup
- **Error Handling**: robust validation and error reporting
- **System Calls**: Working with process IDs, environment variables

### Programming Skills

- POSIX API usage
- Resource management (files, memory, processes)
- Concurrent programming fundamentals
- Input validation and sanitization
- Clean code practices

## 🛠️ Development

### Compilation

All programs are compiled with strict flags:

```bash
gcc -Wall -Wextra -Werror -std=c11 -pedantic -O2
```

### Code Quality

- K&R style formatting
- Comprehensive error checking
- No memory leaks
- Proper resource cleanup
- POSIX compliant

## 📖 Learning Resources

Each program demonstrates specific concepts:

| Program | Primary Concepts |
|---------|-----------------|
| maxtab | File I/O, string processing |
| pspid | Pipes, fork, dup2, IPC |
| searchstr | Concurrent execution, fork/exec |
| necho | Argument validation, string manipulation |
| pathmlen | Environment variables, tokenization |

## 🧪 Testing

### Manual Testing

```bash
# Test maxtab
echo -e "\tone\n\t\ttwo\n\t\t\tthree" | ./maxtab -
./maxtab /etc/fstab

# Test pspid
./pspid $$  # Current shell PID (should exist)
./pspid 1   # Init process (should exist)

# Test necho with various inputs
./necho 2 5 hello world
./necho 5 3 a b c d e f g h

# Test pathmlen
./pathmlen
./pathmlen -s
```

## ⚠️ Limitations

- **maxtab**: File must fit in 8KB buffer per line
- **pspid**: Depends on `/bin/ps` output format
- **searchstr**: Expects even number of arguments (pairs)
- **necho**: Maximum integer limits for N and L
- **pathmlen**: Requires PATH to be set

## 🤝 Contributing

Improvements welcome! Areas to enhance:

- [ ] Add comprehensive test suites
- [ ] Add man pages for each utility
- [ ] Improve error messages
- [ ] Add more utility programs
- [ ] Performance optimizations

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👨‍💻 Author

**Juan Sánchez**
- GitHub: [@Jsanchezv2201](https://github.com/Jsanchezv2201)
- University: Universidad Rey Juan Carlos (URJC)

## 🔗 Related Projects

- [mysplit](https://github.com/Jsanchezv2201/mysplit) - File splitting utility
- [killprocs](https://github.com/Jsanchezv2201/killprocs) - Concurrent process terminator
- [Shell-Scripts-Collection](https://github.com/Jsanchezv2201/Shell-Scripts-Collection) - POSIX shell scripts
- [Concurrent-TCP-GroupChat](https://github.com/Jsanchezv2201/Concurrent-TCP-GroupChat) - TCP chat server

## ⭐ Acknowledgments

- Operating Systems course at URJC
- Unix/Linux system programming community

---

*Built with ❤️ for learning system programming in C*
