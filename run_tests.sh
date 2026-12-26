#!/bin/sh
# Builds the program, runs every tests/NN_input.txt and compares the output
# with tests/NN_expected.txt.
g++ -std=c++11 -O2 main.cpp -o matrix || exit 1
pass=0; total=0
for f in tests/*_input.txt; do
    total=$((total+1)); e="${f%_input.txt}_expected.txt"
    if [ "$(./matrix < "$f" | tr -d '\r')" = "$(tr -d '\r' < "$e")" ]; then
        pass=$((pass+1)); echo "PASS $f"
    else
        echo "FAIL $f"
    fi
done
echo "$pass / $total passed"
