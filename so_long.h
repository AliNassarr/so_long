/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 00:49:09 by alnassar          #+#    #+#             */
/*   Updated: 2025/07/07 22:23:59 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <stddef.h>
# include <mlx.h>

# include "libft/libft.h"
# include "get_next_line/get_next_line.h"

# define TILE_SIZE 50

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		width;
	int		height;

	int		player_x;
	int		player_y;
	int		collectibles;
	int		moves;

	void	*img_wall;
	void	*img_floor;
	void	*img_player;
	void	*img_exit;
	void	*img_collectible;
}	t_game;

int		load_map(char *file, t_game *game);
void	free_map(char **map);
int		contain_ber(char *str);
int		is_rectangular(t_game *game);
int		validate_char(t_game *game);
int		validate_walls(t_game *game);
char	**duplicate_map(char **map, int height);
void	flood_fill(char **map, int x, int y);
int		get_player_position(char **map, int *x, int *y);
int		has_unreachable_collectibles_or_exit(char **map);
int		validate_path(t_game *game);

void	init_game(t_game *game);
void	load_images(t_game *game);
void	render_map(t_game *game);
int		handle_key(int key, t_game *game);
int		close_game(t_game *game);
void	count_collectibles(t_game *game);

#endif