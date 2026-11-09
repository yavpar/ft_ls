/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_has_acl.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:19:37 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:19:37 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
**  ft_has_acl — TRUE if the file has a POSIX ACL.
**
**  POSIX ACLs are not a separate mechanism: the kernel stores them
**  as an extended attribute named "system.posix_acl_access".
**  So asking whether that xattr exists is enough.
**  The 'l' variant (lgetxattr) is used: it does NOT follow symlinks,
**  just like lstat. A link and its target may have different ACLs.
**
**  lgetxattr with size 0 copies nothing: it only returns the size the
**  value would take, or -1 if the attribute does not exist. It is the
**  cheap way to ask "does it exist?" without allocating a buffer.
*/
int	ft_has_acl(char *path)
{
	return (lgetxattr(path, "system.posix_acl_access", NULL, 0) >= 0);
}
