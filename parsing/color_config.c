/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:53:19 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 14:55:37 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_color_config_line(char *line)
{
	char	*trimmed;
	int		result;

	if (is_empty_line(line))
		return (0);
	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	result = ((ft_strncmp(trimmed, "F", 1) == 0 && (trimmed[1] == ' '
					|| trimmed[1] == '\t')) || (ft_strncmp(trimmed, "C", 1) == 0
				&& (trimmed[1] == ' ' || trimmed[1] == '\t')));
	free(trimmed);
	return (result);
}

int	parse_floor_config(char *line, t_config *config)
{
	if (config->floor_set)
	{
		write(2, "Error\nDuplicate floor color (F)\n", 32);
		return (0);
	}
	if (!parse_floor_color(line, &config->floor_color[0],
			&config->floor_color[1], &config->floor_color[2]))
		return (0);
	config->floor_set = 1;
	return (1);
}

int	parse_ceiling_config(char *line, t_config *config)
{
	if (config->ceiling_set)
	{
		write(2, "Error\nDuplicate ceiling color (C)\n", 34);
		return (0);
	}
	if (!parse_ceiling_color(line, &config->ceiling_color[0],
			&config->ceiling_color[1], &config->ceiling_color[2]))
		return (0);
	config->ceiling_set = 1;
	return (1);
}

int	parse_config_colors(char *line, t_config *config)
{
	char	*trimmed;
	int		result;

	trimmed = ft_strtrim(line, " \t\n");
	if (!trimmed)
		return (0);
	if (ft_strncmp(trimmed, "F", 1) == 0 && (trimmed[1] == ' '
			|| trimmed[1] == '\t'))
		result = parse_floor_config(line, config);
	else if (ft_strncmp(trimmed, "C", 1) == 0 && (trimmed[1] == ' '
			|| trimmed[1] == '\t'))
		result = parse_ceiling_config(line, config);
	else
	{
		write(2, "Error\nInvalid color identifier\n", 31);
		result = 0;
	}
	free(trimmed);
	return (result);
}

int	validate_cf_config(char *filename, t_config *config)
{
	int	fd;
	int	result;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	ft_memset(&config, 0, sizeof(t_config));
	result = parse_color_lines(fd, config);
	close(fd);
	if (!result)
		return (0);
	return (1);
}
