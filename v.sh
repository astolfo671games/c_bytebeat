#!/bin/bash

clear
cd src

# load bytebeat
python3 getbb.py

# complile code
gcc -std=c2x -o t thing.c func.c func.h 2> ../errordata.txt
gcc -std=c2x -o b bitwcomp.c func.c func.h -O2

# run code
if [`cat ../errordata.txt` = ""]
then
    ./t
    ./b
else
    echo "Bytebeat is not C-compatible!"
    rm t && rm b
    cd ..
    exit 1
fi

# delete temporary files
rm t && rm b && rm ../errordata.txt && rm thing.c
cd ..
read -p ""
clear
