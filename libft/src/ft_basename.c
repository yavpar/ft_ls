/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_basename.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:12:00 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:12:00 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char    *ft_basename(char *path)
{
    char    *name;
    int     len;
    int     i;

    if (!path || !*path)
        return (NULL);
    i = ft_strlen(path) - 1;
    while (i > 0 && path[i] != '/') 
        i--;
    if (path[i] == '/') 
        i++;
    len = ft_strlen(path + i);
    name = ft_calloc(len + 1, sizeof(char));
    if (!name)
        return (NULL);
    ft_strlcpy(name, path + i, len + 1);
    return (name);
}
