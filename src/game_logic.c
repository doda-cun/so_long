/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_logic.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 18:20:53 by doda-cun          #+#    #+#             */
/*   Updated: 2025/04/01 20:18:28 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_player(t_game *game, int new_x, int new_y)
{
	printf("Old pos: (%d, %d) → New pos: (%d, %d)\n",
           game->player.x, game->player.y, new_x, new_y);
	printf("Collectibles: %d/%d\n",
			game->map.collected, game->map.collectible_count);
	if (new_x < 0 || new_x >= game->map.cols || new_y < 0 || new_y >= game->map.rows)
		return ;
	printf("Target position (%d, %d): %c\n", new_x, new_y, game->map.map[new_y][new_x]);
	if (game->map.map[new_y][new_x] == '1')
	{
		ft_printf("You cannot move through walls!\n");
		return ;
	}
	if (game->map.map[new_y][new_x] == 'E')
	{
		if (game->map.collected == game->map.collectible_count)
		{
			ft_printf("You have all collectibles!\n");
			exit(0);
		}
		else
		{
			ft_printf("You need %d more itmes to exit!\n", game->map.collectible_count - game->map.collected);
			return;
		}
	}
	if (game->map.map[new_y][new_x] == 'C')
	{
		game->map.collected++;
		game->map.map[new_y][new_x] = '0';
		ft_printf("You collected an item!\n");
	}
	printf("Moving player from (%d, %d) to (%d, %d)\n", game->player.x, game->player.y, new_x, new_y);
	game->map.map[game->player.y][game->player.x] = '0';
	game->map.map[new_y][new_x] = 'P';
	game->player.x = new_x;
	game->player.y = new_y;
	printf("Player moved to (%d, %d)\n", game->player.x, game->player.y);
	mlx_clear_window(game->mlx, game->win);
	printf("map rendering...\n");
	render_map(game);
}


int ft_keypress(int key, t_game *game)
{
printf("Key pressed: %d\n", key);
	if (key == KEY_W)
		move_player(game, game->player.x, game->player.y - 1);
	else if (key == KEY_S)
		move_player(game, game->player.x, game->player.y + 1);
	else if (key == KEY_A)
		move_player(game, game->player.x - 1, game->player.y);
	else if (key == KEY_D)
		move_player(game, game->player.x + 1, game->player.y);
	else if (key == KEY_ESC)
	{
		mlx_destroy_window(game->mlx, game->win);
		free_map(game->map.map);
		free_textures(game);
		free(game->mlx);
		exit(0);
	}
	return (0);
}
