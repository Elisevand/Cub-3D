/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 15:31:36 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/16 17:44:27 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	cleanup_textures(t_game *game)
{
	clean_textures(game, game->texture);
	if (game->textures.north)
	{
		free(game->textures.north);
		game->textures.north = NULL;
	}
	if (game->textures.south)
	{
		free(game->textures.south);
		game->textures.south = NULL;
	}
	if (game->textures.east)
	{
		free(game->textures.east);
		game->textures.east = NULL;
	}
	if (game->textures.west)
	{
		free(game->textures.west);
		game->textures.west = NULL;
	}
}

void	cleanup_map(t_game *game)
{
	if (game->map.map)
		ft_free_tab(game->map.map);
}

void	cleanup_mlx(t_game *game)
{
	if (game->data.win && game->data.mlx)
		mlx_destroy_window(game->data.mlx, game->data.win);
	if (game->data.mlx)
	{
		mlx_destroy_display(game->data.mlx);
		free(game->data.mlx);
	}
	game->data.win = NULL;
	game->data.mlx = NULL;
}

void	cleanup_all(t_game *game)
{
	cleanup_textures(game);
	cleanup_map(game);
	cleanup_mlx(game);
}
