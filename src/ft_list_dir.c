#include "data_structure.h"

// ordena 'data' en 'dir' con respecto a los flags en input
int sort_struct(t_list **dir, t_list *data, t_input_data *input)
{
    int pos;
    int (*cmp)(void *, void *);

    pos = 0;

    if (input->is_t && input->is_u && input->is_r) //[-tur]
        cmp = cmp_atime_asc;
    else if (input->is_t && input->is_u)// [-tu]
        cmp = cmp_atime_desc;
    else if (input->is_t && input->is_r) // [-tr]
        cmp = cmp_mtime_asc;
    else if (input->is_t) // [-t]
        cmp = cmp_mtime_desc;
    else if (input->is_r) // [-r]
        cmp = cmp_name_desc;
    else
        cmp = cmp_name_asc;

    pos = ft_lst_find_if(dir, data, cmp);
    ft_lst_insert(dir, data, pos);
    return TRUE;
}

static void ft_set_width2(t_info *f_info, t_input_data *data)
{
    int len;

    if (f_info->group)
    {
        len = (int)ft_strlen(f_info->group);
        if (len > data->group_width)
            data->group_width = len;
    }
    {
        len = (int)ft_strlen(f_info->size);
        if (len > data->size_width)
            data->size_width = len;
    }
    if (f_info->link_target)
    {
        len = (int)ft_strlen(f_info->link_target);
        if (len > data->linkpath_width)
            data->linkpath_width = len;
    }
}


/*
**  ft_set_width — actualiza los anchos maximos de cada columna en 'data'
**  Se llama por cada entrada encontrada en get_data_dir.
**  Compara el strlen del campo actual con el maximo guardado
**  y actualiza si el nuevo es mayor.
*/
void ft_set_width(t_info *f_info, t_input_data *data)
{
    int len;
    if (data->is_a == 0 && (f_info->name[0] == '.'))
        return;
    if (f_info->inode)
    {
        len = (int)ft_strlen(f_info->inode);
        if (len > data->inode_width)
            data->inode_width = len;
    }
    if (f_info->links)
    {
        len = (int)ft_strlen(f_info->links);
        if (len > data->links_width)
            data->links_width = len;
    }
    if (f_info->owner)
    {
        len = (int)ft_strlen(f_info->owner);
        if (len > data->owner_width)
            data->owner_width = len;
    }
    ft_set_width2(f_info, data);
}

int ft_get_data_entry(char *path, t_info *f_info, char *name, t_input_data *data)
{
    f_info->path  = ft_strdup(path);
    f_info->name  = ft_strdup(name);
    f_info->inode = ft_ulltoa((unsigned long long)f_info->st.st_ino);
    f_info->mTime = f_info->st.st_mtime;
    f_info->aTime = f_info->st.st_atime;
    f_info->links = ft_itoa((int)f_info->st.st_nlink);
    f_info->perm  = ft_get_perm(f_info->st.st_mode);
    if (f_info->perm)
        f_info->type = f_info->perm[0];
    if (!data->has_dir && f_info->type == 'd')
        data->has_dir = TRUE;
    f_info->has_xattr = ft_has_xattr(path);
    f_info->has_acl = ft_has_acl(path);
    f_info->owner = ft_get_owner(f_info->st.st_uid);
    f_info->group = ft_get_group(f_info->st.st_gid);
    f_info->link_target = ft_get_link(path);
    if (data->is_h)
        f_info->size = ft_size_human(f_info->st.st_size);
    else
        f_info->size = ft_itoa((int)f_info->st.st_size);
    ft_set_width(f_info, data);
    data->total += f_info->st.st_blocks;
    return (0);
}

//reutilizar esta funcion y agregar condicion cuando sea un directorio
// if (S_ISDIR) OK se llama a dir 
DIR *open_dir(char *path, t_input_data *input)
{
    DIR *dir = NULL;

    input->total = input->st.st_blocks;
    dir = opendir(path);
    if (!dir)
    {
        ft_printf("total %d\n", input->total);
        opendir_error(path, errno);
        return (NULL);
    }
    return(dir);
}

int read_entry(t_info *file_info, char *name, t_input_data *input, char *path)
{
    char *new_path;

    new_path = ft_join_path(path, name);
    if (!new_path)
        return (0);
    if (lstat(new_path, &file_info->st))
    {
        opendir_error(path, errno);
        free(new_path);
        return (0);
    }
    ft_get_data_entry(new_path, file_info, name, input);
    free(new_path);
    return (1);
}

// recorre el directorio y guarda una lista con la informacion de cada archivo/directorio encontrado
// la lista se crea ya ordenadamente con respecto los flags
int get_data_dir(t_list **lst_dir, char *path, t_input_data *input)
{
    DIR *dir;
    struct dirent *entry;
    t_info *file_info;
    t_list *target;

    dir = open_dir(path, input);
    if (!dir)
        return (1);
    input->total = 0;
    input->has_dir = FALSE;
    while ((entry = readdir(dir)) != NULL)
    {
        if (!input->is_a && entry->d_name[0] == '.')
            continue ;
        if (alloc_structs(&file_info, &target) == 0)
            return (1);
        if (read_entry(file_info, entry->d_name, input, path) == 0)
           return (err_in_readdir(file_info, target, lst_dir, dir));
        sort_struct(lst_dir, target, input);
    }
    closedir(dir);
    return (0);
}
