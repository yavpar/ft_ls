#include "libft.h"
#include <sys/stat.h>

char *ft_get_link(char *pathname)
{
    char        buf[1024];
    ssize_t     ret;
    struct stat st;

    if (lstat(pathname, &st) != 0)      /* verificar que el path existe */
        return (NULL);
    if (!S_ISLNK(st.st_mode))           /* si NO es symlink → no hay target */
        return (NULL);
    ret = readlink(pathname, buf, sizeof(buf) - 1);
    if (ret == -1)                      /* error real de readlink */
        return (NULL);
    buf[ret] = '\0';                    /* readlink no agrega '\0' — hacerlo manual */
    return (ft_strdup(buf));
}