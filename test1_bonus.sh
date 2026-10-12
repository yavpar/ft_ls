#!/bin/bash

# Mandatory + bonus: -u -t -g -G -i -h 
FLAGS=("-l" "-la" "-lr" "-lR" "-lt" "-laR" "-lar" "-lat" "-lrR" "-lrt" "-lRt" "-lartR" \
	"-li" "-lh" "-lu" "-lg" "-lG" \
	"-lih" "-liu" "-ltu" "-ltur" "-lgG" "-lahi" \
	"-laih" "-lartRu" "-lhi" "-lGg")
FILE="/tmp/result"

if [ $# -eq 0 ]; then
	echo "Please write a path"
	exit 1
fi

echo "" > ${FILE}

for f in "${FLAGS[@]}"; do
	for p in "$@"; do
		if diff <(./ft_ls $f "$p" 2>&1) <(ls $f "$p" 2>&1) > ${FILE} 2>&1; then
			echo "OK: ft_ls $f $p"
		else
			echo "DIFF : $f $p"
			cat ${FILE}
		fi
	done
done

