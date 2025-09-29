/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 15:23:24 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/17 12:59:52 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	handle_map_line_validation(char *line, int found_empty_line)
{
	if (found_empty_line && is_map_line(line))
		return (write(2, "Error\nMap fragmented with empty lines\n", 38), 0);
	if (!is_map_line(line))
		return (write(2, "Error\nInvalid content after map start\n", 38), 0);
	return (1);
}

static int	process_map_line(char *line, char **map, int *i, int *found_empty)
{
	int	len;

	if (is_empty_or_whitespace(line))
	{
		*found_empty = 1;
		return (1);
	}
	if (!handle_map_line_validation(line, *found_empty))
		return (0);
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	if (ft_strlen(line) > 0)
	{
		map[*i] = line;
		(*i)++;
		*found_empty = 0;
		return (2);
	}
	return (1);
}

static int	parse_file_lines(int fd, char **map, int *vars)
{
	char	*line;
	int		result;

	line = get_next_line(fd);
	while (line != NULL)
	{
		if (!vars[1] && is_map_line(line))
			vars[1] = 1;
		if (vars[1])
		{
			result = process_map_line(line, map, &vars[0], &vars[2]);
			if (result == 0)
			{
				free(line);
				map[vars[0]] = NULL;
				return (ft_free_tab(map), 0);
			}
			if (result == 1)
				free(line);
		}
		else
			free(line);
		line = get_next_line(fd);
	}
	return (1);
}

static char	**read_map_from_file(char *filename)
{
	int		fd;
	char	**map;
	int		vars[3];

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	map = malloc(sizeof(char *) * 5000);
	if (!map)
		return (NULL);
	vars[0] = 0;
	vars[1] = 0;
	vars[2] = 0;
	if (!parse_file_lines(fd, map, vars))
	{
		close(fd);
		return (NULL);
	}
	map[vars[0]] = NULL;
	close(fd);
	return (map);
}

int	read_and_parse_map(char *filename, char ***map_ptr)
{
	char	**map;

	map = read_map_from_file(filename);
	if (!map)
		return (0);
	*map_ptr = map;
	return (1);
}
