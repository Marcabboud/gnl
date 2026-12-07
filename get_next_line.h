#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

size_t	ft_strlen(char *str);
char	*ft_find_newline(char *str);
char	*ft_join(char *saved, char *chunk);
char	*ft_read_until_newline(int fd, char *saved, char *chunk);
char	*ft_take_line(char **saved);
char	*get_next_line(int fd);

#endif
