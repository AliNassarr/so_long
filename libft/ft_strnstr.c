/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 00:01:02 by alnassar          #+#    #+#             */
/*   Updated: 2025/05/27 00:51:11 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;
	size_t	l_len;

	i = 0;
	l_len = 0;
	while (little[l_len])
		l_len++;
	if (l_len == 0)
		return ((char *)big);
	while (i + l_len <= len && big[i])
	{
		j = 0;
		while (little[j] && big[i + j] == little[j])
			j++;
		if (j == l_len)
			return ((char *)&big[i]);
		i++;
	}
	return (NULL);
}
