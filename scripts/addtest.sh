#!/bin/bash

if [ "$#" -ne 1 ]; then
  echo "Not enough arguments! Supply a cache size!"
fi



CACHE_SIZE="$1"



RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
CYAN="\033[0;36m"
RESET="\033[0m"

DOC_DIR="./tmp"
TOTAL_FAILED=0
TOTAL_DONE=0
TOTAL_TESTS=0

echo -e "[ ${CYAN}START${RESET} ] Starting test with cache $1 [ ${CYAN}START${RESET} ]"
# Start server
SERVER_OUTPUT=$(./bin/dserver $DOC_DIR $CACHE_SIZE) &
sleep 1


# MESSAGE
print_failed()
{
    echo -e "[ ${RED}FAILED${RESET} ] $1 [ ${RED}FAILED${RESET} ]"
}

print_sucess()
{
    echo -e "[ ${GREEN}DONE${RESET} ] $1 [ ${GREEN}DONE${RESET} ]"
}


KEYWORD=Systems
SEARCH_PROC_1=$( { time bin/dclient -s $KEYWORD 10; } 2>&1 )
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
    #print_sucess "Keyword $KEYWORD with $GREP_RES occurences on file $id"
    TOTAL_DONE=$((TOTAL_DONE + 1))
  fi
done

if [ $GOOD_GREPS -eq 1 ]; then
  print_sucess "Greps are all good! Start the performance tests John!"
  SEARCH_PROC_50=$( { time bin/dclient -s $KEYWORD 50; } 2>&1 )
  SEARCH_PROC_100=$( { time bin/dclient -s $KEYWORD 100; } 2>&1 )
  SEARCH_PROC_1000=$( { time bin/dclient -s $KEYWORD 1000; } 2>&1 )
  TIME_PROC_50=$(echo "$SEARCH_PROC_50" | grep "real" | awk '{print $2}')
  TIME_PROC_100=$(echo "$SEARCH_PROC_100" | grep "real" | awk '{print $2}')
  TIME_PROC_1000=$(echo "$SEARCH_PROC_1000" | grep "real" | awk '{print $2}')
  echo "Times Taken With Number of Processes"
  ./bin/testsfile 3 "$TIME_PROC_1" "0010 Processes"
  ./bin/testsfile 3 "$TIME_PROC_50" "0050 Processes"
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
#CLEAN_OUTPUT=$(make clean)
#kill $SERVER_PID




