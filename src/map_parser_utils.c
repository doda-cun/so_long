/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 18:33:11 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/06 20:19:58 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	*read_map_lines(char *filename)
{
	int		fd;
	char	*line;
	char	*map_lines;
	char	*temp;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (perror("Error: File couldn't open\n"), NULL);
	map_lines = get_next_line(fd);
	line = get_next_line(fd);
	while (line != NULL)
	{
		temp = ft_strjoin(map_lines, line);
		free (map_lines);
		free(line);
		if (!temp)
		{
			close(fd);
			return (NULL);
		}
		map_lines = temp;
		line = get_next_line(fd);
	}
	close (fd);
	return (map_lines);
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

int	count_elements(char **map, int *player, int *exit, int *collectible)
{
	int	x;
	int	y;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (!is_valid_char(map[y][x]))
				return (0);
			if (map[y][x] == 'P')
				(*player)++;
			else if (map[y][x] == 'E')
				(*exit)++;
			else if (map[y][x] == 'C')
				(*collectible)++;
			x++;
		}
		y++;
	}
	return (1);
}

int	is_valid_char(char c)
{
	return (c == '1' || c == '0' || c == 'P' || c == 'E' || c == 'C');
}
