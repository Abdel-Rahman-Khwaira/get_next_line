/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akhwaira <akhwaira@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 16:22:05 by akhwaira          #+#    #+#             */
/*   Updated: 2026/12/04 00:03:30 by akhwaira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	t_tmp		tmp;
	static char	*str[1024];

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	tmp.rread = 1;
	if (!(read_file(&tmp, fd, &str[fd], tmp.rread)))
	{
		free(str[fd]);
		str[fd] = NULL;
		return (NULL);
	}
	tmp.i = ft_strchr(str[fd], '\n');
	if (tmp.i == -1)
	{
		tmp.rbuf = ft_substr(str[fd], 0, ft_strlen(str[fd]));
		free(str[fd]);
		str[fd] = NULL;
		return (tmp.rbuf);
	}
	tmp.rbuf = ft_substr(str[fd], 0, tmp.i + 1);
	tmp.jbuf = ft_substr(str[fd], tmp.i + 1, ft_strlen(str[fd]) - tmp.i -1);
	free(str[fd]);
	str[fd] = tmp.jbuf;
	return (tmp.rbuf);
}
