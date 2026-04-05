#ifndef DATA_STRUCTURE_H
#define DATA_STRUCTURE_H

#include "libft.h" 


#define FALSE 0
#define TRUE 1

typedef struct s_input_data
{
    int is_r;
    int is_R;
    int is_u;
    int is_d;
    int is_g;
    int is_G;
    int is_a;
    int is_t;
    int is_h;
    int is_l;
    int is_i;
    int is_f;
    int is_error;
    int inode_width;
    int owner_width;
    int group_width;
    int size_width;
    int links_width;
    int linkpath_width;
    int is_flag;
    char *_root_paths;
    char **_paths;
    char _flags[12];
}               t_input_data;

typedef struct s_info
{
    char *path;
    struct stat st;
    char *inode;
    char type;
    char *perm;
    char *links;
    int has_xattr;
    char *owner;
    char *group;
    time_t mTime;
    time_t aTime;
    char *name;
    char *link_target;
    char *date;

} t_info;

/*      width calculator                */
void    ft_set_width(t_info *f_info, t_input_data *data);

/*      funciones de tipo FUNCTOR       */
int cmp_name_asc(void *a, void *b);
int cmp_name_desc(void *a, void *b);
int cmp_atime_asc(void *a, void *b);
int cmp_atime_desc(void *a, void *b);
int cmp_mtime_asc(void *a, void *b);
int cmp_mtime_desc(void *a, void *b);

/*       funciones para imprimir columnas de informacion    */
typedef void (*f)(t_info *entry, t_input_data *data);
void print_col_inode(t_info *entry, t_input_data *data);
void print_col_perm(t_info *entry, t_input_data *data);
void print_col_link(t_info *entry, t_input_data *data);
void print_col_owner(t_info *entry, t_input_data *data);
void print_col_group(t_info *entry, t_input_data *data);
void print_col_size(t_info *entry, t_input_data *data);
void print_col_date(t_info *entry, t_input_data *data);
void print_col_name(t_info *entry, t_input_data *data);

#endif