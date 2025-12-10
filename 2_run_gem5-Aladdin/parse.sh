#!/usr/bin/env bash

# Compile
gcc -O3 parse_power_trace.c -o parse_power_trace

# Run
./parse_power_trace

# Run python script
python3 parse_power_trace_all.py