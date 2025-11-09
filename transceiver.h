#if ! defined __TRANSCEIVER_H
#define __TRANSCEIVER_H

#include "pico/stdlib.h"
#include  "rfm69c.h"
#include  "encoder.h"

#define sendID 5
#define receiveID 6
extern int Mode;

void transceiver_init();



#endif