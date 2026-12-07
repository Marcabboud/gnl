#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*chunk;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!ft_find_newline(saved))
	{
		chunk = malloc((size_t)BUFFER_SIZE + 1);
		if (!chunk)
		{
			free(saved);
			saved = NULL;
			return (NULL);
		}
		saved = ft_read_until_newline(fd, saved, chunk);
		free(chunk);
	}
	return (ft_take_line(&saved));
}
