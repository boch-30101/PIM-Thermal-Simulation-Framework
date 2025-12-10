#!/bin/bash

# Move to the directory where Hotspot is located
hotspot_dir=/home/seunghwan/ext/hotspot/3_run_Hotspot
cd ${hotspot_dir}

# Alias
prep=/home/seunghwan/ext/hotspot/3_run_Hotspot/HotSpot/scripts/split_grid_steady.py
draw=/home/seunghwan/ext/hotspot/3_run_Hotspot/HotSpot/scripts/grid_thermal_map.pl
flp=/home/seunghwan/ext/hotspot/3_run_Hotspot/HotSpot/floorplan/AIM.flp
Output_Folder=ResultFolder_AIM

nlayer=4
grid_width=64
grid_height=64

temp_min=25
temp_max=85

################################# HOW TO USE #################################
# ### [Experiment Type]
# testcnt=test[Experiment Identifier]
# AIM_MAC_temp=${Output_Folder}/${testcnt}/MAC_AIM.steady
# AIM_MAC_tmap=${Output_Folder}/${testcnt}/MAC_AIM

# ${prep} ${AIM_MAC_temp} ${nlayer} ${grid_width} ${grid_height}
# ${draw} ${flp} ${AIM_MAC_temp}0 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}0.svg
# ${draw} ${flp} ${AIM_MAC_temp}1 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}1.svg
# ${draw} ${flp} ${AIM_MAC_temp}2 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}2.svg
# ${draw} ${flp} ${AIM_MAC_temp}3 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}3.svg
##############################################################################

# ### GPT-2 short FCL
# testcnt=test204
# AIM_MAC_temp=${Output_Folder}/${testcnt}/MAC_AIM.steady
# AIM_MAC_tmap=${Output_Folder}/${testcnt}/MAC_AIM

# ${prep} ${AIM_MAC_temp} ${nlayer} ${grid_width} ${grid_height}
# ${draw} ${flp} ${AIM_MAC_temp}0 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}0.svg
# ${draw} ${flp} ${AIM_MAC_temp}1 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}1.svg
# ${draw} ${flp} ${AIM_MAC_temp}2 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}2.svg
# ${draw} ${flp} ${AIM_MAC_temp}3 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}3.svg


### Steady-state: GPT-2 long FCL max power
testcnt=test2025120311206
AIM_MAC_temp=${Output_Folder}/${testcnt}/MAC_AIM.steady
AIM_MAC_tmap=${Output_Folder}/${testcnt}/MAC_AIM

${prep} ${AIM_MAC_temp} ${nlayer} ${grid_width} ${grid_height}
${draw} ${flp} ${AIM_MAC_temp}0 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}0.svg
${draw} ${flp} ${AIM_MAC_temp}1 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}1.svg
${draw} ${flp} ${AIM_MAC_temp}2 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}2.svg
${draw} ${flp} ${AIM_MAC_temp}3 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}3.svg

# ### Steady-state: GPT-2 long FCL average power
# testcnt=test11240227
# AIM_MAC_temp=${Output_Folder}/${testcnt}/MAC_AIM.steady
# AIM_MAC_tmap=${Output_Folder}/${testcnt}/MAC_AIM

# ${prep} ${AIM_MAC_temp} ${nlayer} ${grid_width} ${grid_height}
# ${draw} ${flp} ${AIM_MAC_temp}0 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}0.svg
# ${draw} ${flp} ${AIM_MAC_temp}1 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}1.svg
# ${draw} ${flp} ${AIM_MAC_temp}2 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}2.svg
# ${draw} ${flp} ${AIM_MAC_temp}3 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}3.svg

# ### Steady-state: BERT long FC max power
# testcnt=test3240227
# AIM_MAC_temp=${Output_Folder}/${testcnt}/MAC_AIM.steady
# AIM_MAC_tmap=${Output_Folder}/${testcnt}/MAC_AIM

# ${prep} ${AIM_MAC_temp} ${nlayer} ${grid_width} ${grid_height}
# ${draw} ${flp} ${AIM_MAC_temp}0 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}0.svg
# ${draw} ${flp} ${AIM_MAC_temp}1 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}1.svg
# ${draw} ${flp} ${AIM_MAC_temp}2 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}2.svg
# ${draw} ${flp} ${AIM_MAC_temp}3 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}3.svg

# ### Steady-state: BERT long FC average power
# testcnt=test33240227
# AIM_MAC_temp=${Output_Folder}/${testcnt}/MAC_AIM.steady
# AIM_MAC_tmap=${Output_Folder}/${testcnt}/MAC_AIM

# ${prep} ${AIM_MAC_temp} ${nlayer} ${grid_width} ${grid_height}
# ${draw} ${flp} ${AIM_MAC_temp}0 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}0.svg
# ${draw} ${flp} ${AIM_MAC_temp}1 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}1.svg
# ${draw} ${flp} ${AIM_MAC_temp}2 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}2.svg
# ${draw} ${flp} ${AIM_MAC_temp}3 ${grid_width} ${grid_height} ${temp_min} ${temp_max} > ${AIM_MAC_tmap}3.svg
