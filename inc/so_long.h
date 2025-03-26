/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 19:23:53 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/26 20:08:26 by doda-cun         ###   ########.fr       */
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

char	**read_map(char *filename);
int		map_validation(char **map);
int		count_rows(char **str);
int		check_columns(char **map);
int		border_check(char **map);
void	free_map(char **map);

#endif
