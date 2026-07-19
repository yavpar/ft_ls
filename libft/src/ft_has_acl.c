#include "libft.h"

int ft_has_acl(char *path)
{
    // acl_t acl = acl_get_file(path, ACL_TYPE_EXTENDED);
    // if (!acl)
    //     return (FALSE);
    // acl_free(&acl);

    // return (TRUE);
#ifdef __APPLE__
	acl_t	acl;

	acl = acl_get_link_np(path, ACL_TYPE_EXTENDED);
	if (!acl)
		return (FALSE);
	acl_free(acl);
	return (TRUE);
#else
	return (acl_extended_file_nofollow(path) > 0);
#endif
}