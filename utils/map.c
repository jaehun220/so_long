/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaehlee <jaehlee@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 15:31:17 by jaehlee           #+#    #+#             */
/*   Updated: 2025/08/21 15:31:17 by jaehlee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static char	*join_and_free(char *s1, const char *s2)
{
	char	*res;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (s1);
	res = ft_strjoin(s1, s2);
	free(s1);
	return (res);
}

static int	consume_line(t_game *g, const char *raw, char **acc)
{
	char	*ln;
	int		w;

	ln = dup_no_nl(raw);
	if (!ln)
		return (-1);
	w = (int)ft_strlen(ln);
	if (g->map.width < 0)
		g->map.width = w;
	else if (w != g->map.width)
		return (free(ln), -1);
	*acc = join_and_free(*acc, ln);
	free(ln);
	if (!*acc)
		return (-1);
	g->map.height++;
	return (0);
}

char	*map_read(t_game *game)
{
	char	*raw;
	char	*acc;

	if (!game || game->fd < 0)
		return (NULL);
	game->map.width = -1;
	game->map.height = 0;
	acc = NULL;
	raw = get_next_line(game->fd);
	while (raw)
	{
		if (consume_line(game, raw, &acc) != 0)
			return (free(raw), free(acc), NULL);
		free(raw);
		raw = get_next_line(game->fd);
	}
	if (game->map.width <= 0 || game->map.height <= 0)
		return (free(acc), NULL);
	if (ft_strlen(acc) != (game->map.width * game->map.height))
		return (free(acc), NULL);
	return (acc);
}

int	make_map(t_game *game, char *s)
{
	int		off;
	int		y;

	if (!game || !s || game->map.width <= 0 || game->map.height <= 0)
		return (-1);
	game->map.map = (char **)malloc(sizeof(char *) * (game->map.height + 1));
	if (!game->map.map)
		return (-1);
	y = 0;
	off = 0;
	while (y < game->map.height)
	{
		game->map.map[y] = (char *)malloc(game->map.width + 1);
		if (!game->map.map[y])
			return ((void)free_rows(game->map.map, y), free(s), -1);
		ft_memcpy(game->map.map[y], s + off, game->map.width);
		game->map.map[y][game->map.width] = '\0';
		off += game->map.width;
		y++;
	}
	game->map.map[y] = NULL;
	free(s);
	return (0);
}
