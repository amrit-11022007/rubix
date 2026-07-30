# Rubix

Rubix is a simple Unix shell written in C++. It provides a minimal command-line interface capable of executing system commands by creating child processes with `fork()` and replacing them using `execvp()`.

This project is intended as a learning exercise to understand how Unix shells work internally, including process creation, command parsing, and execution.

---

## Features

- Interactive shell prompt
- Execute Linux commands
- Command parsing using a simple lexer
- Process creation using `fork()`
- Command execution using `execvp()`
- Parent process waits for child completion
- Built-in `exit` command
- Basic `cd` command support

---

## Technologies Used

- C++17
- POSIX System Calls
  - `fork()`
  - `execvp()`
  - `waitpid()`
  - `chdir()`

---

## Project Structure

```
.
├── main.cpp
└── README.md
```

---

## Building

Compile using g++:

```bash
g++ -std=c++17 main.cpp -o rubix
```

---

## Running

```bash
./rubix
```

Example:

```text
rubix >> pwd
/home/user

rubix >> ls
Documents Downloads Music

rubix >> echo Hello, World!
Hello, World!

rubix >> exit
```

---

## How It Works

1. Displays the shell prompt.
2. Reads user input.
3. Splits the input into command-line arguments.
4. Creates a child process using `fork()`.
5. The child executes the command using `execvp()`.
6. The parent waits for the child process to finish before accepting the next command.

---

## Current Limitations

This is an educational shell and currently does **not** support:

- Pipes (`|`)
- Input/output redirection (`>`, `<`, `>>`)
- Background processes (`&`)
- Command history
- Tab completion
- Environment variable expansion
- Quoted strings
- Multiple commands on one line

> **Note:** The current implementation of `cd` runs in the child process. Since directory changes do not affect the parent shell, `cd` does not persist after the command finishes. This can be fixed by handling `cd` in the parent process before calling `fork()`.

---

## Future Improvements

- Proper built-in command handling
- Pipe support
- File redirection
- Background jobs
- Signal handling (`Ctrl+C`)
- Command history
- Tab completion
- Environment variables
- Better lexer/parser

---

## Learning Goals

This project explores fundamental Unix operating system concepts:

- Process management
- System calls
- Parent-child processes
- Command parsing
- Shell architecture

---

## License

This project is open source and available under the MIT License.
