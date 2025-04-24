#!/bin/bash

if [ "$#" -ne 1 ]; then
  echo "Not enough arguments. Need number of files to add"
fi

TO_ADD=$1


DOC_DIR="./tmp"
TOTAL_FAILED=0
TOTAL_DONE=0
TOTAL_TESTS=0
COUNT=0

while [ $COUNT -le $TO_ADD ]; do
  while IFS=$'\t' read -r filename title year authors; do
    CLIENT_OUTPUT=$(./bin/dclient -a "$title" "$authors" "$year" "$filename")

      if [ ! -f "$DOC_DIR/$COUNT" ]; then
          TOTAL_FAILED=$((TOTAL_FAILED + 1))
          COUNT=$((COUNT + 1))
          echo -e "Error on file adding script"
          exit 1
      fi
      COUNT=$((COUNT + 1))
  done < <(tail -n +2 "Gcatalog.tsv")
done



