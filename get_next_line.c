/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kosugimo <kosugimo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 04:46:08 by kosugimo          #+#    #+#             */
/*   Updated: 2025/11/12 06:08:10 by kosugimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*is_newline_char(char *str)
{
	if (!str)
		return (NULL);
	while (*str)
	{
		if (*str == '\n')
			return ((char *)str);
		str++;
	}
	if (*str == '\n')
		return ((char *)str);
	return (NULL);
}

static char	*dup_and_free(char *dest, char *src, long read_result)
{
	char	*duped;
	size_t	dest_len;
	size_t	index;

	dest_len = 0;
	if (dest)
		dest_len = ft_strlen(dest);
	index = 0;
	duped = malloc(sizeof(char) * (dest_len + read_result + 1));
	if (!duped)
		return (NULL);
	while (index < dest_len)
	{
		duped[index] = dest[index];
		index++;
	}
	index = 0;
	while (index < read_result)
	{
		duped[dest_len + index] = src[index];
		index++;
	}
	duped[dest_len + index] = '\0';
	return (free(dest), duped);
}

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

char	*get_next_line(int fd)
{
	static char	*storage;
	char		*tmp;
	long		read_result;
	long		len;
	long		index;
	char		*newline_ptr;
	char		*new_stash;

	read_result = 1;
	tmp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!tmp)
		return (NULL);
	while (0 < read_result && !is_newline_char(storage))
	{
		if (0 < read_result)
		{
			read_result = read(fd, tmp, BUFFER_SIZE);
			if (read_result < 0)
				break ;
			else if (0 < read_result)
			{
				tmp[read_result] = '\0';
				storage = dup_and_free(storage, tmp, read_result);
				if (!storage)
					read_result = -1;
			}
		}
	}
	free(tmp);
	if (read_result < 0)
		return (free(storage), NULL);
	newline_ptr = is_newline_char(storage);
	index = -1;
	if (newline_ptr)
	{
		len = newline_ptr - storage + 1;
		tmp = malloc(sizeof(char) * (len + 1));
		if (!tmp)
			return (free(storage), NULL);
		while (++index < len)
			tmp[index] = storage[index];
		tmp[len] = '\0';
		new_stash = new_storage(storage, len);
		if (!new_stash)
			return (free(tmp), NULL);
		storage = new_stash;
		return (tmp);
	}
	else if (read_result == 0 && storage)
	{
		len = ft_strlen(storage);
		tmp = malloc(sizeof(char) * (len + 1));
		if (!tmp)
			return (free(storage), NULL);
		while (++index < len)
			tmp[index] = storage[index];
		tmp[len] = '\0';
		return (free(storage), tmp);
	}
	else if (read_result == 0 && !storage)
		return (NULL);
}
