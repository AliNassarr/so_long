/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchar.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 23:36:22 by alnassar          #+#    #+#             */
/*   Updated: 2025/05/26 23:45:30 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t					i;
	const unsigned char		*str;

	str = (const unsigned char *)s;
	i = 0;
	while (n > 0)
	{
		if (str[i] == (unsigned char) c)
		{
			return ((void *)&str[i]);
		}
		i++;
		n--;
	}
	return (NULL);
}
