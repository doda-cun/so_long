/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 10:28:43 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/01 19:06:35 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_map(t_game *game)
{
	int		x;
	int		y;
	void	*img;


	y = 0;
	while (y < game->map.rows)
	{
		x = 0;
		while (x < game->map.cols)
		{
			mlx_put_image_to_window(game->mlx, game->win, game->img_floor, x * 64, y * 64);
			img = game->img_floor;
			if (game->map.map[y][x] == '1')
				img = game->img_wall;
			else if (game->map.map[y][x] == 'P')
				img = game->img_player;
			else if (game->map.map[y][x] == 'E')
				img = game->img_exit;
			else if (game->map.map[y][x] == 'C')
				img = game->img_collectible;
			mlx_put_image_to_window(game->mlx, game->win, img, x * 64, y * 64);
			x++;
		}
		y++;
	}
	game->textures_loaded = 1;
}
