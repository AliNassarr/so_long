/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 02:00:27 by alnassar          #+#    #+#             */
/*   Updated: 2025/07/07 18:34:06 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	init_game(t_game *game)
{
	game->mlx = mlx_init();
	game->win = mlx_new_window(game->mlx, game->width * TILE_SIZE,
			game->height * TILE_SIZE, "so_long");
	game->moves = 0;
}

void	load_images(t_game *game)
{
	int	x;
	int	y;

	game->img_wall = mlx_xpm_file_to_image(game->mlx,
			"textures/wall.xpm", &x, &y);
	game->img_floor = mlx_xpm_file_to_image(game->mlx,
			"textures/floor.xpm", &x, &y);
	game->img_player = mlx_xpm_file_to_image(game->mlx,
			"textures/player.xpm", &x, &y);
	game->img_exit = mlx_xpm_file_to_image(game->mlx,
			"textures/exit.xpm", &x, &y);
	game->img_collectible = mlx_xpm_file_to_image(game->mlx,
			"textures/collectible.xpm", &x, &y);
}

void	render_tile(t_game *game, char tile, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		game->img_floor, x * TILE_SIZE, y * TILE_SIZE);
	if (tile == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_wall, x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'P')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_player, x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'E')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_exit, x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'C')
		mlx_put_image_to_window(game->mlx, game->win,
			game->img_collectible, x * TILE_SIZE, y * TILE_SIZE);
}

void	render_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			render_tile(game, game->map[y][x], x, y);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->img_wall, 0, 0);
}

int	validate_walls(t_game *game)
{
	int	i;
	int	w;

	i = 0;
	w = game->width;
	while (i < w)
	{
		if ((game->map[0][i] != '1' && game->map[0][i] != 'E')
			|| (game->map[game->height - 1][i] != '1'
				&& game->map[game->height - 1][i] != 'E'))
			return (1);
		i++;
	}
	i = 0;
	while (i < game->height)
	{
		if ((game->map[i][0] != '1' && game->map[i][0] != 'E')
			|| (game->map[i][w - 1] != '1' && game->map[i][w - 1] != 'E'))
			return (1);
		i++;
	}
	return (0);
}
