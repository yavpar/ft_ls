# Guía de Implementación: `ft_ls`
> Basada en las funciones autorizadas: `write`, `opendir`, `readdir`, `closedir`, `stat`, `lstat`, `getpwuid`, `getgrgid`, `listxattr`, `getxattr`, `readlink`, `malloc`, `free`, `perror`, `strerror`, `exit`

---

## Índice

1. [Visión general del algoritmo](#1-visión-general-del-algoritmo)
2. [Flags y su comportamiento](#2-flags-y-su-comportamiento)
3. [Estructuras de datos propuestas](#3-estructuras-de-datos-propuestas)
4. [Algoritmo principal paso a paso](#4-algoritmo-principal-paso-a-paso)
5. [Flag -R: ¿recursión o iteración?](#5-flag--r-recursión-o-iteración)
6. [Orden de aplicación de flags](#6-orden-de-aplicación-de-flags)
7. [Pseudocódigo por flag](#7-pseudocódigo-por-flag)
8. [Tabla resumen de funciones autorizadas por etapa](#8-tabla-resumen-de-funciones-autorizadas-por-etapa)

---

## 1. Visión General del Algoritmo

El flujo general de `ls` tiene siempre las mismas 4 fases, independientemente de los flags:

```
1. LEER     → opendir / readdir / closedir
2. FILTRAR  → aplicar flags (ocultos, tipo, etc.)
3. ORDENAR  → aplicar flags (-r, -t, -u, -f)
4. IMPRIMIR → aplicar flags (-l, -1, -g, -h)
```

Cada fase es independiente. Separar bien estas responsabilidades hace el código mantenible.

---

## 2. Flags y su Comportamiento

### `-l` — Formato largo (long format)

Muestra una línea por archivo con todos sus metadatos.

**Salida ejemplo:**
```
-rw-r--r--  1 juan  staff  4096 Mar 15 10:30 archivo.txt
drwxr-xr-x  3 juan  staff   96 Apr  1 09:00 carpeta/
```

**Campos en orden:**
```
permisos  nlinks  owner  group  size  fecha  nombre
```

**Funciones autorizadas que necesitas:**
- `stat` / `lstat` → permisos, nlinks, size, fecha, inode
- `getpwuid` → nombre del owner (uid → string)
- `getgrgid` → nombre del group (gid → string)
- `readlink` → si es symlink, muestra `nombre -> destino`
- `listxattr` → para detectar si tiene xattr (símbolo `@`)

**Pseudo ejemplo:**
```
// para cada archivo en la lista:
lstat(path, &st)
perms = calcular_permisos(st.st_mode)    // "drwxr-xr-x"
owner = getpwuid(st.st_uid)->pw_name     // "juan"
group = getgrgid(st.st_gid)->gr_name     // "staff"
size  = st.st_size                       // 4096
fecha = ctime(&st.st_mtime)             // "Mar 15 10:30"
nlink = st.st_nlink                      // 1
```

---

### `-r` — Orden inverso (reverse)

Invierte el orden final del listado. Se aplica **después** de ordenar.

**No cambia la lógica de lectura, solo la de impresión.**

```
// Sin -r: imprimir lista de i=0 a i=n-1
// Con -r: imprimir lista de i=n-1 a i=0
```

**Combinaciones comunes:**
```
ls -lr   → formato largo, orden alfabético inverso
ls -ltr  → formato largo, por fecha, más nuevo al final
```

---

### `-R` — Recursivo (recursive)

Lista el contenido de subdirectorios recursivamente.

**Formato de salida:**
```
.:
archivo1.txt  carpeta/

./carpeta:
archivo2.txt  sub/

./carpeta/sub:
archivo3.txt
```

Cada directorio encontrado se lista con su ruta relativa como encabezado.

---

### `-a` — Mostrar ocultos (all)

Incluye archivos que comienzan con `.` (incluyendo `.` y `..`).

```
// Sin -a: filtrar entradas donde d_name[0] == '.'
// Con -a: incluir TODAS las entradas
```

---

### `-t` — Ordenar por fecha de modificación (time)

En lugar de orden alfabético, ordena por `st_mtime` (más reciente primero).

```
// Comparador para sort:
// Sin -t: comparar por nombre (strcmp)
// Con -t: comparar por st_mtime (más grande primero)
```

**Combinado con `-r`:** más antiguo primero.

---

### `-i` — Mostrar número de inodo (inode)

Muestra el número de inodo antes del nombre.

```
// stat o lstat → st_ino
// ejemplo de salida:
// 123456 archivo.txt
// 123457 carpeta/
```

---

### `-h` — Tamaños legibles (human readable)

Solo útil con `-l`. Convierte bytes a unidades legibles.

```
// Sin -h: mostrar bytes exactos → 1048576
// Con -h: mostrar unidad legible → 1.0M
```

**Tabla de conversión:**
```
>= 1024^3  → GB
>= 1024^2  → MB
>= 1024    → KB
< 1024     → B
```

---

### `-u` — Ordenar por fecha de último acceso (use time)

En lugar de `st_mtime`, usa `st_atime` para ordenar y/o mostrar.

```
// Con -u solo:       ordena por st_atime
// Con -u -l:         muestra st_atime en vez de st_mtime
// Con -u -l -t:      ordena por st_atime Y lo muestra
```

---

### `-f` — Sin ordenar (no sort)

Deshabilita cualquier ordenamiento. Los archivos se muestran en el orden en que `readdir` los devuelve (orden del filesystem).

-f básicamente te dice "dame los archivos tal como el kernel los tiene en disco".

**Implica `-a`:** también muestra ocultos.

```
// Con -f: no llamar a ninguna función de sort
//         tratar igual -a (mostrar todos)
```

---

### `-g` — Formato largo sin owner

Como `-l` pero omite la columna del owner (solo muestra grupo).

```
// Con -l:   permisos nlinks owner group size fecha nombre
// Con -g:   permisos nlinks       group size fecha nombre
```

---

### `-d` — Listar directorio como archivo (directory as file)

Si el argumento es un directorio, lo muestra como si fuera un archivo en vez de listar su contenido.

```
// Sin -d: ls carpeta/ → lista el CONTENIDO de carpeta/
// Con -d: ls -d carpeta/ → muestra carpeta/ como una línea
```

---

## 3. Estructuras de Datos Propuestas

### 3.1 Struct principal: información de un archivo

```c
typedef struct s_file
{
    char            *name;          // nombre del archivo (d_name)
    char            *path;          // ruta completa (para stat)
    char            *link_target;   // destino si es symlink (readlink)
    struct stat     st;             // toda la info del stat/lstat
    char            *owner;         // string del owner (getpwuid)
    char            *group;         // string del group (getgrgid)
    char            perms[11];      // "drwxr-xr-x\0"
    int             has_xattr;      // 1 si tiene extended attributes
    struct s_file   *next;          // puntero al siguiente (lista enlazada)
}   t_file;
```

### 3.2 Struct de flags (parseados desde argv)

```c
typedef struct s_flags
{
    int l;      // -l formato largo
    int r;      // -r orden inverso
    int R;      // -R recursivo
    int a;      // -a mostrar ocultos
    int t;      // -t ordenar por tiempo
    int i;      // -i mostrar inodo
    int h;      // -h human readable
    int u;      // -u usar atime
    int f;      // -f sin ordenar
    int g;      // -g sin owner
    int d;      // -d directorio como archivo
}   t_flags;
```

### 3.3 Struct de un directorio a procesar (para -R iterativo)

```c
typedef struct s_dir
{
    char        *path;      // ruta del directorio
    struct s_dir *next;     // siguiente en la cola
}   t_dir;
```

### 3.4 Struct de contexto global

```c
typedef struct s_ctx
{
    t_flags flags;          // flags parseados
    t_dir   *dir_queue;     // cola de directorios pendientes (para -R)
    int     exit_code;      // código de salida acumulado
}   t_ctx;
```

---

## 4. Algoritmo Principal Paso a Paso

```
MAIN:
  1. parsear flags de argv           → t_flags
  2. recolectar paths de argv        → lista de strings
  3. si no hay paths → usar "."
  4. separar paths en:
       - archivos regulares          → listar primero
       - directorios                 → listar después
  5. para cada archivo regular:
       imprimir directamente
  6. para cada directorio:
       procesar_directorio(path, flags)

PROCESAR_DIRECTORIO(path, flags):
  1. opendir(path)
  2. mientras readdir() != NULL:
       a. filtrar ocultos si no -a
       b. crear t_file con la info
       c. lstat(path + "/" + name, &st)
       d. rellenar t_file (owner, group, perms...)
       e. agregar a lista enlazada
  3. closedir()
  4. si no -f: ordenar lista
  5. si -r: invertir lista
  6. imprimir lista
  7. si -R: encolar subdirectorios encontrados
```

---

## 5. Flag -R: ¿Recursión o Iteración?

### ¿Es obligatorio usar recursión?

**No.** Se puede implementar de forma iterativa usando una **cola (queue)** de directorios pendientes. Es perfectamente válido y evita stack overflows en jerarquías muy profundas.

---

### Opción A: Recursiva (más simple de entender)

```
función listar_recursivo(path):
  listar_directorio(path)
  
  para cada entrada en path:
    si es directorio Y no es "." Y no es "..":
      imprimir "\n" + nueva_ruta + ":"
      listar_recursivo(nueva_ruta)    // ← llamada recursiva
```

**Ventaja:** código corto y natural.

**Desventaja:** si hay 1000 niveles de profundidad, el stack explota.

---

### Opción B: Iterativa con cola (recomendada)

```
función listar_iterativo(path_inicial):
  cola = nueva_cola()
  encolar(cola, path_inicial)
  
  mientras cola no esté vacía:
    path_actual = desencolar(cola)
    
    imprimir path_actual + ":"
    listar_directorio(path_actual)
    
    para cada entrada en path_actual:
      si es directorio Y no es "." Y no es "..":
        nueva_ruta = path_actual + "/" + nombre
        encolar(cola, nueva_ruta)    // ← no hay recursión
    
    si cola no vacía: imprimir línea en blanco
```

**La cola es simplemente tu lista enlazada `t_dir`:**

```
encolar:
  nuevo = malloc(t_dir)
  nuevo->path = strdup(path)
  nuevo->next = NULL
  agregar al final de la lista

desencolar:
  guardar = cola->path
  cola = cola->next
  free(nodo)
  return guardar
```

---

### Comparación visual

```
Árbol de directorios:
  ./
  ├── a/
  │   └── b/
  └── c/

Recursiva:                    Iterativa (BFS):
  listar(".")                   cola: ["."]
    listar("a")                 procesar "." → cola: ["a", "c"]
      listar("a/b")             procesar "a" → cola: ["c", "a/b"]
    listar("c")                 procesar "c" → cola: ["a/b"]
                                procesar "a/b" → cola vacía
```

La iterativa usa BFS (anchura primero), la recursiva usa DFS (profundidad primero). El `ls` real usa DFS, pero para el proyecto es aceptable cualquiera de los dos.

---

## 6. Orden de Aplicación de Flags

El orden importa. Aplicarlos en el orden incorrecto da resultados distintos.

```
1. LEER       opendir/readdir → lista raw de t_file
2. FILTRAR    -a  → incluir o excluir ocultos
              -d  → no abrir directorio, mostrarlo como archivo
3. STAT       lstat/stat → rellenar st, owner, group, perms
4. ORDENAR    -f  → no ordenar (saltar este paso)
              -t  → por mtime (o atime si -u)
              alphabético → por defecto
5. INVERTIR   -r  → recorrer lista al revés
6. IMPRIMIR   -l  → formato largo
              -g  → formato largo sin owner
              -i  → agregar inodo al inicio
              -h  → tamaños legibles (solo con -l o -g)
7. RECURSION  -R  → encolar subdirectorios y volver al paso 1
```

---

## 7. Pseudocódigo por Flag

### Construir permisos (`-l`)

```
función build_perms(mode, buf[11]):
  buf[0] = tipo:
    S_ISDIR  → 'd'
    S_ISLNK  → 'l'
    S_ISCHR  → 'c'
    S_ISBLK  → 'b'
    S_ISFIFO → 'p'
    S_ISSOCK → 's'
    default  → '-'
  
  buf[1] = (mode & S_IRUSR) ? 'r' : '-'
  buf[2] = (mode & S_IWUSR) ? 'w' : '-'
  buf[3] = (mode & S_IXUSR) ? 'x' : '-'
  // ... igual para group (4-6) y other (7-9)
  buf[10] = '\0'
```

### Detectar símbolo ACL/xattr (`+` o `@`)

```
función get_acl_char(path):
  // macOS: ACL tiene prioridad
  acl = acl_get_file(path, ACL_TYPE_EXTENDED)
  si acl != NULL:
    acl_free(acl)
    return '+'
  
  // xattr como fallback
  size = listxattr(path, NULL, 0, XATTR_NOFOLLOW)
  si size > 0:
    return '@'
  
  return ' '
```

### Ordenar por tiempo (`-t`)

```
función comparar_tiempo(a, b):
  si a->st.st_mtime > b->st.st_mtime: return -1  // más nuevo primero
  si a->st.st_mtime < b->st.st_mtime: return  1
  return strcmp(a->name, b->name)                 // desempate por nombre
```

### Tamaño legible (`-h`)

```
función human_size(bytes, buf):
  si bytes >= 1024^3: sprintf(buf, "%.1fG", bytes / 1024.0^3)
  si bytes >= 1024^2: sprintf(buf, "%.1fM", bytes / 1024.0^2)
  si bytes >= 1024:   sprintf(buf, "%.1fK", bytes / 1024.0)
  sino:               sprintf(buf, "%lld",  bytes)
```

### Invertir lista enlazada (`-r`)

```
función invertir_lista(head):
  prev = NULL
  curr = head
  mientras curr != NULL:
    next = curr->next
    curr->next = prev
    prev = curr
    curr = next
  return prev   // nueva cabeza
```

### Imprimir symlink (`-l` con symlink)

```
si S_ISLNK(st.st_mode):
  n = readlink(path, buf, sizeof(buf) - 1)
  buf[n] = '\0'
  imprimir nombre + " -> " + buf
```

### Total de bloques (`-l`, primera línea)

```
// Antes de imprimir la lista, sumar los bloques:
total = 0
para cada archivo en lista:
  total += archivo->st.st_blocks / 2   // st_blocks es en 512B, ls muestra en 1K

imprimir "total " + total
```

---

## 8. Tabla Resumen de Funciones Autorizadas por Etapa

| Etapa | Función | Para qué |
|---|---|---|
| Leer directorio | `opendir` | Abrir directorio |
| Leer directorio | `readdir` | Leer cada entrada |
| Leer directorio | `closedir` | Cerrar directorio |
| Info del archivo | `lstat` | Stat sin seguir symlinks (preferir) |
| Info del archivo | `stat` | Stat siguiendo symlinks |
| Info del archivo | `readlink` | Destino de un symlink |
| Metadata | `getpwuid` | uid → nombre de usuario |
| Metadata | `getgrgid` | gid → nombre de grupo |
| Metadata | `listxattr` | Detectar xattr (símbolo `@`) |
| Metadata | `getxattr` | Leer xattr específico |
| Imprimir | `write` | Salida (ft_printf usa esto) |
| Errores | `perror` | Imprimir error con contexto |
| Errores | `strerror` | Obtener string de error |
| Memoria | `malloc` | Alocar nodos de lista, strings |
| Memoria | `free` | Liberar nodos al terminar |
| Salida | `exit` | Terminar con código de error |

---

## Notas Finales

- **Siempre usar `lstat` en vez de `stat`** para no seguir symlinks al listar. Solo usar `stat` si necesitas info del archivo destino.
- **Los errores van a `fd 2` (stderr)**, nunca a `fd 1`. Si el usuario redirige con `>`, los errores no deben contaminar el archivo.
- **`.` y `..` son entradas reales** devueltas por `readdir`. Sin `-a` debes filtrarlas. Con `-R` nunca las encoles como subdirectorios o entrarás en un loop infinito.
- **El `total` de bloques** solo aparece con `-l` y solo para el contenido de un directorio (no para archivos pasados como argumento directamente).
- **Manejo de múltiples argumentos:** si `ls` recibe varios paths, primero lista archivos regulares (sin encabezado), luego cada directorio con su nombre como encabezado (`directorio:`).
