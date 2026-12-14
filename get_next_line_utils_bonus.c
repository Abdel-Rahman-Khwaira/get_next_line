/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akhwaira <akhwaira@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 16:22:08 by akhwaira          #+#    #+#             */
/*   Updated: 2026/12/04 00:04:23 by akhwaira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

ssize_t	ft_strchr(const char *s, char c)
{
	ssize_t	i;

	i = 0;
	if (!s)
		return (-1);
	while (s[i])
	{
		if (s[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	if (!s)
		return (len);
	while (*s != '\0')
	{
		s++;
		len++;
	}
	return (len);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*str;
	size_t	i;
	size_t	lens1;
	size_t	lens2;

	i = 0;
	if (!s2)
		return (0);
	lens1 = ft_strlen(s1);
	lens2 = ft_strlen(s2);
	str = malloc(lens1 + lens2 + 1);
	if (!str)
		return (NULL);
	while (i < lens1)
	{
		str[i] = s1[i];
		i++;
	}
	i = -1;
	while (++i < lens2)
		str[i + lens1] = s2[i];
	str[i + lens1] = '\0';
	return (str);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	i;

	if (!s)
		return (NULL);
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub[i] = s[i + start];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

int	read_file(t_tmp *tmp, int fd, char **str, ssize_t rread)
{
	tmp->i = ft_strchr(*str, '\n');
	while (tmp->i == -1 && rread > 0)
	{
		tmp->rbuf = malloc(BUFFER_SIZE + 1);
		rread = read(fd, tmp->rbuf, BUFFER_SIZE);
		if (rread < 0 || tmp->rbuf == NULL)
		{
			free(*str);
			free(tmp->rbuf);
			return (0);
		}
		tmp->rbuf[rread] = '\0';
		tmp->jbuf = ft_strjoin(*str, tmp->rbuf);
		free(tmp->rbuf);
		free(*str);
		*str = tmp->jbuf;
		tmp->i = ft_strchr(*str, '\n');
	}
	if (rread == 0)
	{
		if (*str && **str)
			return (1);
		return (0);
	}
	return (1);
}
