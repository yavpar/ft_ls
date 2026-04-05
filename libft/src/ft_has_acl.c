#include "libft.h"

int ft_has_acl(char *path)
{
    acl_t acl = acl_get_file(path, ACL_TYPE_EXTENDED);
    if (!acl)
        return (FALSE);
    acl_free(&acl);

    return (TRUE);
}