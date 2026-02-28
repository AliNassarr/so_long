/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 02:00:24 by alnassar          #+#    #+#             */
/*   Updated: 2025/07/07 18:33:59 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	contain_ber(char *str)
{
	int	len;

	len = ft_strlen(str);
	if (len < 5)
		return (0);
	return (ft_strncmp(str + len - 4, ".ber", 4) == 0);
}

int	is_rectangular(t_game *game)
{
	size_t	len;
	size_t	i;

	if (!game->map || !game->map[0])
		return (0);
	len = ft_strlen(game->map[0]);
	i = 1;
	while (game->map[i])
	{
		if (ft_strlen(game->map[i]) != len)
			return (0);
		i++;
	}
	game->width = len;
	game->height = i;
	return (1);
}

int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'P' || c == 'C' || c == 'E');
}

static void	count_elements(char **map, int *p, int *c, int *e)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (!is_valid_char(map[i][j]))
			{
				*p = -1;
				return ;
			}
			if (map[i][j] == 'P')
				(*p)++;
			else if (map[i][j] == 'C')
				(*c)++;
			else if (map[i][j] == 'E')
				(*e)++;
			j++;
		}
		i++;
	}
}

int	validate_char(t_game *game)
{
	int	player_count;
	int	collectible_count;
	int	exit_count;

	player_count = 0;
	collectible_count = 0;
	exit_count = 0;
	count_elements(game->map, &player_count, &collectible_count, &exit_count);
	if (player_count == -1)
		return (0);
	if (player_count != 1 || collectible_count < 1 || exit_count != 1)
		return (0);
	return (1);
}
