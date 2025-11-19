/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kosugimo <kosugimo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 03:33:24 by kosugimo          #+#    #+#             */
/*   Updated: 2025/11/19 16:14:48 by kosugimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char *str)
{
	size_t	index;

	index = 0;
	while (str[index])
		index++;
	return (index);
}

char	*dup_and_free(char *dest, char *src, long read_result)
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
		return (free(dest), NULL);
	while (index < dest_len)
	{
		duped[index] = dest[index];
		index++;
	}
	index = 0;
	while (index < (size_t)read_result)
	{
		duped[dest_len + index] = src[index];
		index++;
	}
	duped[dest_len + index] = '\0';
	return (free(dest), duped);
}

char	*is_newline_char(char *str)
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
