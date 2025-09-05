/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaehlee <jaehlee@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 15:31:17 by jaehlee           #+#    #+#             */
/*   Updated: 2025/08/30 15:01:00 by Gemini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static int	populate_map_rows(t_game *game, char *s)
{
	int	y;
	int	off;

	y = 0;
	off = 0;
	while (y < game->map.height)
	{
		game->map.map[y] = (char *)malloc(game->map.width + 1);
		if (!game->map.map[y])
		{
			free_rows(game->map.map, y);
			return (-1);
		}
		ft_memcpy(game->map.map[y], s + off, game->map.width);
		game->map.map[y][game->map.width] = '\0';
		off += game->map.width;
		y++;
	}
	game->map.map[y] = NULL;
	return (0);
}

int	make_map(t_game *game, char *s)
{
	if (!game || !s || game->map.width <= 0 || game->map.height <= 0)
	{
		free(s);
		return (-1);
	}
	game->map.map = (char **)malloc(sizeof(char *) * (game->map.height + 1));
	if (!game->map.map)
	{
		free(s);
		return (-1);
	}
	if (populate_map_rows(game, s) != 0)
	{
		free(s);
		return (-1);
	}
	free(s);
	return (0);
}

void	invalid_map(t_game *game, char *str)
{
	if (!game)
		return ;
	if (game->mlx)
	{
		destroy_images(game);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game->map.dfs_map)
		free_rows(game->map.dfs_map, game->map.height);
	if (game->map.map)
		free_rows(game->map.map, game->map.height);
	free(game);
	print_error(str);
}
