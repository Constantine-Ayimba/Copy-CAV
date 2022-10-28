#!/bin/bash

TotalCount=$(wc -l Follow_Log | awk '{print $1}' )
modThis=$(echo "$TotalCount" |  LC_NUMERIC=C  awk '{print int(($1)%2)}')

if [ $modThis -eq 1 ]
then
	fnRer=$(echo "$TotalCount" |  LC_NUMERIC=C awk '{print int(($1+1)/2)}')
	LC_NUMERIC=C awk '{print (($2-10)^2)^0.5}' Follow_Log | sort -t. -k 1,1n | LC_NUMERIC=C awk -v rPos=$fnRer 'FNR==rPos{print 0-int($1+0.5)}'
else
	fnRer=$(echo "$TotalCount" | LC_NUMERIC=C awk '{print int($1/2)}')
	p1=$(LC_NUMERIC=C awk '{print (($2-10)^2)^0.5}' Follow_Log | sort -t. -k 1,1n | awk -v rPos=$fnRer 'FNR==rPos{print $1}')
	p2=$(LC_NUMERIC=C awk '{print (($2-10)^2)^0.5}' Follow_Log | sort -t. -k 1,1n | awk -v rPos=$fnRer 'FNR==(rPos+1){print $1}')
	
	echo "$p1 $p2" | LC_NUMERIC=C awk '{print 0-int((($1+$2)/2)+0.5)}'
fi
