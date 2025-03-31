/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 17:22:31 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/31 21:07:10 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

// int main(void)
// {
//     void *mlx;
//     void *mlx_win;

//     mlx = mlx_init();
//     if (!mlx)
//         return (1);

//     mlx_win = mlx_new_window(mlx, 800, 600, "so_long");
//     if (!mlx_win)
//         return (1);
//     mlx_loop(mlx);
//     return (0);
// }

int	main(int argc, char **argv)
{
	t_game	game;
	char	*filename;

	if (argc != 2)
	{
		ft_printf("Error: too many arguments");
		return (1);
	}
	ft_memset(&game, 0, sizeof(t_game));
	game.mlx = mlx_init();
	if(game.mlx == NULL)
	{
		ft_printf("Error: failed to initialized minilibx\n");
		return 1;
	}
	filename = argv[1];
	game.map.map = read_map(filename, &game);
	if (map_validation(game.map.map) != 0)
	{
		ft_printf("Map is invalid\n");
		free_map(game.map.map);
		return(1);
	}
	game.map.cols = check_columns(game.map.map);
	game.map.rows = count_rows(game.map.map);
	load_textures(&game);
	game.win = mlx_new_window(game.mlx, game.map.cols * 64, game.map.rows * 64, "So_long");
	render_map(&game);
	mlx_hook(game.win, 2, 1L << 0, ft_keypress, &game);
	mlx_hook(game.win, 17, 0, ft_keypress, &game);
	mlx_loop(game.mlx);
	free_map(game.map.map);
	return(0);

}
