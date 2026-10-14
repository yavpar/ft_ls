/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmp_aTime_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:48 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

#ifdef __APPLE__
# define ST_MTIME_NS(s) ((s).st_mtimespec.tv_nsec)
# define ST_ATIME_NS(s) ((s).st_atimespec.tv_nsec)
#else
# define ST_MTIME_NS(s) ((s).st_mtim.tv_nsec)
# define ST_ATIME_NS(s) ((s).st_atim.tv_nsec)
#endif

int	cmp_atime_desc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	if (fa->st.st_atime == fb->st.st_atime
		&& ST_ATIME_NS(fa->st) == ST_ATIME_NS(fb->st))
		return (cmp_str(fa->name, fb->name) < 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (ST_ATIME_NS(fa->st) > ST_ATIME_NS(fb->st));
	return (fa->st.st_atime > fb->st.st_atime);
}

int	cmp_atime_asc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	if (fa->st.st_atime == fb->st.st_atime
		&& ST_ATIME_NS(fa->st) == ST_ATIME_NS(fb->st))
		return (cmp_str(fa->name, fb->name) > 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (ST_ATIME_NS(fa->st) < ST_ATIME_NS(fb->st));
	return (fa->st.st_atime < fb->st.st_atime);
}
