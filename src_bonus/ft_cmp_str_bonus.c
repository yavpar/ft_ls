#include "ft_ls_bonus.h"

static int	skip_punct(char **s)
{
	while (**s && !ft_isalnum((unsigned char)**s))
		(*s)++;
	return (**s != '\0');
}

/*
**  primera pasada: solo alfanumericos, sin distinguir mayusculas
*/
static int	cmp_alnum(char *a, char *b)
{
	int	ca;
	int	cb;

	while (1)
	{
		skip_punct(&a);
		skip_punct(&b);
		if (!*a || !*b)
			return ((*a != '\0') - (*b != '\0'));
		ca = ft_tolower((unsigned char)*a);
		cb = ft_tolower((unsigned char)*b);
		if (ca != cb)
			return (ca - cb);
		a++;
		b++;
	}
}

int	cmp_str(char *a, char *b)
{
	int	diff;

	diff = cmp_alnum(a, b);
	if (diff != 0)
		return (diff);
	while (*a && *a == *b)          /* desempate: cadena completa */
	{
		a++;
		b++;
	}
	return ((unsigned char)*a - (unsigned char)*b);
}
