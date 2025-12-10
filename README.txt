gem5-Aladdin/LLVM-Tracer build
-> LLVM-Tracer run: dynamic_trace.gz (GDDR6-AiM memory trace)
-> gem5-Aladdin run: dramsim3epoch.json (DRAM transient power trace)
                     power_traces/power_trace***.csv (PU transient power traces)
-> dramsim3epoch.json fix (for VGG-16, ResNet-50)
-> dummy PU power traces generation
-> PU power traces merge: power_trace_PU_result_mW.csv (PU transient power trace)
                          power_trace_PU_result_pJ.csv
-> power traces merge: [model]_[length]_AiM_2ch.ptrace (GDDR6-AiM transient power trace)
                       [model]_[length]_AiM_2ch.csv
-> copy power traces to Hotspot_steady/container/ITC-CSCC/[model]
-> bank power fix
-> power trace pattern search
-> (optional) check maximum package power, average package power
-> power trace pattern duplication: average
-> Hotspot steady-state temperature simulation run
-> check maximum grid steady-state temperature
-> draw steady-state temperature thermal map
-> power trace pattern duplication: normal
-> Hotspot transient temperature simulation run
-> check maximum block transient temperature
-> convert to 1s sampled total 20min hotspot block temperature .xlsx
-> copy to the host and draw figures

    3. run Hotspot
    ├── scripts                                     # useful scripts
    │   ├── ITC-CSCC                                # Hotspot run scripts
    │   ├── avg_power.py                            # average package power
    │   ├── draw_thermal_map_template.sh
    │   ├── max_temp.py                             # maximum grid/block temperature
    │   ├── transient_temperature_compress.py       # 1ms sampled .steady/.transient -> 1s sampled total 20min hotspot temperature .xlsx
    │   ├── draw_thermal_map.sh                     # steady-state temperature thermal map
    │   ├── duplicate_ptrace_pattern.py             # total 20min power trace pattern duplication: 1. normal 2. constant (min/max) 3. average
    │   ├── max_power.py                            # maximum package power + time
    │   ├── ptrace_bank_power_fix.py                # bank power fix (+20mW)

    2. run gem5-Aladdin
    ├── power_traces                        # PU power traces
    ├── app.sh                              # model run
    ├── build.sh                            # gem5-Aladdin/LLVM-Tracer build
    ├── clean.sh                            # clean all
    ├── [model].c                           # model code
    ├── GDDR6_AiM_[model].cfg               # GDDR6-AiM configuration
    ├── GDDR6_AiM_functional_[model].cfg    # GDDR6-AiM offloading configuration
    ├── llvm_trace.sh                       # LLVM-Tracer run
    ├── Makefile
    ├── make.sh                             # model build
    ├── parse_power_trace_all.py            # DRAM/PU power traces merge
    ├── parse_power_trace.c                 # PU power traces merge
    ├── parse.sh                            # power traces merge automation
    ├── run.sh                              # gem5-Aladdin run