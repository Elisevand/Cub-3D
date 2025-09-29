/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 16:52:48 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/17 12:07:29 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_dir(t_player *player, char dir)
{
	if (dir == 'N' || dir == 'S')
		player->dir_x = 0;
	else if (dir == 'E')
		player->dir_x = 1;
	else if (dir == 'W')
		player->dir_x = -1;
	if (dir == 'N')
		player->dir_y = -1;
	else if (dir == 'S')
		player->dir_y = 1;
	else
		player->dir_y = 0;
}

static void	set_plane(t_player *player, char dir)
{
	if (dir == 'N')
	{
		player->plane_x = 0.8;
		player->plane_y = 0;
	}
	else if (dir == 'S')
	{
		player->plane_x = -0.8;
		player->plane_y = 0;
	}
	else if (dir == 'E')
	{
		player->plane_x = 0;
		player->plane_y = 0.8;
	}
	else if (dir == 'W')
	{
		player->plane_x = 0;
		player->plane_y = -0.8;
	}
}

void	init_player_from_map(t_player *player, t_map *map_data)
{
	player->pos_x = (double)map_data->player_start_x + 0.5;
	player->pos_y = (double)map_data->player_start_y + 0.5;
	set_dir(player, map_data->player_dir);
	set_plane(player, map_data->player_dir);
	player->move_speed = 0.043;
	player->rot_speed = 0.025;
}

static int	handle_init_error(char ***map, t_textures *textures)
{
	if (map && *map)
	{
		ft_free_tab(*map);
		*map = NULL;
	}
	if (textures)
		free_textures(textures);
	return (0);
}

int	initialize_game(int ac, char **av, t_game *game, char ***map)
{
	t_textures	textures;
	t_config	config;

	ft_memset(game, 0, sizeof(t_game));
	if (ac != 2)
	{
		write(2, "Error\nUsage: ./cub3D <map.cub>\n", 31);
		return (0);
	}
	if (!verif_file(av) || !validate_file_format(av[1])
		|| !validate_textures_config(av[1], &textures))
		return (handle_init_error(NULL, NULL));
	game->textures = textures;
	if (!get_colors_config(av[1], &config))
		return (handle_init_error(NULL, &game->textures));
	game->config = config;
	if (!read_and_parse_map(av[1], map))
		return (handle_init_error(NULL, &game->textures));
	if (!map_is_valid(*map))
		return (handle_init_error(map, &game->textures));
	init_map_data(&game->map, *map);
	if (!check_map_closure(*map, &game->player))
		return (handle_init_error(map, &game->textures));
	init_player_from_map(&game->player, &game->map);
	return (1);
}
