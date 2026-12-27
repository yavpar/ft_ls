#!/bin/bash
# COMPARE FT_LS ERROR HANDLING & EXIT CODES AGAINST SYSTEM LS ON FEDORA
# FLAGS HANDLED: -a -l -r -R -t -u -g -G -i -h

RESET='\033[0m'
BOLD='\033[1m'
RED='\033[31m'
GREEN='\033[32m'
YELLOW='\033[33m'
BLUE='\033[34m'

FT_LS="./ft_ls"
TMP_FT="/tmp/ft_ls_err_out"
TMP_SYS="/tmp/sys_ls_err_out"
TMP_DIFF="/tmp/ls_err_diff"

PASS=0
FAIL=0
COUNT=1

# Asegura que los mensajes de error del sistema esten en ingles (LC_ALL=C)
export LC_ALL=C

# Rutas del sistema en Fedora para forzar distintos tipos de errores
ERROR_CASES=(
    # 1. Rutas inexistentes
    "-l /ruta_inexistente_12345"
    "-la /etc/subruta_que_no_existe/archivo"
    
    # 2. Permiso denegado en directorio directo (EACCES)
    "-l /root"
    "-la /etc/sudoers.d"
    "-l /var/log/audit"
    
    # 3. Permiso denegado en subdirectorios durante recursion (-R)
    "-lR /etc/pki/CA"
    "-R /var/spool"
    
    # 4. Mezcla de rutas validas e invalidas (verifica orden de impresióon y exit code)
    "-l Makefile /no_existe src /root"
    "-la /no_existe_1 /no_existe_2"
    
    # 5. Archivos especiales, dispositivos y enlaces en /dev y /proc
    "-l /dev/null /dev/tty /dev/zero"
    "-l /proc/1/fd"
    "-l /dev/sda"
    
    # 6. Combinaciones con tus flags bonus (-u, -g, -G, -i, -h) en rutas restringidas
    # "-lugGih /root"
    # "-lai /etc/sudoers.d"
    # "-lRuh /etc/NetworkManager/system-connections"
    
    # 7. Flags invalidos
    "-z ."
    "--opcion-invalida ."
)

# Crea un entorno temporal local con un enlace roto y un directorio sin permisos
SANDBOX="/tmp/ft_ls_sandbox"
setup_sandbox() {
    rm -rf "$SANDBOX"
    mkdir -p "$SANDBOX/dir_sin_permisos"
    touch "$SANDBOX/dir_sin_permisos/archivo_oculto"
    chmod 000 "$SANDBOX/dir_sin_permisos"
    ln -s "/archivo_que_no_existe_jamas" "$SANDBOX/enlace_roto"
    touch "$SANDBOX/archivo_normal"
}

cleanup_sandbox() {
    chmod 755 "$SANDBOX/dir_sin_permisos" 2>/dev/null
    rm -rf "$SANDBOX" "$TMP_FT" "$TMP_SYS" "$TMP_DIFF"
}

run_test() {
    local args="$1"
    
    # Ejecutar ft_ls (capturando stdout + stderr y exit code)
    # Normalizamos './ft_ls:' a 'ft_ls:' por si argv[0] lleva ruta
    $FT_LS $args 2>&1 | sed 's|^\./ft_ls:|ft_ls:|' > "$TMP_FT"
    local ret_ft=${PIPESTATUS[0]}

    # Ejecutar ls del sistema (normalizando 'ls:' -> 'ft_ls:', el punto SELinux -> espacio, y comillas)
    ls $args 2>&1 \
        | sed 's/^ls:/ft_ls:/' \
        | sed 's/^\(.\{10\}\)\./\1 /' > "$TMP_SYS"
    local ret_sys=${PIPESTATUS[0]}

    # Comparar salida y código de retorno
    diff "$TMP_FT" "$TMP_SYS" > "$TMP_DIFF" 2>&1
    local diff_status=$?

    if [ $diff_status -eq 0 ] && [ "$ret_ft" -eq "$ret_sys" ]; then
        printf "${GREEN}[OK]${RESET} Test %02d: ${BOLD}ft_ls %s${RESET} (exit: %d)\n" "$COUNT" "$args" "$ret_ft"
        PASS=$((PASS + 1))
    else
        printf "${RED}[FAIL]${RESET} Test %02d: ${YELLOW}ft_ls %s${RESET}\n" "$COUNT" "$args"
        if [ "$ret_ft" -ne "$ret_sys" ]; then
            printf "   ${RED}Exit code mismatch:${RESET} ft_ls=%d vs ls=%d\n" "$ret_ft" "$ret_sys"
        fi
        if [ $diff_status -ne 0 ]; then
            printf "   ${YELLOW}< left = ft_ls (yours)   > right = ls (system)${RESET}\n"
            cat "$TMP_DIFF"
        fi
        echo ""
        FAIL=$((FAIL + 1))
    fi
    COUNT=$((COUNT + 1))
}

# --- MAIN ---
if [ ! -x "$FT_LS" ]; then
    printf "${RED}Error: No se encuentra el ejecutable %s${RESET}\n" "$FT_LS"
    exit 1
fi

setup_sandbox
trap cleanup_sandbox EXIT

printf "${BOLD}${BLUE}====================================================${RESET}\n"
printf "${BOLD}${BLUE}   TESTING ERROR HANDLING & SPECIAL FILES (FEDORA)  ${RESET}\n"
printf "${BOLD}${BLUE}====================================================${RESET}\n\n"

# Pruebas en rutas del sistema
for case_args in "${ERROR_CASES[@]}"; do
    run_test "$case_args"
done

# Pruebas en el sandbox temporal (enlaces rotos y chmod 000)
run_test "-l $SANDBOX"
run_test "-laR $SANDBOX"
#run_test "-liuh $SANDBOX/enlace_roto"

printf "\n${BOLD}====================================================${RESET}\n"
printf "${BOLD}   RESULTADOS:  ${GREEN}PASS: %d${RESET}   ${RED}FAIL: %d${RESET}\n" "$PASS" "$FAIL"
printf "${BOLD}====================================================${RESET}\n"

if [ "$FAIL" -eq 0 ]; then
    printf "${BOLD}${GREEN}TODOS LOS TESTS DE ERROR PASARON CORRECTAMENTE${RESET}\n"
else
    printf "${BOLD}${RED}HAY DIFERENCIAS EN EL MANEJO DE ERRORES${RESET}\n"
fi

