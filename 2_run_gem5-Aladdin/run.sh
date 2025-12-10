#!/usr/bin/env bash

bmk_home=${ALADDIN_HOME}/integration-test/with-cpu/GPT-2_long_fcl
gem5_dir=${ALADDIN_HOME}/../..

${gem5_dir}/build/X86/gem5.opt \
    --debug-flags=HybridDatapath,Aladdin \
    --outdir=${bmk_home}/outputs \
    --stats-db-file=stats.db \
    ${gem5_dir}/configs/aladdin/aladdin_se.py \
    --num-cpus=1 \
    --mem-size=8GB \
    --mem-type=DRAMsim3 \
    --sys-clock=1GHz \
    --cpu-type=DerivO3CPU \
    --caches \
    --cacheline_size=32 \
    --accel_cfg_file=${bmk_home}/GDDR6_AiM_gpt2.cfg \
    -c ${bmk_home}/gpt2-gem5-accel \
    > ${bmk_home}/outputs/stdout 2> ${bmk_home}/outputs/stderr