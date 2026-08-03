#include "data_structure.h"

// void print_col_perm(t_info *entry, t_input_data *data)
// {
//     if (entry->name[0] == '.')
//     {
//         if (data->is_l && data->is_a)
//         {
//             ft_printf("%s",entry->perm);
//             if (entry->has_xattr)
//                 ft_printf("@ ");
//             else if (entry->has_acl)
//                 ft_printf("+ ");
//             else
//                 ft_printf(" ");
//         }
//     }
//     else
//     {
//         ft_printf("%s",entry->perm);
//         if (entry->has_xattr)
//             ft_printf("@ ");
//         else if (entry->has_acl)
//             ft_printf("+ ");
//         else
//             ft_printf(" ");
//     }
// }
void print_col_perm(t_info *entry, t_input_data *data)
{
    if (entry->name[0] == '.' && !(data->is_l && data->is_a))
        return ;
    ft_printf("%s", entry->perm);
    if (entry->has_acl)
        ft_printf("+ ");
    else
        ft_printf(" ");
}