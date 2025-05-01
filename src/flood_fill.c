/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:48:35 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/01 20:11:01 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	**copy_map(char **original, int rows)
{
	char	**copy;
	int		i;

	copy = malloc(sizeof(char *) * (rows + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < rows)
	{
		copy[i] = ft_strdup(original[i]);
		if (!copy[i])
		{
			while (i-- > 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

void	flood_fill(char **map, int x, int y, t_game *game)
{
	if (y < 0 || x < 0 || y >= game-> map.rows || x >= game->map.cols)
		return ;
	ft_printf("  Cell contains: '%c'\n", map[y][x]);

	if (map[y][x] == '1' || map[y][x] == 'V')
	{
        ft_printf("Blocked or visited (%d,%d)\n", x, y);
        return;
    }
	if (map[y][x] == 'C')
	{
		game->collected_in_flood++;
		ft_printf("Found collectible at (%d,%d), total now: %d\n", x, y, game->collected_in_flood);
    }
	if (map[y][x] == 'E')
		game->exit_found = 1;
	map[y][x] = 'V';
	ft_printf("  Marked (%d,%d) as visited\n", x, y);

	flood_fill(map, x + 1, y, game); //right
	flood_fill(map, x - 1, y, game); //left
	flood_fill(map, x, y + 1, game); //down;
	flood_fill(map, x, y - 1, game); //up
}

void print_actual_map(t_game *game)
{
    ft_printf("Actual map content:\n");
    for (int y = 0; y < game->map.rows; y++) {
        ft_printf("%s\n", game->map.map[y]);
    }
}

int	map_reachable(t_game *game)
{
	char	**map_copy;

	print_actual_map(game);
	map_copy = copy_map(game-> map.map, game-> map.rows);
	if (!map_copy)
	{
		ft_printf("Malloc failed during copy\n");
		return (0);
	}
	game->collected_in_flood = 0;
	game->exit_found = 0;
	ft_printf("Debug: Starting flood fill at position (%d,%d)\n",
		game->player.x, game->player.y);
	ft_printf("Debug: Need to find %d collectibles\n",
		game->map.collectible_count);
	flood_fill(map_copy, game->player.x, game->player.y, game);
	ft_printf("Debug: Found %d/%d collectibles\n",
		game->collected_in_flood, game->map.collectible_count);
	ft_printf("Debug: Exit found: %d\n", game->exit_found);
	free_map(map_copy);
	if (game->collected_in_flood != game->map.collectible_count
		|| !game->exit_found)
		return (0);
	return (1);
}

