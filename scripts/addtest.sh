#!/bin/bash

RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
CYAN="\033[0;36m"
RESET="\033[0m"

# do make
MAKE_OUTPUT=$(make test)
if [ ! -f "./bin/dserver" ]; then
  echo "Server program was not compiled! Fix your code."
  exit 1
fi
if [ ! -f "./bin/dclient" ]; then
  echo "Client program was not compiled! Fix your code."
  exit 1
fi
if [ ! -f "./bin/testsfile" ]; then
  echo "Tests program was not compiled! Fix your code."
  exit 1
fi


DOC_DIR="./tmp"
TOTAL_FAILED=0
TOTAL_DONE=0
TOTAL_TESTS=0

# MESSAGE
print_failed()
{
    echo -e "[ ${RED}FAILED${RESET} ] $1 [ ${RED}FAILED${RESET} ]"
}

print_sucess()
{
    echo -e "[ ${GREEN}DONE${RESET} ] $1 [ ${GREEN}DONE${RESET} ]"
}


# FILE ADDING TESTS #
echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Now starting File adding Tests [ ${CYAN}ANNOUNCEMENT${RESET} ]"

# open server with cache 5
SERVER_OUTPUT=$(./bin/dserver $DOC_DIR 5) &
SERVER_PID=$!
sleep 1

COUNT=0
while IFS=$'\t' read -r filename title year authors; do
  CLIENT_OUTPUT=$(./bin/dclient -a "$title" "$authors" "$year" "$filename")

    if [ ! -f "$DOC_DIR/$COUNT" ]; then
        print_failed "File ${COUNT} not added"
        TOTAL_FAILED=$((TOTAL_FAILED + 1))
        COUNT=$((COUNT + 1))
        continue
    fi

    OUTPUT=$(./bin/testsfile 1 "$COUNT" "$DOC_DIR" "$title" "$authors" "$year" "$filename")
    exit_code=$?
    if [ "$exit_code" -ne 0 ]; then
        print_failed "File $COUNT has wrong contents"
        TOTAL_FAILED=$((TOTAL_FAILED + 1))
        echo -e "$OUTPUT"
    else
        print_sucess "File $COUNT added correctly!"
        TOTAL_DONE=$((TOTAL_DONE + 1))
    fi
    COUNT=$((COUNT + 1))
done < <(tail -n +2 "Gcatalog.tsv")

# FILE REMOVAL TESTS #
# Attempts to remove files 50 to 100 #
REMOVAL_COUNT=50
while [ $REMOVAL_COUNT -ne 101 ]; do
    OUTPUT_RESULT=$(./bin/dclient -d "$REMOVAL_COUNT")

    if [ -f "$DOC_DIR/$REMOVAL_COUNT" ]; then
        print_failed "File $REMOVAL_COUNT was not removed."
        TOTAL_FAILED=$((TOTAL_FAILED + 1))
    else
        print_sucess "File $REMOVAL_COUNT removed correctly!"
        TOTAL_DONE=$((TOTAL_DONE + 1))
    fi
    REMOVAL_COUNT=$((REMOVAL_COUNT + 1))

done

# time escreve para stderr ainda bem :)
SEARCH_PROC_1=$({ time ./bin/dclient jesus 1; } 2>&1 )
IDENTIFIERS=$(echo $SEARCH_PROC_1 | grep -Eo '^[0-9]+$' | tr '\n' ' ')
TIME_PROC_1=$(echo $SEARCH_PROC_1 | grep "sys time" | awk '{print $3}')



echo ----------------------------------------------------------------------

print_failed "$TOTAL_FAILED Tests"
print_sucess "$TOTAL_DONE Tests"

CLEAN_OUTPUT=$(make clean)
kill $SERVER_PID




