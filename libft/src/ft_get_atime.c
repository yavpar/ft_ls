#include "libft.h"

time_t  ft_get_atime(struct stat st)
{
    return (st.st_atime);
}