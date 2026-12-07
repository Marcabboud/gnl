#include "get_next_line.h"

char	*ft_find_newline(char *str)
{
	if (!str)
		return (NULL);
	while (*str && *str != '\n')
		str++;
	if (*str == '\n')
		return (str);
	else
		return (NULL);
}

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_join(char *saved, char *chunk)
{
	size_t	len_saved;
	size_t	len_chunk;
	char	*dest;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (saved == NULL)
		saved = "";
	if (chunk == NULL)
		return (NULL);
	len_saved = ft_strlen(saved);
	len_chunk = ft_strlen(chunk);
	dest = malloc(len_saved + len_chunk + 1);
	if (!dest)
		return (NULL);
	while (saved[i])
		dest[j++] = saved[i++];
	i = 0;
	while (chunk[i])
		dest[j++] = chunk[i++];
	dest[j] = '\0';
	return (dest);
}

char	*ft_read_until_newline(int fd, char *saved, char *chunk)
{
	ssize_t	bytes_read;
	char	*joined;

	while (!ft_find_newline(saved))
	{
		bytes_read = read(fd, chunk, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(saved);
			return (NULL);
		}
		if (bytes_read == 0)
			break ;
		chunk[bytes_read] = '\0';
		joined = ft_join(saved, chunk);
		if (!joined)
		{
			free(saved);
			return (NULL);
		}
		free(saved);
		saved = joined;
	}
	return (saved);
}

char	*ft_take_line(char **saved)
{
	char	*line;
	char	*newline;

	line = *saved;
	if (!line)
		return (NULL);
	newline = ft_find_newline(line);
	*saved = NULL;
	if (newline && newline[1])
	{
		*saved = ft_join(NULL, newline + 1);
		if (!*saved)
		{
			free(line);
			return (NULL);
		}
		newline[1] = '\0';
	}
	return (line);
}
