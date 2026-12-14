*This project has been created as part of the 42 curriculum by akhwaira.*

# get_next_line

`get_next_line` is a C function that reads and returns a single line from a file descriptor, one call at a time, including the terminating newline character (`\n`) when present, or the remaining bytes up to End-Of-File (EOF) when no newline precedes EOF.

**The goals of this project:**

- Discover the use of **`static` variables** to keep state between calls to the same function
- Work with **constrained I/O**: `read()` may only be used in chunks of `BUFFER_SIZE` bytes
- Practice **rigorous memory management**: no leaks, no invalid reads, verified with Valgrind
- Reimplement the needed string helpers (the libft is **not** allowed)

## Description

`get_next_line(fd)` reads a text file (or any file descriptor) **line by line**.
Each call returns the next line including its terminating `\n`, when there is one
as a heap-allocated string that the caller must `free`. It returns `NULL` when there
is nothing left to read or when an error occurs.

### Overview

The implementation in `get_next_line.c` and `get_next_line_utils.c` consists of:
- `get_next_line(int fd)`: Validates arguments, coordinates reading and line extraction, updates the persistent buffer (`static char *str`), and returns the next line or `NULL` on EOF or error.
- `read_file(...)`: Loops `read()` calls into a temporary `BUFFER_SIZE + 1` buffer and joins chunks until a newline is found or EOF/error occurs.
- Helper functions (`ft_strchr`, `ft_strlen`, `ft_strjoin`, `ft_substr`): Handle string scanning, length calculation, concatenation, and substring extraction.

### Features

- Works on any file descriptor: regular files, stdin, pipes
- Works with any `BUFFER_SIZE` set at compile time (1, 42, 9999, …)
- Handles lines **longer than `BUFFER_SIZE`**, files **without a trailing newline**,
  and **empty files**
- Error-safe: a failed `read()` cleans up everything and returns `NULL`

### Files

| File | Contents |
|------|----------|
| `get_next_line.h` | Header: prototypes, includes, `t_tmp` struct |
| `get_next_line.c` | `get_next_line(int fd)`|
| `get_next_line_utils.c` | Reimplemented string helpers: `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`  and the `read_file()` helper |

## Instructions

### Compilation

```bash
git clone https://github.com/<your_login>/get_next_line.git
cd get_next_line
```
```bash
# compile the sources (BUFFER_SIZE must be defined at compile time)
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -c get_next_line.c get_next_line_utils.c
```
```bash
# link with a test main of your choice
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.o get_next_line_utils.o main.c -o gnl
```

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can test different buffer sizes (such as `1`, `42`, or `10000`) by changing `-D BUFFER_SIZE=<size>`.

### Execution

Run the compiled binary against a test file or standard input (`fd = 0`):

```bash
./gnl < test.txt
```

To check memory safety and leaks with Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl < test.txt
```

### Usage Example

`main.c` is a usage example only and is not part of the delivered files:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("example.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd)
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd)
	}
	close(fd);
	return (0);
}
```
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

```bash
./gnl
```

Every returned line is `malloc`'d, so the caller must `free` it after use.

## Algorithm and Technical Choices

### Core idea

Keep the part of the stream that has been read but **not yet returned** in a
`static char *`. Each call:

1. **Fills** this buffer with `read()` until it contains a `\n` (or EOF is reached)
2. **Splits** it: everything up to and including the `\n` is the line to return;
   the rest stays in the static buffer for the next call

```text
static buffer : "World\nrest of\nfile"
call returns  :  "World\n"
buffer after  :          "rest of\nfile"
```

### Accumulate-and-Slice Buffering with a Static Accumulator

This implementation uses a **chunk-accumulation and slice** strategy backed by a single `static char *str` accumulator:

1. **Chunk Accumulation (`read_file`)**: Each iteration allocates `BUFFER_SIZE + 1` bytes, calls `read(fd, tmp->rbuf, BUFFER_SIZE)`, null-terminates the chunk, and appends it to `*str` via `ft_strjoin` until `'\n'` appears in `*str` or `read()` returns `0` (EOF) or `< 0` (error).
2. **Line Slicing (`get_next_line`)**:
   - When `'\n'` is found at index `i`, `ft_substr(str, 0, i + 1)` extracts the line including `'\n'`, and `ft_substr(str, i + 1, ft_strlen(str) - i - 1)` preserves the unread remainder as the new `str`.
   - When no `'\n'` is found before EOF (`rread == 0`), any non-empty remainder in `str` is returned as the final line and `str` is freed and reset to `NULL`; if `str` is empty or `NULL`, `str` is freed/reset and `NULL` is returned.

### Justification

- **Handles arbitrary `BUFFER_SIZE`**: Decoupling `read()` chunk size from line length allows `BUFFER_SIZE = 1` (many small reads), lines longer than `BUFFER_SIZE` (multiple concatenated chunks), and multi-line reads in a single chunk (sliced into sequential calls).
- **Preserves unread tail across calls**: Storing leftover bytes after `'\n'` in `static char *str` ensures characters already read past a newline are not lost before the next `get_next_line(fd)` call.
- **Trade-offs**: Joining chunks with `ft_strjoin` copies the accumulated prefix on each new `BUFFER_SIZE` chunk, which is simple and self-contained for typical file sizes, though less optimal than a linked-list chunk buffer on very large lines with a tiny `BUFFER_SIZE`. Using a single `static char *` targets the mandatory single-`fd` behavior rather than concurrent multi-`fd` state.

## Resources



### Documentation and references

- **Peer to Peer Learning**
- 42 subject: *get_next_line.pdf* (intranet)
- [`read(2)`](https://man7.org/linux/man-pages/man2/read.2.html) and
  [`open(2)`](https://man7.org/linux/man-pages/man2/open.2.html): system calls and
  their return values
- [`malloc(3)`](https://man7.org/linux/man-pages/man3/malloc.3.html): dynamic allocation
- [Valgrind manual](https://valgrind.org/docs/manual/manual.html): used to verify
  "no leaks" and "no invalid read/write"
- [GNU C Library manual](https://www.gnu.org/software/libc/manual/): I/O on file
  descriptors


### Use of AI

AI was used as a documentation assistant on this project:
- **Documentation**: Assisted in drafting and structuring this `README.md` from the codebase and debugging notes.

## Bonus part

same as mandotory in general but handle read multi files in same `program`