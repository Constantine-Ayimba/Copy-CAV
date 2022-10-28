#!/bin/bash

source /data/ayimba/omnetpp-6.0/setenv

cd /data/ayimba/simu5G/simulations/NR/carla

opp_run -m -u Cmdenv -n ../..:../../../src:../../../../inet4.4/src:../../../../carla_inet/omnet_side/simulations:../../../../carla_inet/omnet_side/src --image-path=../../../images:../../../../inet4.4/images -l ../../../src/simu5g -l ../../../../inet4.4/src/INET -l ../../../../carla_inet/omnet_side/src/omnet_side omnetpp_wTow.ini
