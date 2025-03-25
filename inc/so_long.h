/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 19:23:53 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/25 19:57:10 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

ifndef SO_LONG_H
# define SO_LONG_H

# include "../../libft/libft.h"
# include "../../minilibx-linux/mlx.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#innclude <math.h>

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


#endif