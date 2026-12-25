#!/bin/bash
# for every N in all.txt: independent maximal-set list (Python) + independent cover test (C)
while read -r line; do n=$(echo "$line" | grep -o '^N=[0-9]*' | cut -d= -f2)
  r=$(echo "$line" | python3 -I indep.py list)
  res=$(./icover < max_$n.txt | awk '{c[$3]++} END{printf "cover=%d nocover=%d", c["COVER"]+0, c["NOCOVER"]+0}')
  echo "$r | icover: $res"
done
