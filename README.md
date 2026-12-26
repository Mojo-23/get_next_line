*This project has been created as part of the 42 curriculum by malquran.*

# get_next_line

## Description

`get_next_line` is a function that returns one line from a file descriptor each
time it is called:

```c
char	*get_next_line(int fd);
```

The first call returns the first line, the second call the second line, and so
on. The returned line includes its terminating `\n`, except for the last line of
a file that does not end with one. When there is nothing left to read, or when
an error occurs, the function returns `NULL`.

The goal of the project is to learn how **static variables** keep state between
function calls, how `read()` and file descriptors work, and how to manage heap
memory without leaks. Only `read`, `malloc` and `free` are used. `libft`,
`lseek` and global variables are not used.

This repository contains the mandatory part only.

| File | Content |
|---|---|
| `get_next_line.h` | prototypes, default `BUFFER_SIZE` |
| `get_next_line.c` | `get_next_line` and its three static helpers |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr` |

## Instructions

Compile the two source files together with your own program. `BUFFER_SIZE` sets
how many bytes are requested from `read()` at a time; it defaults to 42. With a
`BUFFER_SIZE` of 0 or less, the function always returns `NULL`.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c    # default size
```

Example of a `main.c`:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

The caller owns every returned line and must `free` it. To read standard input,
call `get_next_line(0)`.

### Quick test

Copy and paste this whole block in the root of the repository. It creates a
`main.c` and a `test.txt`, compiles everything and prints each line:

```sh
cat > main.c << 'EOF'
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	int		i;
	char	*line;

	fd = 0;
	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	i = 1;
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("[%d] %s", i, line);
		free(line);
		line = get_next_line(fd);
		i++;
	}
	printf("\n[end] NULL\n");
	if (fd > 0)
		close(fd);
	return (0);
}
EOF
printf 'Hello World\n42 Amman\n\nlast line without newline' > test.txt
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl test.txt
```

Expected output:

```
[1] Hello World
[2] 42 Amman
[3] 
[4] last line without newline
[end] NULL
```

Check for leaks, try the standard input, then clean up:

```sh
valgrind --leak-check=full ./gnl test.txt
printf 'from\nstdin\n' | ./gnl
rm -f gnl main.c test.txt
```

## Algorithm

`read()` returns fixed-size chunks, not lines, so two problems must be solved:
a line can be longer than one chunk, and a chunk can contain more than one line.

A static pointer called `stash` keeps the bytes that were read but not returned
yet. Each call does three things:

1. **Fill** (`read_to_stash`): read `BUFFER_SIZE` bytes at a time and append them
   to the stash, until the stash contains a `\n` or `read()` returns 0. The stash
   is checked before every read, so the function never reads more than needed to
   complete one line.
2. **Cut** (`extract_line`): copy everything up to and including the first `\n`
   (or the whole stash at end of file) into a new string for the caller.
3. **Keep** (`update_stash`): copy what follows the `\n` into a new stash and free
   the old one. If nothing follows, the stash becomes `NULL`.

Why this design:

- The read buffer is allocated on the heap, so very large values of
  `BUFFER_SIZE` (for example 10000000) do not overflow the stack.
- The stash is rebuilt with `ft_strjoin`, which frees the previous stash, so
  exactly one stash block is alive at any time.
- Every function that receives the stash either returns it, returns its
  replacement, or frees it. All error paths (invalid fd, `read` error, `malloc`
  failure) free the stash and return `NULL`.
- A negative file descriptor is rejected before anything is allocated. Any other
  invalid descriptor is detected when `read()` returns -1.

Known limits: only one file descriptor can be read at a time (one stash), which
is the scope of the mandatory part. Appending with `ft_strjoin` copies the stash
on every read, so very long lines with `BUFFER_SIZE=1` are slow (quadratic).
In the same way, `update_stash` copies the rest of the stash after every line, so
a big file made of many short lines is slow with a very large `BUFFER_SIZE`.

## Resources

- `man 2 read`, `man 3 malloc`, `man 2 open`
- Static variables in C: <https://en.cppreference.com/w/c/language/storage_duration>
- File descriptors: <https://en.wikipedia.org/wiki/File_descriptor>
- Valgrind quick start: <https://valgrind.org/docs/manual/quick-start.html>
- The 42 Norm

### How AI was used

I wrote the entire implementation of this project myself.

AI was used as a learning and debugging assistant to help me understand
memory management, pointer arithmetic, static variables, and edge cases.
It was also used to review my code, identify potential memory leaks,
generate test cases, and suggest improvements to the documentation.

All implementation decisions and source code were written by me.