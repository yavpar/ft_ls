#include "libft.h"

char    *ft_get_owner(uid_t uid)
{
    char *owner;
    struct passwd *uid_owner;

    uid_owner = getpwuid(uid);
    if (!uid_owner)
        return (NULL);
    
    owner = ft_strdup(uid_owner->pw_name);
    if (!owner)
        return (NULL);
    return (owner);
}