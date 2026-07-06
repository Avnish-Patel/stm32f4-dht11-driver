#ifndef DHT11_H
#define DHT11_H

#define DHT11_START_LOW_MS 18
#define DHT11_START_HIGH_US 30
#define DHT11_SAMPLE_TIME_US 40

#include "stm32f4xx_hal.h"

typedef enum
{
    DHT11_OK,
    DHT11_NO_RESPONSE,
    DHT11_CHECKSUM_ERROR,
    DHT11_TIMEOUT
} DHT11_Status_t;

typedef struct{
	uint8_t humidity;
	uint8_t humiditydecimal;
	uint8_t temperature;
	uint8_t temperaturedecimal;
}DHT11_Data_t;

typedef struct
{
    GPIO_TypeDef *port;      // GPIO port to be used
    uint16_t pin;            //   GPIO pin
    uint8_t pinNumber;       // GPIO pin number
} DHT11_Handle_t;


void DHT11_Init(DHT11_Handle_t *hdht,
                GPIO_TypeDef *port,
                uint16_t pin,
                uint8_t pinNumber);

DHT11_Status_t DHT11_ReadData(DHT11_Handle_t *hdht , DHT11_Data_t *data);

#endif
