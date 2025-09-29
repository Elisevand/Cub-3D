/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 15:01:03 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/17 11:59:15 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_ray	*compute_distances(t_ray *ray, double camera_x)
{
	ray->dir_x_ray = ray->dir_x + ray->plane_x * camera_x;
	ray->dir_y_ray = ray->dir_y + ray->plane_y * camera_x;
	ray->map_x = (int)(ray->pos_x);
	ray->map_y = (int)(ray->pos_y);
	if (ray->dir_x_ray == 0)
		ray->incr_dist_x = 1e30;
	else
		ray->incr_dist_x = fabs(1.0 / ray->dir_x_ray);
	if (ray->dir_y_ray == 0)
		ray->incr_dist_y = 1e30;
	else
		ray->incr_dist_y = fabs(1.0 / ray->dir_y_ray);
	return (ray);
}

t_ray	*compute_side_dist(t_ray *ray)
{
	if (ray->dir_x_ray < 0)
	{
		ray->grid_dir_x = -1;
		ray->total_side_d_x = (ray->pos_x - ray->map_x) * ray->incr_dist_x;
	}
	else
	{
		ray->grid_dir_x = 1;
		ray->total_side_d_x = (ray->map_x + 1.0 - ray->pos_x)
			* ray->incr_dist_x;
	}
	if (ray->dir_y_ray < 0)
	{
		ray->grid_dir_y = -1;
		ray->total_side_d_y = (ray->pos_y - ray->map_y) * ray->incr_dist_y;
	}
	else
	{
		ray->grid_dir_y = 1;
		ray->total_side_d_y = (ray->map_y + 1.0 - ray->pos_y)
			* ray->incr_dist_y;
	}
	return (ray);
}

t_ray	*dda(t_game *game, t_ray *ray)
{
	ray->hit = 0;
	while (ray->hit == 0)
	{
		if (ray->total_side_d_x < ray->total_side_d_y)
		{
			ray->total_side_d_x += ray->incr_dist_x;
			ray->map_x += ray->grid_dir_x;
			ray->side = 0;
		}
		else
		{
			ray->total_side_d_y += ray->incr_dist_y;
			ray->map_y += ray->grid_dir_y;
			ray->side = 1;
		}
		if (ray->map_y < 0 || ray->map_y >= game->map.height || ray->map_x < 0
			|| ray->map_x >= (int)ft_strlen(game->map.map[ray->map_y]))
		{
			ray->hit = 1;
			break ;
		}
		if (game->map.map[ray->map_y][ray->map_x] == '1')
			ray->hit = 1;
	}
	return (ray);
}

t_ray	*compute_draw(t_ray *ray)
{
	double	dist;

	if (ray->side == 0)
		dist = ray->total_side_d_x - ray->incr_dist_x;
	else
		dist = ray->total_side_d_y - ray->incr_dist_y;
	ray->perp_dist = dist;
	if (ray->perp_dist <= 0.001)
		ray->perp_dist = 0.001;
	ray->line_height = (int)(WIN_HEIGHT / ray->perp_dist);
	if (ray->line_height > WIN_HEIGHT * 10)
		ray->line_height = WIN_HEIGHT * 10;
	ray->draw_start = -ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
	return (ray);
}

void	cast_single_ray(t_game *game, t_ray *ray, int x)
{
	double	camera_x;
	int		tex_x;

	camera_x = 2.0 * x / WIN_WIDTH - 1.0;
	ray = compute_distances(ray, camera_x);
	ray = compute_side_dist(ray);
	ray = dda(game, ray);
	ray = compute_draw(ray);
	if (ray->side == 0)
	{
		if (ray->dir_x_ray > 0)
			ray->tex_num = EAST;
		else
			ray->tex_num = WEST;
	}
	else
	{
		if (ray->dir_y_ray > 0)
			ray->tex_num = SOUTH;
		else
			ray->tex_num = NORTH;
	}
	tex_x = compute_texture(ray);
	draw_texture(game, ray, tex_x, x);
}
