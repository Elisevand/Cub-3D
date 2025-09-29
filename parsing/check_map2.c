/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:14:25 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:18:51 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_line_format(char *line, int *map_started, int fd)
{
	if (*map_started)
	{
		if (!is_empty_line_tex(line) && !is_map_line_check(line))
		{
			write(2, "Error\nInvalid line after map start: ", 37);
			write(2, line, ft_strlen(line));
			close(fd);
			return (0);
		}
	}
	else
	{
		if (!is_empty_line_tex(line) && !is_valid_config_line(line))
		{
			write(2, "Error\nInvalid configuration line: ", 34);
			write(2, line, ft_strlen(line));
			close(fd);
			return (0);
		}
		if (is_map_line_check(line))
			*map_started = 1;
	}
	return (1);
}

int	validate_file_format(char *filename)
{
	int		fd;
	char	*line;
	int		map_started;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	map_started = 0;
	line = get_next_line(fd);
	while (line != NULL)
	{
		if (!validate_line_format(line, &map_started, fd))
			return (free(line), 0);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (1);
}

int	is_valid_rgb_number(char *str)
{
	int		i;
	int		num;
	char	*trimmed;

	if (!str || !str[0])
		return (0);
	trimmed = ft_strtrim(str, " \t");
	if (!trimmed || !trimmed[0])
		return (free(trimmed), 0);
	i = 0;
	while (trimmed[i])
	{
		if (trimmed[i] < '0' || trimmed[i] > '9')
			return (free(trimmed), 0);
		i++;
	}
	if (i > 3)
		return (free(trimmed), 0);
	num = ft_atoi(trimmed);
	free(trimmed);
	return (num >= 0 && num <= 255);
}

int	is_walkable_char(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W' || c == ' '
		|| c == '\t');
}

int	is_map_line(char *line)
{
	int	i;
	int	has_map_char;

	if (!line)
		return (0);
	i = 0;
	has_map_char = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] == '1' || line[i] == '0' || line[i] == 'N' || line[i] == 'S'
			|| line[i] == 'E' || line[i] == 'W')
			has_map_char = 1;
		else if (line[i] != ' ' && line[i] != '\t')
			return (0);
		i++;
	}
	return (has_map_char);
}
