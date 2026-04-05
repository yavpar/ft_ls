#include "libft.h"

char    *ft_get_group(gid_t gid)
{
    char *group;
    struct group *gid_group;

    gid_group = getgrgid(gid);
    if (!gid_group)
        return (NULL);

    group = ft_strdup(gid_group->gr_name);
    if (!group)
        return (NULL);
    return (group);
}