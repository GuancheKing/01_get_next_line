/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: josjimen <josjimen@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 17:58:21 by josjimen          #+#    #+#             */
/*   Updated: 2025/11/07 12:27:30 by josjimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

#define HAS_NL 1
#define EOF_EMPTY 2
#define EOF_DATA 3
#define ERR 4

/* -- handle_eof -- */
/* When r==0 (enf of file) decides. Frees buf. */
static int	handle_eof(char **prest, char *buf)
{
	int		state;

	free(buf);
	if (gnl_strlen(*prest) == 0)
		state = EOF_EMPTY;
	else
		state = EOF_DATA;
	return (state);
}

/* -- append_buf -- */
/* concats buf (r bytes) with *prest, returns 1 when ok, 0 on error and frees*/
static int	append_buf(char **prest, char *buf, ssize_t r)
{
	char	*tmp;

	buf[r] = '\0';
	tmp = gnl_joinfree(*prest, buf);
	if (tmp == NULL)
	{
		free(buf);
		return (0);
	}
	*prest = tmp;
	return (1);
}
/* -- fill_until_newline -- */
/* Reads blocks until finding \n in rest, EOF or error. Returns state*/

static int	fill_until_newline(int fd, char **prest)
{
	ssize_t	r;
	char	*buffer;

	if (gnl_findnewline(*prest) != -1)
		return (HAS_NL);
	buffer = (char *)malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (ERR);
	while (gnl_findnewline(*prest) == -1)
	{
		r = read (fd, buffer, BUFFER_SIZE);
		if (r < 0)
		{
			free(buffer);
			return (ERR);
		}
		if (r == 0)
			return (handle_eof(prest, buffer));
		if (!append_buf(prest, buffer, r))
			return (ERR);
	}
	free(buffer);
	return (HAS_NL);
}

static char	*extract_line_update_rest( char **prest)
{
	int		pos;
	size_t	len;
	char	*line;
	char	*tail;

	pos = gnl_findnewline(*prest);
	len = gnl_strlen(*prest);
	line = gnl_substr(*prest, 0, (size_t)pos + 1);
	if (line == NULL)
		return (NULL);
	tail = gnl_substr(*prest, (size_t) pos + 1, len - ((size_t)pos + 1));
	if (tail == NULL)
	{
		free(line);
		return (NULL);
	}
	free(*prest);
	*prest = tail;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash[OPEN_MAX];
	int			state;
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	state = fill_until_newline(fd, &stash[fd]);
	if (state == ERR || state == EOF_EMPTY)
	{
		if (stash[fd] != NULL)
			free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	if (state == EOF_DATA)
	{
		line = stash[fd];
		stash[fd] = NULL;
		return (line);
	}
	return (extract_line_update_rest(&stash[fd]));
}
