/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_helpers.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 12:30:09 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/11 17:35:29 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_vec	vec_new(float x, float y)
{
	t_vec	v;

	v.x = x;
	v.y = y;
	return (v);
}

t_vec	vec_add(t_vec a, t_vec b)
{
	t_vec	res;

	res.x = a.x + b.x;
	res.y = a.y + b.y;
	return (res);
}

t_vec	vec_scale(t_vec v, float sc)
{
	t_vec	res;

	res.x = v.x * sc;
	res.y = v.y * sc;
	return (res);
}

void	ft_bzero(void *s, size_t n)
{
	size_t	i;
	char	*cp;

	i = 0;
	cp = s;
	while (i < n)
	{
		cp[i] = '\0';
		i++;
	}
}

float	get_delta_time(void)
{
	static long		prev_ms = 0;
	struct timeval	v;
	long			now_ms;
	float			delta_t;

	gettimeofday(&v, NULL);
	now_ms = v.tv_sec * 1000L + v.tv_usec / 1000L;
	if (prev_ms == 0)
		prev_ms = now_ms;
	delta_t = (now_ms - prev_ms) / 1000.0f;
	prev_ms = now_ms;
	return (delta_t);
}
