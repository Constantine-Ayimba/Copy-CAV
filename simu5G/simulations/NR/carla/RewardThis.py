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

RightID=sys.argv[1]
eps_act=int(sys.argv[2])
epsilon=float(sys.argv[3])
pickAct=int(sys.argv[4])
TransportTimeInterval=float(sys.argv[5])
script_dir = os.path.dirname(os.path.abspath(__file__))
rel_path = "./QCumbersome"
fleNme = os.path.join(script_dir, rel_path)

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

if os.path.isfile(fleNme):
    Open_SaysMe()
else:
    lista = []
    for counta in range(0,2):
        lista.append([np.zeros((5,10)),np.zeros((5,10))])
    df_QDF = pd.DataFrame(data=lista)

def xyz(Haraka):
    y=0
    x=int((Haraka[2]/0.2)+0.5)-1
    if Haraka[2]>1.0:
        y=1
        x=int(((1/Haraka[2])/0.2)+0.5)-1
    if x>=5 : x=4
    if x<0 : x=0 

    z=int((Haraka[1]/0.1)+0.5)-1
    if z<0 : z=0
    if z>=10 : z=9 
    return [x,y,z]

NimepataNdai=check_output(['./pickApart.sh',str(RightID)]).decode('utf8').strip().split()
Ndai=np.array(NimepataNdai,float).tolist()

GotThis=xyz(Ndai)

x=GotThis[0]
y=GotThis[1]
z=GotThis[2]

gamma = 0.8
alpha = 0.2

Arr_Good=[]
for leadOpt in check_output(['./listLeaders.sh']).decode('utf8').strip().split('\n'):
    Arr_Good.append(leadOpt.strip().split())
Arr_Nums=np.array(Arr_Good,float).tolist()

R_tail=round(float(check_output(['./jumosi_Calculate.sh']).strip().split()[0]),0)/10.0
R_tail=R_tail+round((((4.0*60)-TransportTimeInterval)/(4.0*60)),1)

RefQA=df_QDF.loc[y][0][x][z]
print("Immediate Reward = " + str(R_tail) + ", Ref Q = " + str(RefQA))

nCount = float(df_QDF.loc[y][1][x][z])
df_QDF.loc[y][1][x][z]= (nCount+1.0)
r_prime = R_tail + gamma*RefQA 

strTotus=["("+str(round(k[1],3))+","+str(round(k[2],3))+")" for i,k in enumerate(Arr_Nums,1)]
strA=str(strTotus).replace("[","").replace("]","").replace("'","").replace("),",")")
strB=["("+str(round(k[1],3))+","+str(round(k[2],3))+")" for i,k in enumerate(Arr_Nums,1)][pickAct]

strFix=strB+" "+strA.replace(strB,"").strip() 
strFix=strFix.replace("(","{").replace(")","}")

call("echo " +  str(y) + " " + str(x)  + " " + str(z) + " " + str(eps_act)  + " " + str(round(epsilon,3)) + " " + str(round(r_prime,3)) + " " + strFix + " >> MigEpsilons",shell=True)

#UPDATE the right card in the correct box
df_QDF.loc[y][0][x][z]= round(((r_prime-df_QDF.loc[y][0][x][z])/(nCount+1.0))+((nCount/(nCount+1.0))*(df_QDF.loc[y][0][x][z])),0)


with open(fleNme, "wb") as fleOut: 
	#lock the file  
	fcntl.flock(fleOut, fcntl.LOCK_EX | fcntl.LOCK_NB)
	df_QDF.to_pickle(fleOut)
	print("Simulation started @ Writing Policy") 
	fcntl.flock(fleOut, fcntl.LOCK_UN)
	
call(['cp','Follow_Log','Follow_Log_'+str(int(time.time()))])
call(['cp','Lead_Log','Lead_Log_'+str(int(time.time()))])
