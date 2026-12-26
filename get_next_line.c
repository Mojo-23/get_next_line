/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malquran <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 04:16:26 by malquran          #+#    #+#             */
/*   Updated: 2026/12/26 14:20:00 by malquran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_to_stash(int fd, char *stash, char *buf)
{
	ssize_t	bytes;

	if (buf == NULL)
	{
		free(stash);
		return (NULL);
	}
	bytes = 1;
	while (bytes > 0 && ft_strchr(stash, '\n') == NULL)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(stash);
			return (NULL);
		}
		buf[bytes] = '\0';
		stash = ft_strjoin(stash, buf);
		if (stash == NULL)
			return (NULL);
	}
	return (stash);
}

static char	*extract_line(char *stash)
{
	char	*store;

	if (stash == NULL)
		return (NULL);
	store = ft_strchr(stash, '\n');
	if (store != NULL)
	{
		return (ft_substr(stash, 0, (store - stash) + 1));
	}
	if (ft_strlen(stash) == 0)
	{
		return (NULL);
	}
	return (ft_substr(stash, 0, ft_strlen(stash)));
}

static char	*update_stash(char *stash, char **line)
{
	char	*store;
	char	*rest;

	store = ft_strchr(stash, '\n');
	if (store == NULL || store[1] == '\0')
	{
		free(stash);
		return (NULL);
	}
	rest = ft_substr(stash, (store - stash) + 1, ft_strlen(store + 1));
	if (rest == NULL)
	{
		free(*line);
		*line = NULL;
	}
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buf;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	buf = malloc((size_t)BUFFER_SIZE + 1);
	stash = read_to_stash(fd, stash, buf);
	free(buf);
	line = extract_line(stash);
	if (line == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = update_stash(stash, &line);
	return (line);
}
