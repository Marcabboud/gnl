#include "get_next_line.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int	main(void)
{
	char	*line;

	line = get_next_line(0);
	assert(line != NULL && strcmp(line, "Marc\n") == 0);
	free(line);
	line = get_next_line(0);
	assert(line != NULL && strcmp(line, "Hi") == 0);
	free(line);
	assert(get_next_line(0) == NULL);
	puts("PASS: both lines and end of file");
	return (0);
}
