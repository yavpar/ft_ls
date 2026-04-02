# Funciones C — Referencia Profunda: Prototipos, Retorno e Internals del Kernel

> Guía para programadores con base en sistemas Unix/C. Cada función es analizada desde su prototipo hasta cómo interactúa con el kernel de Linux.

---

## Índice

1. [write](#1-write)
2. [opendir](#2-opendir)
3. [readdir](#3-readdir)
4. [closedir](#4-closedir)
5. [stat](#5-stat)
6. [lstat](#6-lstat)
7. [getpwuid](#7-getpwuid)
8. [getgrgid](#8-getgrgid)
9. [listxattr](#9-listxattr)
10. [getxattr](#10-getxattr)
11. [time](#11-time)
12. [ctime](#12-ctime)
13. [readlink](#13-readlink)
14. [malloc](#14-malloc)
15. [free](#15-free)
16. [perror](#16-perror)
17. [strerror](#17-strerror)
18. [exit](#18-exit)

---

## 1. `write`

### Prototipo
```c
#include <unistd.h>

ssize_t write(int fd, const void *buf, size_t count);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `fd` | `int` | File descriptor destino (0=stdin, 1=stdout, 2=stderr, o cualquier fd abierto) |
| `buf` | `const void *` | Puntero al buffer con los datos a escribir |
| `count` | `size_t` | Número de bytes a escribir desde `buf` |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Número de bytes efectivamente escritos (puede ser < `count`) |
| Error | `-1` y `errno` se establece |

**Errores comunes en `errno`:**
- `EBADF` — `fd` no es un file descriptor válido o no está abierto para escritura
- `EFAULT` — `buf` apunta fuera del espacio de direcciones del proceso
- `EINTR` — la llamada fue interrumpida por una señal antes de escribir nada
- `ENOSPC` — no hay espacio en el dispositivo
- `EPIPE` — el extremo de lectura de un pipe está cerrado

### Cómo trabaja internamente / Kernel

1. La llamada entra al kernel vía `syscall(SYS_write, fd, buf, count)`.
2. El kernel busca el `fd` en la **tabla de file descriptors del proceso** (`task_struct → files_struct → fd_array[]`).
3. Cada entrada apunta a un `struct file`, que contiene el offset actual y un puntero a `file_operations`.
4. El kernel invoca `file_operations->write()` del driver/VFS correspondiente.
5. Para archivos regulares, escribe en el **page cache** (memoria) y marca las páginas como *dirty*.
6. Un hilo del kernel (`pdflush`/`kworker`) eventualmente sincroniza las páginas sucias al almacenamiento físico (escritura diferida).
7. Para `stdout` en terminal, el driver TTY maneja el buffer y envía los bytes al dispositivo.

```
Proceso → syscall write() → VFS → page cache → driver → hardware
```

> **Nota:** `write()` puede retornar menos bytes de los solicitados sin ser error (partial write). Siempre verificar que el retorno == `count`.

---

## 2. `opendir`

### Prototipo
```c
#include <dirent.h>

DIR *opendir(const char *name);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `name` | `const char *` | Ruta (absoluta o relativa) del directorio a abrir |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Puntero a `DIR *` (stream del directorio) |
| Error | `NULL` y `errno` se establece |

**Errores comunes:**
- `EACCES` — permiso denegado
- `ENOENT` — el directorio no existe
- `ENOTDIR` — la ruta existe pero no es un directorio
- `EMFILE` / `ENFILE` — demasiados archivos abiertos

### Estructura `DIR`

`DIR` es un tipo opaco definido internamente en la libc. Su implementación típica en glibc contiene:

```c
/* Representación conceptual — no acceder directamente */
struct __dirstream {
    int    fd;           /* File descriptor del directorio */
    char   *buf;         /* Buffer interno para entradas leídas */
    size_t allocation;   /* Tamaño del buffer */
    size_t size;         /* Bytes válidos en el buffer */
    size_t offset;       /* Offset dentro del buffer */
    off_t  filepos;      /* Posición en el directorio */
};
```

No se debe acceder a los campos de `DIR` directamente; es una abstracción de la libc.

### Cómo trabaja internamente / Kernel

1. `opendir()` llama internamente a `open(name, O_RDONLY | O_DIRECTORY)` → syscall `openat()`.
2. El kernel verifica que la ruta exista y sea un directorio.
3. Crea una entrada en la tabla de file descriptors del proceso y retorna un `fd`.
4. La libc envuelve ese `fd` en una estructura `DIR` y alloca un buffer interno.
5. El `fd` resultante puede recuperarse con `dirfd(dirp)` si se necesita.

```
opendir("./dir") → open(O_DIRECTORY) → kernel crea fd → libc crea DIR* → retorna DIR*
```

---

## 3. `readdir`

### Prototipo
```c
#include <dirent.h>

struct dirent *readdir(DIR *dirp);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `dirp` | `DIR *` | Stream del directorio obtenido con `opendir()` |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Puntero a `struct dirent` con la siguiente entrada |
| Fin del directorio | `NULL` (sin modificar `errno`) |
| Error | `NULL` y `errno` se establece |

> Para distinguir fin-de-directorio de error: poner `errno = 0` antes de llamar, luego verificar si `errno != 0` cuando retorna `NULL`.

### Estructura `struct dirent`

```c
#include <dirent.h>

struct dirent {
    ino_t          d_ino;       /* Número de inodo del archivo */
    off_t          d_off;       /* Offset a la siguiente entrada (opaco) */
    unsigned short d_reclen;    /* Longitud de este registro en bytes */
    unsigned char  d_type;      /* Tipo de archivo (no garantizado en todos los FS) */
    char           d_name[256]; /* Nombre del archivo (null-terminated) */
};
```

#### Campos en detalle

| Campo | Tipo | Descripción |
|-------|------|-------------|
| `d_ino` | `ino_t` | Número de inodo. Identifica unívocamente el archivo en el sistema de archivos |
| `d_off` | `off_t` | Offset opaco a la próxima entrada. No interpretar como número secuencial |
| `d_reclen` | `unsigned short` | Tamaño real de esta entrada (varía según longitud del nombre) |
| `d_type` | `unsigned char` | Tipo del archivo (ver tabla abajo) |
| `d_name` | `char[256]` | Nombre del archivo, terminado en `\0`. No incluye la ruta |

#### Valores de `d_type`

| Constante | Valor | Significado |
|-----------|-------|-------------|
| `DT_REG` | 8 | Archivo regular |
| `DT_DIR` | 4 | Directorio |
| `DT_LNK` | 10 | Enlace simbólico |
| `DT_CHR` | 2 | Dispositivo de carácter |
| `DT_BLK` | 6 | Dispositivo de bloque |
| `DT_FIFO` | 1 | Pipe con nombre (FIFO) |
| `DT_SOCK` | 12 | Socket Unix |
| `DT_UNKNOWN` | 0 | Tipo desconocido (algunos filesystems no lo proveen) |

> Si `d_type == DT_UNKNOWN`, usar `lstat()` para determinar el tipo.

### Cómo trabaja internamente / Kernel

1. `readdir()` lee del buffer interno de `DIR`. Si está vacío, invoca la syscall `getdents64(fd, buf, bufsize)`.
2. `getdents64()` lee las entradas del directorio directamente desde el VFS del kernel.
3. El kernel accede a los bloques del directorio en el sistema de archivos (en ext4, los directorios son árboles B+).
4. El kernel llena el buffer con structs `linux_dirent64` y retorna la cantidad de bytes leídos.
5. La libc parsea ese buffer y retorna una entrada por llamada a `readdir()`.

```
readdir() → buffer vacío? → getdents64() → kernel lee bloques del directorio → llena buffer → libc retorna dirent*
```

---

## 4. `closedir`

### Prototipo
```c
#include <dirent.h>

int closedir(DIR *dirp);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `dirp` | `DIR *` | Stream del directorio a cerrar |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | `0` |
| Error | `-1` y `errno` se establece |

**Errores comunes:**
- `EBADF` — `dirp` no es un stream de directorio válido

### Cómo trabaja internamente / Kernel

1. La libc llama a `close(fd)` donde `fd` es el file descriptor interno de `DIR`.
2. El kernel elimina la entrada de la tabla de file descriptors del proceso.
3. Decrementa el contador de referencias del `struct file` en el kernel.
4. Si el contador llega a 0, libera los recursos asociados (buffers de page cache, locks, etc.).
5. La libc libera el buffer interno y la estructura `DIR` con `free()`.

> Siempre llamar `closedir()` al terminar — cada `opendir()` consume un file descriptor del límite del proceso (`ulimit -n`).

---

## 5. `stat`

### Prototipo
```c
#include <sys/stat.h>

int stat(const char *pathname, struct stat *statbuf);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `pathname` | `const char *` | Ruta del archivo a inspeccionar |
| `statbuf` | `struct stat *` | Buffer donde el kernel escribirá los metadatos |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | `0` |
| Error | `-1` y `errno` se establece |

**Errores comunes:**
- `ENOENT` — el archivo no existe
- `EACCES` — sin permiso de búsqueda en algún componente de la ruta
- `ENOTDIR` — un componente de la ruta no es directorio
- `ELOOP` — demasiados enlaces simbólicos en la ruta

### Estructura `struct stat`

```c
#include <sys/stat.h>

struct stat {
    dev_t     st_dev;     /* ID del dispositivo que contiene el archivo */
    ino_t     st_ino;     /* Número de inodo */
    mode_t    st_mode;    /* Tipo de archivo y permisos */
    nlink_t   st_nlink;   /* Número de hard links */
    uid_t     st_uid;     /* UID del propietario */
    gid_t     st_gid;     /* GID del grupo propietario */
    dev_t     st_rdev;    /* ID de dispositivo (si es archivo especial) */
    off_t     st_size;    /* Tamaño total en bytes */
    blksize_t st_blksize; /* Tamaño de bloque preferido para I/O */
    blkcnt_t  st_blocks;  /* Número de bloques de 512 bytes asignados */
    time_t    st_atime;   /* Tiempo del último acceso */
    time_t    st_mtime;   /* Tiempo de la última modificación del contenido */
    time_t    st_ctime;   /* Tiempo del último cambio de metadatos (inode) */
};
```

#### Campos en detalle

| Campo | Tipo | Descripción |
|-------|------|-------------|
| `st_dev` | `dev_t` | Identifica el dispositivo de bloque (disco) donde reside el archivo |
| `st_ino` | `ino_t` | Número de inodo. Único dentro del mismo sistema de archivos |
| `st_mode` | `mode_t` | Combina tipo de archivo (bits 12-15) y permisos rwx (bits 0-11) |
| `st_nlink` | `nlink_t` | Cantidad de hard links que apuntan a este inodo |
| `st_uid` | `uid_t` | User ID numérico del propietario |
| `st_gid` | `gid_t` | Group ID numérico del grupo propietario |
| `st_rdev` | `dev_t` | Solo relevante para dispositivos de carácter/bloque |
| `st_size` | `off_t` | Tamaño en bytes. Para symlinks, longitud de la ruta destino |
| `st_blksize` | `blksize_t` | Sugerencia de tamaño de bloque para operaciones I/O eficientes |
| `st_blocks` | `blkcnt_t` | Bloques de 512 bytes realmente asignados (puede diferir de `st_size` en archivos sparse) |
| `st_atime` | `time_t` | Última vez que se leyó el contenido del archivo |
| `st_mtime` | `time_t` | Última vez que se modificó el contenido del archivo |
| `st_ctime` | `time_t` | Última vez que cambió el inodo (permisos, propietario, etc.) |

#### Macros para `st_mode`

```c
/* Tipo de archivo */
S_ISREG(m)   /* Archivo regular */
S_ISDIR(m)   /* Directorio */
S_ISLNK(m)   /* Enlace simbólico */
S_ISCHR(m)   /* Dispositivo de carácter */
S_ISBLK(m)   /* Dispositivo de bloque */
S_ISFIFO(m)  /* FIFO/pipe */
S_ISSOCK(m)  /* Socket */

/* Permisos */
S_IRUSR  /* Lectura owner  (0400) */
S_IWUSR  /* Escritura owner (0200) */
S_IXUSR  /* Ejecución owner (0100) */
S_IRGRP  /* Lectura grupo  (0040) */
S_IROTH  /* Lectura otros  (0004) */
```

### Cómo trabaja internamente / Kernel

1. Syscall `stat()` → el kernel resuelve la ruta mediante **path lookup** (namei).
2. Cada componente de la ruta se busca en la **dcache** (directory entry cache).
3. El kernel carga el inodo del archivo desde el sistema de archivos (o desde la **icache**).
4. Copia los campos del inodo (`struct inode` interno) al `struct stat` del userspace.
5. **`stat()` sigue symlinks**: si el último componente es un symlink, lo resuelve antes de leer el inodo.

> **Diferencia clave con `lstat()`**: `stat()` resuelve el symlink final; `lstat()` no lo sigue y retorna info del symlink mismo.

---

## 6. `lstat`

### Prototipo
```c
#include <sys/stat.h>

int lstat(const char *pathname, struct stat *statbuf);
```

### Parámetros

Idénticos a `stat()`.

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `pathname` | `const char *` | Ruta del archivo o symlink a inspeccionar |
| `statbuf` | `struct stat *` | Buffer donde el kernel escribirá los metadatos |

### Retorno

Idéntico a `stat()`: `0` en éxito, `-1` en error con `errno`.

### Estructura `struct stat`

Misma estructura que `stat()` — ver sección anterior.

### Diferencia respecto a `stat()`

```
archivo_real  ←── symlink
     ↑                ↑
  stat()           lstat()
(inodo del real) (inodo del symlink)
```

Cuando `pathname` es un symlink:
- `stat()` → sigue el symlink → retorna info del **archivo destino**
- `lstat()` → NO sigue el symlink → retorna info del **symlink mismo** (`st_size` = longitud de la ruta destino, `st_mode` indica `S_ISLNK`)

### Cómo trabaja internamente / Kernel

Igual que `stat()`, excepto que en el paso de **path lookup** final, el kernel usa el flag `AT_SYMLINK_NOFOLLOW`, instruyendo al VFS a no resolver el último componente si es un symlink.

> `ls -l` usa `lstat()` por esto — necesita saber si una entrada ES un symlink, no a dónde apunta.

---

## 7. `getpwuid`

### Prototipo
```c
#include <pwd.h>

struct passwd *getpwuid(uid_t uid);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `uid` | `uid_t` | User ID numérico a buscar |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Puntero a `struct passwd` (buffer estático interno) |
| No encontrado / Error | `NULL` |

> El puntero retornado apunta a memoria estática — se sobreescribe en cada llamada. Si se necesita persistencia, copiar los datos.

### Estructura `struct passwd`

```c
#include <pwd.h>

struct passwd {
    char   *pw_name;    /* Nombre de usuario (login name) */
    char   *pw_passwd;  /* Contraseña (generalmente "x" si usa shadow) */
    uid_t   pw_uid;     /* User ID numérico */
    gid_t   pw_gid;     /* Group ID primario */
    char   *pw_gecos;   /* Información GECOS (nombre completo, teléfono, etc.) */
    char   *pw_dir;     /* Directorio home del usuario */
    char   *pw_shell;   /* Shell por defecto */
};
```

#### Campos en detalle

| Campo | Tipo | Descripción |
|-------|------|-------------|
| `pw_name` | `char *` | Nombre de login. Ej: `"root"`, `"patrice"` |
| `pw_passwd` | `char *` | En sistemas modernos, `"x"` indica que la contraseña está en `/etc/shadow` |
| `pw_uid` | `uid_t` | UID numérico. Ej: `0` para root, `1000` para primer usuario normal |
| `pw_gid` | `gid_t` | GID del grupo primario del usuario |
| `pw_gecos` | `char *` | Información adicional no estructurada (nombre real, oficina, etc.) |
| `pw_dir` | `char *` | Ruta del directorio home. Ej: `"/home/patrice"` |
| `pw_shell` | `char *` | Shell por defecto. Ej: `"/bin/bash"`, `"/usr/bin/zsh"` |

### Cómo trabaja internamente / Kernel

`getpwuid()` **no es una syscall** — es una función de la libc (NSS: Name Service Switch):

1. Lee el archivo `/etc/passwd` (o consulta LDAP/NIS según `/etc/nsswitch.conf`).
2. Parsea línea por línea buscando el UID solicitado.
3. Construye y retorna un `struct passwd` en un buffer estático interno.
4. No interactúa directamente con el kernel (solo `open()` + `read()` sobre `/etc/passwd`).

> Uso típico con `stat()`: `stat()` retorna `st_uid` (número) → `getpwuid(st_uid)` → convierte a nombre legible.

---

## 8. `getgrgid`

### Prototipo
```c
#include <grp.h>

struct group *getgrgid(gid_t gid);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `gid` | `gid_t` | Group ID numérico a buscar |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Puntero a `struct group` (buffer estático interno) |
| No encontrado / Error | `NULL` |

### Estructura `struct group`

```c
#include <grp.h>

struct group {
    char   *gr_name;    /* Nombre del grupo */
    char   *gr_passwd;  /* Contraseña del grupo (raramente usada) */
    gid_t   gr_gid;     /* Group ID numérico */
    char  **gr_mem;     /* Array de punteros a nombres de miembros (terminado en NULL) */
};
```

#### Campos en detalle

| Campo | Tipo | Descripción |
|-------|------|-------------|
| `gr_name` | `char *` | Nombre del grupo. Ej: `"sudo"`, `"docker"`, `"staff"` |
| `gr_passwd` | `char *` | Contraseña del grupo (prácticamente obsoleto, suele ser `""` o `"x"`) |
| `gr_gid` | `gid_t` | GID numérico del grupo |
| `gr_mem` | `char **` | Array de strings con los nombres de usuario miembros. El último elemento es `NULL` |

### Cómo trabaja internamente / Kernel

Análogo a `getpwuid()`:
1. Abre y parsea `/etc/group` buscando el GID solicitado.
2. Retorna un `struct group` en buffer estático.
3. Usa NSS — puede consultar fuentes externas según `/etc/nsswitch.conf`.

---

## 9. `listxattr`

### Prototipo
```c
#include <sys/xattr.h>

ssize_t listxattr(const char *path, char *list, size_t size);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `path` | `const char *` | Ruta del archivo cuyas xattrs se listan |
| `list` | `char *` | Buffer donde se escribirán los nombres de los atributos |
| `size` | `size_t` | Tamaño del buffer `list`. Si es `0`, retorna el tamaño necesario |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Número de bytes escritos en `list` |
| `size == 0` | Tamaño total necesario para el buffer (para pre-calcular) |
| Error | `-1` y `errno` se establece |

**Errores comunes:**
- `ERANGE` — `size` es demasiado pequeño para contener la lista
- `ENOTSUP` — el sistema de archivos no soporta atributos extendidos
- `ENOENT` — el archivo no existe

### Formato del buffer `list`

Los nombres de atributos se almacenan concatenados, separados por `\0`:
```
"security.selinux\0user.myattr\0system.posix_acl_access\0"
```

### Cómo trabaja internalmente / Kernel

1. Syscall directa: `syscall(SYS_listxattr, path, list, size)`.
2. El kernel resuelve la ruta y accede al inodo.
3. Consulta el subsistema **xattr** del VFS, que delega al driver del sistema de archivos (ext4, btrfs, etc.).
4. Los atributos extendidos se almacenan en bloques especiales asociados al inodo (en ext4, en el mismo bloque del inodo si caben, o en un bloque externo).
5. El kernel copia los nombres al buffer del userspace.

> **`llistxattr()`** es la variante que no sigue symlinks (análoga a `lstat()`).

---

## 10. `getxattr`

### Prototipo
```c
#include <sys/xattr.h>

ssize_t getxattr(const char *path, const char *name, void *value, size_t size);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `path` | `const char *` | Ruta del archivo |
| `name` | `const char *` | Nombre del atributo extendido a leer. Ej: `"user.comment"` |
| `value` | `void *` | Buffer donde se escribirá el valor del atributo |
| `size` | `size_t` | Tamaño del buffer. Si es `0`, retorna el tamaño necesario |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Número de bytes escritos en `value` |
| `size == 0` | Tamaño del valor (para pre-calcular el buffer) |
| Error | `-1` y `errno` se establece |

**Errores comunes:**
- `ENODATA` — el atributo no existe en el archivo
- `ERANGE` — buffer demasiado pequeño
- `ENOTSUP` — sistema de archivos sin soporte de xattrs

### Cómo trabaja internamente / Kernel

1. Syscall `getxattr()` → kernel resuelve la ruta.
2. Accede al inodo y busca el atributo por nombre en los bloques de xattr.
3. Los namespaces de xattr tienen significado especial:
   - `user.*` — atributos de usuario (requieren permiso de escritura)
   - `security.*` — SELinux y otros LSM
   - `system.*` — ACLs POSIX
   - `trusted.*` — solo root puede leer/escribir
4. El kernel copia el valor al buffer del userspace.

---

## 11. `time`

### Prototipo
```c
#include <time.h>

time_t time(time_t *tloc);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `tloc` | `time_t *` | Si no es `NULL`, también almacena el resultado en `*tloc`. Puede pasarse `NULL` |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Segundos transcurridos desde el **Unix Epoch** (1970-01-01 00:00:00 UTC) |
| Error | `(time_t)-1` y `errno` se establece (rarísimo en práctica) |

### Tipo `time_t`

```c
typedef long time_t;  /* En sistemas de 64 bits: long de 64 bits */
```

Es simplemente un entero que representa segundos desde el Epoch. En sistemas de 32 bits, se desbordará el **19 de enero de 2038** (problema Y2K38).

### Cómo trabaja internamente / Kernel

En Linux moderno, `time()` es especialmente eficiente:

1. **vDSO (virtual Dynamic Shared Object)**: el kernel mapea una página especial en el espacio de cada proceso con datos del reloj del sistema.
2. `time()` lee el tiempo directamente de esa página **sin hacer una syscall real**.
3. Esto evita el coste del cambio de modo usuario→kernel.
4. La página vDSO es actualizada periódicamente por el kernel (tick del timer o hrtimer).

```
time() → lee vDSO → retorna time_t (sin syscall en la mayoría de los casos)
```

> Internamente el kernel mantiene el tiempo en `struct timespec64` con nanosegundos. `time()` devuelve solo los segundos.

---

## 12. `ctime`

### Prototipo
```c
#include <time.h>

char *ctime(const time_t *timep);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `timep` | `const time_t *` | Puntero a un valor `time_t` a convertir |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Puntero a string estático con la fecha formateada |
| Error | `NULL` |

### Formato del string retornado

```
"Thu Apr  3 14:22:00 2025\n"
 ^^^  ^^^  ^  ^^:^^:^^  ^^^^
 día  mes  d  hora      año
```

- Siempre 26 caracteres, incluyendo `\n` y `\0` final.
- El string está en **hora local** (según la variable de entorno `TZ`).

> **⚠️ No thread-safe**: retorna un puntero a un buffer estático interno. Llamadas concurrentes se sobreescriben. Usar `ctime_r()` en código multihilo.

### Cómo trabaja internamente / Kernel

`ctime()` es **puramente userspace** — no involucra al kernel:

1. Llama internamente a `localtime(timep)` para convertir `time_t` a `struct tm` en hora local.
2. `localtime()` lee las reglas de timezone desde `/etc/localtime` (archivo TZif).
3. Luego formatea el `struct tm` en el string con `asctime()`.
4. Retorna el puntero al buffer estático compartido.

```
ctime(t) → localtime() → lee /etc/localtime → struct tm → asctime() → "Thu Apr  3..."
```

---

## 13. `readlink`

### Prototipo
```c
#include <unistd.h>

ssize_t readlink(const char *pathname, char *buf, size_t bufsiz);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `pathname` | `const char *` | Ruta del symlink a leer |
| `buf` | `char *` | Buffer donde se escribirá la ruta destino |
| `bufsiz` | `size_t` | Tamaño del buffer |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Número de bytes escritos en `buf` |
| Error | `-1` y `errno` se establece |

**Errores comunes:**
- `EINVAL` — `pathname` no es un symlink
- `ENOENT` — el symlink no existe
- `ENAMETOOLONG` — la ruta destino no cabe en `buf`

> **Importante**: `readlink()` **NO añade `\0`** al final del buffer. Siempre terminar manualmente: `buf[ret] = '\0'`.

### Cómo trabaja internamente / Kernel

1. Syscall `readlink()` → kernel hace path lookup hasta el penúltimo componente.
2. El último componente **no se resuelve** (no sigue el symlink).
3. El kernel verifica que el inodo sea de tipo `S_ISLNK`.
4. Lee el contenido del symlink: si la ruta destino es corta (≤ 60 chars en ext4), está guardada **directamente en el inodo** (fast symlink, sin bloque adicional).
5. Copia la ruta al buffer del userspace.

```
readlink("/etc/localtime") → lee inodo → retorna "../usr/share/zoneinfo/Europe/Paris"
```

---

## 14. `malloc`

### Prototipo
```c
#include <stdlib.h>

void *malloc(size_t size);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `size` | `size_t` | Número de bytes a asignar |

### Retorno

| Caso | Valor |
|------|-------|
| Éxito | Puntero a la memoria asignada (alineada para cualquier tipo) |
| Error / `size == 0` | `NULL` (con `size==0` puede retornar `NULL` o un puntero único, depende de la implementación) |

### Cómo trabaja internamente / Kernel

`malloc()` es una función de la **libc** (glibc usa `ptmalloc2`), no una syscall directa:

#### Nivel libc (ptmalloc2/glibc)

1. Mantiene un **heap** privado por proceso con **chunks** libres y usados.
2. Cada chunk tiene una cabecera con metadatos (tamaño, flags).
3. Para solicitudes pequeñas/medianas, busca un chunk libre del tamaño adecuado en las **bins** (listas de chunks libres organizadas por tamaño).
4. Si no hay chunk disponible, puede expandir el heap.

#### Interacción con el kernel

Para expandir el heap, la libc usa dos mecanismos:

- **`brk()` / `sbrk()`**: mueve el límite del segmento de datos del proceso hacia arriba. Para asignaciones pequeñas.
- **`mmap()`**: mapea páginas anónimas directamente. Para asignaciones grandes (por defecto > 128 KB en glibc) o cuando `brk()` no es conveniente.

```
malloc(100)  → chunk en heap existente (sin syscall)
malloc(200KB) → mmap(NULL, 200KB, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0)
```

#### El kernel solo interviene cuando la libc necesita más memoria del SO

El kernel asigna páginas virtuales (no físicas inmediatamente) — **lazy allocation**: las páginas físicas se asignan solo al primer acceso (page fault).

> **Importante**: `malloc()` no inicializa la memoria. Usar `calloc()` para memoria zeroed.

---

## 15. `free`

### Prototipo
```c
#include <stdlib.h>

void free(void *ptr);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `ptr` | `void *` | Puntero previamente retornado por `malloc()`, `calloc()`, o `realloc()`. Puede ser `NULL` (no hace nada) |

### Retorno

No retorna nada (`void`).

### Cómo trabaja internamente / Kernel

1. La libc recibe el puntero y accede a la **cabecera del chunk** (justo antes del puntero).
2. Marca el chunk como libre y lo inserta en la **bin** correspondiente según su tamaño.
3. Puede hacer **coalescing**: fusionar chunks libres adyacentes en uno más grande (para reducir fragmentación).
4. Si el chunk era `mmap()`-ed (grande), la libc llama a `munmap()` para devolver las páginas al kernel.
5. Para chunks pequeños en el heap (`brk()`), la libc generalmente **no devuelve la memoria al kernel** inmediatamente — la guarda para reutilizar.

```
free(ptr) → libc: chunk → free list → coalesce? → si mmap: munmap() → kernel libera páginas
```

#### Errores comunes (comportamiento indefinido)

```c
free(ptr);  free(ptr);  // Double free → corrupción del heap
free(ptr);  *ptr = 1;   // Use after free → comportamiento indefinido
free(ptr + 1);          // Puntero inválido → corrupción del heap
```

---

## 16. `perror`

### Prototipo
```c
#include <stdio.h>

void perror(const char *s);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `s` | `const char *` | Prefijo personalizado del mensaje de error. Si es `NULL` o string vacío, solo imprime el mensaje del sistema |

### Retorno

No retorna nada (`void`).

### Comportamiento

Imprime en **stderr** un mensaje con el formato:
```
s: mensaje_del_error\n
```
Donde `mensaje_del_error` es la descripción textual del valor actual de `errno`.

Ejemplo:
```c
FILE *f = fopen("noexiste.txt", "r");
if (!f) {
    perror("Error al abrir archivo");
    // Imprime: "Error al abrir archivo: No such file or directory"
}
```

### Cómo trabaja internamente / Kernel

`perror()` es completamente userspace:

1. Lee el valor global `errno`.
2. Llama internamente a `strerror(errno)` para obtener el string descriptivo.
3. Usa `write(STDERR_FILENO, ...)` para escribir en stderr.

> `errno` es una variable global (en realidad, thread-local en glibc: `__thread int errno`) que el kernel establece al retornar de una syscall fallida.

---

## 17. `strerror`

### Prototipo
```c
#include <string.h>

char *strerror(int errnum);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `errnum` | `int` | Código de error (generalmente el valor de `errno`) |

### Retorno

| Caso | Valor |
|------|-------|
| Siempre | Puntero a string estático con la descripción del error |

> Buffer estático — no thread-safe. Usar `strerror_r()` en código multihilo.

### Ejemplos de mensajes

| `errnum` | Constante | Mensaje |
|----------|-----------|---------|
| `1` | `EPERM` | `"Operation not permitted"` |
| `2` | `ENOENT` | `"No such file or directory"` |
| `13` | `EACCES` | `"Permission denied"` |
| `22` | `EINVAL` | `"Invalid argument"` |
| `9` | `EBADF` | `"Bad file descriptor"` |

### Cómo trabaja internamente / Kernel

Puramente userspace:
1. Consulta una tabla estática en la libc que mapea códigos de error a strings descriptivos.
2. Los códigos están definidos en `<errno.h>` y son constantes del sistema POSIX.
3. Para códigos desconocidos, retorna algo como `"Unknown error NNN"`.

---

## 18. `exit`

### Prototipo
```c
#include <stdlib.h>

void exit(int status);
```

### Parámetros

| Parámetro | Tipo | Descripción |
|-----------|------|-------------|
| `status` | `int` | Código de salida del proceso. Solo los 8 bits bajos son significativos para el padre |

### Retorno

No retorna — la función es `noreturn`.

### Constantes estándar

```c
EXIT_SUCCESS  /* 0  — éxito */
EXIT_FAILURE  /* 1  — fallo genérico */
```

### Cómo trabaja internamente / Kernel

`exit()` realiza una **terminación limpia** (a diferencia de `_exit()` que es abrupta):

#### Fase userspace (libc)

1. Ejecuta todas las funciones registradas con **`atexit()`** en orden inverso al registro.
2. Ejecuta todas las funciones registradas con **`on_exit()`**.
3. Llama a `fclose()` en todos los streams `FILE *` abiertos (flush de buffers).
4. Limpia estructuras internas de la libc (locale, etc.).

#### Fase kernel (`_exit()` syscall)

5. Invoca la syscall `exit_group(status)` (termina todos los threads del proceso).
6. El kernel:
   - Cierra todos los file descriptors abiertos.
   - Libera la memoria virtual del proceso (page tables, VMAs).
   - Desvincula al proceso de su grupo de proceso y sesión.
   - Envía `SIGCHLD` al proceso padre.
   - Convierte el proceso en **zombie** hasta que el padre llame a `wait()`.
   - El padre lee el `status` de salida con `wait()`/`waitpid()`.
   - Finalmente el kernel elimina la entrada de la tabla de procesos (`task_struct`).

```
exit(0)
  → funciones atexit()
  → fclose() todos los FILE*
  → _exit() / exit_group()
      → kernel cierra fds
      → libera memoria
      → envía SIGCHLD al padre
      → proceso → zombie
      → padre: waitpid() → kernel elimina task_struct
```

#### `exit()` vs `_exit()`

| | `exit()` | `_exit()` |
|--|----------|-----------|
| `atexit()` handlers | ✅ Ejecuta | ❌ No ejecuta |
| `fclose()` / flush | ✅ Hace flush | ❌ No hace flush |
| Syscall final | `exit_group()` | `exit_group()` |
| Uso típico | Código de aplicación | Signal handlers, `fork()` + `exec()` en el hijo |

---

## Resumen Rápido

| Función | Header | Syscall directa | Thread-safe |
|---------|--------|-----------------|-------------|
| `write` | `<unistd.h>` | ✅ Sí | ✅ Sí |
| `opendir` | `<dirent.h>` | Via `open()` | ✅ Sí |
| `readdir` | `<dirent.h>` | Via `getdents64()` | ❌ No (usar `readdir_r`) |
| `closedir` | `<dirent.h>` | Via `close()` | ✅ Sí |
| `stat` | `<sys/stat.h>` | ✅ Sí | ✅ Sí |
| `lstat` | `<sys/stat.h>` | ✅ Sí | ✅ Sí |
| `getpwuid` | `<pwd.h>` | ❌ No (lee `/etc/passwd`) | ❌ No (usar `getpwuid_r`) |
| `getgrgid` | `<grp.h>` | ❌ No (lee `/etc/group`) | ❌ No (usar `getgrgid_r`) |
| `listxattr` | `<sys/xattr.h>` | ✅ Sí | ✅ Sí |
| `getxattr` | `<sys/xattr.h>` | ✅ Sí | ✅ Sí |
| `time` | `<time.h>` | Via vDSO (sin syscall) | ✅ Sí |
| `ctime` | `<time.h>` | ❌ No | ❌ No (usar `ctime_r`) |
| `readlink` | `<unistd.h>` | ✅ Sí | ✅ Sí |
| `malloc` | `<stdlib.h>` | Via `brk()`/`mmap()` | ✅ Sí (mutex interno) |
| `free` | `<stdlib.h>` | Via `munmap()` si procede | ✅ Sí (mutex interno) |
| `perror` | `<stdio.h>` | Via `write()` | ❌ No |
| `strerror` | `<string.h>` | ❌ No | ❌ No (usar `strerror_r`) |
| `exit` | `<stdlib.h>` | Via `exit_group()` | N/A |
