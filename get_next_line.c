/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jonadomi <jonadomi@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 16:05:51 by jonadomi          #+#    #+#             */
/*   Updated: 2025/12/11 17:41:26 by jonadomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char *s)
{
	int		len;
	char	*line;
	int		i;

	len = 0;
	while (s[len] && s[len] != '\n')
		len++;
	if (s[len] == '\n')
		len++;
	line = (char *)malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = s[i];
		i++;
	}
	line[len] = '\0';
	return (line);
}

static char	*update_resto(char *s)
{
	char	*nl;
	char	*new_resto;

	nl = ft_strchr(s, '\n');
	if (!nl)
	{
		free(s);
		return (NULL);
	}
	new_resto = (ft_strdup(nl + 1));
	free(s);
	if (!new_resto)
		return (NULL);
	return (new_resto);
}

static char	*read_until_newline(int fd, char *resto)
{
	char	*buffer;
	int		bytes_read;
	char	*tmp;

	buffer = (char *)malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while ((!resto || !ft_strchr(resto, '\n')) && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read > 0)
		{
			buffer[bytes_read] = '\0';
			tmp = ft_strjoin(resto, buffer);
			free(resto);
			resto = tmp;
		}
	}
	free(buffer);
	return (resto);
}

char	*get_next_line(int fd)
{
	static char	*resto;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	resto = read_until_newline(fd, resto);
	if (!resto || resto[0] == '\0')
	{
		free(resto);
		resto = NULL;
		return (NULL);
	}
	line = extract_line(resto);
	resto = update_resto(resto);
	return (line);
}
