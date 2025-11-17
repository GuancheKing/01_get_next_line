/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: josjimen <josjimen@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 17:58:52 by josjimen          #+#    #+#             */
/*   Updated: 2025/11/03 19:48:54 by josjimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	gnl_strlen(char	*s)
{
	size_t	i;

	if (s == NULL)
		return (0);
	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

int	gnl_findnewline(char *s)
{
	int		i;

	if (s == NULL)
		return (-1);
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*gnl_memcpy(char *dst, const char *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (n == 0)
		return (dst);
	if (n > 0 && (!dst || !src))
		return (NULL);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	while (n > 0)
	{
		*d = *s;
		d++;
		s++;
		n--;
	}
	return (dst);
}

char	*gnl_substr(char *s, size_t start, size_t len)
{
	char	*subs;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = gnl_strlen(s);
	if (start >= s_len)
	{
		subs = malloc(1);
		if (!subs)
			return (NULL);
		subs[0] = '\0';
		return (subs);
	}
	if (len > (s_len - start))
		len = (s_len - start);
	subs = malloc ((len + 1) * sizeof(char));
	if (!subs)
		return (NULL);
	gnl_memcpy(subs, s + start, len);
	subs[len] = '\0';
	return (subs);
}

//this function frees s1 when succeeding and does not when failing
char	*gnl_joinfree(char *s1, char *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*joinstr;

	s1_len = gnl_strlen(s1);
	s2_len = gnl_strlen(s2);
	joinstr = malloc ((s1_len + s2_len + 1) * sizeof(char));
	if (!joinstr)
		return (NULL);
	gnl_memcpy(joinstr, s1, s1_len);
	gnl_memcpy(joinstr + s1_len, s2, s2_len);
	joinstr[s1_len + s2_len] = '\0';
	free(s1);
	return (joinstr);
}
