/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 11:56:43 by alnassar          #+#    #+#             */
/*   Updated: 2025/07/07 18:33:53 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

char	**duplicate_map(char **map, int height)
{
	char	**copy;
	int		i;

	copy = malloc(sizeof(char *) * (height + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < height)
	{
		copy[i] = ft_strdup(map[i]);
		if (!copy[i])
		{
			while (--i >= 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

void	flood_fill(char **map, int x, int y)
{
	if (y < 0 || x < 0 || !map[y] || !map[y][x])
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F' || map[y][x] == 'E')
		return ;
	map[y][x] = 'F';
	flood_fill(map, x + 1, y);
	flood_fill(map, x - 1, y);
	flood_fill(map, x, y + 1);
	flood_fill(map, x, y - 1);
}

int	get_player_position(char **map, int *x, int *y)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'P')
			{
				*x = j;
				*y = i;
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	has_unreachable_collectibles_or_exit(char **map)
{
	int	y;
	int	x;
	int	exit_reachable;

	y = -1;
	exit_reachable = 0;
	while (map[++y])
	{
		x = -1;
		while (map[y][++x])
		{
			if (map[y][x] == 'C')
				return (1);
			if (map[y][x] == 'E')
			{
				if ((y > 0 && map[y - 1][x] == 'F')
					|| (map[y + 1] && map[y + 1][x] == 'F') ||
					(x > 0 && map[y][x - 1] == 'F') ||
					(map[y][x + 1] && map[y][x + 1] == 'F'))
					exit_reachable = 1;
			}
		}
	}
	return (!exit_reachable);
}

int	validate_path(t_game *game)
{
	char	**copy;

	copy = duplicate_map(game->map, game->height);
	if (!copy)
		return (0);
	flood_fill(copy, game->player_x, game->player_y);
	if (has_unreachable_collectibles_or_exit(copy))
	{
		free_map(copy);
		return (0);
	}
	free_map(copy);
	return (1);
}
