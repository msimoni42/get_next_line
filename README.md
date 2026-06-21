*This project has been created as part of the 42 curriculum by msimoni.*
# get_next_line

## Description

`get_next_line` is a 42 project whose goal is to implement a function that reads and returns one line at a time from a file descriptor.

The function prototype is:

```c
char	*get_next_line(int fd);
```

Each call to `get_next_line()` returns the next line read from the given file descriptor. Repeated calls allow a file or input stream to be read progressively, one line at a time.

The function returns:

* the next line read from the file descriptor;
* `NULL` if there is nothing left to read;
* `NULL` if an error occurs.

### Project Files

The mandatory part of the project contains:

| File                    | Purpose                                                         |
| ----------------------- | --------------------------------------------------------------- |
| `get_next_line.c`       | Contains the main `get_next_line()` logic                       |
| `get_next_line_utils.c` | Contains helper functions used by the main function             |
| `get_next_line.h`       | Contains the function prototype, includes, and macro protection |

## Instructions

### Compilation

The project can be compiled with the `BUFFER_SIZE` macro, which defines how many bytes are read at each call to `read()`.

Example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

The project must also compile without explicitly defining `BUFFER_SIZE`, a default value is provided in the header.

Example:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

### Example usage 

The following example reads from the file get_next_line.c

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("get_next_line.c", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Run the program and type input manually:

```bash
./a.out
```

`get_next_line()` can also read from standard input using file descriptor `0`. To end standard input, press:

```text
CTRL + D
```

You can also redirect a file into standard input:

```bash
./a.out < test.txt
```
### Bonus

The bonus files contain similar functions, but can manage multiple file descriptors at the same time.

## Algorithm

The function reads from a file descriptor using a temporary buffer of size `BUFFER_SIZE`.

The main algorithm is:

1. Keep a static string that stores leftover characters between function calls.
2. Read from the file descriptor into a temporary buffer.
3. Append the buffer content to the static storage.
4. Stop reading as soon as a newline character is found or the end of the file is reached.
5. Extract the next complete line from the static storage.
6. Update the static storage by keeping only the characters after the extracted line.
7. Return the extracted line.

## Resources

The following resources were used to understand the concepts required for this project:

* 42 Get Next Line subject, used as the main reference for project requirements.
* Linux manual page for `read()`.
* Linux manual page for `open()`.
* Linux manual page for file descriptors.
* C documentation about static variables.
* AI tools for clarifying concepts from above documentation and for reviewing README structure, markdown formatting and syntax.
All code was written, tested and debugged manually.

