#include "libft.h"

time_t  ft_get_mtime(struct stat st)
{
    return (st.st_atime);
}