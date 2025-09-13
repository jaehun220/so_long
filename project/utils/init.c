/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaehlee <jaehlee@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:58:16 by jaehlee           #+#    #+#             */
/*   Updated: 2025/09/13 15:24:46 by jaehlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	init_map(t_game *game)
{
	if (!game)
		return (-1);
	game->map.map = NULL;
	game->map.c_count = 0;
	game->map.e_count = 0;
	game->map.p_count = 0;
	game->map.height = 0;
	game->map.width = 0;
	game->map.p_start_x = -1;
	game->map.p_start_y = -1;
	return (0);
}

t_img	init_img(t_game *game, char *path)
{
	t_img	img;

	img.img_ptr = NULL;
	img.path = (char *)path;
	img.width = 0;
	img.height = 0;
	if (!game || !game->mlx || !path)
		return (img);
	img.img_ptr = mlx_xpm_file_to_image(game->mlx, path,
			&img.width, &img.height);
	return (img);
}

int	init_imgs(t_game *game)
{
	if (!game)
		return (-1);
	game->cat_img = init_img(game, "assets/imgs/cat.xpm");
	game->box_cat_img = init_img(game, "assets/imgs/box_cat.xpm");
	game->close_door = init_img(game, "assets/imgs/close_door.xpm");
	game->open_door = init_img(game, "assets/imgs/open_door.xpm");
	game->fish = init_img(game, "assets/imgs/fish.xpm");
	game->tile = init_img(game, "assets/imgs/tile.xpm");
	game->wall = init_img(game, "assets/imgs/wall.xpm");
	if (!game->cat_img.img_ptr || !game->box_cat_img.img_ptr
		|| !game->close_door.img_ptr || !game->open_door.img_ptr
		|| !game->fish.img_ptr || !game->tile.img_ptr
		|| !game->wall.img_ptr)
	{
		destroy_images(game);
		return (-1);
	}
	return (0);
}

int	init_p(t_game *game)
{
	if (!game)
		return (-1);
	game->player.c_count = 0;
	game->player.move_count = 0;
	game->player.pos_x = -1;
	game->player.pos_y = -1;
	game->player.on_exit = 0;
	return (0);
}

int	init_game(t_game *game, char **argv)
{
	if (!game || !argv || !argv[1])
		return (-1);
	ft_bzero(game, sizeof(t_game));
	game->mlx = mlx_init();
	if (!game->mlx)
		return (-1);
	game->fd = open(argv[1], O_RDONLY);
	if (game->fd < 0)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		return (-1);
	}
	if (init_map(game) == -1 || init_p(game) == -1 || init_imgs(game) == -1)
	{
		if (game->mlx)
		{
			mlx_destroy_display(game->mlx);
			free(game->mlx);
		}
		close(game->fd);
		return (-1);
	}
	game->win = NULL;
	return (0);
}
