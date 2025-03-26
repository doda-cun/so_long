/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 11:44:09 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/26 19:45:57 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// size_t	ft_strlen(const char *s)
// {
// 	size_t	i;

// 	i = 0;
// 	while (s[i] != '\0')
// 	{
// 		i++;
// 	}
// 	return (i);
// }

// char	*ft_strchr(const char *s, int c)
// {
// 	if (!s)
// 		return (NULL);
// 	while (*s)
// 	{
// 		if (*s == (char)c)
// 		{
// 			return ((char *)s);
// 		}
// 		s++;
// 	}
// 	if (c == '\0')
// 		return ((char *)s);
// 	return (NULL);
// }

// char	*ft_strjoin(const char *s1, const char *s2)
// {
// 	char	*new_str;
// 	size_t	len;
// 	int		i;
// 	int		j;

// 	i = 0;
// 	if (!s1 || !s2)
// 		return (NULL);
// 	len = ft_strlen(s1) + ft_strlen(s2);
// 	new_str = (char *) malloc((len + 1) * sizeof(char));
// 	if (!new_str)
// 		return (NULL);
// 	while (s1[i])
// 	{
// 		new_str[i] = s1[i];
// 		i++;
// 	}
// 	j = 0;
// 	while (s2[j])
// 	{
// 		new_str[i++] = s2[j++];
// 	}
// 	new_str[len] = '\0';
// 	return (new_str);
// }

char	*ft_joinfree(char *result, char *join)
{
	char	*temp;

	temp = ft_strjoin(result, join);
	free(result);
	return (temp);
}
