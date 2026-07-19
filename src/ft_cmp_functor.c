#include "data_structure.h"

int cmp_name_asc(void *a, void *b)
{
    t_info *fa = (t_info*)a;
    t_info *fb = (t_info*)b;

    return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) < 0);
}

int cmp_name_desc(void *a, void *b)
{
    t_info *fa = (t_info*)a;
    t_info *fb = (t_info*)b;

    return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) > 0);
}

int cmp_atime_asc(void *a, void *b)
{
    t_info *fa = (t_info*)a;
    t_info *fb = (t_info*)b;

    if (fa->aTime == fb->aTime)
        return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) > 0);
    return (fa->aTime < fb->aTime);
}

int cmp_atime_desc(void *a, void *b)
{
    t_info *fa = (t_info*)a;
    t_info *fb = (t_info*)b;

    if (fa->aTime == fb->aTime)
        return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) < 0);
    return (fa->aTime > fb->aTime);
}

int cmp_mtime_asc(void *a, void *b)
{
    t_info *fa = (t_info*)a;
    t_info *fb = (t_info*)b;

    if (fa->mTime == fb->mTime)
        return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) > 0);
    return (fa->mTime < fb->mTime);
}

int cmp_mtime_desc(void *a, void *b)
{
    t_info *fa = (t_info*)a;
    t_info *fb = (t_info*)b;

    if (fa->mTime == fb->mTime)
        return (ft_strncmp(fa->name, fb->name, ft_strlen(fb->name) + 1) < 0);
    return (fa->mTime > fb->mTime);
}