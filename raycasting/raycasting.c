/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 17:01:06 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/17 11:58:44 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	get_ticks(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000.0 + tv.tv_usec / 1000.0);
}

t_ray	init_ray2(t_ray ray)
{
	ray.draw_start = 0;
	ray.draw_end = 0;
	return (ray);
}

t_ray	init_ray(t_game *game)
{
	t_ray	ray;

	ray.pos_x = game->player.pos_x;
	ray.pos_y = game->player.pos_y;
	ray.dir_x = game->player.dir_x;
	ray.dir_y = game->player.dir_y;
	ray.plane_x = game->player.plane_x;
	ray.plane_y = game->player.plane_y;
	ray.dir_x_ray = 0;
	ray.dir_y_ray = 0;
	ray.map_x = 0;
	ray.map_y = 0;
	ray.total_side_d_x = 0;
	ray.total_side_d_y = 0;
	ray.incr_dist_x = 0;
	ray.incr_dist_y = 0;
	ray.grid_dir_x = 0;
	ray.grid_dir_y = 0;
	ray.hit = 0;
	ray.side = 0;
	ray.perp_dist = 0;
	ray.tex_num = 0;
	ray.line_height = 0;
	return (init_ray2(ray));
}

void	raycasting(t_game *game)
{
	t_img	img;
	t_ray	ray;
	int		x;
	double	frame_time;

	x = 0;
	frame_time = (game->time - game->old_time) / 1000.0;
	ray = init_ray(game);
	img.img = mlx_new_image(game->data.mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!img.img)
		return ;
	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length,
			&img.endian);
	game->img = img;
	while (x < WIN_WIDTH)
		cast_single_ray(game, &ray, x++);
	mlx_put_image_to_window(game->data.mlx, game->data.win, img.img, 0, 0);
	mlx_destroy_image(game->data.mlx, img.img);
	game->old_time = game->time;
	game->time = get_ticks();
	game->player.move_speed = frame_time * 7;
	game->player.rot_speed = frame_time * 1;
}
