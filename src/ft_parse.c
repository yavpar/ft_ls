#include "data_structure.h"

/************************** */
/*      FOR PARSING         */
/************************** */

static void print_parse(t_input_data *input)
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

static void setflag(char flag, int *_flag, t_input_data *input)
{
    int i = 0;
    char c;

    *_flag = TRUE;// true el is_[lrtR][gfuidhG]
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

static void addFlag(char *token, t_input_data *input)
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
static int addDir(char *token, t_input_data *input)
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


