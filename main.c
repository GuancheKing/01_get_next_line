/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: josjimen <josjimen@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 17:12:33 by josjimen          #+#    #+#             */
/*   Updated: 2025/11/07 15:48:11 by josjimen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;
	/* int		i; */

	fd = open ("test.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("error opening file\n");
		return (1);
	}
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break;
		printf("line -> %s", line);
		free(line);
	}
	close(fd);
	return (0);
}
