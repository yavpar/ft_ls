#include "libft.h"

char    ft_get_type(mode_t mode)
{
    if (S_ISDIR(mode)) return ('d');
    return ('-');
}