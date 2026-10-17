/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_path.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:21:32 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:21:32 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char    *ft_join_path(char *dir, char *file)
{
    char    *path;

    if (!dir && !file)
        return NULL;
    if (!file)
        return (ft_strdup(dir));
    if (!dir)
        return (ft_strdup(file));
    
    int len = ft_strlen(dir) + ft_strlen(file) + 2;
    path = ft_calloc(len, sizeof(char));
    if (!path)
        return NULL;

    ft_strlcat(path, dir, len);
    if (dir[ft_strlen(dir) - 1] != '/')
        ft_strlcat(path, "/", len);
    ft_strlcat(path, file, len);

    return (path);
}
