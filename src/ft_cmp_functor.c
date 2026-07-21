#include "data_structure.h"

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

	return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) < 0);
}

int	cmp_name_desc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) > 0);
}

int	cmp_mtime_desc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	if (fa->st.st_mtime == fb->st.st_mtime
		&& ST_MTIME_NS(fa->st) == ST_MTIME_NS(fb->st))
		return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) < 0);
	if (fa->st.st_mtime == fb->st.st_mtime)
		return (ST_MTIME_NS(fa->st) > ST_MTIME_NS(fb->st));
	return (fa->st.st_mtime > fb->st.st_mtime);
}

int	cmp_mtime_asc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	if (fa->st.st_mtime == fb->st.st_mtime
		&& ST_MTIME_NS(fa->st) == ST_MTIME_NS(fb->st))
		return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) > 0);
	if (fa->st.st_mtime == fb->st.st_mtime)
		return (ST_MTIME_NS(fa->st) < ST_MTIME_NS(fb->st));
	return (fa->st.st_mtime < fb->st.st_mtime);
}

int	cmp_atime_desc(void *a, void *b)
{
	t_info	*fa = (t_info *)a;
	t_info	*fb = (t_info *)b;

	if (fa->st.st_atime == fb->st.st_atime
		&& ST_ATIME_NS(fa->st) == ST_ATIME_NS(fb->st))
		return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) < 0);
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
		return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) > 0);
	if (fa->st.st_atime == fb->st.st_atime)
		return (ST_ATIME_NS(fa->st) < ST_ATIME_NS(fb->st));
	return (fa->st.st_atime < fb->st.st_atime);
}