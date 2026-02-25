/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_interaction.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 17:40:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/23 15:03:51 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_door	*find_door_in_front(t_game *g)
{
	t_vec	ahead;
	t_vec	cell;
	int		i;
	char	c;

	i = 0;
	while (i < (int)(DOOR_REACH * 10))
	{
		ahead.x = g->player.pos.x + g->player.dir.x * (i * 0.1f);
		ahead.y = g->player.pos.y + g->player.dir.y * (i * 0.1f);
		cell.x = (int)ahead.x;
		cell.y = (int)ahead.y;
		if (cell.x >= 0 && cell.y >= 0 && cell.y < g->map->height
			&& cell.x < g->map->width)
		{
			c = g->map->grid[(int)cell.y][(int)cell.x];
			if (c == '2')
				return (find_door_at(g, cell));
		}
		i++;
	}
	return (NULL);
}

void	try_toggle_door(t_game *g)
{
	static long		last_toggle = 0;
	struct timeval	tv;
	long			now;
	t_door			*d;

	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000L + tv.tv_usec / 1000L;
	if (now - last_toggle < 300)
		return ;
	last_toggle = now;
	d = find_door_in_front(g);
	if (!d || d->locked)
		return ;
	d->opening = !d->opening;
}
