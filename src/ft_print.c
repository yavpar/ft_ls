#include "data_structure.h"

// elimina ".0" antes de la letra: "124.0K" -> "124K"
// modifica el string in-place, no realloca, no libera
void change_format(char *s)
{
    int i;
    int j;

    i = 0;
    while (s[i] && s[i] != '.')
        i++;
    if (!s[i])
        return ;
    // si el decimal es ".0", eliminarlo; si no, GNU lo mantiene
    if (s[i + 1] != '0')
        return ;
    j = i;
    i += 2;               // saltar ".0"
    while (s[i])          // desplazar el resto (la letra) sobre el punto
        s[j++] = s[i++];
    s[j] = '\0';
}

// preguntar a claude como introducir esta funcion limpiamente en 'get_data_dir()'
void print_entry(t_list **new_dir, t_input_data *data, char *path, int argc)
{
    int i;
    t_list *current;
    t_info *info;
    funct colunms[] = {print_col_inode, print_col_perm, print_col_link,\
        print_col_owner, print_col_group, print_col_size, print_col_date,\
        print_col_name, NULL };

    if (path != NULL && (argc > 3 || data->is_R || data->print_count != 0))
        ft_printf("%s:\n", path);
    if (path != NULL)
    {
        if (data->is_h)
        {
            char *h = ft_size_human(data->total * 512);   // bloques → bytes
            change_format(h);
            ft_printf("total %s\n", h);
            free(h);
        }
        else
            ft_printf("total %d\n", data->total / 2);
    }
    data->print_count++;
    current = *new_dir;
    while (current)
    {
        info = (t_info *)current->content;
        i = 0;
        while (colunms[i])
        {
            colunms[i](info, data);
            i++;
        }
        current = current->next;
    }
}

void print_width(int width_max, char *str)
{
    int width = width_max;
    int space = width - ft_strlen(str);

    while (space)
    {
        ft_printf(" ");
        --space;
    }
}

void print_directory(t_list **dirs, t_list **files, t_input_data *input)
{
    if (dirs && *dirs)
    {
        print_entry(dirs, input, NULL, 0);
        ft_lstclear(dirs, free);
    }
    if (files && *dirs)
    {
        print_entry(files, input, NULL, 0); 
        ft_lstclear(files, free);
    }
}
