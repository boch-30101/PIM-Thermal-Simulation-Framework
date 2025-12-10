#!/usr/bin/env python3

import argparse

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--input", dest="input", type=str, required=True, help="Input file")

args = parser.parse_args()
filename = args.input

if '.steady' in filename:
    fr = open(filename, "r")

    max = 0
    temp = []
    while True:
        line = fr.readline()
        if not line:
            temp.append(max)
            break
        line = line.strip()
        line = line.split()
        if "Layer" in line:
            if "0:" in line:
                continue
            else:
                temp.append(max)
                max = 0
                continue
        else:
            if float(line[1]) > max:
                max = float(line[1])

    print("Max steady-state grid temperature for each layer: " + str(tuple(temp)))

    fr.close()

if '.transient' in filename:
    fr = open(filename, "r")

    max = 0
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
        for t in line:
            if float(t) > max:
                max = float(t)

    print("Max transient temperature: " + str(max))

    fr.close()