/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncapellu <ncapellu@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 15:28:45 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 15:04:49 by ncapellu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

char	*get_next_line(int fd)
{
	char	*buffer;
	char	*line;
	int		i;
	int		bytes_read;

	buffer = malloc(10000);
	if (!buffer)
		return (NULL);
	i = 0;
	bytes_read = read(fd, &buffer[i], 1);
	while (bytes_read > 0)
	{
		if (buffer[i] == '\n')
		{
			i++;
			break ;
		}
		i++;
		bytes_read = read(fd, &buffer[i], 1);
	}
	if (bytes_read <= 0 && i == 0)
		return (free(buffer), NULL);
	buffer[i] = '\0';
	line = ft_strdup(buffer);
	return (free(buffer), line);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	if (!s1 || !s2)
		return (-1);
	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	is_empty_line(char *line)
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

int	is_map_line_check(char *line)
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
