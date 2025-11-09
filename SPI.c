#include "SPI.h"

bool a=0;

void SPI_Initialize(void){
    spi_init(spi0 , 500000);
    
    gpio_set_function(MISO, GPIO_FUNC_SPI);
    gpio_set_function(MOSI, GPIO_FUNC_SPI);
    gpio_set_function(SCK, GPIO_FUNC_SPI);


    gpio_init(NSS);
    gpio_set_dir(NSS, true);
    gpio_put(NSS, true);
    a=1;

}
bool SPI_isEnabled(void)
{
return a;
}

// Write data to the SPI device
bool SPI_write(uint8_t address, uint8_t *data, uint8_t length)
{
    
    address |= (1 << 7); // Set the address byte as the first byte in the buffer
    

    // Select the SPI device by setting Slave Select Pin (GPIO17) to LOW
    gpio_put(NSS, 0);

    // Write the buffer data to SPI
    spi_write_blocking(spi0, &address, 1);
    sleep_ms(50);
    spi_write_blocking(spi0, data, length);

    // Deselect the SPI device by setting Slave Select Pin (GPIO17) to HIGH
    gpio_put(NSS, 1);


}

// Read data from the SPI device
bool SPI_read(uint8_t address, uint8_t *dataBuffer, uint8_t length)
{
    gpio_put(NSS, 0);

    address |= (0 << 7);
    // Select the SPI device by setting Slave Select Pin (GPIO17) to LOW

    // Write the address byte to SPI to indicate the read operation
    spi_write_blocking(spi0, &address, 1);
    sleep_ms(50);
    // Read data from SPI
    spi_read_blocking(spi0, 0, dataBuffer, length);

    // Deselect the SPI device by setting Slave Select Pin (GPIO17) to HIGH
    gpio_put(NSS, 1);

    printf("read \n");
    
}