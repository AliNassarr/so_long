/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 02:44:03 by alnassar          #+#    #+#             */
/*   Updated: 2025/05/29 01:01:58 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	sizeofsrc;

	sizeofsrc = ft_strlen(src);
	i = 0;
	if (size == 0)
		return (sizeofsrc);
	while (src[i] && i < size - 1)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (sizeofsrc);
}

// strlcpy return the length of the src
// int main()
// {
// 	char s[] = "ayasfsdaghsfh";
// 	char d[] = "asdasd"; 
// 	ft_strlcpy(d,s,5);
// 	printf("S%sS\n",d);
// }