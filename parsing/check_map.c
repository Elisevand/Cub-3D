/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:11:05 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 14:09:24 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	verif_extension(char *filename)
{
	int	len;

	if (!filename)
		return (0);
	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	if (ft_strncmp(filename + len - 4, ".cub", 4) != 0)
		return (0);
	return (1);
}

int	verif_file(char **av)
{
	int	fd;

	if (!verif_extension(av[1]))
		return (write(2, "Error\nInvalid file extension\n", 29), 0);
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		return (write(2, "Error\nCannot open file\n", 23), 0);
	close(fd);
	return (1);
}

int	verif_chars(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' && map[i][j] != 'N'
				&& map[i][j] != 'S' && map[i][j] != 'E' && map[i][j] != 'W'
				&& map[i][j] != '\t' && map[i][j] != ' ' && map[i][j] != '\n')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

static int	verif_init_player_position(char **map)
{
	int	i;
	int	j;
	int	player_count;

	i = 0;
	player_count = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
				player_count++;
			j++;
		}
		i++;
	}
	return (player_count == 1);
}

int	map_is_valid(char **map)
{
	if (!map)
		return (write(2, "Error\nMap is empty\n", 19), 0);
	if (!verif_chars(map))
		return (write(2, "Error\nInvalid characters in map\n", 32), 0);
	if (!verif_init_player_position(map))
		return (write(2, "Error\nWrong number of players\n", 30), 0);
	return (1);
}
