#ifndef DATA_STRUCTURE_H
#define DATA_STRUCTURE_H

#include "libft.h" 
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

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
    char _flags[12];
}               t_input_data;

#endif