/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 12:40:47 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:23:06 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_empty_line_tex(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

int	check_texture_file_exists(char *path)
{
	int	fd;

	if (!path)
		return (0);
	if (!check_texture_extension(path))
	{
		write(2, "Error\nTexture must be .xpm: ", 28);
		write(2, path, ft_strlen(path));
		write(2, "\n", 1);
		return (0);
	}
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		write(2, "Error\nTexture file not found: ", 30);
		write(2, path, ft_strlen(path));
		write(2, "\n", 1);
		return (0);
	}
	close(fd);
	return (1);
}

int	is_texture_line(char *line)
{
	char	*trimmed;
	int		result;

	if (is_empty_line_tex(line))
		return (0);
	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	result = ((ft_strncmp(trimmed, "NO", 2) == 0 && (trimmed[2] == ' '
					|| trimmed[2] == '\t')) || (ft_strncmp(trimmed, "SO",
					2) == 0 && (trimmed[2] == ' ' || trimmed[2] == '\t'))
			|| (ft_strncmp(trimmed, "WE", 2) == 0 && (trimmed[2] == ' '
					|| trimmed[2] == '\t')) || (ft_strncmp(trimmed, "EA",
					2) == 0 && (trimmed[2] == ' ' || trimmed[2] == '\t')));
	free(trimmed);
	return (result);
}

int	validate_textures_config(char *filename, t_textures *textures)
{
	int	fd;
	int	result;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	ft_memset(textures, 0, sizeof(t_textures));
	result = parse_texture_lines(fd, textures);
	close(fd);
	if (!result)
	{
		free_textures(textures);
		return (0);
	}
	return (1);
}

int	is_valid_config_line(char *line)
{
	char	*trimmed;

	if (is_empty_line_tex(line))
		return (1);
	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	if ((ft_strncmp(trimmed, "NO", 2) == 0 && (trimmed[2] == ' '
				|| trimmed[2] == '\t')) || (ft_strncmp(trimmed, "SO", 2) == 0
			&& (trimmed[2] == ' ' || trimmed[2] == '\t'))
		|| (ft_strncmp(trimmed, "WE", 2) == 0 && (trimmed[2] == ' '
				|| trimmed[2] == '\t')) || (ft_strncmp(trimmed, "EA", 2) == 0
			&& (trimmed[2] == ' ' || trimmed[2] == '\t')))
		return (free(trimmed), 1);
	if ((ft_strncmp(trimmed, "F", 1) == 0 && (trimmed[1] == ' '
				|| trimmed[1] == '\t')) || (ft_strncmp(trimmed, "C", 1) == 0
			&& (trimmed[1] == ' ' || trimmed[1] == '\t')))
		return (free(trimmed), 1);
	if (is_map_line_check(line))
		return (free(trimmed), 1);
	free(trimmed);
	return (0);
}
