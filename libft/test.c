#include "libft.h"
#include <stdio.h>

#define OK "\033[32m[OK]\033[0m"
#define KO "\033[31m[KO]\033[0m"

static void	check(int r1, int r2, const char *label)
{
	if (r1 == r2)
		printf("%s %s | ret ft=%d printf=%d\n", OK, label, r1, r2);
	else
		printf("%s %s | ret ft=%d printf=%d\n", KO, label, r1, r2);
}

int	main(void)
{
	int	r1;
	int	r2;
	void	*ptr = (void *)0x4242;
	void	*null_ptr = NULL;

	printf("\n--- %%c ---\n");
	r1 = ft_printf("%c", 'A');		printf("\n");
	r2 = printf("%c", 'A');			printf("\n");
	check(r1, r2, "'A'");

	r1 = ft_printf("%c", 0);		printf("\n");
	r2 = printf("%c", 0);			printf("\n");
	check(r1, r2, "null char");

	printf("\n--- %%s ---\n");
	r1 = ft_printf("%s", "hello");	printf("\n");
	r2 = printf("%s", "hello");		printf("\n");
	check(r1, r2, "\"hello\"");

	r1 = ft_printf("%s", "");		printf("\n");
	r2 = printf("%s", "");			printf("\n");
	check(r1, r2, "empty string");

	r1 = ft_printf("%s", NULL);		printf("\n");
	r2 = printf("%s", (char *)NULL);		printf("\n");
	check(r1, r2, "NULL string");

	printf("\n--- %%d / %%i ---\n");
	r1 = ft_printf("%d", 42);		printf("\n");
	r2 = printf("%d", 42);			printf("\n");
	check(r1, r2, "42");

	r1 = ft_printf("%d", -42);		printf("\n");
	r2 = printf("%d", -42);			printf("\n");
	check(r1, r2, "-42");

	r1 = ft_printf("%d", 0);		printf("\n");
	r2 = printf("%d", 0);			printf("\n");
	check(r1, r2, "0");

	r1 = ft_printf("%d", 2147483647);	printf("\n");
	r2 = printf("%d", 2147483647);		printf("\n");
	check(r1, r2, "INT_MAX");

	r1 = ft_printf("%d", -2147483648);	printf("\n");
	r2 = printf("%ld", -2147483648);		printf("\n");
	check(r1, r2, "INT_MIN");

	r1 = ft_printf("%i", 42);		printf("\n");
	r2 = printf("%i", 42);			printf("\n");
	check(r1, r2, "%%i 42");

	printf("\n--- %%d flags + y space ---\n");
	r1 = ft_printf("%+d", 42);		printf("\n");
	r2 = printf("%+d", 42);			printf("\n");
	check(r1, r2, "%+d 42");

	r1 = ft_printf("%+d", -42);	printf("\n");
	r2 = printf("%+d", -42);		printf("\n");
	check(r1, r2, "%+d -42");

	r1 = ft_printf("% d", 42);		printf("\n");
	r2 = printf("% d", 42);			printf("\n");
	check(r1, r2, "% d 42");

	r1 = ft_printf("% d", -42);	printf("\n");
	r2 = printf("% d", -42);		printf("\n");
	check(r1, r2, "% d -42");

	printf("\n--- %%u ---\n");
	r1 = ft_printf("%u", 0);		printf("\n");
	r2 = printf("%u", 0);			printf("\n");
	check(r1, r2, "0");

	r1 = ft_printf("%u", 42);		printf("\n");
	r2 = printf("%u", 42);			printf("\n");
	check(r1, r2, "42");

	r1 = ft_printf("%u", 4294967295U);	printf("\n");
	r2 = printf("%u", 4294967295U);		printf("\n");
	check(r1, r2, "UINT_MAX");

	printf("\n--- %%x / %%X ---\n");
	r1 = ft_printf("%x", 0);		printf("\n");
	r2 = printf("%x", 0);			printf("\n");
	check(r1, r2, "%%x 0");

	r1 = ft_printf("%x", 255);		printf("\n");
	r2 = printf("%x", 255);			printf("\n");
	check(r1, r2, "%%x 255");

	r1 = ft_printf("%X", 255);		printf("\n");
	r2 = printf("%X", 255);			printf("\n");
	check(r1, r2, "%%X 255");

	r1 = ft_printf("%#x", 255);	printf("\n");
	r2 = printf("%#x", 255);		printf("\n");
	check(r1, r2, "%%#x 255");

	r1 = ft_printf("%#X", 255);	printf("\n");
	r2 = printf("%#X", 255);		printf("\n");
	check(r1, r2, "%%#X 255");

	r1 = ft_printf("%#x", 0);		printf("\n");
	r2 = printf("%#x", 0);			printf("\n");
	check(r1, r2, "%%#x 0");

	printf("\n--- %%p ---\n");
	r1 = ft_printf("%p", ptr);		printf("\n");
	r2 = printf("%p", ptr);			printf("\n");
	check(r1, r2, "ptr 0x4242");

	r1 = ft_printf("%p", null_ptr);	printf("\n");
	r2 = printf("%p", null_ptr);	printf("\n");
	check(r1, r2, "NULL ptr");

	printf("\n--- %%%% ---\n");
	r1 = ft_printf("%%");			printf("\n");
	r2 = printf("%%");				printf("\n");
	check(r1, r2, "%%%%");

	printf("\n--- texto sin formato ---\n");
	r1 = ft_printf("hello world");	printf("\n");
	r2 = printf("hello world");		printf("\n");
	check(r1, r2, "\"hello world\"");

	printf("\n--- mixto ---\n");
	r1 = ft_printf("<%s> %d %x", "test", -1, 16);	printf("\n");
	r2 = printf("<%s> %d %x", "test", -1, 16);		printf("\n");
	check(r1, r2, "mixed");

	return (0);
}
