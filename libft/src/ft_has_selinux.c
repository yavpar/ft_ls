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
**  ft_has_selinux — TRUE si el archivo tiene contexto de seguridad SELinux.
**
**  SELinux etiqueta cada archivo con un contexto del estilo
**  "unconfined_u:object_r:user_home_t:s0", guardado en el atributo
**  extendido "security.selinux".
**
**  En Fedora SELinux esta activo por defecto, asi que practicamente
**  todos los archivos lo tienen: de ahi el '.' que ls muestra tras
**  los permisos. En sistemas sin SELinux (Debian, macOS) no existe
**  y la columna queda en blanco.
**
**  Misma tecnica que ft_has_acl: size 0 para preguntar solo si existe.
*/
int	ft_has_selinux(char *path)
{
#ifdef __APPLE__
	(void)path;
	return (0);
#else
	return (lgetxattr(path, "security.selinux", NULL, 0) >= 0);
#endif
}
