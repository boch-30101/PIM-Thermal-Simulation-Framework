import csv, json

###
model_name = 'GPT-2'    # ['GPT-2', 'BERT', 'VGG-11', 'VGG-16', 'ResNet-50', 'Inception_v4']
exp_type = 'long'       # ['long', 'short', 'normal']

###
hotspot_trace_file_name = model_name + '_' + exp_type + '_AiM_2ch.ptrace'
csv_trace_file_name = model_name + '_' + exp_type + '_AiM_2ch.csv'

hotspot_trace_file = open(hotspot_trace_file_name, 'w')
csv_trace_file = open(csv_trace_file_name, 'w')

hotspot_trace_file.write('CHA_BK_0 CHA_BK_1 CHA_BK_2 CHA_BK_3 CHA_BK_4 CHA_BK_5 CHA_BK_6 CHA_BK_7 CHA_BK_8 CHA_BK_9 CHA_BK_10 CHA_BK_11 CHA_BK_12 CHA_BK_13 CHA_BK_14 CHA_BK_15 CHA_PU_0 CHA_PU_1 CHA_PU_2 CHA_PU_3 CHA_PU_4 CHA_PU_5 CHA_PU_6 CHA_PU_7 CHA_PU_8 CHA_PU_9 CHA_PU_10 CHA_PU_11 CHA_PU_12 CHA_PU_13 CHA_PU_14 CHA_PU_15 CHA_Peri CHB_BK_0 CHB_BK_1 CHB_BK_2 CHB_BK_3 CHB_BK_4 CHB_BK_5 CHB_BK_6 CHB_BK_7 CHB_BK_8 CHB_BK_9 CHB_BK_10 CHB_BK_11 CHB_BK_12 CHB_BK_13 CHB_BK_14 CHB_BK_15 CHB_PU_0 CHB_PU_1 CHB_PU_2 CHB_PU_3 CHB_PU_4 CHB_PU_5 CHB_PU_6 CHB_PU_7 CHB_PU_8 CHB_PU_9 CHB_PU_10 CHB_PU_11 CHB_PU_12 CHB_PU_13 CHB_PU_14 CHB_PU_15 CHB_Peri EMC0 EMC1 EMC2 EMC3 EMC4 EMC5 EMC6 EMC7 EMC8 EMC9 EMC10 EMC11 EMC12\n')
csv_trace_file.write('CHA_BK_0,CHA_BK_1,CHA_BK_2,CHA_BK_3,CHA_BK_4,CHA_BK_5,CHA_BK_6,CHA_BK_7,CHA_BK_8,CHA_BK_9,CHA_BK_10,CHA_BK_11,CHA_BK_12,CHA_BK_13,CHA_BK_14,CHA_BK_15,CHA_PU_0,CHA_PU_1,CHA_PU_2,CHA_PU_3,CHA_PU_4,CHA_PU_5,CHA_PU_6,CHA_PU_7,CHA_PU_8,CHA_PU_9,CHA_PU_10,CHA_PU_11,CHA_PU_12,CHA_PU_13,CHA_PU_14,CHA_PU_15,CHA_Peri,CHB_BK_0,CHB_BK_1,CHB_BK_2,CHB_BK_3,CHB_BK_4,CHB_BK_5,CHB_BK_6,CHB_BK_7,CHB_BK_8,CHB_BK_9,CHB_BK_10,CHB_BK_11,CHB_BK_12,CHB_BK_13,CHB_BK_14,CHB_BK_15,CHB_PU_0,CHB_PU_1,CHB_PU_2,CHB_PU_3,CHB_PU_4,CHB_PU_5,CHB_PU_6,CHB_PU_7,CHB_PU_8,CHB_PU_9,CHB_PU_10,CHB_PU_11,CHB_PU_12,CHB_PU_13,CHB_PU_14,CHB_PU_15,CHB_Peri,EMC0,EMC1,EMC2,EMC3,EMC4,EMC5,EMC6,EMC7,EMC8,EMC9,EMC10,EMC11,EMC12\n')

with open('power_trace_PU_result_mW.csv', 'r') as pu_trace, open('dramsim3epoch.json', 'r') as dram_trace:
    pu_power = csv.reader(pu_trace)
    dram_power = json.load(dram_trace)

    i = 0
    for pu_power_line in pu_power:
        hotspot_trace_line = ''
        csv_trace_line = ''

        for j in range(16):
            hotspot_trace_line += str(dram_power[i]['Total_average_power_PB'][str(j)]/1000) + ' '
            csv_trace_line += str(dram_power[i]['Total_average_power_PB'][str(j)]) + ','

        for j in range(16):
            hotspot_trace_line += str(float(pu_power_line[j+1])/1000) + ' '
            csv_trace_line += str(float(pu_power_line[j+1])) + ','

        hotspot_trace_line += str(float(pu_power_line[33])/1000) + ' '
        csv_trace_line += str(float(pu_power_line[33])) + ','

        for j in range(16):
            hotspot_trace_line += str(dram_power[i+1]['Total_average_power_PB'][str(j)]/1000) + ' '
            csv_trace_line += str(dram_power[i+1]['Total_average_power_PB'][str(j)]) + ','

        for j in range(16):
            hotspot_trace_line += str(float(pu_power_line[j+16+1])/1000) + ' '
            csv_trace_line += str(float(pu_power_line[j+16+1])) + ','

        hotspot_trace_line += str(float(pu_power_line[34])/1000) + ' '
        csv_trace_line += str(float(pu_power_line[34])) + ','

        for j in range(13):
            hotspot_trace_line += str(0) + ' '
            csv_trace_line += str(0) + ','

        hotspot_trace_file.write(hotspot_trace_line + '\n')
        csv_trace_file.write(csv_trace_line + '\n')
        i += 1

    pu_trace.close()
    dram_trace.close()

hotspot_trace_file.close()
csv_trace_file.close()