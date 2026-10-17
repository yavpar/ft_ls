/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_perm.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:19:10 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:19:10 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char    *ft_get_perm(mode_t mode)
{
    char *perms = ft_strdup("----------");
    if (!perms)
        return (NULL);

    if (S_ISREG(mode))          perms[0] = '-';
    else if (S_ISDIR(mode))     perms[0] = 'd';
    else if (S_ISLNK(mode))     perms[0] = 'l';
    else if (S_ISFIFO(mode))    perms[0] = 'p';
    else if (S_ISSOCK(mode))    perms[0] = 's';
    else if (S_ISBLK(mode))     perms[0] = 'b';
    else if (S_ISCHR(mode))     perms[0] = 'c';

    if (mode & S_IRUSR)         perms[1] = 'r';
    if (mode & S_IWUSR)         perms[2] = 'w';
    if (mode & S_IXUSR)         perms[3] = 'x';
    if (mode & S_IRGRP)         perms[4] = 'r';
    if (mode & S_IWGRP)         perms[5] = 'w';
    if (mode & S_IXGRP)         perms[6] = 'x';
    if (mode & S_IROTH)         perms[7] = 'r';
    if (mode & S_IWOTH)         perms[8] = 'w';
    if (mode & S_IXOTH)         perms[9] = 'x';
    if (mode & S_ISUID)
        perms[3] = (mode & S_IXUSR) ? 's' : 'S';
    if (mode & S_ISGID)
        perms[6] = (mode & S_IXGRP) ? 's' : 'S';
    if (mode & S_ISVTX)
        perms[9] = (mode & S_IXOTH) ? 't' : 'T';

    return (perms);
}
