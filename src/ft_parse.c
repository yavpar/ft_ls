#include "data_structure.h"

/************************** */
/*      FOR PARSING         */
/************************** */

// static void print_parse(t_input_data *input)
// {
//     ft_printf("programa: %s\n", PROG_NAME);
//     ft_printf("flags: ");
//     if (input->is_flag)
//         ft_printf("%s\n", input->_flags);
//     else
//         ft_printf("No Flags\n");
//     ft_printf("file(s): ");
//     if (input->_paths)
//     {
//         int i = 0;
//         while (input->_paths[i])
//         {
//             ft_printf("%s ", input->_paths[i]);
//             i++;
//         }
//         ft_printf("\n\n\n");
//     }
//     else
//         ft_printf(".\n\n\n");
// }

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

static void addFlag2(char *token, t_input_data *input)
{
        if (*token == 'd')
            setflag('d', &input->is_d, input);
        else if (*token == 'i')
            setflag('i', &input->is_i, input);
        else if (*token == 'h')
            setflag('h', &input->is_h, input);
        else if (*token == 't')
            setflag('t', &input->is_t, input);
        else if (*token == 'G')
            setflag('G', &input->is_G, input);
        else 
        {
            input->_strrno = ft_strnjoin(3, "ft_ls: invalid option -- ", token, "\nUsage: ft_ls [-lrtR] [file ...]\n");// agregar udfgGhi para BONUS
            input->is_error = TRUE;
        }
}

static void addFlag(char *token, t_input_data *input)
{
    if (*token == '\0')
    {
        input->_strrno = ft_strnjoin(3, "ft_ls: invalid option -- ", token, "\nUsage: ft_ls -l[rtR] [file ...]\n");// agregar udfgGhi para BONUS
        input->is_error = TRUE;
    }
    while (*token && input->is_error == FALSE)
    {
        if (*token == 'l') 
            setflag('l', &input->is_l, input);
        else if (*token == 'r')
            setflag('r', &input->is_r, input);
        else if (*token == 'a')
            setflag('a', &input->is_a, input);
        else if (*token == 'R')
            setflag('R', &input->is_R, input);
        else if (*token == 'u')
            setflag('u', &input->is_u, input);
        else if (*token == 'g')
            setflag('g', &input->is_g, input);
        else if (*token == 'f')
            setflag('f', &input->is_f, input);
        else
            addFlag2(token, input);
        token++;
    }
}

// agregar los path con ':' como separador path1:path2:path3 luego se llama con la funcion 'split_args(':')' 
static int addDir(char *token, t_input_data *input)
{
    //struct stat file_info;
    char        *temp;

    if (input->is_flag == FALSE)
    {
        input->_strrno = ft_strnjoin(3, "ft_ls: invalid option -- ", token, "\nUsage: ft_ls -l[rtR] [file ...]\n");// agregar udfgGhi para BONUS
        input->is_error = TRUE;
    }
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
    char *token;

    input->is_error = FALSE;
    i = 1;
    while (av[i])
    {
        token = av[i];
        if (*token == '-')
        {
            while (*token && *token == '-')
                token++;
            addFlag(token, input);
        }
        else
            addDir(token, input); 
        i++;
    }
    if (input->is_error) 
        return (TRUE);
    input->_paths = ft_split_arg(input->_root_paths, ':');
    //print_parse(input);
    return (FALSE);
}