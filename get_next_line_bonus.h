/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: josjimen <josjimen@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 19:44:17 by josjimen          #+#    #+#             */
/*   Updated: 2025/11/05 15:11:23 by josjimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef OPEN_MAX
#  define OPEN_MAX 1024
# endif

char	*get_next_line(int fd);

/* ===== Helpers ===== */
size_t	gnl_strlen(char	*s);
int		gnl_findnewline(char *s);
char	*gnl_memcpy(char *dst, const char *src, size_t n);
char	*gnl_substr(char *s, size_t start, size_t len);
char	*gnl_joinfree(char *s1, char *s2);

#endif