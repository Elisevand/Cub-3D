/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movements_rotate.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 16:14:03 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/16 16:15:36 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	rotate_left(t_player *p)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = p->dir_x;
	p->dir_x = p->dir_x * cos(p->rot_speed) - p->dir_y * sin(p->rot_speed);
	p->dir_y = old_dir_x * sin(p->rot_speed) + p->dir_y * cos(p->rot_speed);
	old_plane_x = p->plane_x;
	p->plane_x = p->plane_x * cos(p->rot_speed) - p->plane_y
		* sin(p->rot_speed);
	p->plane_y = old_plane_x * sin(p->rot_speed) + p->plane_y
		* cos(p->rot_speed);
}

void	rotate_right(t_player *p)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = p->dir_x;
	p->dir_x = p->dir_x * cos(-p->rot_speed) - p->dir_y * sin(-p->rot_speed);
	p->dir_y = old_dir_x * sin(-p->rot_speed) + p->dir_y * cos(-p->rot_speed);
	old_plane_x = p->plane_x;
	p->plane_x = p->plane_x * cos(-p->rot_speed) - p->plane_y
		* sin(-p->rot_speed);
	p->plane_y = old_plane_x * sin(-p->rot_speed) + p->plane_y
		* cos(-p->rot_speed);
}
