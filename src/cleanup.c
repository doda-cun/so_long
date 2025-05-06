/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 17:19:41 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/06 20:53:46 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_map(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

int	win_close(t_game *game)
{
	free_map(game->map.map);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	clean_exit(game);
	return (0);
}

int	clean_exit(t_game *game)
{
	if (!game)
		return (0);
	if (game->mlx && game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx && game->textures_loaded)
		free_textures(game);
	if (game-> mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->map.map)
	{
		free_map(game->map.map);
		game->map.map = NULL;
	}
	exit(0);
	return (0);
}

void	error_exit(char *message)
{
	ft_printf("%s", message);
	exit(EXIT_FAILURE);
}
