#!/bin/env bash
# CREATE A ENVIRONEMENT IN /tmp END TEST FT_LS WITH ls 
# FLAGS HANDLED -laRrt

RESET='\033[0m'
BOLD='\033[1m'
RED='\033[31m'
GREEN='\033[32m'
YELLOW='\033[33m'
BLUE='\033[34m'
CYAN='\033[36m'

set -u
export LC_ALL=C
LAB="/tmp/lab_ft_ls"
PASS=0
FAIL=0
SEC_PASS=0
SEC_FAIL=0
FT_LS="${1:-./ft_ls}"

#----------construction of test environement
setup()
{
    printf "${BOLD}${BLUE}=== SETUP: building test environment in %s ===${RESET}\n" "$LAB"

    printf "${CYAN}[setup]${RESET} cleaning any previous lab directory\n"
    chmod -R +rwx "$LAB" 2>/dev/null
    rm -fr "$LAB"
    mkdir "$LAB"
    cd "$LAB"

    printf "${CYAN}[setup]${RESET} creating files of different sizes (small, big, empty)\n"
    echo "hello" > file_small
    head -c 100000 /dev/zero > big_file 2>/dev/null
    touch empty_file

    printf "${CYAN}[setup]${RESET} creating names for sort order (case, digits, hidden)\n"
    touch a A z Z 1 2 .hidden1 .hidden2 ..weird

    printf "${CYAN}[setup]${RESET} creating files with different timestamps for -t\n"
    touch -t 202001010000 old_2020
    touch -t 202506150000 medium_2025
    touch new_now

    printf "${CYAN}[setup]${RESET} creating empty directory and nested sub directories\n"
    mkdir dir_empty
    mkdir -p dir_full/sub1/sub2
    touch dir_full/f1 dir_full/f2 dir_full/sub1/deep

    printf "${CYAN}[setup]${RESET} creating symlinks (valid, broken, to directory)\n"
    ln -s file_small link_ok
    ln -s no_exist link_broken
    ln -s dir_full link_dir

    printf "${CYAN}[setup]${RESET} creating special permission bits (setuid, setgid, sticky, exec)\n"
    touch file_setuid && chmod 4755 file_setuid
    touch file_setgid && chmod 2755 file_setgid
    mkdir dir_sticky && chmod 1755 dir_sticky
    touch file_exec && chmod +x file_exec

    printf "${CYAN}[setup]${RESET} creating unreadable entries to test error messages\n"
    mkdir dir_no_read && chmod 000 dir_no_read
    mkdir dir_no_exec && chmod 744 dir_no_exec
    touch file_no_read && chmod 000 file_no_read

    cd - > /dev/null || exit 1

    printf "${BOLD}${GREEN}=== SETUP done ===${RESET}\n\n"
}

#----------prints a section header and resets the per section counters
section()
{
    SEC_PASS=0
    SEC_FAIL=0
    printf "\n${BOLD}${BLUE}-----------------------------------------------${RESET}\n"
    printf "${BOLD}${BLUE} %s${RESET}\n" "$1"
    printf "${BLUE} what is checked: %s${RESET}\n" "$2"
    printf "${BOLD}${BLUE}-----------------------------------------------${RESET}\n"
}

#----------prints the subtotal of the section that just ended
section_end()
{
    if [ "$SEC_FAIL" -eq 0 ]; then
        printf "${GREEN} all %d cases OK${RESET}\n" "$SEC_PASS"
    else
        printf "${RED} %d failed${RESET} / ${GREEN}%d passed${RESET}\n" \
            "$SEC_FAIL" "$SEC_PASS"
    fi
}

run()
{
    local flags="$1"
    local out_mine out_real

    shift
    out_mine=$("$FT_LS" $flags "$@" 2>&1)
    out_real=$(ls       $flags "$@" 2>&1 | sed 's/^\(.\{10\}\)\./\1 /')

    if [ "$out_mine" = "$out_real" ]; then
        PASS=$((PASS + 1))
        SEC_PASS=$((SEC_PASS + 1))
    else
        FAIL=$((FAIL + 1))
        SEC_FAIL=$((SEC_FAIL + 1))
        printf "${RED}${BOLD} DIFF${RESET} ${YELLOW}%s${RESET} -> ft_ls %s %s\n" \
            "FAILED" "$flags" "$*"
        printf "${YELLOW}   < left  = ft_ls (yours)   > right = ls (system)${RESET}\n"
        diff <(echo "$out_mine") <(echo "$out_real") | head -20
        echo ""
    fi
}

run_all()
{
    # Solo flags del mandatory: -l -a -R -r -t
    local FLAGS=("-l" "-al" "-lr" "-lt" "-lR" \
                "-lar" "-laR" "-lat" "-lrt" "-larRt")

    local TARGET=(
        "$LAB"
        "$LAB/dir_empty"
        "$LAB/dir_full"
        "$LAB/file_small"
        "$LAB/link_ok"
        "$LAB/link_broken"
        "$LAB/link_dir"
        "$LAB/dir_no_read"
        "$LAB/file_no_read"
        "$LAB/dir_no_exec")

    section "1. LONG FORMAT  -l -a -R -r -t and combinations" \
        "columns, total, sort order, recursion and error messages"
    printf " flags   : %s\n" "${FLAGS[*]}"
    printf " targets : directory, empty dir, file, symlinks, no permission\n\n"
    for f in "${FLAGS[@]}"; do
        for t in "${TARGET[@]}"; do
            run "$f" "$t"
        done
    done
    section_end

    section "2. SIMPLE FORMAT  (without -l): one entry per line" \
        "the listing itself, with no columns, and its sort order"
    printf " flags   : (none) -a -r -t -R -ar -at -aR\n"
    printf " targets : lab root, empty dir, dir with subdirs\n\n"
    for f in "" "-a" "-r" "-t" "-R" "-ar" "-at" "-aR"; do
        for t in "$LAB" "$LAB/dir_empty" "$LAB/dir_full"; do
            run "$f" "$t"
        done
    done
    section_end

    section "3. MULTIPLE ARGUMENTS" \
        "files printed before directories, headers, and missing operands"
    printf " a file and a directory together, order of arguments,\n"
    printf " and a path that does not exist mixed with valid ones\n\n"
    run "-l"  "$LAB/file_small" "$LAB/dir_full"
    run "-l"  "$LAB/dir_full" "$LAB/file_small"
    run "-lR" "$LAB/dir_full" "$LAB/dir_empty"
    run "-l"  "$LAB/no_exist" "$LAB/file_small" "$LAB/dir_full"
    run "-l"  "$LAB/file_small" "$LAB/dir_full" "$LAB/dir_empty"
    section_end
}

cleanup()
{
    printf "\n${CYAN}[cleanup]${RESET} removing %s\n" "$LAB"
    chmod -R +rwx "$LAB" 2>/dev/null
    rm -rf "$LAB"
}

#----------main
printf "${BOLD}testing : %s   against : ls${RESET}\n" "$FT_LS"
printf "${BOLD}flags   : -l -a -R -r -t  (mandatory part)${RESET}\n"
#--------------construction of test environement
setup
#--------------test all cases
run_all
#--------------clean folders
cleanup

printf "\n${BOLD}===================================${RESET}\n"
printf "${BOLD}  ${GREEN}PASS: %d${RESET}${BOLD}    ${RED}FAIL: %d${RESET}\n" "$PASS" "$FAIL"
printf "${BOLD}===================================${RESET}\n"
if [ "$FAIL" -eq 0 ]; then
    printf "${BOLD}${GREEN}ALL TEST OK${RESET}\n"
else
    printf "${BOLD}${RED}THERE ARE SOME DIFFERENCES..${RESET}\n"
fi
