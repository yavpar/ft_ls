#include "ft_ls_bonus.h"

/*
**  print_col_perm — permisos + indicador de atributos de seguridad.
**
**  ls imprime UN caracter tras los 10 de permisos, con esta prioridad:
**      '+'  el archivo tiene una ACL POSIX
**      '.'  tiene contexto SELinux pero no ACL
**      ' '  ninguno de los dos
**
**  El '+' gana: un archivo con ACL lo muestra aunque tambien tenga
**  contexto SELinux (en Fedora casi todos lo tienen).
**
**  Tras el indicador va el espacio separador de la columna, de ahi
**  que el caso sin nada imprima DOS espacios: el hueco del indicador
**  mas el separador.
*/
void print_col_perm(t_info *entry, t_input_data *data)
{
    (void)data;
    ft_printf("%s", entry->perm);
    if (entry->has_acl)
        ft_printf("+ ");
    else if (entry->has_selinux)
        ft_printf(". ");
    else
        ft_printf("  ");
}
