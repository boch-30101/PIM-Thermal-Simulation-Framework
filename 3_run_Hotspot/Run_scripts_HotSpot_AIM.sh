#!/bin/bash

#AIM:
#layer0: Die (with EMC)
#layer1: TIM
#layer2: Flat-lid (Heat Spreader)
#layer3: HestSink (Air)

Time=`date +%m%d_%H%M`

Output_Folder=$1
testcnt=$2
AIM_MAC_power=$3

Config_AIM_MAC=./config/MAC_AIM.config
#AIM_MAC_power=../$Output_Folder/PowerTrace/Transient_MAC_AIM_2ch.ptrace
# AIM_MAC_temp=$Output_Folder/$testcnt/MAC_AIM.grid.ttrace
AIM_MAC_temp=$Output_Folder/$testcnt/MAC_AIM.steady
AIM_MAC_temp2=$Output_Folder/$testcnt/MAC_AIM.transient 
AIM_MAC_tmap=$Output_Folder/$testcnt/MAC_AIM

if [ ! -d ./${Output_Folder} ]; then
    mkdir ./${Output_Folder}
fi
# if [ ! -d ./${Output_Folder}/PowerTrace ]; then
#     mkdir ./${Output_Folder}/PowerTrace
# fi
if [ ! -d ./${Output_Folder}/${testcnt} ]; then
    mkdir ./${Output_Folder}/${testcnt}
fi

cd HotSpot
#3D Grid mode (w/o secondary heat transfer path)

cp $Config_AIM_MAC ../${Output_Folder}/${testcnt}/MAC_AIM.config
cp ./floorplan/AIM.flp ../${Output_Folder}/${testcnt}/AIM.flp
cp ./floorplan/AIM.lcf ../${Output_Folder}/${testcnt}/AIM.lcf

echo -ne "HotSpot 3D Grid mode (w/o secondary heat transfer path)\n"

StartTime2=$(date +%s)
./hotspot -c ${Config_AIM_MAC} -grid_layer_file ./floorplan/AIM.lcf -p ${AIM_MAC_power}\
   -model_type grid -detailed_3D on -grid_steady_file ../${AIM_MAC_temp}
EndTime2=$(date +%s)

echo "It takes $(($EndTime2 - $StartTime2)) seconds to complete Write transient temperature."

echo -ne "End of 3D Grid mode (w/o secondary heat transfer path)\n"

