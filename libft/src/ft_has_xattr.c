#include "libft.h"

// listxattr retorna el tamaño total de los nombres de xattrs
// si > 0 hay xattrs, si == 0 no hay, si -1 error
int ft_has_xattr(char *path)
{
    return (listxattr(path, NULL, 0, XATTR_NOFOLLOW) > 0);
}