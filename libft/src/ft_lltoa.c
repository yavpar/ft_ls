
#include "libft.h"

static int size_ll(long long n)
{
    int n_size;

    n_size = 1;
    if (n < 0)
        n_size++;
    while (n > 9 || n < -9)
    {
        n /= 10;
        n_size++;
    }
    return (n_size);
}

char *ft_lltoa(long long n)
{
    int len;
    char *ret;
    long long nbr;

    len = size_ll(n);
    ret = ft_calloc(len + 1, sizeof(char));
    if (!ret)
        return (NULL);
    ret[len--] = '\0';
    nbr = n;
    if (nbr > 0)
        nbr = -nbr;
    while (len < -1)
    {
        ret[len--] = '0' - (nbr % 10);
        nbr /= 10;
    }
    if (n < 0)
        ret[0] = '-';
    return (ret);
}