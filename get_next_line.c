/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadarwis <hadarwis@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:50:26 by hadarwis          #+#    #+#             */
/*   Updated: 2026/12/04 18:50:26 by hadarwis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

static int	read_to_newline(int fd, char **saved)
{
	char	*buffer;
	char	*joined;
	ssize_t	bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	while (!ft_strchr(*saved, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), -1);
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		joined = ft_strjoin(*saved, buffer);
		if (!joined)
			return (free(buffer), -1);
		free(*saved);
		*saved = joined;
	}
	free(buffer);
	return (0);
}

char	*get_line(char *saved)
{
	char	*newline;
	size_t	len;

	newline = ft_strchr(saved, '\n');
	if (newline)
		len = newline - saved + 1;
	else
		len = ft_strlen(saved);
	return (ft_substr(saved, 0, len));
}

char	*get_remainder(char *saved)
{
	char	*newline;

	newline = ft_strchr(saved, '\n');
	if (!newline)
		return (ft_strdup(""));
	return (ft_strdup(newline + 1));
}

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;
	char		*remainder;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(saved);
		saved = NULL;
		return (NULL);
	}
	if (!saved)
	{
		saved = ft_strdup("");
		if (!saved)
			return (NULL);
	}

}