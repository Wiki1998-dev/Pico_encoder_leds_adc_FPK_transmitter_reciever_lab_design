#include "transceiver.h"

int Mode = 0;  // This is correct - define and initialize here

#define INT2 20  // EXTERNAL INTERRUPT INT2 AT PIN 20



// Initialisation for transceiver with pin GPIO 20 = interrupt detection of rising edge
void transceiver_init() {
    gpio_init(INT2);
    gpio_set_dir(INT2, GPIO_IN);
    gpio_pull_up(INT2);
    
    // Callback now matches the correct signature
    gpio_set_irq_enabled_with_callback(INT2, GPIO_IRQ_EDGE_RISE, true, &irq_handler_rotary);
    
    // Return is defined as enum which could be TX, RX, and STANDBY
    RFM_Initialize(-10, receiveID);  // Set the power from formula -18+Pinput
                                      // The second parameter is the address of recipient node
    Mode = -1;
}
