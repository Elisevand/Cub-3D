/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 18:05:44 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:24:53 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_invalid_color_line(char *line)
{
	char	*trimmed;
	int		len;

	if (is_empty_line(line))
		return (0);
	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	len = ft_strlen(trimmed);
	if (len >= 1)
	{
		if ((trimmed[0] == 'F' || trimmed[0] == 'C'))
		{
			if (len == 1 || (len >= 2 && trimmed[1] != ' '
					&& trimmed[1] != '\t'))
			{
				free(trimmed);
				return (1);
			}
		}
	}
	free(trimmed);
	return (0);
}

int	parse_color_line(char *line, char identifier, t_rgb *color)
{
	char	*trimmed;
	char	*space_pos;
	int		result;

	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	if (trimmed[0] != identifier || (trimmed[1] != ' ' && trimmed[1] != '\t'))
		return (free(trimmed), 0);
	space_pos = trimmed + 1;
	while (*space_pos == ' ' || *space_pos == '\t')
		space_pos++;
	if (!*space_pos)
		return (free(trimmed), 0);
	result = parse_rgb_values(space_pos, &color->r, &color->g, &color->b);
	free(trimmed);
	return (result);
}

static int	process_single_line(char *line, t_config *config)
{
	if (!is_valid_config_line(line))
	{
		write(2, "Error\nInvalid configuration line: ", 34);
		write(2, line, ft_strlen(line));
		return (0);
	}
	if (is_color_config_line(line))
	{
		if (!parse_config_colors(line, config))
			return (0);
	}
	else if (!is_empty_line(line) && is_map_line_check(line))
		return (2);
	return (1);
}

int	parse_color_lines(int fd, t_config *config)
{
	char	*line;
	int		result;

	line = get_next_line(fd);
	while (line != NULL)
	{
		result = process_single_line(line, config);
		if (result == 0)
			return (free(line), 0);
		if (result == 2)
			return (free(line), 1);
		free(line);
		line = get_next_line(fd);
	}
	if (!config->floor_set)
		return (write(2, "Error\nMissing floor color (F)\n", 30), 0);
	if (!config->ceiling_set)
		return (write(2, "Error\nMissing ceiling color (C)\n", 32), 0);
	return (1);
}

int	get_colors_config(char *filename, t_config *config)
{
	int	fd;
	int	result;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	ft_memset(config, 0, sizeof(t_config));
	result = parse_color_lines(fd, config);
	close(fd);
	return (result);
}
