/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 17:22:31 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/27 20:19:07 by doda-cun         ###   ########.fr       */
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
	char		**map;

	if (argc != 2)
	{
		ft_printf("Error: too many arguments");
		return (1);
	}
	game.mlx = mlx_init();
	if(game.mlx == NULL)
	{
		ft_printf("Error: failed to initialized minilibx\n");
		return 1;
	}
	filename = argv[1];
	map = read_map(filename);
	if (map_validation(map) != 0)
	{
		ft_printf("Map is invalid\n");
		free_map(map);
		return(1);
	}
	game.map.cols = check_columns(map);
	game.map.rows = count_rows(map);
	game.map.map = map;
	load_textures(&game);
	game.win = mlx_new_window(game.mlx, 800, 600, "So_long");
	render_map(&game);
	mlx_loop(game.mlx);
	free_map(map);
	return(0);



	return(0);
}
