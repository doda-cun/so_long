/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 16:33:13 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/26 20:45:00 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

// 1 open the .ber FILE
// 2 read the content using get_next_line
// 3 store the map in a 2d array  char map
// 4 validate the map (check for valid characters, walls, collectibles..)
// 5. return the map


char	**read_map(char *filename)
{
	int		fd;
	char	*line;
	char	*map_lines;
	char	**map;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_printf("Error: File couldn't open\n");
		return (NULL);
	}
	map_lines = get_next_line(fd);
	//line = get_next_line(fd);
	while ((line = get_next_line(fd)))
	{

		map_lines = ft_strjoin(map_lines, line);
		free(line);
	}
	close(fd);
	map = ft_split(map_lines, '\n');
	free (map_lines);
	return (map);
}

int	map_validation(char **map)
{
	int		player;
	int		exit;
	char	*row;
	char	**og_map;

	og_map = map;
	player = 0;
	exit = 0;
	while (*map)
	{
		printf("entering loop\n");
		row = *map;
		printf("here in loop\n");
		while (row && *row)
		{
			if (*row == 'P')
				player++;
			else if (*row == 'E')
				exit++;
			row++;
		}
		map++;
	}
	ft_printf("exiting loop\n");
	printf("here\n");
	if (player > 1 || exit > 1)
	{
		ft_printf("Error: Duplicates in map found\n");
		return (1);
	}
	if (((check_columns(og_map) == 1) || (border_check(og_map) == 1)))
		return (1);
	printf("did we reach here?\n");
	return (0);
}
