#!/bin/bash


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


RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
CYAN="\033[0;36m"
RESET="\033[0m"

DOC_DIR="./tmp"
TOTAL_FAILED=0
TOTAL_DONE=0
TOTAL_TESTS=0

print_failed()
{
    echo -e "[ ${RED}FAILED${RESET} ] $1 [ ${RED}FAILED${RESET} ]"
}

print_sucess()
{
    echo -e "[ ${GREEN}DONE${RESET} ] $1 [ ${GREEN}DONE${RESET} ]"
}



SERVER_OUTPUT=$(./bin/dserver $DOC_DIR 5) &
SERVER_PID=$!
sleep 1

echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Now starting File adding Tests [ ${CYAN}ANNOUNCEMENT${RESET} ]"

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
        #print_sucess "File $COUNT added correctly!"
        TOTAL_DONE=$((TOTAL_DONE + 1))
    fi
    COUNT=$((COUNT + 1))
done < <(tail -n +2 "Gcatalog.tsv")

print_sucess "Added $TOTAL_DONE Files!"


bin/dclient -f

if [ $TOTAL_FAILED -eq 0 ]; then
  echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Finished adding Files! [ ${CYAN}ANNOUNCEMENT${RESET} ]"
else
  echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Files not added correctly! Stopping [ ${CYAN}ANNOUNCEMENT${RESET} ]"
  exit 1
fi

echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Starting tests with $TOTAL_DONE Files! [ ${CYAN}ANNOUNCEMENT${RESET} ]"
./scripts/addtest.sh 1
./scripts/addtest.sh 5
./scripts/addtest.sh 50
./scripts/addtest.sh 300

echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Finished tests with $TOTAL_DONE Files! [ ${CYAN}ANNOUNCEMENT${RESET} ]"
echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Cleaning! [ ${CYAN}ANNOUNCEMENT${RESET} ]"
CLEAN_OUT=$(make clean)
TEST_MAKE=$(make test)


SERVER_OUTPUT=$(./bin/dserver $DOC_DIR 1) &
FILE_TOTAL=10000
echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Starting add for $FILE_TOTAL files [ ${CYAN}ANNOUNCEMENT${RESET} ]"
ADDING_FILES=$( { time ./scripts/addfiles.sh $FILE_TOTAL; } 2>&1)
TIME_ADD_10000=$(echo "$ADDING_FILES" | grep "real" | awk '{print $2}')
ADD_EXIT=$?
if [ $ADD_EXIT -eq 0 ]; then
  echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Added $FILE_TOTAL files in $TIME_ADD_10000 [ ${CYAN}ANNOUNCEMENT${RESET} ]"
else
  print_failed "Failed to add Files! Exiting"
  exit 1
fi
echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Starting tests with $FILE_TOTAL Files! [ ${CYAN}ANNOUNCEMENT${RESET} ]"
./scripts/addtest.sh 1
./scripts/addtest.sh 5
./scripts/addtest.sh 50
./scripts/addtest.sh 300
echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Finished tests with $FILE_TOTAL Files! [ ${CYAN}ANNOUNCEMENT${RESET} ]"
echo -e "[ ${CYAN}ANNOUNCEMENT${RESET} ] Cleaning! [ ${CYAN}ANNOUNCEMENT${RESET} ]"

CLEAN_OUT=$(make clean)

