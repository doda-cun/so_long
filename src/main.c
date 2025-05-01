/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 17:22:31 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/01 20:22:11 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;
	char	*filename;

	if (argc != 2)
		error_exit("Error: too many arguments.\n");
	ft_memset(&game, 0, sizeof(t_game));
	game.mlx = mlx_init();
	if (game.mlx == NULL)
		error_exit("Error: failed to initialized minilibx.\n");
	filename = argv[1];
	game.map.map = read_map(filename, &game);
	if (map_validation(game.map.map, &game) != 0)
	{
		ft_printf("Map is invalid\n");
		clean_exit(&game);
		return (1);
	}
	game.map.cols = check_columns(game.map.map);
	game.map.rows = count_rows(game.map.map);
	load_textures(&game);
	game.win = mlx_new_window(game.mlx, game.map.cols * 64,
			game.map.rows * 64, "So_long");
	render_map(&game);
	mlx_key_hook(game.win, ft_keypress, &game);
	mlx_hook(game.win, 17, 0, clean_exit, &game);
	game.move_count = 0;
	mlx_loop(game.mlx);
	return (0);
}
