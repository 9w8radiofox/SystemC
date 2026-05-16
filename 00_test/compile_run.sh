#!/bin/bash
# compile.sh - 适用于你的实际安装路径

SYSTEMC_HOME=/Storage/Projects/SystemC/systemc-2.3.3

echo "SystemC Home: $SYSTEMC_HOME"
echo "Library files:"
ls -la $SYSTEMC_HOME/lib-linux64/

# 创建符号链接（如果没有的话）
if [ ! -e $SYSTEMC_HOME/lib-linux64/libsystemc.so ]; then
    cd $SYSTEMC_HOME/lib-linux64/
    ln -sf libsystemc.so.2.3.3 libsystemc.so
    echo "Created symlink: libsystemc.so"
fi

# 编译
g++ -std=c++17 \
    -I${SYSTEMC_HOME}/include \
    -L${SYSTEMC_HOME}/lib-linux64 \
    -Wl,-rpath,${SYSTEMC_HOME}/lib-linux64 \
    hello_systemc.cpp \
    -lsystemc -lpthread \
    -o hello_systemc

echo "Compilation complete!"

./hello_systemc
