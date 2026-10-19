# Refactor — funciones de mas de 25 lineas

Las 5 funciones que exceden el limite, con el codigo propuesto.
Criterios: max 25 lineas de cuerpo, max 80 columnas, max 5 variables.

| Funcion | Archivo | Lineas | Tras refactor |
|---|---|---|---|
| `ft_get_data_entry` | `ft_list_dir.c:86` | 33 | 13 + 2 auxiliares |
| `get_data_dir` | `ft_list_dir.c:165` | 28 | 19 + 1 auxiliar |
| `ft_set_width2` | `ft_utils_ls.c:70` | 28 | 14 + 1 auxiliar |
| `parse_input` | `ft_parse.c:156` | 26 | 17 + 1 auxiliar |
| `print_entry` | `ft_print.c:24` | 26 | 16 + 1 auxiliar |

---

## 1. `ft_get_data_entry` — 33 lineas

**Problema.** Hace tres cosas distintas: rellenar campos, decidir el
formato del tamaño, y gestionar el fallo de memoria.

**Propuesta.** Extraer dos auxiliares. `fill_size` aisla la bifurcacion
de dispositivos; `mem_error` centraliza el mensaje de error, que ademas
se repite en `get_data_dir`.

```c
/*
**  fill_size — para dispositivos de bloque/caracter ls no muestra el
**  tamaño sino "major, minor"; el campo size se compone despues, en
**  compose_dev_size, cuando ya se conocen los anchos del directorio.
*/
static void	fill_size(t_info *i)
{
	if (S_ISBLK(i->st.st_mode) || S_ISCHR(i->st.st_mode))
	{
		i->dev_major = ft_itoa((int)major(i->st.st_rdev));
		i->dev_minor = ft_itoa((int)minor(i->st.st_rdev));
		i->size = ft_strdup("");
	}
	else
		i->size = ft_itoa((int)i->st.st_size);
}

/*
**  mem_error — marca el fallo de memoria y lo propaga.
**  fatal corta los bucles de recorrido; exit_code llega hasta main.
*/
int	mem_error(t_input_data *data)
{
	ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
	data->exit_code = 2;
	data->fatal = 1;
	return (1);
}

static void	fill_meta(char *path, t_info *i)
{
	i->path = ft_strdup(path);
	i->inode = ft_ulltoa((unsigned long long)i->st.st_ino);
	i->mTime = i->st.st_mtime;
	i->aTime = i->st.st_atime;
	i->links = ft_itoa((int)i->st.st_nlink);
	i->perm = ft_get_perm(i->st.st_mode);
	i->has_xattr = ft_has_xattr(path);
	i->owner = ft_get_owner(i->st.st_uid);
	i->group = ft_get_group(i->st.st_gid);
	i->link_target = ft_get_link(path);
}

int	ft_get_data_entry(char *path, t_info *i, char *name, t_input_data *data)
{
	i->name = ft_strdup(name);
	fill_meta(path, i);
	if (i->perm)
		i->type = i->perm[0];
	if (!data->has_dir && i->type == 'd')
		data->has_dir = TRUE;
	fill_size(i);
	if (has_null_field(i))
		return (mem_error(data));
	ft_set_width(i, data);
	data->total += i->st.st_blocks;
	return (0);
}
```

**Resultado:** 13 lineas de cuerpo. `mem_error` queda publica (sin
`static`) para reutilizarla en `get_data_dir`; añade su prototipo en
`ft_ls.h`.

---

## 2. `get_data_dir` — 28 lineas

**Problema.** El bloque de error de `alloc_structs` ocupa 7 lineas
dentro del bucle.

**Propuesta.** Con `mem_error` ya extraida en el punto 1, el bloque se
reduce a dos lineas.

```c
int	get_data_dir(t_list **lst_dir, char *path, t_input_data *input)
{
	DIR				*dir;
	struct dirent	*entry;
	t_info			*file_info;
	t_list			*target;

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
			return (closedir(dir), mem_error(input));
		if (read_entry(file_info, entry->d_name, input, path) == 0)
			return (err_in_readdir(file_info, target, lst_dir, dir));
		sort_struct(lst_dir, target, input);
	}
	closedir(dir);
	return (0);
}
```

**Resultado:** 19 lineas. El operador coma `(closedir(dir), mem_error(input))`
evalua ambas expresiones y devuelve la ultima — es idiomatico en 42 para
encadenar limpieza y retorno sin gastar lineas.

Si prefieres evitarlo por legibilidad:

```c
		if (alloc_structs(&file_info, &target) == 0)
		{
			closedir(dir);
			return (mem_error(input));
		}
```

Eso son 21 lineas, igualmente dentro del limite.

---

## 3. `ft_set_width2` — 28 lineas

**Problema.** Cuatro bloques identicos repitiendo el patron
"medir, comparar, actualizar".

**Propuesta.** Una auxiliar que encapsule ese patron.

```c
/*
**  upd_width — si str es mas largo que el maximo actual, lo actualiza.
**  Centraliza el patron "medir, comparar, guardar" que se repite en
**  cada columna.
*/
static void	upd_width(char *str, int *width)
{
	int	len;

	if (!str)
		return ;
	len = (int)ft_strlen(str);
	if (len > *width)
		*width = len;
}

static void	ft_set_width2(t_info *f_info, t_input_data *data)
{
	upd_width(f_info->group, &data->group_width);
	upd_width(f_info->size, &data->size_width);
	upd_width(f_info->link_target, &data->linkpath_width);
	upd_width(f_info->dev_major, &data->major_width);
	upd_width(f_info->dev_minor, &data->minor_width);
}
```

**Resultado:** 5 lineas de cuerpo, y `upd_width` otras 6.

Nota: el bloque de `size` en tu version actual no tiene guarda `if`
(esta envuelto en llaves sueltas). `upd_width` añade la comprobacion
de NULL para todos por igual, lo que ademas cierra un posible
`ft_strlen(NULL)`.

**Bonus:** `ft_set_width` (22 lineas) tiene el mismo patron repetido
tres veces. Con `upd_width` bajaria a 5 lineas:

```c
void	ft_set_width(t_info *f_info, t_input_data *data)
{
	if (data->is_a == 0 && f_info->name[0] == '.')
		return ;
	upd_width(f_info->inode, &data->inode_width);
	upd_width(f_info->links, &data->links_width);
	upd_width(f_info->owner, &data->owner_width);
	ft_set_width2(f_info, data);
}
```

Y entonces las dos podrian fusionarse en una sola de 8 lineas, haciendo
innecesaria `ft_set_width2`.

---

## 4. `parse_input` — 26 lineas

**Problema.** Mezcla el bucle de argumentos con la validacion final.

**Propuesta.** Extraer el tratamiento de un argumento.

```c
/*
**  handle_arg — clasifica un argumento: flag o ruta.
**  is_flag valida TODOS los caracteres antes de que addFlag active
**  ninguno, para no dejar el struct a medio rellenar si uno falla.
*/
static void	handle_arg(char *token, t_input_data *input)
{
	if (*token == '-')
	{
		if (is_flag(token + 1, input) == TRUE)
			addFlag(token + 1, input);
	}
	else
		addDir(token, input);
}

int	parse_input(char **av, t_input_data *input)
{
	int	i;

	input->is_error = FALSE;
	i = 1;
	while (av[i] && input->is_error == FALSE)
	{
		handle_arg(av[i], input);
		i++;
	}
	if (input->is_error == TRUE)
		return (FALSE);
	input->_paths = ft_split_arg(input->_root_paths, ':');
	if (input->_root_paths && !input->_paths)
	{
		input->is_error = TRUE;
		return (parse_error(2, PROG_NAME, ": memory exhausted\n"));
	}
	return (TRUE);
}
```

**Resultado:** 17 lineas, y desaparece la variable `token`.

---

## 5. `print_entry` — 26 lineas

**Problema.** El bucle anidado de columnas ocupa 10 lineas dentro de
la funcion.

**Propuesta.** Extraer la impresion de una entrada.

```c
/*
**  print_one — imprime una entrada recorriendo el array de columnas.
**  Sin -l solo salen inodo y nombre; el resto de columnas pertenecen
**  al formato largo.
*/
static void	print_one(t_info *info, t_input_data *data, funct *cols)
{
	int	i;

	i = 0;
	while (cols[i])
	{
		if (data->is_l || cols[i] == print_col_inode
			|| cols[i] == print_col_name)
			cols[i](info, data);
		i++;
	}
}

void	print_entry(t_list **new_dir, t_input_data *data, char *path, int argc)
{
	t_list	*current;
	funct	cols[9];

	cols[0] = print_col_inode;
	cols[1] = print_col_perm;
	cols[2] = print_col_link;
	cols[3] = print_col_owner;
	cols[4] = print_col_group;
	cols[5] = print_col_size;
	cols[6] = print_col_date;
	cols[7] = print_col_name;
	cols[8] = NULL;
	if (data->is_l)
		print_header(path, data, argc);
	else if (path != NULL && (data->dir_count > 1 || data->is_R))
		ft_printf("%s:\n", path);
	data->print_count++;
	current = *new_dir;
	while (current)
	{
		print_one((t_info *)current->content, data, cols);
		current = current->next;
	}
}
```

**Resultado:** 20 lineas. El array se rellena elemento a elemento porque
la Norma prohibe inicializar en la declaracion.

Si tu evaluador no aplica ese criterio a los arrays, la version con
inicializador directo baja a 12 lineas:

```c
	funct	cols[] = {print_col_inode, print_col_perm, print_col_link,
		print_col_owner, print_col_group, print_col_size,
		print_col_date, print_col_name, NULL};
```

---

## Orden de aplicacion sugerido

1. **`mem_error`** primero — la usan los puntos 1 y 2
2. **`upd_width`** — simplifica `ft_set_width` y `ft_set_width2` a la vez
3. El resto en cualquier orden

## Tras aplicarlo

```bash
make re && ./test1_ft_ls.sh . && ./test2_ft_ls.sh
```

Son refactorizaciones sin cambio de comportamiento: los 141 tests deben
seguir pasando identicos.

## Prototipos a añadir en `ft_ls.h`

```c
int     mem_error(t_input_data *data);
```

Las demas auxiliares son `static` y no necesitan declaracion.
