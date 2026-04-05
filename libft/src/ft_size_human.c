#include "libft.h"

/*
**  ft_size_human — convierte bytes a string legible
**  Umbrales:
**      < 1024              → "512B"
**      < 1024^2            → "1.0K"
**      < 1024^3            → "3.4M"
**      < 1024^4            → "2.1G"
**      >= 1024^4           → "1.2T"
**
**  Formato: una cifra decimal si hay decimales, sin punto si es entero exacto
**  Retorna: string allocado con malloc — el caller debe hacer free()
*/

static char *build_str(long long whole, long long frac, char unit)
{
    char    *s_whole;
    char    *result;
    char    unit_str[2];

    unit_str[0] = unit;
    unit_str[1] = '\0';
    s_whole = ft_itoa((int)whole);
    if (!s_whole)
        return (NULL);
    if (frac == 0)
        result = ft_strnjoin(2, s_whole, unit_str);
    else
    {
        char frac_str[4];
        frac_str[0] = '.';
        frac_str[1] = '0' + (char)frac;
        frac_str[2] = '\0';
        result = ft_strnjoin(3, s_whole, frac_str, unit_str);
    }
    free(s_whole);
    return (result);
}

char    *ft_size_human(off_t size)
{
    long long   s;
    long long   whole;
    long long   frac;

    s = (long long)size;
    if (s < 1024LL)
        return (build_str(s, 0, 'B'));
    if (s < 1024LL * 1024)
    {
        whole = s / 1024;
        frac = (s % 1024) * 10 / 1024;
        return (build_str(whole, frac, 'K'));
    }
    if (s < 1024LL * 1024 * 1024)
    {
        whole = s / (1024LL * 1024);
        frac = (s % (1024LL * 1024)) * 10 / (1024LL * 1024);
        return (build_str(whole, frac, 'M'));
    }
    if (s < 1024LL * 1024 * 1024 * 1024)
    {
        whole = s / (1024LL * 1024 * 1024);
        frac = (s % (1024LL * 1024 * 1024)) * 10 / (1024LL * 1024 * 1024);
        return (build_str(whole, frac, 'G'));
    }
    whole = s / (1024LL * 1024 * 1024 * 1024);
    frac = (s % (1024LL * 1024 * 1024 * 1024)) * 10 / (1024LL * 1024 * 1024 * 1024);
    return (build_str(whole, frac, 'T'));
}
