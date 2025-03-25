/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 17:22:31 by doda-cun          #+#    #+#             */
/*   Updated: 2025/03/25 20:12:18 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <mlx.h>

int main(void)
{
    void *mlx;
    void *mlx_win;

    mlx = mlx_init();
    if (!mlx)
        return (1);

    mlx_win = mlx_new_window(mlx, 800, 600, "so_long");
    if (!mlx_win)
        return (1);
    mlx_loop(mlx);
    return (0);
}
