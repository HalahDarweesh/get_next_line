*This project has been created as part of the 42 curriculum by hadarwis.*

# Get Next Line

## Description

Get Next Line is a project from the 42 curriculum that focuses on file reading and memory management in C.

The goal is to write a function called `get_next_line()` that reads a file or standard input one line at a time, returning one line per function call.

The function must:
- Return a line ending with `\n` when a newline is encountered.
- Return the remaining characters if the end of the file is reached without a newline.
- Return `NULL` when there is nothing more to read or when an error occurs.
- Work with different buffer sizes.

The project introduces important concepts such as static variables, dynamic memory allocation, file descriptors, and the `read()` system call.

## Algorithm

### General Approach

The implementation uses a **static variable** to preserve unread data between function calls.

A static pointer named `saved` stores characters that have been read from the file but have not yet been returned to the user.

The algorithm works in the following steps:

1. **Initialize the saved data:**  
   On the first call, `saved` is initialized as an empty string.

2. **Read from the file:**  
   Allocate a temporary buffer of `BUFFER_SIZE + 1` bytes and use `read()` to read data from the given file descriptor.

3. **Accumulate data:**  
   Append the contents of the temporary buffer to `saved` using string concatenation.

4. **Check for a newline:**  
   Continue reading while no newline character is found in `saved` and the end of the file has not been reached.

5. **Extract the line:**  
   Once a newline is found, or EOF is reached, extract the first line from `saved`. The returned line includes the newline character if one exists.

6. **Preserve the remainder:**  
   Store the characters after the extracted line back in `saved`. They will be used in the next call.

7. **Handle errors and EOF:**  
   If a reading or memory allocation error occurs, clean up allocated memory and return `NULL`. If no data remains, return `NULL`.

### Why This Algorithm?

Reading one character at a time would cause many system calls and would be inefficient.

Instead, this implementation reads chunks of data using `BUFFER_SIZE`. The static variable allows the function to preserve extra characters read beyond the first newline, avoiding the need to discard or reread them.

This approach provides:
- Efficient chunk-based reading.
- Preservation of unread data between calls.
- Support for lines of different lengths.
- Proper handling of the final line without a newline.

## Instructions

### Compilation

Compile the mandatory files with your desired buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c
```

You can change `42` to another positive buffer size.

To compile with your own `main.c`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution

Run the executable:

```bash
./gnl
```

The program should open a file or read from standard input, depending on how `main.c` is implemented.

### Function Prototype

```c
char *get_next_line(int fd);
```

### Allowed External Functions

- `read()`
- `malloc()`
- `free()`

## Resources

### References

- [42 Get Next Line Subject](https://cdn.intra.42.fr/pdf/pdf/000/000/000/gnl.en.pdf) — Project requirements and specifications.
- [Linux read() documentation](https://man7.org/linux/man-pages/man2/read.2.html) — Understanding file reading.
- [Linux malloc() documentation](https://man7.org/linux/man-pages/man3/malloc.3.html) — Dynamic memory allocation.
- [Static variables in C](https://en.cppreference.com/w/c/language/static.html) — Understanding static storage duration.
- [C Programming Language - String Handling](https://en.cppreference.com/w/c/string/byte.html) — String operations and manipulation.

### AI Usage

AI tools, including ChatGPT, were used as learning and development assistance during this project.

They were used for:
- Understanding the requirements and the expected behavior of `get_next_line()`.
- Explaining concepts such as static variables, pointers, dynamic memory allocation, and file descriptors.
- Discussing the algorithm and breaking it down into smaller steps.
- Debugging errors and understanding AddressSanitizer output.
- Reviewing code structure and helping identify ways to comply with 42 Norminette rules.
- Preparing test cases and explaining unexpected results.

The implementation was written and tested by the student. AI assistance was used to support understanding and problem-solving rather than replace the learning process.

