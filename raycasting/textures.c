/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 13:31:37 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/17 11:58:44 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

int	load_textures(t_game *game, t_texture *tex)
{
	int	bpp;
	int	size_line;
	int	endian;

	tex[NORTH].img = mlx_xpm_file_to_image(game->data.mlx, game->textures.north,
			&tex[NORTH].width, &tex[NORTH].height);
	tex[SOUTH].img = mlx_xpm_file_to_image(game->data.mlx, game->textures.south,
			&tex[SOUTH].width, &tex[SOUTH].height);
	tex[EAST].img = mlx_xpm_file_to_image(game->data.mlx, game->textures.east,
			&tex[EAST].width, &tex[EAST].height);
	tex[WEST].img = mlx_xpm_file_to_image(game->data.mlx, game->textures.west,
			&tex[WEST].width, &tex[WEST].height);
	if (!tex[NORTH].img || !tex[SOUTH].img || !tex[EAST].img || !tex[WEST].img)
		return (clean_textures(game, tex), 0);
	tex[NORTH].pixels = (int *)mlx_get_data_addr(tex[NORTH].img, &bpp,
			&size_line, &endian);
	tex[SOUTH].pixels = (int *)mlx_get_data_addr(tex[SOUTH].img, &bpp,
			&size_line, &endian);
	tex[EAST].pixels = (int *)mlx_get_data_addr(tex[EAST].img, &bpp, &size_line,
			&endian);
	tex[WEST].pixels = (int *)mlx_get_data_addr(tex[WEST].img, &bpp, &size_line,
			&endian);
	return (1);
}

int	compute_texture(t_ray *ray)
{
	double	wall_x;
	int		tex_x;

	if (ray->side == 0)
		wall_x = ray->pos_y + ray->perp_dist * ray->dir_y_ray;
	else
		wall_x = ray->pos_x + ray->perp_dist * ray->dir_x_ray;
	wall_x = wall_x - floor(wall_x);
	tex_x = (int)(wall_x * TEX_W);
	if (ray->side == 0 && ray->dir_x_ray > 0)
		tex_x = TEX_W - tex_x - 1;
	if (ray->side == 1 && ray->dir_y_ray < 0)
		tex_x = TEX_W - tex_x - 1;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= TEX_W)
		tex_x = TEX_W - 1;
	return (tex_x);
}

void	draw_texture(t_game *game, t_ray *ray, int tex_x, int x)
{
	double		tex_pos;
	int			y;
	int			tex_y;
	int			color;
	t_texture	*tex;

	tex = &game->texture[ray->tex_num];
	y = 0;
	tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2)
		* (double)tex->height / ray->line_height;
	while (y < ray->draw_start && y < WIN_HEIGHT)
		my_mlx_pixel_put(&game->img, x, y++, game->config.ceiling_color_valid);
	while (y <= ray->draw_end && y <= WIN_HEIGHT)
	{
		tex_y = (int)tex_pos & (tex->height - 1);
		tex_pos += (double)tex->height / ray->line_height;
		color = tex->pixels[tex_y * tex->width + tex_x];
		my_mlx_pixel_put(&game->img, x, y++, color);
	}
	while (y < WIN_HEIGHT)
		my_mlx_pixel_put(&game->img, x, y++, game->config.floor_color_valid);
}

void	load_floor_ceiling_colors(t_game *game)
{
	game->config.floor_color_valid = (game->config.floor_color[0] << 16)
		| (game->config.floor_color[1] << 8) | game->config.floor_color[2];
	game->config.ceiling_color_valid = (game->config.ceiling_color[0] << 16)
		| (game->config.ceiling_color[1] << 8) | game->config.ceiling_color[2];
}
