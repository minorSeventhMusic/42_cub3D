/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:35:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/09 16:35:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_UTILS_H
# define GET_NEXT_LINE_UTILS_H

char	*gnl_strchr(const char *s, int c);
char	*gnl_dup_segment(const char *src, size_t len);
char	*gnl_join_and_replace(char *buffer, char *addition);

#endif
