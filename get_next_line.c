/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akhwaira <akhwaira@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 16:22:05 by akhwaira          #+#    #+#             */
/*   Updated: 2026/12/04 00:01:04 by akhwaira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	t_tmp		tmp;
	static char	*str;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	tmp.rread = 1;
	if (!(read_file(&tmp, fd, &str, tmp.rread)))
	{
		free(str);
		str = NULL;
		return (NULL);
	}
	tmp.i = ft_strchr(str, '\n');
	if (tmp.i == -1)
	{
		tmp.rbuf = ft_substr(str, 0, ft_strlen(str));
		free(str);
		str = NULL;
		return (tmp.rbuf);
	}
	tmp.rbuf = ft_substr(str, 0, tmp.i + 1);
	tmp.jbuf = ft_substr(str, tmp.i + 1, ft_strlen(str) - tmp.i -1);
	free(str);
	str = tmp.jbuf;
	return (tmp.rbuf);
}
