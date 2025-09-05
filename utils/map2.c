/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaehlee <jaehlee@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 15:00:00 by Gemini            #+#    #+#             */
/*   Updated: 2025/08/30 21:03:46 by jaehlee          ###   ########.fr       */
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

static void	cleanup_gnl(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}

static int	read_lines_to_acc(t_game *game, char **acc)
{
	char	*raw;

	raw = get_next_line(game->fd);
	while (raw)
	{
		if (consume_line(game, raw, acc) != 0)
		{
			free(raw);
			free(*acc);
			*acc = NULL;
			cleanup_gnl(game->fd);
			return (-1);
		}
		free(raw);
		raw = get_next_line(game->fd);
	}
	return (0);
}

char	*map_read(t_game *game)
{
	char	*acc;

	if (!game || game->fd < 0)
		return (NULL);
	game->map.width = -1;
	game->map.height = 0;
	acc = NULL;
	if (read_lines_to_acc(game, &acc) != 0)
		return (NULL);
	if (game->map.width <= 0 || game->map.height <= 0)
		return (free(acc), NULL);
	if ((int)ft_strlen(acc) != (game->map.width * game->map.height))
		return (free(acc), NULL);
	return (acc);
}
