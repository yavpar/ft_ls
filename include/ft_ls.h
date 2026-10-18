/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ls.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:02 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:02 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_LS_H
#define FT_LS_H

#include "libft.h" 

#define PROG_NAME "ls"
#define FALSE 0
#define TRUE 1
#define ERR_PARAM "ft_ls: Error: not enough parameters\n"
#define ERR_OPT "ft_ls: invalid option -- "
#define ERR_USAGE "Usage: ft_ls [-lrtR] [file ...]\n"

#ifdef __APPLE__
# define ST_MTIME_NS(s) ((s).st_mtimespec.tv_nsec)
# define ST_ATIME_NS(s) ((s).st_atimespec.tv_nsec)
#else
# define ST_MTIME_NS(s) ((s).st_mtim.tv_nsec)
# define ST_ATIME_NS(s) ((s).st_atim.tv_nsec)
#endif

typedef struct s_input_data
{
    int is_r;
    int is_R;
    int is_a;
    int is_t;
    int is_l;
    int is_error;
    int exit_code;
    int fatal;
    int has_dir;
    int total;
    int inode_width;
    int owner_width;
    int group_width;
    int size_width;
    int links_width;
    int linkpath_width;
    int major_width;
    int minor_width;
    int is_flag;
    int print_count;
    int dir_count;
    char *_root_paths;
    char **_paths;
    char _flags[12];
    struct stat st;
}       t_input_data;

typedef struct s_info
{
    struct stat st;
    int has_xattr;
    time_t mTime;
    time_t aTime;
    char type;
    char *path;
    char *inode;
    char *perm;
    char *links;
    char *owner;
    char *group;
    char *name;
    char *link_target;
    char *date;
    char *size;
    char *dev_major;
    char *dev_minor;
}       t_info;

/*      ft_parse.c                           */
int     parse_input(char **av, t_input_data *input);
int     is_flag(const char *token, t_input_data  *input);
void    reset_width(t_input_data *input);


/*      ft_parse_utils.c                      */
int     parse_error(int n, char *str, ...);
int     is_flag(const char *token, t_input_data  *input);

/*      ft_ls.c                         */
void    ft_ls(t_input_data *input, int argc);
int     alloc_structs(t_info **file_info, t_list **target);
int     list_dir(char *path, t_input_data *input, int argc);

/*      ft_list_dir.c                  */
int     get_data_dir(t_list **lst_dir, char *path, t_input_data *input);
int     ft_get_data_entry(char *path, t_info *f_info, char *name, t_input_data *data);
int     sort_struct(t_list **dir, t_list *data, t_input_data *input);
void    compose_dev_size(t_list **lst, t_input_data *data);
int	    mem_error(t_input_data *data);

/*      width calculator                */
void    ft_set_width(t_info *f_info, t_input_data *data);

/*      funciones de tipo FUNCTOR       */
int     cmp_name_asc(void *a, void *b);
int     cmp_name_desc(void *a, void *b);
int     cmp_atime_asc(void *a, void *b);
int     cmp_atime_desc(void *a, void *b);
int     cmp_mtime_asc(void *a, void *b);
int     cmp_mtime_desc(void *a, void *b);
int     cmp_str(char *a, char *b);

/*       funciones para imprimir columnas de informacion    */
typedef void (*funct) (t_info *entry, t_input_data *data);
void    print_col_inode(t_info *entry, t_input_data *data);
void    print_col_perm(t_info *entry, t_input_data *data);
void    print_col_link(t_info *entry, t_input_data *data);
void    print_col_owner(t_info *entry, t_input_data *data);
void    print_col_group(t_info *entry, t_input_data *data);
void    print_col_size(t_info *entry, t_input_data *data);
void    print_col_date(t_info *entry, t_input_data *data);
void    print_col_name(t_info *entry, t_input_data *data);
void    print_col_link_path(t_info *entry, t_input_data *data);

/*      UTILS INFO                      */
/*      ft_utils_ls.c                 */
void    print_lists(t_list *files, t_list *dirs, t_input_data *input, int argc);
int     mystat(char *path, t_input_data *input);
void    print_directories(t_list **dirs, t_input_data *input, int argc);

//void    print_data_dir(t_list **dir, int argc, char *path);

/*      ft_print.c                      */
void    print_entry(t_list **new_dir, t_input_data *data, char *path, int argc);
void    print_width(int width_max, char *str);
void    print_files(t_list  **files, t_input_data *input);
void    print_directories(t_list **dirs, t_input_data *input, int argc);
void    print_directory(t_list **dirs, t_list **files, t_input_data *input);

void    opendir_error(char *path, int _errno);
void    access_error(char *path, int _errno);
void    alloc_free(t_list **dir, t_list **files, t_input_data *input);
void    free_data(t_input_data *input);
int     err_in_readdir(t_info *f_info, t_list *target, t_list **lst_dir, DIR *dir );
void    clear_list(t_list **list);
void    clear_entry(t_info *i);

void	compose_dev_size(t_list **lst, t_input_data *data);
void	fill_meta(char *path, t_info *i);
void	fill_size(t_info *i);
int     has_null_field(t_info *f);

#endif
