#!/bin/bash
for task in b c d e f; do
	timeout 300 bash -c "
	echo task $task start
  ./binary ./data/${task}_*.txt 2
	echo task $task done
  "&
done
wait
