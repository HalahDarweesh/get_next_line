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

static char	*read_and_save(int fd, char *saved)
{
	char		*buffer;
	char		*temp;
	ssize_t		bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(saved), NULL);
	bytes = 1;
	while (!ft_strchr(saved, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), free(saved), NULL);
		buffer[bytes] = '\0';
		temp = ft_strjoin(saved, buffer);
		free(saved);
		saved = temp;
		if (!saved)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (saved);
}


static char	*extract_line(char *saved)
{
	char	*line;
	size_t	len;

	if (!saved || !saved[0])
		return (NULL);
	len = 0;
	while (saved[len] && saved[len] != '\n')
		len++;
	if (saved[len] == '\n')
		len++;
	line = ft_substr(saved, 0, len);
	return (line);
}


static char	*update_saved(char *saved)
{
	char	*remaining;
	size_t	i;

	i = 0;
	while (saved[i] && saved[i] != '\n')
		i++;
	if (!saved[i])
	{
		free(saved);
		return (NULL);
	}
	remaining = ft_strdup(saved + i + 1);
	free(saved);
	if (!remaining || !remaining[0])
		return (free(remaining), NULL);
	return (remaining);
}


char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!saved)
		saved = ft_strdup("");
	saved = read_and_save(fd, saved);
	if (!saved)
		return (NULL);
	line = extract_line(saved);
	saved = update_saved(saved);
	return (line);
}
