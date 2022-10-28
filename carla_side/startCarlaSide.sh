#!/bin/bash
cd /data/ayimba/simu5G/simulations/NR/carla
#/bin/bash reward_me

cd ~
. setHybridPath.sh
cd /data/ayimba/carla_inet/carla_side
export LC_NUMERIC=C

/bin/bash ~ayimba/start_Server.sh
sleep 3
/bin/python ./test_run.py
