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
**  ft_has_acl — TRUE si el archivo tiene una ACL POSIX.
**
**  Las ACL de POSIX no son un mecanismo aparte: el kernel las guarda
**  como un atributo extendido llamado "system.posix_acl_access".
**  Por eso basta con preguntar si ese xattr existe, y no hace falta
**  enlazar libacl (<sys/acl.h>), que no esta instalada en todas las
**  maquinas.
**
**  Se usa la variante 'l' (lgetxattr): NO sigue los symlinks, igual
**  que lstat. Un enlace y su destino pueden tener ACL distintas.
**
**  lgetxattr con size 0 no copia nada: solo devuelve el tamaño que
**  tendria el valor, o -1 si el atributo no existe. Es la forma
**  barata de preguntar "¿existe?" sin reservar buffer.
*/
int	ft_has_acl(char *path)
{
#ifdef __APPLE__
	(void)path;
	return (0);
#else
	return (lgetxattr(path, "system.posix_acl_access", NULL, 0) >= 0);
#endif
}
