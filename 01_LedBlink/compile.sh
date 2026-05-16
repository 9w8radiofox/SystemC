#!/bin/bash
# compile.sh - 编译 LED Blink SystemC Simulation

set -e

# ========== 配置 ==========
SYSTEMC_HOME=/Storage/Projects/SystemC/systemc-2.3.3
LIB_NAME=linux64
TARGET=led_blink_sim

echo "========================================"
echo "  Compiling LED Blink SystemC Simulation"
echo "========================================"

echo "SystemC Home: $SYSTEMC_HOME"

# 检查库目录
echo "Library files:"
ls -la ${SYSTEMC_HOME}/lib-${LIB_NAME}/

# 创建 libsystemc.so 符号链接（如果不存在）
if [ ! -e ${SYSTEMC_HOME}/lib-${LIB_NAME}/libsystemc.so ]; then
    cd ${SYSTEMC_HOME}/lib-${LIB_NAME}/
    ln -sf libsystemc.so.2.3.3 libsystemc.so
    echo "Created symlink: libsystemc.so"
    cd - > /dev/null
fi

# 编译
g++ -std=c++17 -O2 \
    -I${SYSTEMC_HOME}/include \
    -L${SYSTEMC_HOME}/lib-${LIB_NAME} \
    -Wl,-rpath,${SYSTEMC_HOME}/lib-${LIB_NAME} \
    tb_led_blink.cpp \
    -lsystemc -lpthread \
    -o ${TARGET}

echo "Compilation complete!"
echo "Run with: ./${TARGET}"

# 可选：自动运行
./${TARGET}