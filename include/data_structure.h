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
    int is_a;
    int is_t;
    int is_h;
    int is_l;
    int is_i;
    int is_f;
    int is_error;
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

/*      funciones de tipo FUNCTOR       */
int cmp_name_asc(void *a, void *b);
int cmp_name_desc(void *a, void *b);
int cmp_atime_asc(void *a, void *b);
int cmp_atime_desc(void *a, void *b);
int cmp_mtime_asc(void *a, void *b);
int cmp_mtime_desc(void *a, void *b);

#endif