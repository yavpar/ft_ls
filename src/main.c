#include "data_structure.h"

int list_dir(char *path, t_input_data *input);

void	errno_msg(char *s, int _errno)
{
	char	*prog_name;

	prog_name = "ls: ";
	ft_putstr_fd(prog_name, STDERR_FILENO);
	ft_putstr_fd(s, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	ft_putstr_fd(strerror(_errno), STDERR_FILENO);
	ft_putstr_fd("\n", 1);
}
/************************** */
/*      FOR PARSING         */
/************************** */
void setflag(char flag, int *_flag, t_input_data *input)
{
    // agregar el flag dentro de input->_flags[]
    int i = 0;
    char c;

    *_flag = TRUE;
    input->is_flag = TRUE;
    while ((c = input->_flags[i]) != 0)
    {
        if (c == flag)
            break;
        i++;
    }
    if (c != flag)
        input->_flags[i] = flag;
}

void addFlag(char *token, t_input_data *input)
{
    while (*token && *token == '-') token++;

    while (*token)
    {
        if (*token == 'l') setflag('l', &input->is_l, input);
        else if (*token == 'r') setflag('r', &input->is_r, input);
        else if (*token == 'a') setflag('a', &input->is_a, input);
        else if (*token == 'R') setflag('R', &input->is_R, input);
        else if (*token == 'u') setflag('u', &input->is_u, input);
        else if (*token == 'g') setflag('g', &input->is_g, input);
        else if (*token == 'f') setflag('f', &input->is_f, input);
        else if (*token == 'd') setflag('d', &input->is_d, input);
        else if (*token == 'i') setflag('i', &input->is_i, input);
        else if (*token == 'h') setflag('h', &input->is_h, input);
        else if (*token == 't') setflag('t', &input->is_t, input);
        else { (ft_putstr_fd("ft_ls: invalid option -- ", 2)); ft_putstr_fd(token, 2); ft_putstr_fd("\nUsage: ft_ls [-lrtR] [file ...]\n", 2);  input->is_error = TRUE; }
        token++;
    }
}

// agregar los path con ':' como separador path1:path2:path3 luego se llama con la funcion 'split_args(':')' 
int addDir(char *token, t_input_data *input)
{
    //verificar si existen con stat()
    struct stat file_info;
    if (stat(token, &file_info) != 0)
    {
        input->is_error = TRUE;
        int _errno = errno;
        errno_msg(token, _errno);
        return (FALSE);
    }
    if ((file_info.st_mode & S_IRUSR) == 0)
    {
        input->is_error = TRUE;
        int _errno = EACCES;
        errno_msg(token, _errno);
        return (FALSE);
    }
    //agregarlo a la cadena
    char *temp;
    if (!input->_root_paths)
        input->_root_paths = ft_strjoin("", token);
    else
    {
        temp = ft_strnjoin(3, input->_root_paths, ":", token);
        if (!temp)
            return (FALSE);
        free(input->_root_paths);
        input->_root_paths = temp;
    }
    return (TRUE);
}

int parse_input(char **av, t_input_data *input)
{
    int i;
    i = 1;

    while (av[i])
    {
        char *token = av[i];
        if (token[0] == '-')
            addFlag(token + 1, input);
        else
            addDir(token, input);
        i++;    
    }
    if (input->is_error)
    {
        if (input->_root_paths)
            free(input->_root_paths);
        return (FALSE);
    }
    input->_paths = ft_split_arg(input->_root_paths, ':');
    return (TRUE);
}

void print_parse(t_input_data *input)
{
    ft_printf("programa: ls\n");
    ft_printf("flags: ");
    if (input->is_flag)
        ft_printf("%s\n", input->_flags);
    else
        ft_printf("No Flags\n");
    ft_printf("file(s): ");
    if (input->_paths)
    {
        int i = 0;
        while (input->_paths[i])
        {
            ft_printf("%s ", input->_paths[i]);
            i++;
        }
        ft_printf("\n");
    }
    else
        ft_printf(".\n");
}

/************************** */
/*      MAIN OPERATIONS     */
/************************** */

// ordena 'data' en 'dir' con respecto a los flags en input
int sort_data_dir(t_list **dir, t_list *data, t_input_data *input)
{
    int pos;
    int (*cmp)(void *, void *);

    pos = 0;

    if (input->is_t && input->is_r) // add && is_u for bonus [-rut]
        cmp = cmp_atime_asc;
    // BONUS: else if (input->is_t && input->is_u) [-tu]
    //    cmp = cmp_atime_desc;
    else if (input->is_t && input->is_r) // [-tr]
        cmp = cmp_mtime_desc;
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

/*
**  ft_set_width — actualiza los anchos maximos de cada columna en 'data'
**  Se llama por cada entrada encontrada en get_data_dir.
**  Compara el strlen del campo actual con el maximo guardado
**  y actualiza si el nuevo es mayor.
*/
void ft_set_width(t_info *f_info, t_input_data *data)
{
    int len;

    /* inode — numero convertido a string por ft_itoa */
    if (f_info->inode)
    {
        len = (int)ft_strlen(f_info->inode);
        if (len > data->inode_width)
            data->inode_width = len;
    }
    /* links — numero de hard links convertido a string */
    if (f_info->links)
    {
        len = (int)ft_strlen(f_info->links);
        if (len > data->links_width)
            data->links_width = len;
    }
    /* owner — nombre del usuario (variable segun el sistema) */
    if (f_info->owner)
    {
        len = (int)ft_strlen(f_info->owner);
        if (len > data->owner_width)
            data->owner_width = len;
    }
    /* group — nombre del grupo */
    if (f_info->group)
    {
        len = (int)ft_strlen(f_info->group);
        if (len > data->group_width)
            data->group_width = len;
    }
    /* size — tamaño en bytes como string (o human readable con -h) */
    {
        char *_size = ft_itoa((int)f_info->st.st_size);
        len = (int)ft_strlen(_size);
        if (len > data->size_width)
            data->size_width = len;
        free(_size);
    }
    /* link_target — path del symlink con " -> target" */
    if (f_info->link_target)
    {
        len = (int)ft_strlen(f_info->link_target);
        if (len > data->linkpath_width)
            data->linkpath_width = len;
    }
}

int ft_get_data_entry(char *path, t_info *f_info, struct dirent *entry, t_input_data *data)
{
    f_info->path  = ft_strdup(path);
    f_info->name  = ft_strdup(entry->d_name);
    f_info->inode = ft_itoa((int)entry->d_ino);
    f_info->mTime = f_info->st.st_mtime;
    f_info->aTime = f_info->st.st_atime;
    f_info->links = ft_itoa((int)f_info->st.st_nlink);
    f_info->perm  = ft_get_perm(f_info->st.st_mode);
    if (f_info->perm)
        f_info->type = f_info->perm[0];
    f_info->has_xattr    = ft_has_xattr(path);
    f_info->owner        = ft_get_owner(f_info->st.st_uid);
    f_info->group        = ft_get_group(f_info->st.st_gid);
    f_info->link_target  = ft_get_link(path);
    
    ft_set_width(f_info, data);

    return (0);
}

// recorre el directorio y guarda una lista con la informacion de cada archivo/directorio encontrado
// la lista se crea ya ordenadamente con respecto los flags
int get_data_dir(t_list **lst_dir, char *path, t_input_data *input)
{
    DIR *dir;
    struct dirent *entry;
    char *new_path;

    dir = opendir(path);
    if (!dir)
    {
        ft_putstr_fd(C_RED, STDERR_FILENO);
        ft_putstr_fd("opendir falló con path: [", STDERR_FILENO);
        ft_putstr_fd(path ? path : "NULL", STDERR_FILENO);
        ft_putstr_fd("] error: ", STDERR_FILENO);
        ft_putstr_fd(strerror(errno), STDERR_FILENO);
        ft_putstr_fd(C_RESET "\n", STDERR_FILENO);
        return (1);
    }

    errno = 0;
    while ((entry = readdir(dir)) != NULL)
    {
        if (ft_strncmp(entry->d_name, ".", 2) == 0 ||
            ft_strncmp(entry->d_name, "..", 3) == 0)
            continue ;

        t_info *file_info = ft_calloc(1, sizeof(t_info));
        if (!file_info)
            { closedir(dir); ft_printf("GET_DATA_DIR: error de calloc\n"); return 788; }

        new_path = ft_join_path(path, entry->d_name);
        t_list *target = ft_lstnew(file_info);
        if (!target)
            { free(file_info); closedir(dir); ft_printf("GET_DATA_DIR: error de ft_sltnew()\n"); return 789; }

        lstat(new_path, &file_info->st);
        ft_get_data_entry(new_path, file_info, entry, input);

        sort_data_dir(lst_dir, target, input);

        free(new_path);
    }
    closedir(dir);
    if (!entry && errno)
    {
        ft_printf("GET_DATA_DIR: error de readdir() error=%d\n", errno);
        return(2);//ERROR de 'readdir(dir)'
    }
    return (0);
}


void print_info(t_info *f)
{
    ft_printf(C_BOLD C_BLUE "%s" C_RESET "\n", f->name ? f->name : "(null)");
    ft_printf("  " C_YELLOW "path"      C_RESET " = %s\n", f->path       ? f->path       : "(null)");
    ft_printf("  " C_YELLOW "type"      C_RESET " = %c\n", f->type ? f->type : '?');
    ft_printf("  " C_YELLOW "perm"      C_RESET " = %s\n", f->perm       ? f->perm       : "(null)");
    ft_printf("  " C_YELLOW "inode"     C_RESET " = %s\n", f->inode      ? f->inode      : "(null)");
    ft_printf("  " C_YELLOW "links"     C_RESET " = %s\n", f->links      ? f->links      : "(null)");
    ft_printf("  " C_YELLOW "owner"     C_RESET " = %s\n", f->owner      ? f->owner      : "(null)");
    ft_printf("  " C_YELLOW "group"     C_RESET " = %s\n", f->group      ? f->group      : "(null)");
    ft_printf("  " C_YELLOW "size"      C_RESET " = %d\n", (int)f->st.st_size);
    ft_printf("  " C_YELLOW "mtime"     C_RESET " = %d\n", (int)f->mTime);
    ft_printf("  " C_YELLOW "atime"     C_RESET " = %d\n", (int)f->aTime);
    ft_printf("  " C_YELLOW "has_xattr" C_RESET " = %d\n", f->has_xattr);
    ft_printf("  " C_YELLOW "link_tgt"  C_RESET " = %s\n", f->link_target ? f->link_target : "(none)");
    ft_printf("\n");
}

void print_data_dir(t_list **dir)
{
    t_list  *current;
    t_info  *info;

    if (!dir || !*dir)
        return ;
    current = *dir;
    while (current)
    {
        info = (t_info *)current->content;
        if (info)
            print_info(info);//ft_print_entry()
        current = current->next;
    }
}



/************************** */
/*      MAIN LOOP           */
/************************** */

void ls_recursion(t_list **oldNode, t_input_data *input)
{
    t_list  *current;
    t_info  *file_info;

    current = *oldNode;
    while (current)
    {
        file_info = (t_info *)current->content;
        if (file_info->type == 'd'
            && ft_strncmp(file_info->name, ".", 2) != 0
            && ft_strncmp(file_info->name, "..", 3) != 0)
        {
            ft_printf(C_CYAN "  [R] recursion → path:[%s] name:[%s]\n" C_RESET,
                file_info->path ? file_info->path : "NULL",
                file_info->name ? file_info->name : "NULL");
            list_dir(file_info->path, input);
        }
        current = current->next;
    }
}

int ft_has_dir(t_list **dir)
{
    t_list *current;
    t_info *target;

    current = *dir;
    while (current)
    {
        target = (t_info *)current->content;
        if (target->type == 'd'
            && ft_strncmp(target->name, ".", 2) != 0
            && ft_strncmp(target->name, "..", 3) != 0)
            return (TRUE);
        current = current->next;
    }
    return (FALSE);
}

int list_dir(char *path, t_input_data *input)
{
    t_list *new_dir = NULL;

    if (get_data_dir(&new_dir, path, input) == 0)
        print_data_dir(&new_dir);//, path, input);
    else
        ft_printf(C_RED "hubo error\n" C_RESET);

    if (input->is_R && new_dir && ft_has_dir(&new_dir))
        ls_recursion(&new_dir, input);

    ft_lstclear(&new_dir, free);
    return (0);
}

void ft_ls(t_input_data *input)
{
    int i;
    char **path;

    i = 0;
    path = input->_paths;

    if (!input->_paths)
        list_dir(".", input);
    else
    {
        while (path[i])
        {
            list_dir(path[i], input);
            i++;
        }
    }
}


int main(int ac, char **av)
{
    t_input_data _input = {0};
    if (ac == 1)
    {
        ft_putstr_fd("Usage: ft_ls [-lrtR] [file ...]\n", 2);
        return (1);
    }
    if (parse_input(av, &_input))
        print_parse(&_input);
    ft_ls(&_input);
    return (0);
}