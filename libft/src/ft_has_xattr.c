/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_has_xattr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:19:50 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:19:50 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// listxattr retorna el tamaño total de los nombres de xattrs
// si > 0 hay xattrs, si == 0 no hay, si -1 error
// int ft_has_xattr(char *path)
// {
//     return (listxattr(path, NULL, 0, XATTR_NOFOLLOW) > 0);
// }
// #include <sys/xattr.h>

int	ft_has_xattr(char *path)
{
    #ifdef __APPLE__
        return (listxattr(path, NULL, 0, XATTR_NOFOLLOW) > 0);
    #else
        return (llistxattr(path, NULL, 0) > 0);
    #endif
}
