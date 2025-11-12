/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soraya <soraya@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 17:46:58 by soraya            #+#    #+#             */
/*   Updated: 2025/11/12 01:53:00 by soraya           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strjoin(char *rest, char *buffer)
{
	char	*str;
	size_t	n1;
	size_t	i;

	if (!rest && !buffer)
		return (NULL);
	if (!rest)
	{
		rest = malloc(1);
		if (!rest)
			return (NULL);
		rest[0] = 0;
	}
	str = malloc(ft_strlen(rest) + ft_strlen(buffer) + 1);
	if (!str)
		return (ft_free(&rest));
	i = -1;
	while (rest[++i])
		str[i] = rest[i];
	n1 = -1;
	while (buffer[++n1])
		str[i++] = buffer[n1];
	str[i] = 0;
	free(rest);
	return (str);
}

char	*ft_strchr(const char *s, int c)
{
	int		i;
	char	*us;
	char	uc;

	i = 0;
	if (!s)
		return (NULL);
	us = (char *)s;
	uc = (char)c;
	while (us[i] != '\0')
	{
		if ((us)[i] == uc)
			return (&(us)[i]);
		i++;
	}
	if (us[i] == uc)
		return (&(us)[i]);
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	size;

	if (!s)
		return (NULL);
	if (start >= ft_strlen(s))
	{
		sub = malloc(1);
		if (!sub)
			return (NULL);
		sub[0] = '\0';
		return (sub);
	}
	if (len <= ft_strlen(&s[start]))
		size = len;
	else
		size = ft_strlen(&s[start]);
	sub = malloc(size + 1);
	if (!sub)
		return (NULL);
	ft_strlcpy(sub, &s[start], size + 1);
	return (sub);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	sizesrc;

	i = 0;
	sizesrc = 0;
	while (src[i])
		i++;
	sizesrc = i;
	i = 0;
	if (size == 0)
		return (sizesrc);
	while (src[i] && i < (size - 1))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = 0;
	i = 0;
	return (sizesrc);
}
