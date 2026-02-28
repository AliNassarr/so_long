/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 00:18:19 by alnassar          #+#    #+#             */
/*   Updated: 2025/07/09 21:44:49 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_args(int argc, char **argv)
{
	if (argc != 2 || !contain_ber(argv[1]))
	{
		write(2, "Error\nInvalid map file\n", 24);
		return (0);
	}
	return (1);
}

void	count_collectibles(t_game *game)
{
	int	y;
	int	x;

	game->collectibles = 0;
	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'C')
				game->collectibles++;
		}
		y++;
	}
}

static int	is_valid_game_map(t_game *game)
{
	if (!validate_char(game))
	{
		write(2, "Error\nMap contains invalid characters\n", 38);
		free_map(game->map);
		return (0);
	}
	if (validate_walls(game))
	{
		write(2, "Error\nMap is not surrounded by walls\n", 38);
		free_map(game->map);
		return (0);
	}
	if (!get_player_position(game->map, &game->player_x, &game->player_y))
	{
		write(2, "Error\nPlayer position not found\n", 32);
		free_map(game->map);
		return (0);
	}
	if (!validate_path(game))
	{
		write(2, "Error\nMap is not valid\n", 24);
		free_map(game->map);
		return (0);
	}
	return (1);
}

int	setup_game(t_game *game, char *path)
{
	if (!load_map(path, game))
	{
		write(2, "Error\nMap could not be loaded\n", 31);
		return (0);
	}
	if (!is_rectangular(game))
	{
		write(2, "Error\nMap is not rectangular\n", 30);
		free_map(game->map);
		return (0);
	}
	if (!is_valid_game_map(game))
		return (0);
	return (1);
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2 || !contain_ber(argv[1]))
	{
		write(2, "Error\nInvalid map file\n", 24);
		return (1);
	}
	if (!setup_game(&game, argv[1]))
		return (1);
	count_collectibles(&game);
	init_game(&game);
	load_images(&game);
	render_map(&game);
	mlx_key_hook(game.win, handle_key, &game);
	mlx_hook(game.win, 17, 0, close_game, &game);
	mlx_loop(game.mlx);
	return (0);
}
