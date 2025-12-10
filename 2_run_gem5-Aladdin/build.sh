#!/usr/bin/env bash

src_dir=`pwd -P`
gem5_dir=/workspace/gem5-aladdin
llvm_dir=/workspace/LLVM-Tracer
smaug_dir=/workspace/smaug

cd ${gem5_dir}
python2.7 `which scons` build/X86/gem5.opt PROTOCOL=MESI_Two_Level_aladdin -j32

cd ${llvm_dir}
cd build
cmake ..
make
make install

cd ${smaug_dir}
make clean
make all -j32

cd ${src_dir}