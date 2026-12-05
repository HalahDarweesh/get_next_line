/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadarwis <hadarwis@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:50:26 by hadarwis          #+#    #+#             */
/*   Updated: 2026/12/05 17:05:38 by hadarwis         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	append_buffer(char **saved, char *buffer)
{
	char	*joined;

	joined = ft_strjoin(*saved, buffer);
	if (!joined)
		return (-1);
	free(*saved);
	*saved = joined;
	return (0);
}

static int	read_to_newline(int fd, char **saved, char *buffer)
{
	ssize_t	bytes;

	bytes = 1;
	while (!ft_strchr(*saved, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		if (append_buffer(saved, buffer) < 0)
			return (-1);
	}
	if (bytes < 0)
		return (-1);
	return (0);
}

static char	*get_remainder(char *saved)
{
	char	*newline;

	newline = ft_strchr(saved, '\n');
	if (!newline)
		return (ft_strdup(""));
	return (ft_strdup(newline + 1));
}

static char	*extract_line(char **saved)
{
	char	*line;
	char	*remainder;
	char	*newline;
	size_t	len;

	newline = ft_strchr(*saved, '\n');
	len = ft_strlen(*saved);
	if (newline)
		len = newline - *saved + 1;
	line = ft_substr(*saved, 0, len);
	if (!line)
		return (NULL);
	remainder = get_remainder(*saved);
	if (!remainder)
	{
		free(line);
		return (NULL);
	}
	free(*saved);
	*saved = remainder;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;
	char		*buffer;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (free(saved), saved = NULL, NULL);
	if (!saved)
		saved = ft_strdup("");
	if (!saved)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	if (read_to_newline(fd, &saved, buffer) < 0 || !saved[0])
		return (free(buffer), free(saved), saved = NULL, NULL);
	free(buffer);
	line = extract_line(&saved);
	if (!line)
	{
		free(saved);
		saved = NULL;
	}
	return (line);
}
