/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diagonal_close.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:39:18 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:13:40 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_edge_position(int i, int j, int height, char **map)
{
	return (i == 0 || i == height - 2 || j == 0 || j >= (int)ft_strlen(map[i])
		- 2 || j >= (int)ft_strlen(map[i + 1]) - 2);
}

static int	has_space_in_square(char tl, char tr, char bl, char br)
{
	return (tl == ' ' || tl == '\t' || tr == ' ' || tr == '\t' || bl == ' '
		|| bl == '\t' || br == ' ' || br == '\t');
}

static int	check_diagonal_pattern(char tl, char tr, char bl, char br)
{
	if (is_walkable_char(tl) && is_walkable_char(br) && tr == '1' && bl == '1')
	{
		write(2, "Error\nMap is not properly closed\n", 33);
		return (0);
	}
	if (is_walkable_char(tr) && is_walkable_char(bl) && tl == '1' && br == '1')
	{
		write(2, "Error\nMap is not properly closed\n", 33);
		return (0);
	}
	return (1);
}

static int	check_square_at_position(char **map, int i, int j, int height)
{
	char	tl;
	char	tr;
	char	bl;
	char	br;
	int		is_edge;

	tl = map[i][j];
	tr = map[i][j + 1];
	bl = map[i + 1][j];
	br = map[i + 1][j + 1];
	is_edge = is_edge_position(i, j, height, map);
	if (is_edge || has_space_in_square(tl, tr, bl, br))
	{
		if (!check_diagonal_pattern(tl, tr, bl, br))
			return (0);
	}
	return (1);
}

int	check_diagonal_holes(char **map)
{
	int	i;
	int	j;
	int	height;

	height = get_map_height(map);
	i = 0;
	while (i < height - 1)
	{
		j = 0;
		while (j < (int)ft_strlen(map[i]) - 1 && j < (int)ft_strlen(map[i + 1])
			- 1)
		{
			if (!check_square_at_position(map, i, j, height))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}
