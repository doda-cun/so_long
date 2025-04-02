/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 18:18:23 by doda-cun          #+#    #+#             */
/*   Updated: 2025/04/02 19:27:48 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	load_textures(t_game *game)
{
	int width;
	int height;

	game->img_wall = mlx_xpm_file_to_image(game->mlx, "assets/wall.xpm",
			&width, &height);
	if (game-> img_wall == NULL)
	{
		ft_printf("Error: failed to load wall\n");
		exit (1);
	}
	game->img_floor = mlx_xpm_file_to_image(game->mlx, "assets/floor.xpm",
			&width, &height);
	if (game->img_floor == NULL)
	{
		ft_printf("Error: failed to load floor\n");
		exit (1);
	}
	game->img_player = mlx_xpm_file_to_image(game->mlx, "assets/player.xpm",
			&width, &height);
	if (game->img_player == NULL)
	{
		ft_printf("Error: failed to load player\n");
		exit (1);
	}
	game->img_exit = mlx_xpm_file_to_image(game->mlx, "assets/exit.xpm",
			&width, &height);
	if (game->img_exit == NULL)
	{
		ft_printf("Error: failed to load exit\n");
		exit (1);
	}
	game->img_collectible = mlx_xpm_file_to_image(game->mlx,
			"assets/collectible.xpm", &width, &height);
	if (game->img_collectible == NULL)
	{
		ft_printf("Error: failed to load collectible\n");
		exit (1);
	}
	if (!game->img_wall || !game->img_floor || !game->img_player ||
		!game->img_exit || !game->img_collectible)
	{
		ft_printf("Error: Failure loading textures\n");
		exit (1);
	}
}

void	free_textures(t_game *game)
{
	mlx_destroy_image(game->mlx, game->img_wall);
	mlx_destroy_image(game->mlx, game->img_floor);
	mlx_destroy_image(game->mlx, game->img_player);
	mlx_destroy_image(game->mlx, game->img_exit);
	mlx_destroy_image(game->mlx, game->img_collectible);
}
