/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 17:32:47 by doda-cun          #+#    #+#             */
/*   Updated: 2025/04/28 20:49:49 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	count_rows(char **str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	check_columns(char **map)
{
	size_t	length;
	int	i;

	i = 0;
	length = ft_strlen(map[0]);
	while (map[i])
	{
		if ((ft_strlen(map[i])) != length)
		{
			ft_printf("Map is not a rectangle\n");
			return (1);
		}
		i++;
	}
	return (length);

}

int	border_check(char **map)
{
	int	i;
	int	j;
	int	row_length;
	int	last_row;

	row_length = ft_strlen(map[0]);
	i = 0;
	j = 0;
	last_row = count_rows(map);

	while (j < row_length)
	{
		if (map[0][j] != '1' || map[last_row - 1][j] != '1')
		{
			ft_printf("Error: Map not enclosed by walls\n");
			return (1);
		}
		j++;
	}
	while (i < last_row)
	{
		if (map[i][0] != '1' || map[i][row_length - 1] != '1')
		{
			ft_printf(" Error: Map not surrounded by walls\n");
			return (1);
		}
		i++;
	}

	return (0);
}

void	set_map_dimensions(t_game *game)
{
	game->map.rows = count_rows(game->map.map);
	game->map.cols = ft_strlen(game->map.map[0]);
	ft_printf("Set map dimensions to: %d rows x %d cols\n",
		game->map.rows, game->map.cols);
}
