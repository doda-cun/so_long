/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 19:23:53 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/27 20:15:35 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../libft/libft.h"
# include "../mlx/mlx.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

typedef struct s_map
{
    char    **map;
    int     rows;
    int     cols;
}   t_map;

typedef struct s_player
{
    int     x;
    int     y;
}   t_player;

typedef struct s_game
{
    void    *mlx;
    void    *win;
    t_map   map;
    t_player    player;
    void   *img_wall;
    void   *img_player;
    void   *img_exit;
    void   *img_collectible;
    void   *img_floor;
}   t_game;

char	**read_map(char *filename);
int		map_validation(char **map);
int		count_rows(char **str);
int		check_columns(char **map);
int		border_check(char **map);
void	free_map(char **map);
void	render_map(t_game *game);
void	load_textures(t_game *game);
void	free_textures(t_game *game);

#endif
