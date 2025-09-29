/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 17:40:19 by evan-dro          #+#    #+#             */
/*   Updated: 2025/06/16 17:43:19 by evan-dro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	clean_textures(t_game *game, t_texture *tex)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (tex[i].img)
		{
			mlx_destroy_image(game->data.mlx, tex[i].img);
			tex[i].img = NULL;
			tex[i].pixels = NULL;
		}
		i++;
	}
}
