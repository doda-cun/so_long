/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 10:28:43 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/06 20:12:13 by doda-cun         ###   ########.fr       */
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
			mlx_put_image_to_window(game->mlx, game->win, game->img_floor,
				x * 64, y * 64);
			img = get_tile_img(game, game->map.map[y][x]);
			mlx_put_image_to_window(game->mlx, game->win, img, x * 64, y * 64);
			x++;
		}
		y++;
	}
}

void	*get_tile_img(t_game *game, char tile)
{
	if (tile == '1')
		return (game->img_wall);
	else if (tile == 'P')
		return (game->img_player);
	else if (tile == 'E')
		return (game->img_exit);
	else if (tile == 'C')
		return (game->img_collectible);
	if (tile != '0')
        ft_printf("Warning: Unknown tile '%c'\n", tile);
	return (game->img_floor);
}
