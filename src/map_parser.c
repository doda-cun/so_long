/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 16:33:13 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/31 21:23:02 by doda-cun         ###   ########.fr       */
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
	char 	*temp;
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
	//line = get_next_line(fd);
	while ((line = get_next_line(fd)))
	{

		temp = ft_strjoin(map_lines, line);
		free(map_lines);
		map_lines = temp;
		free(line);
		if(!map_lines)
			return (NULL);
	}
	close(fd);
	map = ft_split(map_lines, '\n');
	free (map_lines);
	y = 0;
	while(map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
			{
				game->player.x = x;
				game->player.y = y;
				//game->map.map[y][x] = '0';
			}
			x++;
		}
		y++;
	}

	return (map);
}

int	map_validation(char **map)
{
	int		player;
	int		exit;
	int		y;
	int		x;

	y = 0;
	player = 0;
	exit = 0;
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
	if (player != 1 || exit != 1)
	{
		ft_printf("Error: Duplicates in map found\n");
		return (1);
	}
	if (((check_columns(map) == 1) || (border_check(map) == 1)))
		return (1);
	return (0);
}
