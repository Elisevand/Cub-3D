/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:33:33 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/17 11:58:44 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "libft/includes/libft.h"
# include "minilibx-linux/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define WIN_WIDTH 1920
# define WIN_HEIGHT 1080

# define TEX_W 1024
# define TEX_H 1024
# define NORTH 0
# define SOUTH 1
# define EAST 2
# define WEST 3

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_ESC 65307
# define KEY_Q 113
# define KEY_R 114
# define KEY_LEFT_ARROW 65361
# define KEY_UP_ARROW 65362
# define KEY_RIGHT_ARROW 65363
# define KEY_DOWN_ARROW 65364

typedef struct s_data
{
	void		*mlx;
	void		*win;
}				t_data;

typedef struct s_rgb
{
	int			r;
	int			g;
	int			b;
}				t_rgb;

typedef struct s_img
{
	void		*img;
	char		*addr;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
}				t_img;

typedef struct s_texture
{
	void		*img;
	int			*pixels;
	int			width;
	int			height;
}				t_texture;

typedef struct s_textures
{
	char		*north;
	char		*south;
	char		*west;
	char		*east;
	int			north_set;
	int			south_set;
	int			west_set;
	int			east_set;
}				t_textures;

typedef struct s_config
{
	int			floor_color[3];
	int			floor_color_valid;
	int			ceiling_color[3];
	int			ceiling_color_valid;
	int			floor_set;
	int			ceiling_set;
}				t_config;

typedef struct s_player
{
	double		pos_x;
	double		pos_y;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	double		move_speed;
	double		rot_speed;
}				t_player;

typedef struct s_map
{
	char		**map;
	int			width;
	int			height;
	char		player_dir;
	int			player_start_x;
	int			player_start_y;
}				t_map;

typedef struct s_ray
{
	double		pos_x;
	double		pos_y;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	double		dir_x_ray;
	double		dir_y_ray;
	int			map_x;
	int			map_y;
	int			grid_dir_x;
	int			grid_dir_y;
	double		incr_dist_x;
	double		incr_dist_y;
	double		total_side_d_x;
	double		total_side_d_y;
	int			hit;
	int			side;
	double		perp_dist;
	int			line_height;
	int			draw_start;
	int			draw_end;
	int			tex_num;
}				t_ray;

typedef struct s_game
{
	t_data		data;
	t_img		img;
	t_player	player;
	t_texture	texture[4];
	t_textures	textures;
	t_config	config;
	t_map		map;
	double		time;
	double		old_time;
}				t_game;

void			init_mlx(t_data *data);
void			cleanup_exit(t_data *data);

void			ft_free_tab(char **tab);
char			*get_next_line(int fd);
int				ft_strcmp(const char *s1, const char *s2);
int				is_empty_line(char *line);
int				is_map_line_check(char *line);
int				is_map_line(char *line);
int				get_map_width(char **map);
int				get_map_height(char **map);
void			init_map_data(t_map *map_data, char **map);
int				count_commas(char *str);
int				is_empty_or_whitespace(char *line);

int				verif_file(char **av);
int				verif_chars(char **map);
int				map_is_valid(char **map);
int				check_map_closure(char **map, t_player *player);
int				check_diagonal_holes(char **map);
int				is_walkable_char(char c);

int				read_and_parse_map(char *filename, char ***map_ptr);
int				validate_file_format(char *filename);

int				parse_floor_color(char *line, int *r, int *g, int *b);
int				parse_ceiling_color(char *line, int *r, int *g, int *b);
int				parse_rgb_values(char *rgb_str, int *r, int *g, int *b);
int				parse_color_line(char *line, char identifier, t_rgb *color);
int				parse_color_lines(int fd, t_config *config);
int				get_colors_config(char *filename, t_config *config);
int				is_color_config_line(char *line);
int				parse_config_colors(char *line, t_config *config);
int				is_valid_rgb_number(char *str);

int				validate_textures_config(char *filename, t_textures *textures);
int				is_empty_line_tex(char *line);
int				is_texture_line(char *line);
void			free_textures(t_textures *textures);
int				validate_all_textures_present(t_textures *textures);
int				check_texture_extension(char *path);
int				check_texture_file_exists(char *path);
int				is_valid_config_line(char *line);
int				parse_texture_lines(int fd, t_textures *textures);
int				parse_texture_config(char *line, t_textures *textures);
int				parse_texture_path(char *line, char **path);

int				key_press(int keycode, t_game *game);
void			rotate_left(t_player *p);
void			rotate_right(t_player *p);

void			raycasting(t_game *game);
double			get_ticks(void);
t_ray			*compute_distances(t_ray *ray, double camera_x);
t_ray			*compute_side_dist(t_ray *ray);
t_ray			*dda(t_game *game, t_ray *ray);
t_ray			*compute_draw(t_ray *ray);
void			cast_single_ray(t_game *game, t_ray *ray, int x);

int				load_textures(t_game *game, t_texture *tex);
void			my_mlx_pixel_put(t_img *img, int x, int y, int color);
int				compute_texture(t_ray *ray);
void			draw_texture(t_game *game, t_ray *ray, int tex_x, int x);
void			load_floor_ceiling_colors(t_game *game);

void			cleanup_textures(t_game *game);
void			clean_textures(t_game *game, t_texture *tex);
void			cleanup_map(t_game *game);
void			cleanup_mlx(t_game *game);
void			cleanup_all(t_game *game);

void			init_player_from_map(t_player *player, t_map *map_data);
int				initialize_game(int ac, char **av, t_game *game, char ***map);

#endif