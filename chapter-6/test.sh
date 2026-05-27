#!/bin/bash

make -k
make hashtab

# echo '#define BUF 10
# BUF' | ./a.out

./a.out < temp
