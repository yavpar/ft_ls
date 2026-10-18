/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmp_aTime.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:41 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:12 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

// #ifdef __APPLE__
// # define ST_MTIME_NS(s) ((s).st_mtimespec.tv_nsec)
// # define ST_ATIME_NS(s) ((s).st_atimespec.tv_nsec)
// #else
// # define ST_MTIME_NS(s) ((s).st_mtim.tv_nsec)
// # define ST_ATIME_NS(s) ((s).st_atim.tv_nsec)
// #endif

int	cmp_atime_desc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	if (fa->st.st_atime == fb->st.st_atime
		&& ST_ATIME_NS(fa->st) == ST_ATIME_NS(fb->st))
		return (cmp_str(fa->name, fb->name) < 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (ST_ATIME_NS(fa->st) > ST_ATIME_NS(fb->st));
	return (fa->st.st_atime > fb->st.st_atime);
}

int	cmp_atime_asc(void *a, void *b)
{
	t_info	*fa;
	t_info	*fb;

	fa = (t_info *)a;
	fb = (t_info *)b;
	if (fa->st.st_atime == fb->st.st_atime
		&& ST_ATIME_NS(fa->st) == ST_ATIME_NS(fb->st))
		return (cmp_str(fa->name, fb->name) > 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (ST_ATIME_NS(fa->st) < ST_ATIME_NS(fb->st));
	return (fa->st.st_atime < fb->st.st_atime);
}
