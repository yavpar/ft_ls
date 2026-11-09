#!/bin/bash

RESET='\033[0m'
BOLD='\033[1m'
RED='\033[31m'
GREEN='\033[32m'
YELLOW='\033[33m'
BLUE='\033[34m'
CYAN='\033[36m'

FLAGS=("-l" "-la" "-lr" "-lR" "-lt" "-laR" "-lar" "-lat" "-lrR" "-lrt" "-lRt" "-lartR" \
	"-li" "-lh" "-lu" "-lg" "-lG" \
	"-lih" "-liu" "-ltu" "-ltur" "-lgG" "-lahi" \
	"-laih" "-lartRu" "-lhi" "-lGg")
FILE="/tmp/result"
COUNT=1

if [ $# -eq 0 ]; then
	echo "Please write a path"
	exit 1
fi

echo "" > ${FILE}

for f in "${FLAGS[@]}"; do
	for p in "$@"; do
		printf "${CYAN}=== Test ${COUNT}: Comparing ${YELLOW}./ft_ls $f $p ${CYAN}and ${YELLOW}ls $f $p${CYAN}${RESET}\n"
		if diff <(./ft_ls $f "$p" 2>&1) <(ls $f "$p" 2>&1) > ${FILE} 2>&1; then
			printf "${GREEN}TEST ${COUNT}: <${YELLOW}ft_ls $f $p${GREEN}> OK${RESET}\n\n"
		else
			printf "${RED}DIFF : $f $p${RESET}\n\n"
			cat ${FILE}
		fi
	COUNT=$((COUNT + 1))
	done
done

