#!/bin/bash

cutOff=$1

#tail -5 carlog | LC_NUMERIC="C" awk -v cOff=$cutOff 'BEGIN{avg1=0.0;avg2=0.0;avg3=0.0;avg4=0.0;counta=0}$5>cOff{avg1=$1;avg2=$2;avg3+=$3;avg4+=$5;counta++}END{if(counta==0){counta=1};print avg1"\t"avg2"\t"avg3/counta"\t-1.0\t"avg4/counta}'

#LC_NUMERIC="C" awk -v cOff=$cutOff '$1>cOff{print $6"\t"$1"\t"$2"\t"$8}' carlog
LC_NUMERIC="C" awk -v cOff=$cutOff '$1>cOff{print $0}' carpos | sort -nk1
