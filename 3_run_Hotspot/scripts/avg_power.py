#!/usr/bin/env python3

import argparse

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--input", dest="input", type=str, required=True, help="Input file")
parser.add_argument("-s", "--start", dest="start", type=int, help="Start line", default=0)
parser.add_argument("-e", "--end", dest="end", type=int, help="End line", default=0)

args = parser.parse_args()
filename = args.input
start = args.start
end = args.end

fr = open(filename, "r")

avg = 0
sampling_pos = 0
first_line = True
while True:
    line = fr.readline()
    if not line:
        break
    line = line.strip()
    if first_line:
        first_line = False
        continue
    if sampling_pos >= start and sampling_pos <= end:
        line = line.split()
        total = 0
        total = sum([float(x) for x in line])
        avg += total
    sampling_pos += 1

count = end - start + 1
print("Average package power at the range: " + "{:.3f}".format(avg / count) + "W")

fr.close()