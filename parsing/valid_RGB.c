/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_RGB.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 17:44:09 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:12:55 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	trim_and_assign_rgb(char **values, int *r, int *g, int *b)
{
	char	*trimmed_r;
	char	*trimmed_g;
	char	*trimmed_b;
	int		result;

	trimmed_r = ft_strtrim(values[0], " \t");
	trimmed_g = ft_strtrim(values[1], " \t");
	trimmed_b = ft_strtrim(values[2], " \t");
	result = (trimmed_r && trimmed_g && trimmed_b);
	if (result)
	{
		*r = ft_atoi(trimmed_r);
		*g = ft_atoi(trimmed_g);
		*b = ft_atoi(trimmed_b);
	}
	if (trimmed_r)
		free(trimmed_r);
	if (trimmed_g)
		free(trimmed_g);
	if (trimmed_b)
		free(trimmed_b);
	return (result);
}

static int	validate_and_assign_rgb(char **values, int *r, int *g, int *b)
{
	if (!is_valid_rgb_number(values[0]))
		return (0);
	if (!is_valid_rgb_number(values[1]))
		return (0);
	if (!is_valid_rgb_number(values[2]))
		return (0);
	return (trim_and_assign_rgb(values, r, g, b));
}

int	parse_rgb_values(char *rgb_str, int *r, int *g, int *b)
{
	char	**values;
	int		result;

	if (count_commas(rgb_str) != 2)
		return (0);
	values = ft_split(rgb_str, ',');
	if (!values || !values[0] || !values[1] || !values[2] || values[3])
	{
		ft_free_tab(values);
		return (0);
	}
	result = validate_and_assign_rgb(values, r, g, b);
	ft_free_tab(values);
	return (result);
}

int	parse_floor_color(char *line, int *r, int *g, int *b)
{
	t_rgb	color;

	if (!parse_color_line(line, 'F', &color))
		return (write(2, "Error\nInvalid floor color format\n", 33), 0);
	*r = color.r;
	*g = color.g;
	*b = color.b;
	return (1);
}

int	parse_ceiling_color(char *line, int *r, int *g, int *b)
{
	t_rgb	color;

	if (!parse_color_line(line, 'C', &color))
		return (write(2, "Error\nInvalid ceiling color format\n", 35), 0);
	*r = color.r;
	*g = color.g;
	*b = color.b;
	return (1);
}
