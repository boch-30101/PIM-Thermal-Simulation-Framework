#!/usr/bin/env python3

import argparse
import numpy as np

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--input", dest="input", type=str, required=True, help="Input file")
parser.add_argument("-s", "--start", dest="start", type=int, help="Start line", default=0)
parser.add_argument("-e", "--end", dest="end", type=int, help="End line", default=0)
parser.add_argument("-cp", "--constant_power", dest="constant_power", action="store_true", help="Use constant power duplication mode", default=False)
parser.add_argument("-avp", "--average_power", dest="average_power", action="store_true", help="Use average power duplication mode", default=False)

args = parser.parse_args()
filename = args.input
start = args.start
end = args.end
constant_power = args.constant_power
average_power = args.average_power

fr = None
fw = None
if constant_power:
    fr = open(filename, "r")
    fw = open(filename + "_dup_cp.ptrace", "w")
elif average_power:
    fr = open(filename, "r")
    fw = open(filename + "_dup_avp.ptrace", "w")
else:
    fr = open(filename, "r")
    fw = open(filename + "_dup.ptrace", "w")

pattern = []
header = ""
sampling_pos = 0
first_line = True
while True:
    line = fr.readline()
    if not line:
        break
    line = line.strip()
    if first_line:
        header = line
        first_line = False
        continue
    if sampling_pos >= start and sampling_pos <= end:
        pattern.append(line)
    sampling_pos += 1
fr.close()

avg_line = ""
if average_power:
    pattern = [line.split() for line in pattern]
    for i in range(len(pattern)):
        pattern[i] = [float(x) for x in pattern[i]]
    count = len(pattern)
    nel = len(pattern[0])
    avg = np.zeros(nel)
    for i in range(len(pattern)):
        avg += np.array(pattern[i])
    avg /= count
    avg = list(avg)
    avg = ["{:.20f} ".format(x) for x in avg]
    avg_line = "".join(avg)
    avg_line = avg_line.strip()

global_pos = 0
first_line = True
npattern = len(pattern)
while global_pos < 1200000:
    if first_line:
        fw.write(header + "\n")
        first_line = False
        continue
    if average_power:
        fw.write(avg_line + "\n")
    else:
        fw.write(pattern[global_pos % npattern] + "\n")
    global_pos += 1
fw.close()