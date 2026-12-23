#!/usr/bin/env bash

: > src.mk
echo "LOCAL_SRC := \\" >> src.mk
for f in $(find src -type f -name '*.cpp' -print | sort); do
    file=${f#src/}
    echo -e "\t$file \\" >> src.mk
done