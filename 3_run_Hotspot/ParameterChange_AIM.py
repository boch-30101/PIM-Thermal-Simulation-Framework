import numpy as np
import os
import re
import sys

print("yes")
print(sys.argv[5])
print(sys.argv[6])
Data = sys.argv[1]
Val = sys.argv[2]
AIM_lcf = sys.argv[3]    # TIM
AIM_flp = sys.argv[4]    # EMC
AIM_config_R = sys.argv[5]    #Flatlid, Ambient, R_convec, HeatSink
AIM_config_W = sys.argv[6]    #Flatlid, Ambient, R_convec, HeatSink

EMC = r'(EMC\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)'   # EMC
FlatLID = r'(\s+)(-k_spreader)(\s+)(\S+)'                                       # It means the flat-lid
Ambient = r'(\s+)(-ambient)(\s+)(\S+)'
ConvecR = r'(\s+)(-r_convec)(\s+)(\S+)'
H_SinkR = r'(\s+)(-k_sink)(\s+)(\S+)'

if Data == "DIE":
    #print("DIE")
    Val = str(1/float(Val))
    fr = open(AIM_lcf, 'r')
    lines = fr.readlines()
    lines[18] = Val + '\n'
    fr.close()
    fw = open(AIM_lcf, 'w')
    for line in lines:
        fw.write(line)
    fw.close()

elif Data == "TIM":
    #print("TIM")
    Val = str(1/float(Val))
    fr = open(AIM_lcf, 'r')
    lines = fr.readlines()
    lines[27] = Val + '\n'
    fr.close()
    fw = open(AIM_lcf, 'w')
    for line in lines:
        fw.write(line)
    fw.close()
    
elif Data == "EMC":
    #print("EMC")
    Val2 = str(1/float(Val))
    regex = re.compile(EMC)
    fr = open(AIM_flp, 'r')
    lines = fr.readlines()
    for i,line in enumerate(lines):
        matchobj = regex.search(line)
        if regex.match(line):
            newline = ""
            for j in np.arange(1,12,1):
                newline = newline + matchobj.group(j)
            newline = newline + " " + Val2 + "\n"
            lines[i] = newline
    fr.close()
    
    fw = open(AIM_flp, 'w')
    for line in lines:
        fw.write(line)
    fw.close()
    

elif (Data == "FlatLID") or (Data == "Ambient") or (Data == "ConvecR") or (Data == "H_SinkR"):
    #print("ConfigFile")
    if Data == "FlatLID":
        #print("FlatLID")
        regex = re.compile(FlatLID)
    elif Data == "Ambient":
        #print("Ambient")
        regex = re.compile(Ambient)
    elif Data == "ConvecR":
        #print("ConvecR")
        regex = re.compile(ConvecR)
    elif Data == "H_SinkR":
        #print("H_SinkR")
        regex = re.compile(H_SinkR)
        
    fr = open(AIM_config_R, 'r')
    lines = fr.readlines()
    for i,line in enumerate(lines):
        matchobj = regex.search(line)
        if regex.match(line):
            lines[i] = matchobj.group(1) + matchobj.group(2) + matchobj.group(3) + Val + "\n"
    fr.close()
    
    fw = open(AIM_config_W, 'w')
    for line in lines:
        fw.write(line)
    fw.close()