import os
import re
import sys

AIM_BankPower_Idle = sys.argv[1] + ' '
AIM_BankPower_Active = sys.argv[2] + ' '
AIM_BankPower_Write = sys.argv[3] + ' '
AIM_PeripheralPower = sys.argv[4] + ' '
AIM_PUPower = sys.argv[5] + ' '
SameCH = int(sys.argv[6])
Output_Folder = sys.argv[7]
cnt = int(sys.argv[8])

AIM_BankPower_Idle0    = AIM_BankPower_Idle
AIM_BankPower_Active0  = AIM_BankPower_Active
AIM_BankPower_Write0   = AIM_BankPower_Write
AIM_PUPower0           = AIM_PUPower
AIM_PeripheralPower0   = AIM_PeripheralPower

if SameCH == 1:
    AIM_BankPower_Idle1    = AIM_BankPower_Idle
    AIM_BankPower_Active1  = AIM_BankPower_Active
    AIM_BankPower_Write1   = AIM_BankPower_Write
    AIM_PUPower1           = AIM_PUPower
    AIM_PeripheralPower1   = AIM_PeripheralPower
    ch = '2ch'
else:
    AIM_BankPower_Idle1    = '0 '
    AIM_BankPower_Active1  = '0 '
    AIM_BankPower_Write1   = '0 '
    AIM_PUPower1           = '0 '
    AIM_PeripheralPower1   = AIM_PeripheralPower
    ch = '1ch'

AIM_key = "CHA_BK_0 CHA_BK_1 CHA_BK_2 CHA_BK_3 CHA_BK_4 CHA_BK_5 CHA_BK_6 CHA_BK_7 CHA_BK_8 CHA_BK_9 CHA_BK_10 CHA_BK_11 CHA_BK_12 CHA_BK_13 CHA_BK_14 CHA_BK_15 CHA_PU_0 CHA_PU_1 CHA_PU_2 CHA_PU_3 CHA_PU_4 CHA_PU_5 CHA_PU_6 CHA_PU_7 CHA_PU_8 CHA_PU_9 CHA_PU_10 CHA_PU_11 CHA_PU_12 CHA_PU_13 CHA_PU_14 CHA_PU_15 CHA_Peri CHB_BK_0 CHB_BK_1 CHB_BK_2 CHB_BK_3 CHB_BK_4 CHB_BK_5 CHB_BK_6 CHB_BK_7 CHB_BK_8 CHB_BK_9 CHB_BK_10 CHB_BK_11 CHB_BK_12 CHB_BK_13 CHB_BK_14 CHB_BK_15 CHB_PU_0 CHB_PU_1 CHB_PU_2 CHB_PU_3 CHB_PU_4 CHB_PU_5 CHB_PU_6 CHB_PU_7 CHB_PU_8 CHB_PU_9 CHB_PU_10 CHB_PU_11 CHB_PU_12 CHB_PU_13 CHB_PU_14 CHB_PU_15 CHB_Peri EMC0 EMC1 EMC2 EMC3 EMC4 EMC5 EMC6 EMC7 EMC8 EMC9 EMC10 EMC11 EMC12\n"

EMC6 = "0 "
fw_A_Idle  = open(Output_Folder + '/Transient_Idle_AIM_'+ch+'.ptrace', 'w')
fw_A_Write = open(Output_Folder + '/Transient_Write_AIM_'+ch+'.ptrace', 'w')
fw_A_MACAB = open(Output_Folder + '/Transient_MAC_AIM_'+ch+'.ptrace', 'w')
#AIM Idle power trace
fw_A_Idle.write(AIM_key)
for i in range(cnt):
    fw_A_Idle_data = AIM_BankPower_Idle0*16 + "0 "*16 + AIM_PeripheralPower0 + AIM_BankPower_Idle1*16 + "0 "*16 + AIM_PeripheralPower1 + "0 "*6 + EMC6 + "0 "*6
    fw_A_Idle.write(fw_A_Idle_data)
    fw_A_Idle.write('\n')
fw_A_Idle.write(fw_A_Idle_data)
#AIM Write power trace
fw_A_Write.write(AIM_key)
for i in range(cnt):
    fw_A_Write_data = AIM_BankPower_Active0 + AIM_BankPower_Write0 + AIM_BankPower_Active0*14 + "0 "*16 + AIM_PeripheralPower0 + AIM_BankPower_Active1 + AIM_BankPower_Write1  +AIM_BankPower_Active1*14 + "0 "*16 + AIM_PeripheralPower1 + "0 "*6 + EMC6 +"0 "*6
    fw_A_Write.write(fw_A_Write_data)
    fw_A_Write.write('\n')
fw_A_Write.write(fw_A_Write_data)
#AIM MACAB power trace
fw_A_MACAB.write(AIM_key)
for i in range(cnt):
    fw_A_MACAB_data = AIM_BankPower_Active0*16 + AIM_PUPower0*16 + AIM_PeripheralPower0 + AIM_BankPower_Active1*16 + AIM_PUPower1*16 + AIM_PeripheralPower1 + "0 "*6 + EMC6 +"0 "*6
    fw_A_MACAB.write(fw_A_MACAB_data)
    fw_A_MACAB.write('\n')
fw_A_MACAB.write(fw_A_MACAB_data)