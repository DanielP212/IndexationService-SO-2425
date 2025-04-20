#!/bin/bash

RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
CYAN="\033[0;36m"
RESET="\033[0m"

INIT_CLEAN=$(make clean)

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


KEYWORD=Systems
SEARCH_PROC_1=$( { time bin/dclient -s $KEYWORD 2; } 2>&1 )
IDENTIFIERS=$(echo "$SEARCH_PROC_1" | grep -Eo '^[0-9]+$' | tr '\n' ' ')
TIME_PROC_1=$(echo "$SEARCH_PROC_1" | grep "real" | awk '{print $2}')
GOOD_GREPS=1
#echo $IDENTIFIERS

for id in $IDENTIFIERS; do
  FILE_PATH=$(./bin/testsfile 2 $id "$DOC_DIR")
  GREP_RES=$(grep -c $KEYWORD "$FILE_PATH")
  if [ $GREP_RES -eq 0 ]; then
    print_failed "Wrong grep on File $id"
    TOTAL_FAILED=$((TOTAL_FAILED + 1))
    GOOD_GREPS=0
  else
    print_sucess "Keyword $KEYWORD with $GREP_RES occurences on file $id"
    TOTAL_DONE=$((TOTAL_DONE + 1))
  fi
done

if [ $GOOD_GREPS -eq 1 ]; then
  print_sucess "Greps are all good! Start the performance tests John!"
  SEARCH_PROC_10=$( { time bin/dclient -s $KEYWORD 10; } 2>&1 )
  SEARCH_PROC_100=$( { time bin/dclient -s $KEYWORD 100; } 2>&1 )
  SEARCH_PROC_1000=$( { time bin/dclient -s $KEYWORD 1000; } 2>&1 )
  TIME_PROC_10=$(echo "$SEARCH_PROC_10" | grep "real" | awk '{print $2}')
  TIME_PROC_100=$(echo "$SEARCH_PROC_100" | grep "real" | awk '{print $2}')
  TIME_PROC_1000=$(echo "$SEARCH_PROC_1000" | grep "real" | awk '{print $2}')
  echo "Times Taken With Number of Processes"
  ./bin/testsfile 3 "$TIME_PROC_1" "0002 Processes"
  ./bin/testsfile 3 "$TIME_PROC_10" "0010 Processes"
  ./bin/testsfile 3 "$TIME_PROC_100" "0100 Processes"
  ./bin/testsfile 3 "$TIME_PROC_1000" "1000 Processes"

  print_sucess "Search Performance Tests"
else
  print_failed "Bad Greps detected! Not calculating performance metrics"
fi

echo ----------------------------------------------------------------------

print_failed "$TOTAL_FAILED Tests"
print_sucess "$TOTAL_DONE Tests"

bin/dclient -f
CLEAN_OUTPUT=$(make clean)
#kill $SERVER_PID




