/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_is_close.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 16:08:21 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 14:39:56 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	find_player_position(char **map, t_player *player)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
			{
				player->pos_x = (double)j + 0.5;
				player->pos_y = (double)i + 0.5;
				return ;
			}
			j++;
		}
		i++;
	}
}

static char	**copy_map(char **original)
{
	char	**copy;
	int		i;
	int		height;

	height = 0;
	while (original[height])
		height++;
	copy = malloc(sizeof(char *) * (height + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < height)
	{
		copy[i] = ft_strdup(original[i]);
		if (!copy[i])
		{
			ft_free_tab(copy);
			return (NULL);
		}
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

static int	is_out_of_bounds_or_space(char **map, int x, int y)
{
	int	height;

	height = 0;
	while (map[height])
		height++;
	if (y < 0 || y >= height)
		return (1);
	if (x < 0 || x >= (int)ft_strlen(map[y]))
		return (1);
	if (map[y][x] == ' ' || map[y][x] == '\t')
		return (1);
	return (0);
}

static int	flood_fill(char **map, int x, int y)
{
	if (is_out_of_bounds_or_space(map, x, y))
		return (0);
	if (map[y][x] == '1' || map[y][x] == 'V')
		return (1);
	if (map[y][x] != '0' && map[y][x] != 'N' && map[y][x] != 'S'
		&& map[y][x] != 'E' && map[y][x] != 'W')
		return (1);
	map[y][x] = 'V';
	if (!flood_fill(map, x + 1, y) || !flood_fill(map, x - 1, y)
		|| !flood_fill(map, x, y + 1) || !flood_fill(map, x, y - 1))
		return (0);
	return (1);
}

int	check_map_closure(char **map, t_player *player)
{
	char	**map_copy;
	int		result;

	if (!check_diagonal_holes(map))
		return (0);
	find_player_position(map, player);
	map_copy = copy_map(map);
	if (!map_copy)
	{
		write(2, "Error\nMemory allocation failed\n", 31);
		return (0);
	}
	result = flood_fill(map_copy, (int)player->pos_x, (int)player->pos_y);
	ft_free_tab(map_copy);
	if (!result)
	{
		write(2, "Error\nMap is not properly closed\n", 33);
		return (0);
	}
	return (1);
}
