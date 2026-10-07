#include "ft_ls_bonus.h"

#ifdef __APPLE__
# define ST_MTIME_NS(s) ((s).st_mtimespec.tv_nsec)
# define ST_ATIME_NS(s) ((s).st_atimespec.tv_nsec)
#else
# define ST_MTIME_NS(s) ((s).st_mtim.tv_nsec)
# define ST_ATIME_NS(s) ((s).st_atim.tv_nsec)
#endif

int	cmp_name_asc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	return (cmp_str(fa->name, fb->name) < 0);
}

int	cmp_name_desc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	return (cmp_str(fa->name, fb->name) > 0);
}
