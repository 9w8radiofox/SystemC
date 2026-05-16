// led_blink.h
#ifndef LED_BLINK_H
#define LED_BLINK_H

#include <systemc.h>

SC_MODULE(LedBlink) {
    sc_in<bool> clk;
    sc_in<bool> rst_n;
    sc_out<bool> led;

    sc_uint<8> counter;  // 减小计数器宽度
    int led_state;

    void process() {
        if (!rst_n) {
            counter = 0;
            led_state = 0;
            led.write(false);
        } else {
            counter++;
            
            // 每 500ms 翻转一次
            // @ 100Hz (10ms周期): 50 cycles = 500ms
            if (counter >= 50) {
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
        sensitive << clk.pos();
    }
};

#endif