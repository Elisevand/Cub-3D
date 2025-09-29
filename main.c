/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 15:32:31 by ncapellu          #+#    #+#             */
/*   Updated: 2025/06/16 16:53:07 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_window(t_game *game)
{
	cleanup_all(game);
	exit(0);
	return (0);
}

int	main(int ac, char **av)
{
	t_game	game;
	char	**map;

	if (!initialize_game(ac, av, &game, &map))
		return (1);
	init_mlx(&game.data);
	game.time = get_ticks();
	game.old_time = 0;
	if (!load_textures(&game, game.texture))
	{
		write(2, "Error: failed to load textures\n", 31);
		ft_free_tab(map);
		free_textures(&game.textures);
		return (1);
	}
	load_floor_ceiling_colors(&game);
	mlx_hook(game.data.win, 2, 1L << 0, key_press, &game);
	mlx_hook(game.data.win, 17, 1L << 17, close_window, &game);
	mlx_key_hook(game.data.win, key_press, &game);
	mlx_loop_hook(game.data.mlx, (int (*)(void *))raycasting, &game);
	mlx_loop(game.data.mlx);
	ft_free_tab(map);
	free_textures(&game.textures);
	cleanup_all(&game);
	return (0);
}
