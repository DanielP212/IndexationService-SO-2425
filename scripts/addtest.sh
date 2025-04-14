#!/bin/bash

if [ "$#" -ne 1 ]; then
    echo "Insufficient arguments for test"
    exit 1
fi


GREEN="\033[0;32m"
YELLOW="\033[0;33m"
CYAN="\033[0;36m"
RESET="\033[0m"

DOC_DIR="$1"

# MESSAGE
print_failed()
{
    echo -e "[ ${RED}FAILED${RESET} ] $1 [ ${RED}FAILED${RESET} ]"
}

print_sucess()
{
    echo -e "[ ${GREEN}DONE${RESET} ] $1 [ ${GREEN}DONE${RESET} ]"
}


echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Now starting File adding Tests [ ${CYAN}ANNOUNCEMENT${RESET} ]"


COUNT=0
while IFS=$'\t' read -r filename title year authors; do
    COUNT=$((COUNT + 1))
    ./bin/dclient -a "$title" "$authors" "$year" "$filename"

    if [ ! -f "${DOC_DIR}/${COUNT}" ]; then
        print_failed "File ${COUNT} not added"
        continue
    fi

    OUTPUT=$(./bin/testsfile 0 "$COUNT" "$DOC_DIR" "$title" "$authors" "$year" "$filename")
    exit_code=$?
    if [ "$exit_code" -ne 0 ]; then
        print_failed "File $COUNT has wrong contents"
        echo -e "$OUTPUT"
    else
        print_sucess "File $COUNT added correctly!"
    fi


done < <(tail -n +2 "Gcatalog.tsv")
