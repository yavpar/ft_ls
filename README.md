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

- A Unix-like system (**Linux**)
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
| `-G` | no group       | Long format without the group column. Implies `-l`.                                                 |
| `--color` | color          | Colors names: directories in **blue**, symbolic links in **magenta**, executables in **green**.     |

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
Usage: ./ft_ls [-lrtR] [file ...]
```

A path that cannot be accessed prints an error, but the remaining paths are still listed:

```
ls: cannot access 'nope': No such file or directory
```

---

## Understanding the `ls -l` output

With `-l`, each file takes one line, and each column of that line shows one piece of information about the file:

```
-rw-r--r-- 1 yavier yavier 6 Oct  3 15:49 file.txt
│          │ │      │      │ │            └─ name
│          │ │      │      │ └─ date
│          │ │      │      └─ size
│          │ │      └─ group
│          │ └─ owner
│          └─ hard links
└─ type + permissions
```

Almost all of this data comes from the `struct stat` that `lstat` fills in for each file:

| Column              | Meaning                                       | Source                                 |
|---------------------|-----------------------------------------------|----------------------------------------|
| Type + permissions  | Kind of file and who can access it            | `st_mode`                              |
| Hard links          | Number of names that point to this file       | `st_nlink`                             |
| Owner               | User who owns the file                        | `st_uid`, translated with `getpwuid`   |
| Group               | Group the file belongs to                     | `st_gid`, translated with `getgrgid`   |
| Size                | Size of the file in bytes                     | `st_size`                              |
| Date                | Last modification time                        | `st_mtime`                             |
| Name                | Name of the file                              | `d_name` from `readdir`                |

### The type and permissions block

The first column always has 10 characters: one for the file type, then three groups of three for the permissions.

```
- rw- r-- r--
│ │   │   └─ others
│ │   └─ group
│ └─ owner
└─ file type
```

### File types

The first character tells what kind of file it is:

| Character | Type             | Definition                                                                      | Macro      |
|-----------|------------------|---------------------------------------------------------------------------------|------------|
| `-`       | Regular file     | Ordinary data: text, images, compiled programs...                               | `S_ISREG`  |
| `d`       | Directory        | A list of names, each one pointing to a file.                                   | `S_ISDIR`  |
| `l`       | Symbolic link    | A file that stores the path to another file.                                    | `S_ISLNK`  |
| `c`       | Character device | Interface to a device that transfers data as a stream, like a terminal.         | `S_ISCHR`  |
| `b`       | Block device     | Interface to a device that transfers data in fixed-size blocks, like a disk.    | `S_ISBLK`  |
| `p`       | Named pipe (FIFO)| A channel between processes: data is read in the order it was written.          | `S_ISFIFO` |
| `s`       | Socket           | An endpoint for two-way communication between processes.                        | `S_ISSOCK` |

### Permissions

Each group of three characters answers the same three questions, always in the same order. A `-` means that the permission is not granted.

| Character | Permission | On a file                 | On a directory                                |
|-----------|------------|---------------------------|-----------------------------------------------|
| `r`       | Read       | Read its contents         | List the names it contains                    |
| `w`       | Write      | Modify its contents       | Create, delete and rename the files inside it |
| `x`       | Execute    | Run it as a program       | Enter it and access the files inside it       |

For example, `-rw-r--r--` is a regular file that its owner can read and write, while the group and everyone else can only read it.

### Special permissions

Three special bits replace the `x` of one of the groups. The letter is lowercase if the execute permission is also set, and uppercase if it is not.

| Character | Bit    | Position | Meaning                                                                                                     |
|-----------|--------|----------|-------------------------------------------------------------------------------------------------------------|
| `s` / `S` | setuid | Owner    | The program runs with the permissions of the file's owner.                                                  |
| `s` / `S` | setgid | Group    | The program runs with the permissions of the file's group. In a directory, new files inherit its group.     |
| `t` / `T` | sticky | Others   | In a directory, only the owner of a file (or of the directory) can delete or rename it. Example: `/tmp`.    |

### The `total` line

`ls -l` prints a line like `total 16` before listing a directory. This number is not the sum of the file sizes: it is the **disk space** that the listed files occupy. To understand the difference, we need to look at how a disk stores data.

#### What is a block?

A disk does not store a file byte by byte. Its surface is divided into **sectors**, the smallest unit that the hardware can read or write (traditionally 512 bytes, 4096 bytes on many modern disks).

Working with such small pieces would be slow and would require keeping track of a huge number of them. So the filesystem groups sectors into larger units called **blocks**. A block is the smallest amount of space that the filesystem can give to a file. Its size is chosen when the filesystem is created, and is usually **4096 bytes (4 KiB)** on Linux.

Think of blocks as boxes of a fixed size: a file uses as many boxes as it needs, and a box that is only partly full still counts as a whole box.

```
Block size: 4096 bytes

file of 6 bytes        [■□□□□□□□]                 1 block  =  4096 bytes on disk
file of 5000 bytes     [■■■■■■■■] [■■□□□□□□]      2 blocks =  8192 bytes on disk
```

This is why a file's size and the space it occupies on disk are two different things.

#### Three numbers in `struct stat`

| Field        | Meaning                                                              | 6-byte file | 5000-byte file |
|--------------|----------------------------------------------------------------------|-------------|----------------|
| `st_size`    | Length of the content, in bytes. This is the **size** column.        | `6`         | `5000`         |
| `st_blocks`  | Space allocated on disk, counted in units of **512 bytes**.          | `8`         | `16`           |
| `st_blksize` | Preferred block size for reading and writing, in bytes.              | `4096`      | `4096`         |

Be careful with `st_blocks`: despite its name, it does not count filesystem blocks. Its unit is always 512 bytes, the traditional sector size, whatever the real block size is. One 4096-byte block therefore counts as `4096 / 512 = 8`.

#### How `total` is calculated

1. Add up the `st_blocks` of every entry that is listed.
2. Convert the result to the display unit. On Linux, `ls` displays units of **1 KiB**, and since 1 KiB is two 512-byte units, the sum is divided by 2.

```
total = sum(st_blocks) / 2
```

For example, in a filesystem with 4096-byte blocks:

| Entry     | `st_size` | Blocks used | `st_blocks` |
|-----------|-----------|-------------|-------------|
| `a.txt`   | 6         | 1           | 8           |
| `b.txt`   | 5000      | 2           | 16          |
| `sub/`    | 4096      | 1           | 8           |
| **Sum**   |           |             | **32**      |

`total = 32 / 2 = 16`, which means that these entries occupy 16 KiB on disk.

#### Details to keep in mind

- **Only listed entries count.** Without `-a`, hidden files are left out of the sum. With `-a`, `.` and `..` are added too.
- **A directory counts only for itself.** Its entry adds the space used by its list of names, not the contents of the files inside it.
- **A symbolic link counts only for itself**, not for its target. A short link usually uses 0 blocks, because the path fits in the inode.
- **An empty file uses 0 blocks**, since it has no content to store.
- **`total` only appears when listing a directory.** It is not printed for files passed as arguments.
- **With `-h`** *(bonus)*, the total is displayed in readable units: `sum(st_blocks) * 512` bytes (`16K`).
- **Results depend on the filesystem.** Block sizes differ, and some filesystems compress data or support sparse files, whose `st_blocks` can be smaller than `st_size` suggests.

#### The case of `btrfs`

The example above assumes a filesystem like `ext4`, where a directory occupies data blocks of its own. `btrfs`, the default filesystem on Fedora Workstation, works differently: it stores directory entries in its metadata trees, so a directory usually reports **0** in `st_blocks`. Its `st_size` is not a multiple of the block size either, because it is calculated from the length of the names it contains.

The same entries would give this result:

| Entry     | `st_blocks` on `ext4` | `st_blocks` on `btrfs` |
|-----------|-----------------------|------------------------|
| `a.txt`   | 8                     | 8                      |
| `b.txt`   | 16                    | 16                     |
| `sub/`    | 8                     | 0                      |
| **Sum**   | **32**                | **24**                 |
| `total`   | **16**                | **12**                 |

The formula does not change: `ls` simply adds up what the kernel reports. This is why you should compare `ft_ls` with `ls` on the same filesystem.

#### Try it yourself

On Linux, this shows the name, size, number of 512-byte units and unit size of each file:

```bash
stat -c '%n  size=%s  blocks=%b  unit=%B' *
```

And this shows the fundamental block size of the current filesystem:

```bash
stat -f -c '%S' .
```

---

## Understanding the bonus options

### `-i`: the inode number

The `-i` flag prints a number in front of each file:

```
22954732 file.txt
```

This number identifies the file's **inode**. To the kernel, it is the file's real identity: the name is only a label that points to it.

#### What is an inode?

An **inode** (*index node*) is the data structure in which a filesystem stores everything about a file, except its name and its content. Each file has one inode, and each inode has a number that is unique within its filesystem.

An inode exists in two places:

- **On disk**, in the format of each filesystem (for example, `struct ext4_inode`), so that the information survives a reboot.
- **In memory**, as a `struct inode` of the Linux VFS (*Virtual File System*), the kernel layer that gives all filesystems a common interface. The kernel loads an inode into memory when it needs it and keeps it in a cache to avoid reading the disk again.

#### What does it contain?

| Information               | Field in `struct stat` | Where you see it in `ls -l`          |
|---------------------------|------------------------|--------------------------------------|
| Inode number              | `st_ino`               | First column, with `-i`              |
| File type and permissions | `st_mode`              | Type and permissions                 |
| Number of hard links      | `st_nlink`             | Hard links                           |
| Owner and group IDs       | `st_uid`, `st_gid`     | Owner and group, translated to names |
| Size in bytes             | `st_size`              | Size                                 |
| Allocated space           | `st_blocks`            | Added up in `total`                  |
| Last modification         | `st_mtime`             | Date                                 |
| Last access               | `st_atime`             | Date, with `-u`                      |
| Last metadata change      | `st_ctime`             | Not displayed by `ft_ls`             |
| Location of the content   | Not available          | Not displayed                        |

Two details are often confusing:

- `st_ctime` is **not** the creation time. It changes whenever the inode changes, for example with `chmod`.
- The location of the content is only used internally. Classic filesystems store a list of block addresses, while `ext4` uses *extents*, which describe ranges of consecutive blocks.

#### Where is the name?

The name is not in the inode, but in the **directory**. A directory is a file whose content is a list of entries, each one associating a name with an inode number:

```
directory                 inode 1042                data blocks
┌──────────────────┐      ┌──────────────────┐      ┌───────────┐
│ a.txt  →  1042   │ ───► │ type, permissions│ ───► │ content   │
│ b.txt  →  1042   │ ───► │ owner, group     │      └───────────┘
│ sub    →  2077   │      │ size, timestamps │
└──────────────────┘      │ link count: 2    │
                          │ block pointers   │
                          └──────────────────┘
```

To open `a.txt`, the kernel looks up the name in the directory, gets inode number `1042`, reads that inode, checks the permissions and finally finds the data blocks.

This design explains several everyday behaviors:

| Situation                     | What happens to the inode                                                                                    |
|-------------------------------|--------------------------------------------------------------------------------------------------------------|
| `ln a b` (hard link)          | A new name points to the **same inode**, and its link count increases.                                       |
| `ln -s a c` (symbolic link)   | A **new inode** is created, which stores the path `a`.                                                       |
| `mv a b` (same filesystem)    | Only the directory entry changes. The **inode stays the same**, and so does the content.                     |
| `cp a b`                      | A **new inode** and new data blocks are created.                                                             |
| `rm a`                        | The name is removed and the link count decreases. The inode and its blocks are freed when no name points to it and no process has the file open. |

Since inode numbers are only unique within a filesystem, a hard link cannot point to a file on another filesystem. The kernel identifies a file with the pair `st_dev` + `st_ino`.

#### How `ft_ls` uses it

1. `readdir` returns the directory's entries, with the name of each file.
2. `lstat` asks the kernel for the inode's information and copies it into a `struct stat`.
3. With `-i`, `st_ino` is converted to a string and printed as the first column.

Step 2 is why `lstat` matters: for a symbolic link, it returns the inode of the link itself, not the inode of its target.

#### Try it yourself

```bash
touch a
ln a b
ln -s a c
ls -li
```

`a` and `b` show the same inode number and a link count of 2, while `c` has its own inode:

```
22954732 -rw-r--r-- 2 yavier yavier 0 Nov  1 20:50 a
22954732 -rw-r--r-- 2 yavier yavier 0 Nov  1 20:50 b
22954735 lrwxrwxrwx 1 yavier yavier 1 Nov  1 20:50 c -> a
```

This shows how many inodes the filesystem has and how many are in use. On `ext4`, that number is fixed when the filesystem is created, so it can run out even with free disk space. Filesystems like `btrfs` allocate inodes dynamically, and may show `0` here:

```bash
df -i .
```
```bash
Filesystem     Inodes IUsed IFree IUse% Mounted on
/dev/sda3           0     0     0     - /home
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
