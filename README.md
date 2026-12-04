*This project has been created as part of the 42 curriculum by aaycan.*

# get_next_line

## Description

`get_next_line` is a function that returns one line at a time from a file
descriptor.

```c
char	*get_next_line(int fd);
```

- Repeated calls read the descriptor line by line, continuing where the previous
  call stopped.
- The returned line **includes** the terminating `\n`, except when the end of the
  file is reached and the file does not end with a `\n`.
- It returns `NULL` when there is nothing left to read or when an error occurs.
- It works both on regular files and on the standard input (fd `0`).

The main educational goal of the project is to discover **static variables**: the
stash that keeps the leftover bytes between two calls must survive each call.

The implementation uses only the external functions `read`, `malloc` and `free`.
`lseek()` is forbidden, `libft` is forbidden, and no global variable is used.

## Instructions

There is no `Makefile`: the subject asks for the sources to be compiled directly
with `cc`. The buffer size is given at compile time with `-D BUFFER_SIZE=n`.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c <your_main>.c
```

`BUFFER_SIZE` is optional: it defaults to 42 in `get_next_line.h`. The program must
work for any value (for example `1`, `9999`, `10000000`).

Minimal usage:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
	int		fd = open("file.txt", O_RDONLY);
	char	*line;

	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

The caller owns the returned line and must `free()` it.

Files (mandatory, all at the root of the repository):

| File | Contents |
| --- | --- |
| `get_next_line.c` | `get_next_line`, `read_to_buffer`, `append_buffer`, `split_stash` |
| `get_next_line_utils.c` | `ft_strjoin_free`, `ft_strlen`, `ft_strchr`, `ft_strdup_from` |
| `get_next_line.h` | the prototype and the `BUFFER_SIZE` default |

## Algorithm

The program keeps, in a single `static char *` (the *stash*), all the bytes that
have been read but not yet returned. Each call does three things:

1. **Fill** — `read_to_buffer` reads `BUFFER_SIZE` bytes into a temporary buffer
   and appends them to the stash (`append_buffer` + `ft_strjoin_free`) until the
   stash contains a `\n` or `read()` returns 0.
2. **Split** — `split_stash` locates the first `\n` (`ft_strchr`) and copies
   everything up to and including it into a freshly allocated line.
3. **Keep the rest** — the bytes after that `\n` are duplicated into a new stash
   (`ft_strdup_from`) and the old stash is freed, so the next call starts exactly
   after the returned line.

On a read error, or at end of file with an empty stash, the stash is freed and
`NULL` is returned.

**Why this design:**

- A single `static char *` is the only state needed, which satisfies the bonus
  constraint "using only one static variable" for free.
- The function reads *as little as possible*: it stops as soon as a newline has
  been read, and never loads the whole file before processing it.
- The work per call is proportional to the length of the returned line (plus the
  buffer), not to the size of the file.
- The stash carries the leftover bytes across calls, so no data is lost between
  two consecutive `get_next_line()` calls, whatever `BUFFER_SIZE` is.

## Bonus

The bonus manages several file descriptors at the same time without mixing up
their state. It stores one stash per descriptor:

```c
static char	*buffer[4096];
```

This lets the caller read from `fd 3`, then `fd 4`, then `fd 5`, then `fd 3`
again, and so on, keeping the reading state of each descriptor independent.

Bonus files (turned in in addition to the mandatory part):

- `get_next_line_bonus.c`
- `get_next_line_bonus.h`
- `get_next_line_utils_bonus.c`

The stash array is sized 4096 as a practical assumption: the Linux kernel's
default soft limit (`RLIMIT_NOFILE`, shown by `ulimit -n`) is 1024, but it can
be raised, so this is a chosen bound rather than a hard OS limit. Descriptors
above `4095` are treated as invalid.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [cppreference — storage duration](https://en.cppreference.com/w/c/language/storage_duration)
- [The GNU C Manual](https://www.gnu.org/software/c/manual/)
- [File descriptor — Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)

AI usage: AI was used during development to explain C concepts (static variables, pointer arithmetic, undefined behavior) and to suggest structural refactorings.
