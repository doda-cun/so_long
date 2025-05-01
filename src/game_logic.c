/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_logic.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 18:20:53 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/01 19:19:01 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_player(t_game *game, int new_x, int new_y)
{
	ft_printf("Collectibles: %d/%d\n",
		game->map.collected, game->map.collectible_count);
	if (new_x < 0 || new_x >= game->map.cols
		|| new_y < 0 || new_y >= game->map.rows)
		return ;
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
			ft_printf("You need %d more items to exit!\n",
				game->map.collectible_count - game->map.collected);
			return ;
		}
	}
	if (game->map.map[new_y][new_x] == 'C')
	{
		game->map.collected++;
		game->map.map[new_y][new_x] = '0';
		ft_printf("You collected an item!\n");
	}
	game->map.map[game->player.y][game->player.x] = '0';
	game->map.map[new_y][new_x] = 'P';
	game->player.x = new_x;
	game->player.y = new_y;
	game->move_count++;
	ft_printf("Moves: %d\n", game->move_count);
	mlx_clear_window(game->mlx, game->win);
	render_map(game);
}


int	ft_keypress(int key, t_game *game)
{
	ft_printf("Key pressed: %d\n", key);
	if (key == KEY_W)
		move_player(game, game->player.x, game->player.y - 1);
	else if (key == KEY_S)
		move_player(game, game->player.x, game->player.y + 1);
	else if (key == KEY_A)
		move_player(game, game->player.x - 1, game->player.y);
	else if (key == KEY_D)
		move_player(game, game->player.x + 1, game->player.y);
	else if (key == KEY_ESC)
		clean_exit(game);
	return (0);
}

// void	ft_exit_control(t_game *game)
// {
// 	printf("entering exit check\n");
// 	if (game->map.map[game->player.y][game->player.x] == 'E')
// 	{
// 		printf("here in loop");
// 		if (game->map.collected == game->map.collectible_count)
// 		{
// 			ft_printf("You have all collectibles!\n");
// 			exit(0);
// 		}
// 		else
// 		{
// 			ft_printf("You need %d more itmes to exit!\n",
// 				game->map.collectible_count - game->map.collected);
// 			return ;
// 		}
// 	}
// }
