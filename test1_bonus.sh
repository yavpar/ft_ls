#!/bin/bash
# COMPARE FT_LS WITH ls ON THE PATHS GIVEN AS ARGUMENTS
# FLAGS HANDLED -laRrt

RESET='\033[0m'
BOLD='\033[1m'
RED='\033[31m'
GREEN='\033[32m'
YELLOW='\033[33m'
BLUE='\033[34m'
CYAN='\033[36m'

FLAGS=("-l" "-la" "-lr" "-lR" "-lt" "-laR" "-lar" "-lat" "-lrR" "-lrt" "-lRt" "-lartR" \
	   "-li" "-lh" "-lu" "-lg" "-lG" "-lih" "-liu" "-ltu" "-lrtu" "-lgG" "-lahi" "-lartRu")
FILE="/tmp/result"
COUNT=1
PASS=0
FAIL=0
SEC_PASS=0
SEC_FAIL=0

#----------explains in one line what each flag combination verifies
describe()
{
	case "$1" in
		"-l")		echo "long format: columns, total and alignment" ;;
		"-li")		echo "long format: print the index number of each file" ;;
		"-lh")		echo "long format: print sizes like 1K 234M 2G etc." ;;
		"-lg")		echo "long format: do not list owner" ;;
		"-lG")		echo "long format: don't print group names" ;;
		"-lu")		echo "long format: sort by, and show, access time" ;;
		"-la")		echo "long format including hidden entries" ;;
		"-lr")		echo "long format in reverse alphabetical order" ;;
		"-lR")		echo "long format walking into every sub directory" ;;
		"-lt")		echo "long format sorted by modification time" ;;
		"-laR")		echo "hidden entries plus recursion" ;;
		"-lar")		echo "hidden entries in reverse order" ;;
		"-lat")		echo "hidden entries sorted by time" ;;
		"-lrR")		echo "recursion with reversed order" ;;
		"-lrt")		echo "sorted by time then reversed" ;;
		"-lRt")		echo "recursion sorted by time" ;;
		"-lartR")	echo "every mandatory flag combined at once" ;;
		*)			echo "comparison against ls" ;;
	esac
}

#----------prints a section header and resets the per section counters
section()
{
	SEC_PASS=0
	SEC_FAIL=0
	printf "\n${BOLD}${BLUE}-----------------------------------------------${RESET}\n"
	printf "${BOLD}${BLUE} FLAGS: %s${RESET}\n" "$1"
	printf "${BLUE} what is checked: %s${RESET}\n" "$(describe "$1")"
	printf "${BOLD}${BLUE}-----------------------------------------------${RESET}\n"
}

#----------prints the subtotal of the section that just ended
section_end()
{
	if [ "$SEC_FAIL" -eq 0 ]; then
		printf "${GREEN} all %d paths OK${RESET}\n" "$SEC_PASS"
	else
		printf "${RED} %d failed${RESET} / ${GREEN}%d passed${RESET}\n" \
			"$SEC_FAIL" "$SEC_PASS"
	fi
}

#----------compares one flag against one path
run()
{
	local f="$1"
	local p="$2"

	if diff <(./ft_ls $f "$p" 2>&1) \
		<(ls $f "$p" 2>&1) > ${FILE} 2>&1; then
		PASS=$((PASS + 1))
		SEC_PASS=$((SEC_PASS + 1))
	else
		FAIL=$((FAIL + 1))
		SEC_FAIL=$((SEC_FAIL + 1))
		printf "${RED}${BOLD} FAILED${RESET} test %d -> ${YELLOW}ft_ls %s %s${RESET}\n" \
			"$COUNT" "$f" "$p"
		printf "${YELLOW}   < left  = ft_ls (yours)   > right = ls (system)${RESET}\n"
		cat ${FILE}
		echo ""
	fi
	COUNT=$((COUNT + 1))
}

#----------main
if [ $# -eq 0 ]; then
	printf "${RED}Please write a path${RESET}\n"
	exit 1
fi

printf "${BOLD}testing : ./ft_ls   against : ls${RESET}\n"
printf "${BOLD}flags   : -l -a -R -r -t -u -i -h -g -G (bonus part)${RESET}\n"
printf "${BOLD}paths   : %s${RESET}\n" "$*"

echo "" > ${FILE}

for f in "${FLAGS[@]}"; do
	section "$f"
	for p in "$@"; do
		run "$f" "$p"
	done
	section_end
done

printf "\n${BOLD}===================================${RESET}\n"
printf "${BOLD}  ${GREEN}PASS: %d${RESET}${BOLD}    ${RED}FAIL: %d${RESET}\n" "$PASS" "$FAIL"
printf "${BOLD}===================================${RESET}\n"
if [ "$FAIL" -eq 0 ]; then
	printf "${BOLD}${GREEN}ALL TEST OK${RESET}\n"
else
	printf "${BOLD}${RED}THERE ARE SOME DIFFERENCES..${RESET}\n"
fi
