/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soraya <soraya@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 16:54:28 by soraya            #+#    #+#             */
/*   Updated: 2025/11/12 01:46:06 by soraya           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char **str)
{
	free(*str);
	*str = NULL;
	return (NULL);
}

char	*ft_rest(char *rest)
{
	char	*new_rest;
	char	*ptr;
	int		len;

	ptr = ft_strchr(rest, '\n');
	if (!ptr)
		return (ft_free(&rest));
	else
		len = (ptr - rest + 1);
	if (!rest[len])
		return (ft_free(&rest));
	new_rest = ft_substr(rest, len, ft_strlen(rest) - len);
	ft_free(&rest);
	if (!new_rest)
		return (NULL);
	return (new_rest);
}

char	*ft_line(char *rest)
{
	char	*line;
	char	*ptr;
	int		len;

	ptr = ft_strchr(rest, '\n');
	len = (ptr - rest) + 1;
	line = ft_substr(rest, 0, len);
	if (!line)
		return (NULL);
	return (line);
}

char	*ft_read_file(int fd, char *rest)
{
	char	*buffer;
	ssize_t	n;

	n = 1;
	while (!ft_strchr(rest, '\n') && (n > 0))
	{
		buffer = malloc(BUFFER_SIZE + 1);
		if (!buffer)
			return (ft_free(&rest));
		n = read(fd, buffer, BUFFER_SIZE);
		if (n == -1 || (n == 0 && !rest))
		{
			ft_free(&rest);
			return (ft_free(&buffer));
		}
		buffer[n] = 0;
		rest = ft_strjoin(rest, buffer);
		ft_free(&buffer);
	}
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if ((rest && !ft_strchr(rest, '\n')) || !rest)
		rest = ft_read_file(fd, rest);
	if (!rest)
		return (NULL);
	line = ft_line(rest);
	if (!line)
		return (ft_free(&rest));
	rest = ft_rest(rest);
	return (line);
}
/*  
int main(void)
{
	int fd = open("arch.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Error open");
		return (1);
	}
	char *line;
	int i = 1;
	while (line = get_next_line(fd))
	{
		printf("%d Devuelve: [%s] \n", i, line);
		i++;
		free(line);
	}
	line = get_next_line(fd);
	{
		printf("%d Devuelve: [%s] \n", i, line);
		i++;
		free(line);
	}
	if (!line)
		return (0);
	close(fd);
}
 */