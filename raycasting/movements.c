/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movements.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:09:01 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/16 16:44:47 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	can_move_to_position(t_game *game, int new_x, int new_y)
{
	int	old_x;
	int	old_y;

	old_x = (int)game->player.pos_x;
	old_y = (int)game->player.pos_y;
	if (new_x < 0 || new_x >= game->map.width)
		return (0);
	if (new_y < 0 || new_y >= game->map.height)
		return (0);
	if (game->map.map[new_y][new_x] == '1')
		return (0);
	if (game->map.map[old_y][new_x] == '1'
		&& game->map.map[new_y][old_x] == '1')
		return (0);
	return (1);
}

void	move_forward_backward(t_game *game, int direction)
{
	t_player	*p;
	double		next_x;
	double		next_y;
	int			new_x;
	int			new_y;

	p = &game->player;
	if (direction == 1)
	{
		next_x = p->pos_x + p->dir_x * p->move_speed;
		next_y = p->pos_y + p->dir_y * p->move_speed;
	}
	else
	{
		next_x = p->pos_x - p->dir_x * p->move_speed;
		next_y = p->pos_y - p->dir_y * p->move_speed;
	}
	new_x = (int)next_x;
	new_y = (int)next_y;
	if (can_move_to_position(game, new_x, new_y))
	{
		p->pos_x = next_x;
		p->pos_y = next_y;
	}
}

void	compute_strafe_vector(t_player *p, int direction, double *x, double *y)
{
	if (direction == 1)
	{
		*x = -p->dir_y;
		*y = p->dir_x;
	}
	else
	{
		*x = p->dir_y;
		*y = -p->dir_x;
	}
}

void	move_right_left(t_game *game, t_player *p, int direction)
{
	double	next_x;
	double	next_y;
	int		new_x;
	int		new_y;
	double	vector[2];

	compute_strafe_vector(p, direction, &vector[0], &vector[1]);
	next_x = p->pos_x + vector[0] * p->move_speed / 2.0;
	next_y = p->pos_y + vector[1] * p->move_speed / 2.0;
	new_x = (int)next_x;
	new_y = (int)next_y;
	if (can_move_to_position(game, new_x, new_y))
	{
		p->pos_x = next_x;
		p->pos_y = next_y;
	}
}

int	key_press(int keycode, t_game *game)
{
	t_player	*p;

	p = &game->player;
	if (keycode == KEY_ESC)
	{
		cleanup_all(game);
		exit(0);
	}
	if (keycode == KEY_W)
		move_forward_backward(game, 1);
	if (keycode == KEY_S)
		move_forward_backward(game, -1);
	if (keycode == KEY_D)
		move_right_left(game, &game->player, 1);
	if (keycode == KEY_A)
		move_right_left(game, &game->player, -1);
	if (keycode == KEY_RIGHT_ARROW)
		rotate_left(p);
	if (keycode == KEY_LEFT_ARROW)
		rotate_right(p);
	return (0);
}
