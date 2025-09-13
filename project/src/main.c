/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaehlee <jaehlee@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 20:59:34 by jaehlee           #+#    #+#             */
/*   Updated: 2025/08/19 20:59:34 by jaehlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	set_player_pos(t_game *game)
{
	if (!game)
		return ;
	game->player.pos_x = game->map.p_start_x;
	game->player.pos_y = game->map.p_start_y;
}

static void	game_set(t_game *game)
{
	if (!game)
		return ;
	set_player_pos(game);
	make_win(game);
	setting_img(game);
}

static void	free_game(t_game *game)
{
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
	print_error("Invalid map file");
}

int	main(int argc, char *argv[])
{
	t_game	*game;

	if (argc != 2)
		return (0);
	game = malloc(sizeof(t_game));
	if (!game)
		print_error("Malloc Error");
	if (init_game(game, argv) == -1)
	{
		free(game);
		print_error("Init Error\n");
	}
	if (make_map(game, map_read(game)) != 0)
		free_game(game);
	if (map_check(game) == -1)
		free_game(game);
	game_set(game);
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, PRESS_EXIT, 0, exit_game, game);
	mlx_loop(game->mlx);
	exit_game(game);
	return (0);
}
