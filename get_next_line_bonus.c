/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpaupher <gpaupher@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/13 20:58:50 by gpaupher          #+#    #+#             */
/*   Updated: 2023/12/18 12:47:54 by gpaupher         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	free_me(char **save)
{
	int	i;

	i = 0;
	while (save[i])
	{
		free(save[i]);
		i++;
	}
	return ;
}

char	*read_line_bonus(char *save, int fd)
{
	char	*buff;
	int		byte;

	byte = 1;
	buff = (char *) malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	if (!save)
		save = ft_strdup("");
	while (!ft_strchr(save, '\n') && byte != 0)
	{
		byte = read(fd, buff, BUFFER_SIZE);
		if (byte == -1)
		{
			free(buff);
			return (NULL);
		}
		buff[byte] = '\0';
		save = ft_strjoin(save, buff);
		if (save == NULL)
			return (NULL);
	}
	free(buff);
	return (save);
}

char	*fetch_line_bonus(char *save)
{
	char	*this_line;
	int		i;

	i = 0;
	if (save[i] == '\0')
		return (NULL);
	while (save[i] != '\n' && save[i])
		i++;
	this_line = (char *) malloc(sizeof(char) * (i + 2));
	if (!this_line)
		return (NULL);
	i = 0;
	while (save[i] != '\n' && save[i])
	{
		this_line[i] = save[i];
		i++;
	}
	if (save[i] == '\n')
		this_line[i++] = '\n';
	this_line[i] = '\0';
	return (this_line);
}

char	*next_line_bonus(char *save)
{
	char	*next_line;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (save[i] && save[i] != '\n')
		i++;
	if (!save[i])
	{
		free(save);
		return (NULL);
	}
	next_line = (char *) malloc((sizeof(char) * ft_strlen(save) - i + 1));
	if (!next_line)
		return (NULL);
	i++;
	while (save[i])
		next_line[j++] = save[i++];
	next_line[j] = '\0';
	free(save);
	return (next_line);
}

char	*get_next_line(int fd)
{
	static char	*save[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (NULL);
	save[fd] = read_line_bonus(save[fd], fd);
	if (!save[fd])
		return (NULL);
	line = fetch_line_bonus(save[fd]);
	save[fd] = next_line_bonus(save[fd]);
	return (line);
}

//max is 512 on windows
//max is 1024 on linux 