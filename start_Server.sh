#!/bin/bash
#pid_Carla=$(ps -efa | grep Carla | awk 'FNR==2{print $2}')
#[ ! -z "$pid_Carla" ] && sudo kill -9 $pid_Carla

#sudo kill -9 $(ps -efa | grep Carla | awk 'FNR==2{print $2}')
#[ ! -z "$1" ] && echo /dev/null > $1/carID 

cd ~ayimba/carla/Dist/CARLA_Shipping_0.9.11-5-g4c8f4d5f/LinuxNoEditor
#cd ~ayimba/carla_12

export DISPLAY=
#./CarlaUE4.sh HDMaps/Town01.pcd -opengl # -carla-server -fps=15 -windowed -ResX=320  -ResY=240 -opengl 
./CarlaUE4.sh HDMaps/Town04.pcd -opengl & # -carla-server -fps=15 -windowed -ResX=320  -ResY=240 -opengl 
#sleep 30
#cd ~ayimba/
#./carla/PythonAPI/util/config.py --map Town04
