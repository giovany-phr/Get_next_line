/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpaupher <gpaupher@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/13 20:58:44 by gpaupher          #+#    #+#             */
/*   Updated: 2023/12/16 16:25:07 by gpaupher         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strdup(char *s)
{
	char	*ptr;
	int		i;

	i = 0;
	ptr = (char *) malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!ptr)
		return (NULL);
	while (s[i])
	{
		ptr[i] = s[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

char	*ft_strchr(char *s, int c)
{
	size_t		i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i])
	{
		if (s[i] == (unsigned char)c)
			return (s + i);
		i++;
	}
	if (s[i] == (unsigned char) c)
		return (s + i);
	return (NULL);
}

size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strjoin(char *save, char *buff)
{
	char		*ptr;
	size_t		total;
	size_t		i;
	size_t		j;	

	i = 0;
	j = 0;
	total = ft_strlen(save) + ft_strlen(buff);
	ptr = (char *) malloc(sizeof(char) * (total + 1));
	if (!ptr || !save || !buff)
		return (NULL);
	while (save[i] != 0)
	{
		ptr[i] = save[i];
		i++;
	}
	while (buff[j] != 0)
		ptr[i++] = buff[j++];
	ptr[total] = 0;
	free(save);
	return (ptr);
}
