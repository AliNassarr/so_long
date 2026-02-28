/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alnassar <alnassar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 15:49:59 by alnassar          #+#    #+#             */
/*   Updated: 2025/07/07 22:29:32 by alnassar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	count_lines(char *file)
{
	int		fd;
	int		count;
	char	*line;

	count = 0;
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (-1);
	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
		count++;
	}
	close(fd);
	return (count);
}

static int	open_and_allocate(char *file, t_game *game, int *fd)
{
	*fd = open(file, O_RDONLY);
	if (*fd < 0)
		return (0);
	game->height = count_lines(file);
	if (game->height <= 0)
		return (0);
	game->map = malloc(sizeof(char *) * (game->height + 1));
	if (!game->map)
	{
		close(*fd);
		return (0);
	}
	return (1);
}

// int	load_map(char *file, t_game *game)
// {
// 	int		fd;
// 	int		i;
// 	char	*line;
// 	char	*trimmed;
// 	int		len;

// 	if (!open_and_allocate(file, game, &fd))
// 		return (0);
// 	i = 0;
// 	line = get_next_line(fd);
// 	while (line)
// 	{
// 		len = ft_strlen(line);
// 		if (len > 0 && line[len - 1] == '\n')
// 			line[len - 1] = '\0';
// 		trimmed = ft_strtrim(line, " \t");
// 		free(line);
// 		if (!trimmed)
// 		{
// 			close(fd);
// 			return (0);
// 		}
// 		game->map[i++] = trimmed;
// 		line = get_next_line(fd);
// 	}
// 	game->map[i] = NULL;
// 	game->width = ft_strlen(game->map[0]);
// 	game->height = i;
// 	close(fd);
// 	return (1);
// }

static int	process_line(char *line, t_game *game, int *i)
{
	char	*trimmed;
	int		len;

	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	trimmed = ft_strtrim(line, " \t");
	free(line);
	if (!trimmed)
		return (0);
	game->map[(*i)++] = trimmed;
	return (1);
}

static int	read_and_store_map_lines(int fd, t_game *game)
{
	int		i;
	char	*line;

	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (!process_line(line, game, &i))
			return (0);
		line = get_next_line(fd);
	}
	game->map[i] = NULL;
	game->width = ft_strlen(game->map[0]);
	game->height = i;
	return (1);
}

int	load_map(char *file, t_game *game)
{
	int	fd;

	if (!open_and_allocate(file, game, &fd))
		return (0);
	if (!read_and_store_map_lines(fd, game))
	{
		close(fd);
		return (0);
	}
	close(fd);
	return (1);
}
