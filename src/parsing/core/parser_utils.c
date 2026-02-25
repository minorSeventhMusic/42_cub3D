/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:00:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/09 16:00:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

void	trim_line_end(char *line)
{
	size_t	len;

	if (!line)
		return ;
	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || is_space(line[len - 1])))
	{
		line[len - 1] = '\0';
		len--;
	}
}

char	*dup_trimmed_segment(char *start)
{
	size_t	len;
	char	*copy;
	size_t	i;

	while (*start && is_space(*start))
		start++;
	len = ft_strlen(start);
	while (len > 0 && is_space(start[len - 1]))
		len--;
	copy = malloc(len + 1);
	if (!copy)
		return (NULL);
	i = 0;
	while (i < len)
	{
		copy[i] = start[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

int	starts_with_token(const char *line, const char *tok)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	return (!ft_strncmp(&line[i], tok, ft_strlen(tok)));
}
