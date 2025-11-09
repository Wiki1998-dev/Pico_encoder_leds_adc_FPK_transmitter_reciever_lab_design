#if ! defined __SPI_H
#define __SPI_H

#include "pico/stdlib.h"
#include "hardware/spi.h"

#define DIO0 20
#define SCK 18
#define MISO 16
#define MOSI 19
#define NSS 17

void SPI_Initialize(void);
bool SPI_isEnabled(void);
bool SPI_write(uint8_t address, uint8_t *data, uint8_t length);
bool SPI_read(uint8_t address, uint8_t *dataBuffer, uint8_t length);


#endif