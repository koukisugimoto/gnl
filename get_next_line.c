/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kosugimo <kosugimo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 04:46:08 by kosugimo          #+#    #+#             */
/*   Updated: 2025/11/23 01:35:47 by kosugimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*new_storage(char *old, long start_to_newline)
{
	char	*new;
	long	old_len;
	long	newline_to_end;
	long	index;

	old_len = ft_strlen(old);
	newline_to_end = old_len - start_to_newline;
	new = malloc(sizeof(char) * (newline_to_end + 1));
	if (!new)
		return (free(old), NULL);
	index = -1;
	while (++index < newline_to_end)
		new[index] = old[start_to_newline + index];
	new[index] = '\0';
	return (free(old), new);
}

static char	*read_to_storage(int fd, char *storage)
{
	ssize_t	read_result;
	char	*tmp;

	read_result = 1;
	tmp = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!tmp)
		return (free(storage), NULL);
	while (0 < read_result && !is_newline_char(storage))
	{
		read_result = read(fd, tmp, (size_t)BUFFER_SIZE);
		if (0 < read_result)
		{
			storage = dup_and_free(storage, tmp, read_result);
			if (!storage)
				return (free(tmp), NULL);
		}
	}
	free(tmp);
	if (read_result == -1)
		return (free(storage), NULL);
	return (storage);
}

static char	*make_line(char *storage)
{
	char	*tmp;
	char	*newline_ptr;
	size_t	len;
	size_t	index;

	if (!storage || !storage[0])
		return (NULL);
	newline_ptr = is_newline_char(storage);
	if (newline_ptr)
		len = newline_ptr - storage + 1;
	else
		len = ft_strlen(storage);
	tmp = malloc(sizeof(char) * (len + 1));
	if (!tmp)
		return (NULL);
	index = -1;
	while (++index < len)
		tmp[index] = storage[index];
	tmp[len] = '\0';
	return (tmp);
}

char	*get_next_line(int fd)
{
	static char	*storage;
	char		*tmp;
	char		*new_stash;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	storage = read_to_storage(fd, storage);
	if (!storage)
		return (NULL);
	tmp = make_line(storage);
	if (!tmp)
	{
		free(storage);
		storage = NULL;
		return (NULL);
	}
	new_stash = new_storage(storage, ft_strlen(tmp));
	if (!new_stash)
	{
		free(tmp);
		storage = NULL;
		return (NULL);
	}
	storage = new_stash;
	return (tmp);
}

// #include <fcntl.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("test_no_nl.txt", O_RDONLY);
// 	// if (fd == -1)
// 	// {
// 	// 	printf("Error: Could not open file.\n");
// 	// 	return (1);
// 	// }
// 	printf("--- Reading Start ---\n");
// 	while (1)
// 	{
// 		line = get_next_line(fd);
// 		if (line == NULL)
// 			break ;
// 		printf("%s", line);
// 		free(line);
// 	}
// 	printf("--- Reading End ---\n");
// 	close(fd);
// 	return (0);
// }
