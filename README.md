*This activity has been created as part of the 42 curriculum by maabboud.*

# Get Next Line

## Description

`char *get_next_line(int fd)` returns one line per call from an open file descriptor, including standard input. Each line includes its terminating newline when present. A final line without a newline is returned as read. The function returns `NULL` when no text remains or an error occurs. The caller must free each returned line.

## Instructions

Compile the two source files with the default buffer size of 42 bytes:

```sh
cc -Wall -Wextra -Werror -c get_next_line.c get_next_line_utils.c
```

To run the function, save this example as a local `main.c` beside the project files:

```c
#include "get_next_line.h"
#include <stdio.h>

int	main(void)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		fputs(line, stdout);
		free(line);
		line = get_next_line(0);
	}
	return (0);
}
```

Build with a custom buffer size and run with a pipe or an existing text file:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=7 main.c get_next_line.c get_next_line_utils.c -o gnl
printf 'Marc\nHi' | ./gnl
./gnl < example.txt
```

In the pipe example, successive calls return `"Marc\n"`, `"Hi"`, and then `NULL`. Recompile with a different value of `BUFFER_SIZE` to change the maximum number of bytes requested per read.

## Algorithm and design choices

A read can stop halfway through a line or include part of the next one. A local static pointer named `saved` keeps bytes that have already been read and still need to be returned.

1. **Check for a saved line.** If the saved text already contains a newline, the function can extract the line immediately. This avoids an unnecessary read, which could block on a pipe or terminal.
2. **Read and join chunks.** When more input is needed, `ft_read_until_newline` reads into a temporary buffer. It adds a string terminator after the actual number of bytes received, joins the chunk to the saved text, and frees the previous allocation. Reading stops at the first chunk containing a newline or when a read returns zero. Any remaining text at end of input forms the final line.
3. **Separate the line from the leftover text.** `ft_take_line` returns the original allocation. If characters follow the first newline, it copies those characters into a separate allocation before terminating the original string immediately after the newline. If no characters remain, it clears the static pointer.

For example, when the buffer holds `"Marc\nHi"`, the function copies `"Hi"` before shortening the original string to `"Marc\n"`. The caller can immediately free the returned line because the next call has its own copy of `"Hi"`.

This design reads forward using only `read`, `malloc`, and `free`, and tracks one input stream at a time. Joining chunks keeps ownership straightforward. The tradeoff is that a very long line read in small chunks requires repeated copying and can take quadratic time in the line length.

## Resources

- `man 2 read` covers byte counts, end of file, and read errors.
- `man 3 malloc` and `man 3 free` describe allocation and releasing memory.
- The 42 Get Next Line subject (version 1.3) defines the required behavior and project constraints.

### AI usage

I used AI to understand static variables and pointer ownership, review and revise helper functions, and debug how leftover text is preserved between calls. AI also helped design and run tests for different buffer sizes, line endings, and file descriptors, and helped write this README.
