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

/*
**  set_type — primer caracter: el tipo de archivo.
*/
static void	set_type(mode_t mode, char *perms)
{
	if (S_ISDIR(mode))
		perms[0] = 'd';
	else if (S_ISLNK(mode))
		perms[0] = 'l';
	else if (S_ISFIFO(mode))
		perms[0] = 'p';
	else if (S_ISSOCK(mode))
		perms[0] = 's';
	else if (S_ISBLK(mode))
		perms[0] = 'b';
	else if (S_ISCHR(mode))
		perms[0] = 'c';
	else
		perms[0] = '-';
}

/*
**  set_rwx — los 9 bits de lectura, escritura y ejecucion.
*/
static void	set_rwx(mode_t mode, char *perms)
{
	if (mode & S_IRUSR)
		perms[1] = 'r';
	if (mode & S_IWUSR)
		perms[2] = 'w';
	if (mode & S_IXUSR)
		perms[3] = 'x';
	if (mode & S_IRGRP)
		perms[4] = 'r';
	if (mode & S_IWGRP)
		perms[5] = 'w';
	if (mode & S_IXGRP)
		perms[6] = 'x';
	if (mode & S_IROTH)
		perms[7] = 'r';
	if (mode & S_IWOTH)
		perms[8] = 'w';
	if (mode & S_IXOTH)
		perms[9] = 'x';
}

/*
**  set_special — setuid, setgid y sticky bit.
**  Minuscula si el bit de ejecucion esta activo, mayuscula si no.
*/
static void	set_special(mode_t mode, char *perms)
{
	if (mode & S_ISUID)
	{
		if (mode & S_IXUSR)
			perms[3] = 's';
		else
			perms[3] = 'S';
	}
	if (mode & S_ISGID)
	{
		if (mode & S_IXGRP)
			perms[6] = 's';
		else
			perms[6] = 'S';
	}
	if (mode & S_ISVTX)
	{
		if (mode & S_IXOTH)
			perms[9] = 't';
		else
			perms[9] = 'T';
	}
}

char	*ft_get_perm(mode_t mode)
{
	char	*perms;

	perms = ft_strdup("----------");
	if (!perms)
		return (NULL);
	set_type(mode, perms);
	set_rwx(mode, perms);
	set_special(mode, perms);
	return (perms);
}
