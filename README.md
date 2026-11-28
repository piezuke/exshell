# exsh - not my Ex

> **🚧 Work in Progress:** `exsh` is currently under active construction. Core REPL loop, tokenization(a basic implementation), and basic built-ins are implemented for now.

A lightweight, modular POSIX-style command-line shell written from scratch in C.

---

## Features

- **Interactive REPL Loop:** Dynamic line reading with automatic buffer resizing (`getcmd`).
- **Linked-List Tokenizer:** Parses whitespace-delimited arguments cleanly with proper memory cleanup (`tokenise` / `freetokens`). => to be improved later for advanced functionalities
- **Built-in Commands:**
  - `echo [OPTION-1] [OPTION-2] ...` — Prints arguments separated by spaces.
  - `type [OPTION-1] [OPTION-2] ...` — Identifies whether a command is a shell built-in or not [to be improved later]
  - `exit [exitcode(0-255)]` — Validates exit status codes and terminates the shell cleanly without memory leaks.

---

## Project Structure

```text
exsh/
├── shell.h       # Shared structs, function prototypes, and extern globals
├── main.c        # Entry point, REPL loop, and command dispatcher
├── parser.c      # Input reading, tokenization, and memory cleanup
├── builtins.c    # Built-in command implementations and lookup table
├── helpers.c     # Utility functions (e.g., isbuiltin)
└── errors.c      # Custom error and usage formatting handlers
```

---

## 🛠️ Building & Running

### Prerequisites

- `gcc` (or any C99+ compatible compiler)

### Compile

```bash
gcc -Wall -Wextra main.c parser.c builtins.c errors.c helpers.c -o exsh
```

### Run

```bash
./exsh
```

### Example Usage

```text
>> echo hello world
hello world
>> type echo ls
echo is shell builtin
ls is not a shell builtin
>> exit 0
```

(ls hasnt been revolved with PATH 'yet')

---

## License

This project is licensed under the MIT License — see the [LICENSE](https://github.com/piezuke/exshell/blob/main/LICENSE) file for details.
