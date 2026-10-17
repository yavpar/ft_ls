/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_group.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:18:32 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:18:32 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char    *ft_get_group(gid_t gid)
{
    char *group;
    struct group *gid_group;

    gid_group = getgrgid(gid);
    if (!gid_group)
        return (NULL);

    group = ft_strdup(gid_group->gr_name);
    if (!group)
        return (NULL);
    return (group);
}
