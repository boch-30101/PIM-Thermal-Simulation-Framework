#!/usr/bin/env python3

import argparse

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--input", dest="input", type=str, required=True, help="Input file")

args = parser.parse_args()
filename = args.input

fr = open(filename, "r")
fw = open(filename + "_bank_power_fix.ptrace", "w")

first_line = True
while True:
    line = fr.readline()
    if not line:
        break
    line = line.strip()
    if first_line:
        fw.write(line + "\n")
        first_line = False
        continue
    line = line.split()
    for i in range(0, len(line)):
        temp = float(line[i])
        if i >= 0 and i <= 15:
            temp += 0.02
        if i >= 33 and i <= 48:
            temp += 0.02
        line[i] = "{:.20f} ".format(temp)
    line = "".join(line)
    line = line.strip()
    fw.write(line + "\n")

fr.close()
fw.close()