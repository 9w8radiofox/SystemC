// led_blink.h
#ifndef LED_BLINK_H
#define LED_BLINK_H

#include <systemc.h>

SC_MODULE(LedBlink) {
    sc_in<bool> clk;       // 时钟输入
    sc_in<bool> rst_n;     // 复位信号（低有效）
    sc_out<bool> led;      // LED输出

    sc_uint<26> counter;   // 计数器 (~1秒@50MHz)
    int led_state;          // LED状态寄存器

    void process() {
        if (!rst_n) {
            // 复位：清零计数器，LED关闭
            counter = 0;
            led_state = 0;
            led.write(false);
            cout << sc_time_stamp() << " | RST - LED OFF" << endl;
        } else {
            counter++;
            
            // 每0.5秒切换LED状态 (25M cycles @ 50MHz)
            if (counter >= 25000000) {
                counter = 0;
                led_state = !led_state;
                led.write(led_state);
                cout << sc_time_stamp() << " | LED = " 
                     << (led_state ? "*** ON ***" : "   off   ") << endl;
            }
        }
    }

    SC_CTOR(LedBlink) {
        SC_METHOD(process);
        sensitive << clk.pos();  // 敏感于时钟上升沿
    }
};

#endif