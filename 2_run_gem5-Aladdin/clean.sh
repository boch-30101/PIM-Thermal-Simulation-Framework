#!/usr/bin/env bash

rm -f *.llvm
rm -f *.o
rm -f dynamic_trace.gz
rm -f *-instrumented
rm -f full.s
rm -f labelmap
rm -f a.out
rm -f *-gem5
rm -f *-gem5-accel
rm -f *.json
rm -f *.txt
rm -f *.out
rm -f *.ptrace
rm -f *.csv

rm -rf power_traces/*
rm -rf outputs/aladdin/*

rm -f outputs/*.ini
rm -f outputs/*.json
rm -f outputs/*.db
rm -f outputs/*.txt
rm -f outputs/stats
rm -f outputs/stderr
rm -f outputs/stdout
rm -rf outputs/fs