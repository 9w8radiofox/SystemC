// tb_led_blink.cpp
#include <systemc.h>
#include "led_blink.h"

int sc_main(int argc, char* argv[]) {
    cout << "==================================================" << endl;
    cout << "    LED Blink SystemC Simulation (Fast Version)    " << endl;
    cout << "==================================================" << endl;

    // ✅ 使用较慢的时钟，方便观察
    sc_clock clk_sig("clk", 10, SC_MS, 0.5);  // 100Hz = 10ms周期

    sc_signal<bool> rst_sig;
    sc_signal<bool> led_sig;

    LedBlink dut("DUT");
    dut.clk(clk_sig);
    dut.rst_n(rst_sig);
    dut.led(led_sig);

    // VCD 波形文件
    sc_trace_file* tf = sc_create_vcd_trace_file("ch3_led_blink_wave");
    tf->set_time_unit(1, SC_US);  // 微秒级精度
    sc_trace(tf, clk_sig, "clk");
    sc_trace(tf, rst_sig, "rst_n");
    sc_trace(tf, led_sig, "led");

    // 复位
    rst_sig.write(false);
    sc_start(20, SC_MS);  // 复位20ms
    rst_sig.write(true);

    // 运行 1秒（100个LED翻转）
    cout << "Running 1 second simulation..." << endl;
    sc_start(1, SC_SEC);  // 1秒仿真时间

    sc_close_vcd_trace_file(tf);
    cout << "Done! View: gtkwave ch3_led_blink_wave.vcd" << endl;

    return 0;
}