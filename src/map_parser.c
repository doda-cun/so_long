/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 16:33:13 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/01 20:25:21 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

// 1 open the .ber FILE
// 2 read the content using get_next_line
// 3 store the map in a 2d array  char map
// 4 validate the map (check for valid characters, walls, collectibles..)
// 5. return the map


char	**read_map(char *filename, t_game *game)
{
	int		fd;
	char	*line;
	char	*map_lines;
	char	*temp;
	char	**map;
	int		y;
	int		x;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		perror("Error: File couldn't open\n");
		return (NULL);
	}
	map_lines = get_next_line(fd);
	while ((line = get_next_line(fd)))
	{
		temp = ft_strjoin(map_lines, line);
		if (!temp)
		{
			free (map_lines);
			free(line);
			close(fd);
			return (NULL);
		}
		free(map_lines);
		map_lines = temp;
		free(line);
		if (!map_lines)
			return (NULL);
	}
	close(fd);
	map = ft_split(map_lines, '\n');
	free (map_lines);
	if (!map)
	{
		ft_printf("Error in split\n");
		return (NULL);
	}
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
			{
				game->player.x = x;
				game->player.y = y;
			}
			x++;
		}
		y++;
	}
	game->map.map = map;
	collectible_exit_check(game);
	return (map);
}

int	map_validation(char **map, t_game *game)
{
	int		player;
	int		exit;
	int		collectible;
	int		y;
	int		x;

	y = 0;
	player = 0;
	exit = 0;
	collectible = 0;
	set_map_dimensions(game);
	if (!map)
	{
		ft_printf("Error: Map is empty\n");
		return (1);
	}
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
				player++;
			else if (map[y][x] == 'E')
				exit++;
			else if (map[y][x] == 'C')
				collectible++;
			if (map[y][x] != '1' && map[y][x] != '0' && map[y][x] != 'P' &&
				map[y][x] != 'E' && map[y][x] != 'C')
			{
				ft_printf("Error: Invalid character in map\n");
				return (1);
			}
			x++;
		}
		y++;
	}
	if (player != 1 || exit != 1 || collectible < 1)
	{
		ft_printf("Error: Invalid number of players, exit or collectibles\n");
		return (1);
	}
	game->map.collectible_count = collectible;
	if (((check_columns(map) == 1) || (border_check(map) == 1)))
		return (1);
ft_printf("Map dimensions: %d rows x %d cols\n", game->map.rows, game->map.cols);
ft_printf("Total collectibles: %d\n", game->map.collectible_count);
	if (!map_reachable(game))
		return (ft_printf("Error: some elements unreachable\n"), 1);
	return (0);
}

void	collectible_exit_check(t_game *game)
{
	int	y;
	int	x;

	game->map.collectible_count = 0;
	game->exit_found = 0;
	y = 0;
	if (!game->map.map)
		error_exit("ERROR MAP NULL\n");
	game->map.collectible_count = 0;
	game->map.collected = 0;
	while (game->map.map[y])
	{
		x = 0;
		while (game->map.map[y][x])
		{
			if (game->map.map[y][x] == 'C')
				game->map.collectible_count++;
			else if (game->map.map[y][x] == 'E')
			{
				game->map.exit_x = x;
				game->map.exit_y = y;
			}
			x++;
		}
		y++;
	}
}

void	find_player_pos(char **map, t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
			{
				game->player.x = x;
				game->player.y = y;
			}
			x++;
		}
		y++;
	}
}
