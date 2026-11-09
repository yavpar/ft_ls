/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_link.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 17:18:36 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 17:18:36 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/* verify if the pathname is correct		*/
/* if NOT symlink → there is no target		*/
/* readlink does not add '\0'				*/
char	*ft_get_link(char *pathname)
{
	char		buf[1024];
	ssize_t		ret;
	struct stat	st;

	if (lstat(pathname, &st) != 0)
		return (NULL);
	if (!S_ISLNK(st.st_mode))
		return (NULL);
	ret = readlink(pathname, buf, sizeof(buf) - 1);
	if (ret == -1)
		return (NULL);
	buf[ret] = '\0';
	return (ft_strdup(buf));
}
