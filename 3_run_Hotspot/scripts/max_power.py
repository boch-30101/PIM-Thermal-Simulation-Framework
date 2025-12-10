#!/usr/bin/env python3

import argparse

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--input", dest="input", type=str, required=True, help="Input file")

args = parser.parse_args()
filename = args.input

fr = open(filename, "r")

pos = 0
first = 0
avg = 0
max = (0, 0)  # (lineno, power)
first_line = True
while True:
    line = fr.readline()
    if not line:
        break
    if first_line:
        first_line = False
        continue
    line = line.strip()
    line = line.split()
    total = 0
    total = sum([float(x) for x in line])
    if total > max[1]:
        max = (pos, total)
        first = float(line[0])
    avg += total
    pos += 1

print("Max package power: " + "{:.3f}".format(max[1]) + "W at line " + str(max[0]))
print("Average package power: " + "{:.3f}".format(avg / pos) + "W")
print("First block power: " + "{:.10f}".format(first) + "W")

fr.close()