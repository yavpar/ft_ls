/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_owner.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:18:57 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:18:58 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char    *ft_get_owner(uid_t uid)
{
    char *owner;
    struct passwd *uid_owner;

    uid_owner = getpwuid(uid);
    if (!uid_owner)
        return (NULL);
    
    owner = ft_strdup(uid_owner->pw_name);
    if (!owner)
        return (NULL);
    return (owner);
}
