// led_blink.h
#ifndef LED_BLINK_H
#define LED_BLINK_H

#include <systemc.h>

SC_MODULE(LedBlink) {
    sc_in<bool> clk;      // 时钟输入
    sc_in<bool> rst_n;    // 复位信号（低有效）
    sc_out<bool> led;     // LED输出

    int counter;          // 计数器

    void process() {
        if (!rst_n) {
            counter = 0;
            led.write(false);
        } else {
            counter++;
            if (counter >= 25000000) {  // 0.5秒@50MHz
                counter = 0;
                led.write(!led.read());  // 翻转LED
            }
        }
    }

    SC_CTOR(LedBlink) {
        SC_METHOD(process);
        sensitive << clk.pos();
    }
};

#endif
