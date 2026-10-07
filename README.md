# ft_ls

A re-implementation of the Unix `ls` command written in C, built from scratch as part of the 42 school curriculum.

`ft_ls` lists the contents of directories and displays information about files: permissions, owner, group, size, modification date, symbolic links and more. Its goal is to reproduce the behavior and output format of the original `ls` as closely as possible, while working directly with the system calls that the real command uses under the hood.

---

## Constraints & Requirements

### Project constraints

The project follows the rules of the 42 subject:

- Written in **C**, following the **42 Norm** coding style.
- Uses its own library, **libft** (`./libft`), instead of the C standard library helpers (`printf`, `strlen`, `strdup`, ...).
- Only the following external functions are allowed:

| Category            | Functions                                         |
|---------------------|---------------------------------------------------|
| Directory reading   | `opendir`, `readdir`, `closedir`                  |
| File information    | `stat`, `lstat`, `readlink`                       |
| Users & groups      | `getpwuid`, `getgrgid`                            |
| Extended attributes | `listxattr`, `getxattr`                           |
| Time                | `time`, `ctime`                                   |
| Memory              | `malloc`, `free`                                  |
| Output & errors     | `write`, `perror`, `strerror`, `exit`             |

- No memory leaks, and no crashes (segfault, bus error, double free...).
- The project is split into a **mandatory** part and a **bonus** part, each with its own sources and header.

### Requirements to build and run

- A Unix-like system (**macOS** or **Linux**)
- `gcc` (or `cc`)
- `make`

---

## Build

Clone the repository and compile with `make`:

```bash
git clone https://github.com/yavpar/ft_ls.git
cd ft_ls
make
```

This builds `libft` first and then produces the `ft_ls` executable.

| Command       | Description                                                  |
|---------------|--------------------------------------------------------------|
| `make`        | Compiles the **mandatory** version of `ft_ls`                |
| `make bonus`  | Compiles the **bonus** version of `ft_ls` (all options)      |
| `make clean`  | Removes object files (`obj/`, `obj_bonus/`)                  |
| `make fclean` | Removes object files, `libft.a` and the executable           |
| `make re`     | Runs `fclean` and then `make` again                          |

> **Note:** both `make` and `make bonus` produce an executable with the same name, `ft_ls`. The last one you build is the one you run.

---

## Usage

```
./ft_ls [-options] [file ...]
```

- **Options** start with `-` and can be grouped (`-la`) or written separately (`-l -a`).
- **Files** can be one or more files or directories. If only options are given, the current directory (`.`) is listed.
- Files are displayed first, then the contents of each directory, each one under a `path:` header.

> **Note:** unlike the original `ls`, running `./ft_ls` with **no arguments at all** prints a usage message and exits with status `1`. Use `./ft_ls .` or any option (e.g. `./ft_ls -l`) to list the current directory.

### Mandatory options

Available with `make`:

| Flag | Name       | Description                                                                                                 |
|------|------------|-------------------------------------------------------------------------------------------------------------|
| `-l` | long       | Long format: one line per file showing permissions, links, owner, group, size, date and name. Symbolic links are shown as `name -> target`. Prints a `total` line with the number of blocks used. |
| `-R` | recursive  | Recursively lists every subdirectory found, each one under its own `path:` header.                         |
| `-a` | all        | Includes hidden entries (names starting with `.`), including `.` and `..`.                                  |
| `-r` | reverse    | Reverses the sort order.                                                                                    |
| `-t` | time       | Sorts by modification time, newest first.                                                                   |

### Bonus options

Available with `make bonus`, in addition to the mandatory ones:

| Flag | Name           | Description                                                                                         |
|------|----------------|-----------------------------------------------------------------------------------------------------|
| `-u` | access time    | Uses the last **access** time instead of modification time: for sorting (with `-t`) and for the date shown (with `-l`). |
| `-i` | inode          | Prints the inode number of each file before its name (works with or without `-l`).                  |
| `-h` | human-readable | With `-l`, shows sizes in human-readable units (`4.0K`, `12M`, `1.2G`, ...).                        |
| `-g` | no owner       | Long format without the owner column. Implies `-l`.                                                 |
| `-G` | color          | Colors names: directories in **blue**, symbolic links in **magenta**, executables in **green**.     |
| `-d` | directory      | *Accepted, not implemented yet.* Should list directories themselves instead of their contents.      |
| `-f` | no sort        | *Accepted, not implemented yet.* Should disable sorting and imply `-a`.                             |

### Sort order

The sort applied depends on the combination of flags:

| Flags    | Sorted by                                |
|----------|------------------------------------------|
| *(none)* | Name, alphabetical (A → Z)               |
| `-r`     | Name, reverse (Z → A)                    |
| `-t`     | Modification time, newest first          |
| `-tr`    | Modification time, oldest first          |
| `-tu`    | Access time, newest first *(bonus)*      |
| `-tur`   | Access time, oldest first *(bonus)*      |

### Errors and exit status

| Exit status | Meaning                                                               |
|-------------|-----------------------------------------------------------------------|
| `0`         | Success                                                               |
| `1`         | No arguments given                                                    |
| `2`         | Invalid option, or a file/directory that cannot be accessed or opened |

An invalid option stops the program:

```
ft_ls: invalid option -- x
Usage: ft_ls [-lrtR] [file ...]
```

A path that cannot be accessed prints an error, but the remaining paths are still listed:

```
ls: cannot access 'nope': No such file or directory
```

---

## Examples

Given this directory:

```
demo/
├── .hidden
├── file.txt
├── link -> file.txt
└── sub/
    └── notes.md
```

**Long format with hidden files**

```bash
./ft_ls -la demo
```

```
total 8
drwxr-xr-x 6 yavier wheel 192 Oct  3 15:49 .
drwx------ 3 yavier wheel  96 Oct  3 15:49 ..
-rw-r--r-- 1 yavier wheel   2 Oct  3 15:49 .hidden
-rw-r--r-- 1 yavier wheel   6 Oct  3 15:49 file.txt
lrwxr-xr-x 1 yavier wheel   8 Oct  3 15:49 link -> file.txt
drwxr-xr-x 3 yavier wheel  96 Oct  3 15:50 sub
```

**Recursive listing**

```bash
./ft_ls -R demo
```

```
demo:
file.txt
link
sub

demo/sub:
notes.md
```

**Inode numbers and human-readable sizes** *(bonus)*

```bash
./ft_ls -lhi demo
```

```
total 4.0K
21352820 -rw-r--r-- 1 yavier wheel  6 Oct  3 15:49 file.txt
21352822 lrwxr-xr-x 1 yavier wheel  8 Oct  3 15:49 link -> file.txt
21352819 drwxr-xr-x 3 yavier wheel 96 Oct  3 15:50 sub
```

---

## Project Structure

```
ft_ls/
├── Makefile
├── include/
│   └── ft_ls.h             # Structs (t_input_data, t_info) and prototypes
├── include_bonus/
│   └── ft_ls_bonus.h       # Same, for the bonus part
├── src/                    # Mandatory sources
│   ├── program.c           # Entry point (main)
│   ├── ft_parse.c          # Option and argument parsing
│   ├── ft_ls.c             # Main logic and recursion (-R)
│   ├── ft_list_dir.c       # Directory reading and file metadata
│   ├── ft_utils_ls.c       # Sorting and column width calculation
│   ├── ft_cmp_*.c          # Comparison functions (name, mtime, atime)
│   ├── ft_print*.c         # Output, one file per column
│   ├── ft_errors.c         # Error messages
│   └── ft_clean_data.c     # Memory cleanup
├── src_bonus/              # Bonus sources (same layout, *_bonus.c)
├── libft/                  # Personal C library
└── doc/                    # Implementation notes
```

---

## License

This project is licensed under the **GNU General Public License v3.0**. See [LICENSE](LICENSE) for details.

---

## Author

**yavpar** — [github.com/yavpar](https://github.com/yavpar)
