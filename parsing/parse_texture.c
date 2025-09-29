/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:59:44 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:00:41 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_texture_path(char *line, char **path)
{
	char	*trimmed;
	char	*space_pos;
	char	*end_pos;

	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	space_pos = trimmed + 2;
	if (*space_pos != ' ' && *space_pos != '\t')
		return (free(trimmed), 0);
	while (*space_pos == ' ' || *space_pos == '\t')
		space_pos++;
	if (!*space_pos)
		return (free(trimmed), 0);
	end_pos = space_pos + ft_strlen(space_pos) - 1;
	while (end_pos > space_pos && (*end_pos == ' ' || *end_pos == '\t'))
		end_pos--;
	*(end_pos + 1) = '\0';
	*path = ft_strdup(space_pos);
	free(trimmed);
	return (*path != NULL);
}

int	parse_north_south_texture(char *line, t_textures *textures,
		char *trimmed)
{
	if (ft_strncmp(trimmed, "NO", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
	{
		if (textures->north_set)
			return (write(2, "Error\nDuplicate north texture (NO)\n", 35), 0);
		if (!parse_texture_path(line, &textures->north))
			return (0);
		textures->north_set = 1;
	}
	else if (ft_strncmp(trimmed, "SO", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
	{
		if (textures->south_set)
			return (write(2, "Error\nDuplicate south texture (SO)\n", 35), 0);
		if (!parse_texture_path(line, &textures->south))
			return (0);
		textures->south_set = 1;
	}
	else
		return (-1);
	return (1);
}

int	parse_west_east_texture(char *line, t_textures *textures,
		char *trimmed)
{
	if (ft_strncmp(trimmed, "WE", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
	{
		if (textures->west_set)
			return (write(2, "Error\nDuplicate west texture (WE)\n", 34), 0);
		if (!parse_texture_path(line, &textures->west))
			return (0);
		textures->west_set = 1;
	}
	else if (ft_strncmp(trimmed, "EA", 2) == 0 && (trimmed[2] == ' '
			|| trimmed[2] == '\t'))
	{
		if (textures->east_set)
			return (write(2, "Error\nDuplicate east texture (EA)\n", 34), 0);
		if (!parse_texture_path(line, &textures->east))
			return (0);
		textures->east_set = 1;
	}
	else
		return (-1);
	return (1);
}

int	parse_texture_config(char *line, t_textures *textures)
{
	char	*trimmed;
	int		result;

	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	result = parse_north_south_texture(line, textures, trimmed);
	if (result == -1)
		result = parse_west_east_texture(line, textures, trimmed);
	if (result == -1)
	{
		write(2, "Error\nInvalid texture identifier\n", 33);
		result = 0;
	}
	free(trimmed);
	return (result);
}

int	parse_texture_lines(int fd, t_textures *textures)
{
	char	*line;

	line = get_next_line(fd);
	while (line != NULL)
	{
		if (!is_valid_config_line(line))
		{
			write(2, "Error\nInvalid configuration line: ", 34);
			write(2, line, ft_strlen(line));
			return (free(line), 0);
		}
		if (is_texture_line(line))
		{
			if (!parse_texture_config(line, textures))
				return (free(line), 0);
		}
		free(line);
		line = get_next_line(fd);
	}
	return (validate_all_textures_present(textures));
}
