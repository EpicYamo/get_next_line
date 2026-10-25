# get_next_line

Read a file descriptor one line at a time, with any buffer size and no
assumptions about where the newline falls.

> Part of the **42 school curriculum**. Built by **Arda Aycan**.

## Contract

```c
char	*get_next_line(int fd);
```

- Returns the next line **including** the trailing `\n`.
- Returns the last line even if it has no `\n`.
- Returns `NULL` at end of file, on a read error, or for an invalid descriptor.
- Calling it repeatedly on the same descriptor continues where the previous
  call stopped.

The buffer size is a compile-time constant:

```bash
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

It defaults to 42 and works with any value of 1 or more.

## Bonus: several descriptors at once

`get_next_line_bonus.c` keeps one stash per descriptor:

```c
static char	*left_c[4096];
```

So two files (or a file and stdin) can be read alternately without their
remaining data getting mixed up.

## How it works

1. Read `BUFFER_SIZE` bytes and append them to the stash for this descriptor
   until the stash contains a `\n` or the read returns 0.
2. Cut the stash at the newline: the part up to and including it is the line to
   return.
3. Keep the rest as the new stash, so the next call starts after the newline.
4. If the read fails or returns 0 with an empty stash, free and return `NULL`.

The stash is a single `char *` per descriptor (an array of them in the bonus),
which keeps the code short and avoids a second structure to manage.

## Use it

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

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

## Files

| File | Contents |
| --- | --- |
| `get_next_line.c` | the reading loop and line splitting |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, join and stash helpers |
| `get_next_line.h` | the prototype and `BUFFER_SIZE` |
| `*_bonus.c` / `*_bonus.h` | the same, with one stash per descriptor |

## Notes

- The returned line is allocated: the caller owns it and must `free()` it.
- There is no `Makefile`: the subject expects the files to be compiled with the
  project that uses them, and this repository keeps that form.
- The bonus array covers descriptors 0–4095; anything above that is treated as
  invalid.

## Author

**Arda Aycan** ([@EpicYamo](https://github.com/EpicYamo)).
