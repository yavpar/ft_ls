#!/bin/env bash
# CREATE A ENVIRONEMENT IN /tmp END TEST FT_LS WITH ls 
# FLAGS HANDLED -laRrt

set -u
LAB="/tmp/lab_ft_ls"
PASS=0
FAIL=0
FT_LS="${1:-./ft_ls}"

#----------construction of test environement
setup()
{
    chmod -R +rwx "$LAB" 2>/dev/null
    rm -fr "$LAB"
    mkdir "$LAB"
    cd "$LAB"

    echo "hello" > file_small
    head -c 100000 /dev/zero > big_file 2>/dev/null
    touch empty_file

    touch a A z Z 1 2 .oculto1 .oculto2 ..raro
    touch -t 202001010000 old_2020
    touch -t 202506150000 medium_2025
    touch new_now

    mkdir dir_empty
    mkdir -p dir_full/sub1/sub2
    touch dir_full/f1 dir_full/f2 dir_full/sub1/deep

    ln -s file_small link_ok
    ln -s no_exist link_broken
    ln -s dir_full link_dir

    touch file_setuid && chmod 4755 file_setuid
    touch file_setgid && chmod 2755 file_setgid
    mkdir dir_sticky && chmod 1755 dir_sticky
    touch file_exec && chmod +x file_exec

    # Archivos con ACL para ejercitar el '+' de la columna 11.
    # setfacl viene en el paquete acl; si no esta, estos quedan sin ACL
    # y el test sigue siendo valido (solo no prueba ese caso).
    touch file_acl && setfacl -m u:nobody:r file_acl 2>/dev/null
    mkdir dir_acl && setfacl -m u:nobody:rx dir_acl 2>/dev/null

    mkdir dir_no_read && chmod 000 dir_no_read
    mkdir dir_no_exec && chmod 744 dir_no_exec
    touch file_no_read && chmod 000 file_no_read

    # Atimes distintos para cada entrada.
    #
    # Al crearse todo de golpe, varias entradas comparten segundo Y
    # nanosegundo exactos. Ante ese empate total, el orden depende de
    # como readdir() devuelva las entradas, y eso varia entre el ls
    # del sistema y cualquier reimplementacion: el resultado no es
    # comparable y produce falsos FAIL en los casos con -u.
    #
    # Separando los atimes un minuto, -tu y -tur ordenan por tiempo
    # real y el test mide lo que debe medir.
    local i=1
    for entry in $(ls -A); do
        touch -a -d "2025-01-01 00:$(printf '%02d' $((i % 60))):00" "$entry" 2>/dev/null
        i=$((i + 1))
    done

    cd - > /dev/null || exit 1

}

run()
{
    local flags="$1"
    local out_mine out_real

    shift
    out_mine=$("$FT_LS" $flags "$@" 2>&1)
    # El bonus SI gestiona ACL ('+') y SELinux ('.'), asi que se compara
    # la salida tal cual, sin filtrar la columna 11.
    out_real=$(ls       $flags "$@" 2>&1)

    if [ "$out_mine" = "$out_real" ]; then
        PASS=$((PASS + 1))
    else
        FAIL=$((FAIL + 1))
        echo "DIFF: ft_ls $flags $*"
        diff <(echo "$out_mine") <(echo "$out_real") | head -20
    fi
}

run_all()
{
    # Mandatory (-l -a -R -r -t) + bonus (-u -g -G -i -h)
    local FLAGS=("-l" "-al" "-lr" "-lt" "-lR" \
                "-lar" "-laR" "-lat" "-lrt" "-larRt" \
                "-li" "-lh" "-lu" "-lg" "-lG" \
                "-lih" "-ltu" "-ltur" "-lgG" "-laih" "-lartRu")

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

        for f in "${FLAGS[@]}"; do
            for t in "${TARGET[@]}"; do
                run "$f" "$t"
            done
        done


    echo ">>> formato simple (sin -l): una entrada por linea"
    for f in "" "-a" "-r" "-t" "-R" "-ar" "-at" "-aR"; do
        for t in "$LAB" "$LAB/dir_empty" "$LAB/dir_full"; do
            run "$f" "$t"
        done
    done

    echo ">>> casos multi-argumento"
    run "-l"  "$LAB/file_small" "$LAB/dir_full"
    run "-l"  "$LAB/dir_full" "$LAB/file_small"
    run "-lR" "$LAB/dir_full" "$LAB/dir_empty"
    run "-l"  "$LAB/no_existe" "$LAB/file_small" "$LAB/dir_full"
    run "-l"  "$LAB/file_small" "$LAB/dir_full" "$LAB/dir_empty"
}

cleanup()
{
    chmod -R +rwx "$LAB" 2>/dev/null
    rm -rf "$LAB"
}

#----------main
#--------------construction of test environement
setup
#--------------test all cases
run_all
#--------------clean folders
cleanup

echo ""
echo "==================================="
echo "  PASS: $PASS    FAIL: $FAIL"
echo "==================================="
[ "$FAIL" -eq 0 ] && echo "TODOS LOS TESTS PASARON" || echo "HAY DIFERENCIAS"
