#!/usr/bin/python

from subprocess import call
from subprocess import check_output
from collections import OrderedDict
from scipy import signal
import datetime
import time
import sys
import random
import math
import numpy as np, pandas as pd
import os
import os.path
import subprocess
import pickle
import fcntl #file control module

def xyz(Haraka):
    y=0
    x=int((Haraka[2]/0.2)+0.5)-1
    if Haraka[2]>1.0:
        y=1
        x=int(((1/Haraka[2])/0.2)+0.5)
    if x>=5 : x=4
    if x<0 : x=0 
    
    z=int((Haraka[1]/0.1)+0.5)
    if z>=10 : z=9
    if z<0 : z=0  
    return [x,y,z]
    
def Open_SaysMe():
    global df_QDF
    global fleNme
    if os.path.isfile(fleNme):
        while True:
            try:
                with open(fleNme,"rb") as fleIn:
                    fcntl.flock(fleIn, fcntl.LOCK_EX | fcntl.LOCK_NB)
                    df_QDF = pickle.load(fleIn)
                    fcntl.flock(fleIn, fcntl.LOCK_UN)
                    break 
            except:    
                time.sleep(0.1)

script_dir = os.path.dirname(os.path.abspath(__file__))
rel_path = "./QCumbersome"
fleNme = os.path.join(script_dir, rel_path)

lstStateUpdates=[]

#print("Path to policy File: " + str(fleNme))

if os.path.isfile(fleNme):
    Open_SaysMe()
    #print("Loading policies...")
else:
    lista = []
    for counta in range(0,2):
        lista.append([np.zeros((5,10)),np.zeros((5,10))])
    df_QDF = pd.DataFrame(data=lista)

Arr_Good=[]
for leadOpt in check_output(['./listLeaders.sh']).decode('utf8').strip().split('\n'):
    Arr_Good.append(leadOpt.strip().split())
Arr_Nums=np.array(Arr_Good,float).tolist()

visit_Lim=30.0
x_sum = 0.0
strAll=""
epsilon_min=0.01
cells_checked=0
for PosCar in Arr_Nums:
    GotThis=xyz(PosCar)
    
    x=GotThis[0]
    y=GotThis[1]
    z=GotThis[2]
    
    strNowThis= "{" + str(y) + "}," + str(x) + "," + str(z) + " # "
    if strAll.find(strNowThis) == -1:
        # Ensure that excess visitations to a state don't prematurely show convergence
        if df_QDF.loc[y][1][x][z] < visit_Lim: 
            x_sum += df_QDF.loc[y][1][x][z]
        else:
            x_sum += visit_Lim
        #print("{" + str(y) + "}," + str(x) + "," + str(z) + " = " + str(df_QDF.loc[y][1][x][z]))
            
        strAll += strNowThis
        cells_checked+=1
    #else:
        #print( "Card already counted : " + strNowThis )
            
epsilon = 1-(x_sum/(cells_checked*visit_Lim)) #Limit randomness to available options

if round(epsilon,1) <= 0.0:
    epsilon = epsilon_min #0.001
#print("epsilon @" + str(epsilon)+", x_sum = "+str(x_sum))

eps_act = int(np.concatenate((np.ones(int(round((1-epsilon)*1000))),np.zeros(int(round(epsilon*1000)))),axis=0)[np.random.randint(1000, size=1)[0]])
#print("eps Val = "+str(eps_act))
sys.stdout.flush()
callAct = 0
pickAct = 0

if eps_act == 1:
    max_reward=-1000.00
    intIndex=0

    for PosCar in Arr_Nums:
        GotThis=xyz(PosCar)
    
        x=GotThis[0]
        y=GotThis[1]
        z=GotThis[2]

        if df_QDF.loc[y][0][x][z]> max_reward: # First check with Migration options
            pickAct = intIndex
            max_reward = df_QDF.loc[y][0][x][z]

        intIndex=intIndex+1
    #print("Acting GREEDILY pickAct = " + str(pickAct)) 
else:
    x_act = np.zeros(len(Arr_Nums))
    
    #WEIGHTED FAIR EXPLORATION
    abs_sum = 0.0
    for PosCar in Arr_Nums:
        GotThis=xyz(PosCar)
    
        x=GotThis[0]
        y=GotThis[1]
        z=GotThis[2]
        abs_sum += abs(df_QDF.loc[y][0][x][z])

    intIndex=0
    strChecker=""
    if x_sum  > 0.0:
        for PosCar in Arr_Nums:
            GotThis=xyz(PosCar)
    
            x=GotThis[0]
            y=GotThis[1]
            z=GotThis[2]
            
            #visitCount = 20 if df_QDF.loc[PosRef][SwitchCardPos][1][y][get_TccB4(x)]> 20 else df_QDF.loc[PosRef][SwitchCardPos][1][y][get_TccB4(x)]
            visitCount = df_QDF.loc[y][1][x][z]
            x_act[intIndex] = (1-np.tanh((visitCount/x_sum)))*((df_QDF.loc[y][0][x][z])+abs_sum) #*
            strChecker+=str(x_act[intIndex] ) + " "
            intIndex=intIndex+1
        #print("x_act = "+strChecker)
    if sum(x_act) > 0.0:
        arr_Consider=[]        
        for PosCar in Arr_Nums:                
            arr_Consider.append(intIndex)
            intIndex=intIndex+1
    else:
        arr_Consider = range(0,len(x_act))
    if sum(x_act) > 0:
        arr_Consider = np.concatenate([np.ones(int(round((x/sum(x_act)),3)*1000))*(i-1) for i,x in enumerate(x_act,1)])

    pickAct = int(arr_Consider[np.random.randint(len(arr_Consider), size=1)[0]])
RightID=[k for i,k in enumerate(Arr_Nums,1)][pickAct][0]
print(str(int(RightID)) +" "+ str(eps_act) +" " +str(epsilon)+" "+ str(pickAct)+" ")

    