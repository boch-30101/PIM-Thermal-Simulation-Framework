import os
import re
import sys

#delta = 0.00025
#delta = 0.00050
#delta = 0.00075
#delta = 0.00100
delta = float(sys.argv[1])
regex_DIE = re.compile(r'(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)')    #1:name, 3:w, 5:h, 7:x, 9:y
regex_EMC = re.compile(r'(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)(\s+)(\S+)')

l0_list_EMC = ["EMC0", "EMC1", "EMC2"]
l1_list = ["CHB_BK_0","CHB_BK_1","CHB_BK_2","CHB_BK_3","CHB_BK_4","CHB_BK_5","CHB_BK_6","CHB_BK_7","CHB_BK_8","CHB_BK_9","CHB_BK_10","CHB_BK_11","CHB_BK_12","CHB_BK_13","CHB_BK_14","CHB_BK_15","CHB_PU_0","CHB_PU_1","CHB_PU_2","CHB_PU_3","CHB_PU_4","CHB_PU_5","CHB_PU_6","CHB_PU_7","CHB_PU_8","CHB_PU_9","CHB_PU_10","CHB_PU_11","CHB_PU_12","CHB_PU_13","CHB_PU_14","CHB_PU_15","CHB_Peri"]
l1_list_EMC = ["EMC3", "EMC4"]
l2_list_EMC = ["EMC5", "EMC6", "EMC7"]
l3_list = ["CHA_BK_0","CHA_BK_1","CHA_BK_2","CHA_BK_3","CHA_BK_4","CHA_BK_5","CHA_BK_6","CHA_BK_7","CHA_BK_8","CHA_BK_9","CHA_BK_10","CHA_BK_11","CHA_BK_12","CHA_BK_13","CHA_BK_14","CHA_BK_15","CHA_PU_0","CHA_PU_1","CHA_PU_2","CHA_PU_3","CHA_PU_4","CHA_PU_5","CHA_PU_6","CHA_PU_7","CHA_PU_8","CHA_PU_9","CHA_PU_10","CHA_PU_11","CHA_PU_12","CHA_PU_13","CHA_PU_14","CHA_PU_15","CHA_Peri"]
l3_list_EMC = ["EMC8", "EMC9"]
l4_list_EMC = ["EMC10", "EMC11", "EMC12"]

fr = open('./AIM_origin.flp', 'r')
fw = open('./HotSpot/floorplan/AIM.flp', 'w')

for n,line in enumerate(fr.readlines()):
    if n < 66:
        matchobj = regex_DIE.search(line)
    elif n >= 66:
        matchobj = regex_EMC.search(line)
        c = float(matchobj.group(11))
        r = float(matchobj.group(13))
    name = str(matchobj.group(1))
    w = float(matchobj.group(3))
    h = float(matchobj.group(5))
    x = float(matchobj.group(7))
    y = float(matchobj.group(9))

    if name in l0_list_EMC:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h+delta, x, y, c, r)
    
    elif name in l1_list:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h, x, y+delta)
    elif name in l1_list_EMC:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h, x, y+delta, c, r)
    
    elif name in l2_list_EMC:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h-2*delta, x, y+delta, c, r)
    
    elif name in l3_list:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h, x, y-delta)
    elif name in l3_list_EMC:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h, x, y-delta, c, r)
    
    elif name in l4_list_EMC:
        newline = name + "\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\t%.7f\n"%(w, h+delta, x, y-delta, c, r)
    fw.write(newline)