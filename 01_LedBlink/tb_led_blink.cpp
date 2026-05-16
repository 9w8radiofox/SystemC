// tb_led_blink.cpp (最终修正版)
#include <systemc.h>
#include "led_blink.h"

int sc_main(int argc, char* argv[]) {
    cout << "==================================================" << endl;
    cout << "    LED Blink SystemC Simulation + GTKWave         " << endl;
    cout << "==================================================" << endl;

    // ✅ 时钟信号 - 直接用 sc_clock 创建
    sc_clock clk_sig("clk", 20, SC_NS, 0.5);  // 50MHz = 周期20ns, 50%占空比

    // 其他信号
    sc_signal<bool> rst_sig;
    sc_signal<bool> led_sig;

    // 实例化DUT
    LedBlink dut("DUT");
    dut.clk(clk_sig);
    dut.rst_n(rst_sig);
    dut.led(led_sig);

    // 创建VCD波形文件
    sc_trace_file* tf = sc_create_vcd_trace_file("ch3_led_blink_wave");
    tf->set_time_unit(1, SC_NS);

    // 添加追踪信号
    sc_trace(tf, clk_sig, "clk");
    sc_trace(tf, rst_sig, "rst_n");
    sc_trace(tf, led_sig, "led");

    // 复位序列
    rst_sig.write(false);
    cout << "\n[Phase 1] Reset (100ns)" << endl;
    sc_start(100, SC_NS);

    rst_sig.write(true);
    cout << "[Phase 2] Running simulation (2 seconds)..." << endl;
    sc_start(2, SC_SEC);

    // 清理
    sc_close_vcd_trace_file(tf);
    cout << "\n==================================================" << endl;
    cout << "Simulation Complete!" << endl;
    cout << "View waveform: gtkwave ch3_led_blink_wave.vcd" << endl;
    cout << "==================================================" << endl;

    return 0;
}