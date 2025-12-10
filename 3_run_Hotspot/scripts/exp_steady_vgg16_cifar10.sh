#!/bin/bash

cd /home/smrl/JY/tools/Hotspot_steady/

# Convection resistance -> Thermal resistance = [1/Thermal conductivity]
# Other values -> Thermal conductivity
AIM_lcf=./HotSpot/floorplan/AIM.lcf                 # DIE, TIM (L0, L1)
AIM_flp=./HotSpot/floorplan/AIM.flp                 # EMC (L0)
AIM_config_IDLE=./HotSpot/config/Idle_AIM.config    # Flatlid, Ambient, R_convec, HeatSink (L2, L3)
AIM_config_MAC=./HotSpot/config/MAC_AIM.config      # Flatlid, Ambient, R_convec, HeatSink (L2, L3)
# TODO
ptrace_pim=/home/smrl/JY/tools/Hotspot_steady/container/VGG-16_cifar10/VGG-16_normal_AiM_2ch.ptrace_dup.ptrace
# mac_amb=328.15  # Default (55.0 C)
mac_amb=335.55    # Default (62.4 C)
#interval=1000 # 1ms per 1 trace
#interval=1200000


#Initial data

DIE_list="120"
EMC_list="0.9"

TIM_list="0.2"
FlatLID_list="170"
Distance_list="0.00099"

ConvecR_list="0.143"        # default value = 0.143 [K/W] , [1/Thermal Conductivity]
H_SinkR_list="0.0271"        # Air [Thermal Conductivity]
#H_SinkR_list="130"        # default value = 130 [Thermal Conductivity]
# TODO
# cnt=500
cnt=504

if [ ! -d ./ResultFolder_AIM ]; then
    mkdir ./ResultFolder_AIM
fi
if [ ! -d ./ResultFolder_AIM/PowerTrace ]; then
    mkdir ./ResultFolder_AIM/PowerTrace
fi
#rm ResultFolder_AIM/summary.txt
for hsr in $H_SinkR_list; do
  for con in $ConvecR_list; do
    for dist in $Distance_list; do
      for lid in $FlatLID_list; do
        for tim in $TIM_list; do
          for emc in $EMC_list; do
            for die in $DIE_list; do
              for var in {0..0}; do
              #python3 Generate_ptrace_AIM.py ${AIM_BankPower_Idle[var]} ${AIM_BankPower_Active[var]} ${AIM_BankPower_Write[var]} ${AIM_PeripheralPower[var]} ${AIM_PUPower[var]} 1 ./ResultFolder_AIM/PowerTrace $interval
              python3 ParameterChange_AIM.py DIE $die $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_IDLE
              python3 Draw_AIMFloorplan.py $dist
              python3 ParameterChange_AIM.py EMC $emc $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_IDLE
              python3 ParameterChange_AIM.py TIM $tim $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_IDLE
              python3 ParameterChange_AIM.py FlatLID $lid $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_IDLE
              python3 ParameterChange_AIM.py ConvecR $con $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_IDLE
              python3 ParameterChange_AIM.py H_SinkR $hsr $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_IDLE
              python3 ParameterChange_AIM.py Ambient $mac_amb $AIM_lcf $AIM_flp $AIM_config_IDLE $AIM_config_MAC
              ./Run_scripts_HotSpot_AIM.sh ResultFolder_AIM test${cnt} ${ptrace_pim} > ./outputs/HotSpot_AIM_${cnt}.txt
              # ./Run_scripts_HotSpot_AIM.sh ResultFolder_AIM test${cnt} ${ptrace_pim}
              #echo "$cnt - HeatSink: $hsr, ConvectionR: $con, Flat-lid: $lid, TIM: $tim, EMC: $emc, Silicon: $die, Dist: $dist" >> ./summary_2ch_alone.txt
              # echo "$cnt,${AIM_BankPower_Idle[var]},${AIM_BankPower_Active[var]},${AIM_BankPower_Write[var]},${AIM_PeripheralPower[var]},${AIM_PUPower[var]}" >> ./Summary_TIM.txt
              cnt=$(($cnt + 1))
              #Max file to be added
              done
            done
          done
        done
      done
    done
  done
done

