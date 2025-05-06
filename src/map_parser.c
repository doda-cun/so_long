/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 16:33:13 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/06 20:16:23 by doda-cun         ###   ########.fr       */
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
	char	*map_lines;
	char	**map;

	map_lines = read_map_lines(filename);
	if (!map_lines)
		return (NULL);
	map = ft_split(map_lines, '\n');
	free (map_lines);
	if (!map)
	{
		ft_printf("Error in split\n");
		return (NULL);
	}
	find_player_pos(map, game);
	game->map.map = map;
	collectible_exit_check(game);
	return (map);
}

int	map_validation(char **map, t_game *game)
{
	int		player;
	int		exit;
	int		collectible;

	player = 0;
	exit = 0;
	collectible = 0;
	if (!map)
		return (ft_printf("Error: Map is empty\n"), 1);
	if (((check_columns(map) == 1) || (border_check(map) == 1)))
		return (1);
	set_map_dimensions(game);
	if (!count_elements(map, &player, &exit, &collectible))
		return (ft_printf("Error: Invalid charcater in map\n"), 1);
	if (player != 1 || exit != 1 || collectible < 1)
	{
		ft_printf("Error: Invalid number of players, exit or collectibles\n");
		return (1);
	}
	game->map.collectible_count = collectible;
	ft_printf("Total collectibles: %d\n", game->map.collectible_count);
	if (!map_reachable(game))
		return (ft_printf("Error: some elements unreachable\n"), 1);
	return (0);
}

void	collectible_exit_check(t_game *game)
{
	int	y;
	int	x;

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
