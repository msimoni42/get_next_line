/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimoni <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/20 15:43:22 by msimoni           #+#    #+#             */
/*   Updated: 2026/06/20 15:44:44 by msimoni          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	free_ptr(char **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
}

int	fill_static_line(int fd, char **static_line_ptr)
{
	char		*tmp;
	int			bytes;
	char		*buffer;

	bytes = 0;
	if (fd < 0 || BUFFER_SIZE <= 0 || !static_line_ptr || !(*static_line_ptr))
		return (-1);
	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (-1);
	while (ft_strchr(*static_line_ptr, '\n') == NULL)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		tmp = ft_strjoin(*static_line_ptr, buffer);
		if (!tmp)
			return (free_ptr(&buffer), free_ptr(static_line_ptr), -1);
		free_ptr(static_line_ptr);
		*static_line_ptr = tmp;
	}
	free_ptr(&buffer);
	return (bytes);
}

char	*extract_line(char *static_line)
{
	char	*line;
	char	*new_line;
	size_t	len;

	new_line = ft_strchr(static_line, '\n');
	if (!new_line)
		len = ft_strlen(static_line);
	else
		len = (new_line - static_line) + 1;
	if (len == 0)
		return (NULL);
	line = malloc((len + 1) * sizeof(char));
	if (!line)
		return (NULL);
	ft_strlcpy(line, static_line, len + 1);
	return (line);
}

char	*update_static_line(char *static_line)
{
	char	*new_static_line;
	char	*new_line;
	size_t	len;

	new_line = ft_strchr(static_line, '\n');
	if (!new_line)
		return (free_ptr(&static_line), NULL);
	if (*(new_line + 1) == '\0')
		return (free_ptr(&static_line), NULL);
	len = ft_strlen(new_line + 1);
	new_static_line = malloc((len + 1) * sizeof(char));
	if (!new_static_line)
		return (free_ptr(&static_line), NULL);
	ft_strlcpy(new_static_line, new_line + 1, len + 1);
	free(static_line);
	return (new_static_line);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*static_line;
	int			bytes;

	if (!static_line)
	{
		static_line = ft_calloc(1, 1);
		if (!static_line)
			return (NULL);
	}
	bytes = fill_static_line(fd, &static_line);
	if (bytes < 0 || static_line == NULL)
	{
		free_ptr(&static_line);
		return (NULL);
	}
	line = extract_line(static_line);
	if (!line)
	{
		free_ptr(&static_line);
		return (NULL);
	}
	static_line = update_static_line(static_line);
	return (line);
}
/*
#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

//cc -Wall -Wextra -Werror get_next_line.c 
//get_next_line_utils.c get_next_line.h main.c 
int main()
{
        int fd;
        char    *line;

        fd = open("get_next_line.c", O_RDONLY);
        while ((line = get_next_line(fd)) != NULL)
        {
                printf("%s", line);
                free(line);
        }
        close(fd);
}
*/
