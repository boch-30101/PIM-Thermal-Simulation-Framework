#!/usr/bin/env python3

import argparse, openpyxl

parser = argparse.ArgumentParser()
parser.add_argument("-i", "--input", dest="input", type=str, required=True, help="Input file")
parser.add_argument("-m", "--model", dest="model", type=str, required=True, help="Model name")

args = parser.parse_args()
filename = args.input
model = args.model

target = 10
if "GPT" in model or "BERT" in model:
    target = 10
elif "VGG" in model:
    target = 26

fr = open(filename, "r")

workbook = openpyxl.Workbook()
workbook_sheet = workbook.active
workbook.active.title = 'Data'
workbook_sheet.append(["Time", "Temperature"])

pos = 0
clock = 0
total_1s = 0
sampling = 1000
first_line = True
while True:
    line = fr.readline()
    if not line:
        if pos > 0:
            workbook_sheet.append([clock, total_1s / pos])
            total_1s = 0
            pos = 0
            clock += 1
        break
    if first_line:
        first_line = False
        continue
    line = line.strip()
    line = line.split()
    total_1ms = 0
    total_1ms = float(line[target])
    if pos >= sampling:
        workbook_sheet.append([clock, total_1s / sampling])
        total_1s = 0
        pos = 0
        clock += 1
    total_1s += total_1ms
    pos += 1

final_temperture = float(workbook_sheet.cell(row=clock, column=2).value)
while clock < 1200:
    workbook_sheet.append([clock, final_temperture])
    clock += 1

workbook.save(filename + ".xlsx")
workbook.close()

fr.close()