/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 17:22:31 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/26 20:50:27 by doda-cun         ###   ########.fr       */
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
	char	*filename;
	char		**map;

	if (argc != 2)
	{
		ft_printf("Error: too many arguments");
		return (1);
	}
	filename = argv[1];
	map = read_map(filename);
	if (map_validation(map) == 0)
		ft_printf("Map is valid and processed\n");
	else if (map_validation(map) == 1)
		ft_printf("Map is invalid\n");
	free_map(map);
	return(0);
}
