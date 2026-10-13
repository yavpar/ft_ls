/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsunda <bsunda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/12 14:42:24 by yparthen          #+#    #+#             */
/*   Updated: 2025/02/25 15:17:44 by bsunda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <sys/mman.h>
# include <limits.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdarg.h>
# include <fcntl.h>
/*		ft_ls		*/
#include <sys/stat.h>
#include <sys/xattr.h>
#include <errno.h>
#include <string.h>
#include <pwd.h>// getowner
#include <grp.h> // getgroup
#include <dirent.h> // opendir() readdir()
#ifdef __linux__
# include <sys/sysmacros.h>
#endif
/*		ft_ls		*/
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

#define C_RESET     "\033[0m"
#define C_BOLD      "\033[1m"
#define C_RED       "\033[31m"
#define C_GREEN     "\033[32m"
#define C_YELLOW    "\033[33m"
#define C_BLUE      "\033[1;34m"
#define C_CYAN      "\033[36m"
#define C_MAGENTA   "\033[35m"

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;

int					ft_atoi(const char *nptr);
long				ft_atol(const char *nptr);
int					ft_abs(int k);
void				ft_bzero(void *s, size_t n);
void				*ft_calloc(size_t nmemb, size_t size);
int					ft_char_in_str(char *s, int c);
void				*freetab(void **s, int size_s);
void				ft_freenstr(int n, void *str, ...);
void				ft_free(void *data);
long int			ft_htoi(char *hex_str);
int					ft_isalnum(int c);
int					ft_isalpha(int c);
int					ft_isascii(int c);
int					ft_isdigit(int c);
int					ft_isprint(int c);
char				*ft_itoa(int n);
int					ft_len_tab(char **s);
t_list				*ft_lstnew(void *content);
void				ft_lstadd_front(t_list **lst, t_list *new);
int					ft_lstsize(t_list *lst);
t_list				*ft_lstlast(t_list *lst);
void				ft_lstadd_back(t_list **lst, t_list *new);
void				ft_lstdelone(t_list *lst, void (*del)(void *));
void				ft_lstclear(t_list **lst, void (*del)(void *));
void				ft_lstiter(t_list *lst, void (*f)(void *));
t_list				*ft_lstmap(t_list *lst, void *(*f)(void *),
						void (*del)(void *));
int					ft_lst_find_if(t_list **lst, t_list *new, int (*cmp)(void *, void *));
void				ft_lst_insert(t_list **lst, t_list *new, int pos);
int					ft_max(int a, int b);
int					ft_min(int a, int b);
int					ft_putchar(char c);
void				ft_putstr_fd(char *s, int fd);
void				ft_putchar_fd(char c, int fd);
char				*ft_strchr(const char *s, int c);
size_t				ft_strlcpy(char *dst, const char *src, size_t size);
size_t				ft_strlcat(char *dst, const char *src, size_t size);
size_t				ft_strlen(const char *s);
char				*ft_strnstr(const char *big, const char *little,
						size_t len);
int					ft_strncmp(char *s1, char *s2, size_t n);
char				*ft_strrchr(const char *s, int c);
int					ft_tolower(int c);
int					ft_toupper(int c);
char				*ft_strdup(const char *s);
char				*ft_substr(const char *s, unsigned int start, size_t len);
char				*ft_strjoin(char const *s1, char const *s2);
char				*ft_strnjoin(int n, char *str, ...);
char				*ft_strtrim(char const *s1, char const *set);
char				**ft_split(char *s);
char				**ft_split_arg(const char *s, char c);
char				*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void				ft_striteri(char *s, void (*f)(unsigned int, char *));
int					ft_wc(char *s);
int					str_in_str(char *src, char *str);
// void				print_err(int n, char *s, ...);
void				*ft_memset(void *s, int c, size_t n);

/*	FOR PRINTF: to print %[+#' '][csdiuXxp]		*/
typedef struct s_flags
{
	char			type;
	int				plus;
	int				space;
	int				hash;
}					t_flags;

int					ft_printf(const char *fmt, ...);
int					ft_parse_format_spec(const char *s, t_flags *flags);
int					ft_print_char(char c);
int					ft_print_str(const char *s);
int					ft_print_int(int d, t_flags *flags);
int					ft_print_unsigned(unsigned int u);
int					ft_print_hex(unsigned long long x, t_flags *flags);
int					ft_print_ptr(void *ptr, t_flags *flags);

/************************** */
/*          ft_ls           */
/************************** */

char				*ft_join_path(char *dir, char *file);
char				*ft_basename(char *path);
char				ft_get_type(mode_t mode);
char				*ft_get_perm(mode_t mode);
char				*ft_get_owner(uid_t uid);
char				*ft_get_group(gid_t gid);
char				*ft_get_time(time_t t);
time_t				ft_get_atime(struct stat st);
time_t				ft_get_mtime(struct stat st);
char				*ft_get_link(char *path);
int					ft_has_xattr(char *path);
int					ft_has_acl(char *path);
int					ft_has_selinux(char *path);
char				*ft_size_human(off_t size);
char				*ft_lltoa(long long n);
char				*ft_ulltoa(unsigned long long n);

#endif
