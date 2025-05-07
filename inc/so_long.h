/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 19:23:53 by doda-cun          #+#    #+#             */
/*   Updated: 2025/05/07 17:05:26 by doda-cun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../libft/libft.h"
# include "../mlx_linux/mlx.h"
# include "../mlx_os/mlx.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <math.h>

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_ESC 65307

typedef struct s_map
{
	char	**map;
	int		rows;
	int		cols;
	int		collected;
	int		collectible_count;
	int		exit_x;
	int		exit_y;
}	t_map;

typedef struct s_player
{
	int	x;
	int	y;
}	t_player;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_map		map;
	t_player	player;
	void		*img_wall;
	void		*img_player;
	void		*img_exit;
	void		*img_collectible;
	void		*img_floor;
	int			move_count;
	int			textures_loaded;
	int			collected_in_flood;
	int			exit_found;
}	t_game;

char	**read_map(char *filename, t_game *game);
int		map_validation(char **map, t_game *game);
int		count_rows(char **str);
int		check_columns(char **map);
int		border_check(char **map);
void	free_map(char **map);
void	render_map(t_game *game);
void	load_textures(t_game *game);
void	free_textures(t_game *game);
void	move_player(t_game *game, int new_x, int new_y);
int		ft_keypress(int key, t_game *game);
int		win_close(t_game *game);
void	collectible_exit_check(t_game *game);
int		clean_exit(t_game *game);
void	error_exit(char *message);
char	**copy_map(char **original, int rows);
void	flood_fill(char **map, int x, int y, t_game *game);
int		map_reachable(t_game *game);
void	find_player_pos(char **map, t_game *game);
void	set_map_dimensions(t_game *game);
int		is_wall(t_game *game, int x, int y);
int		handle_exit(t_game *game, int x, int y);
void	init_game(t_game *game, char *filename);
char	*read_map_lines(char *filename);
int		count_elements(char **map, int *player, int *exit, int *collectible);
int		is_valid_char(char c);
void	*get_tile_img(t_game *game, char tile);

#endif
