#!/bin/bash
cd /data/ayimba/simu5G/simulations/NR/carla
#/bin/bash reward_me
i="1"

while [ $i -gt 0 ]
do
	sudo kill -9 $(sudo netstat -ltnp | grep Carla | grep -v grep | awk '{print substr($7,1,index($7,"/")-1)}')
	sudo kill -9 $(ps -efa | grep "Carla" | grep -v grep |awk '{print $2}')
	i="$(ps -efa | grep "Carla" | grep -v grep | wc -l)"
done

sudo kill -9 $(ps -efa | grep "opp_run" | grep -v grep |awk '{print $2}')
