/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_texture2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:56:50 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 14:58:21 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_textures(t_textures *textures)
{
	if (textures->north)
		free(textures->north);
	if (textures->south)
		free(textures->south);
	if (textures->west)
		free(textures->west);
	if (textures->east)
		free(textures->east);
	ft_memset(textures, 0, sizeof(t_textures));
}

static int	check_north_texture_uniqueness(t_textures *textures)
{
	if (ft_strcmp(textures->north, textures->south) == 0)
	{
		write(2, "Error\nNorth and South textures are identical\n", 45);
		return (0);
	}
	if (ft_strcmp(textures->north, textures->west) == 0)
	{
		write(2, "Error\nNorth and West textures are identical\n", 44);
		return (0);
	}
	if (ft_strcmp(textures->north, textures->east) == 0)
	{
		write(2, "Error\nNorth and East textures are identical\n", 44);
		return (0);
	}
	return (1);
}

static int	check_textures_uniqueness(t_textures *textures)
{
	if (!check_north_texture_uniqueness(textures))
		return (0);
	if (ft_strcmp(textures->south, textures->west) == 0)
	{
		write(2, "Error\nSouth and West textures are identical\n", 44);
		return (0);
	}
	if (ft_strcmp(textures->south, textures->east) == 0)
	{
		write(2, "Error\nSouth and East textures are identical\n", 44);
		return (0);
	}
	if (ft_strcmp(textures->west, textures->east) == 0)
	{
		write(2, "Error\nWest and East textures are identical\n", 43);
		return (0);
	}
	return (1);
}

int	validate_all_textures_present(t_textures *textures)
{
	if (!textures->north_set)
		return (write(2, "Error\nMissing north texture (NO)\n", 33), 0);
	if (!textures->south_set)
		return (write(2, "Error\nMissing south texture (SO)\n", 33), 0);
	if (!textures->west_set)
		return (write(2, "Error\nMissing west texture (WE)\n", 32), 0);
	if (!textures->east_set)
		return (write(2, "Error\nMissing east texture (EA)\n", 32), 0);
	if (!check_texture_file_exists(textures->north))
		return (0);
	if (!check_texture_file_exists(textures->south))
		return (0);
	if (!check_texture_file_exists(textures->west))
		return (0);
	if (!check_texture_file_exists(textures->east))
		return (0);
	return (check_textures_uniqueness(textures));
}

int	check_texture_extension(char *path)
{
	int	len;

	if (!path)
		return (0);
	len = ft_strlen(path);
	if (len < 4)
		return (0);
	if (ft_strncmp(path + len - 4, ".xpm", 4) != 0)
		return (0);
	return (1);
}
