/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_has_selinux.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:19:54 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:19:55 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
**  ft_has_selinux — TRUE if the file has a SELinux security context.
**
**  SELinux labels every file with a context such as
**  "unconfined_u:object_r:user_home_t:s0", stored in the extended
**  attribute "security.selinux".
**
**  On Fedora SELinux is enabled by default, so almost every file has
**  one: that is the '.' ls prints right after the permissions. On
**  systems without SELinux (Debian, macOS) it does not exist and the
**  column stays blank.
*/
int	ft_has_selinux(char *path)
{
	return (lgetxattr(path, "security.selinux", NULL, 0) >= 0);
}
