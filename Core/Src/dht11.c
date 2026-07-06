

#include"dht11.h"


extern TIM_HandleTypeDef htim2;

void delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&htim2, 0);

    while (__HAL_TIM_GET_COUNTER(&htim2) < us);
}


void DHT11_Init(DHT11_Handle_t *hdht,
                GPIO_TypeDef *port,
                uint16_t pin,
                uint8_t pinNumber){

	hdht->port = port;
	hdht->pin = pin;
	hdht->pinNumber = pinNumber;
}

static void DHT11_SetPinOutput(DHT11_Handle_t *hdht){

	hdht->port->MODER &= ~(3 << (hdht->pinNumber * 2));
	hdht->port->MODER |=  (1 << (hdht->pinNumber * 2));
}


static void DHT11_SetPinInput(DHT11_Handle_t *hdht){
	hdht->port->MODER &= ~(3 << (hdht->pinNumber * 2));
}



static void DHT11_Start(DHT11_Handle_t *hdht){

	DHT11_SetPinOutput(hdht);     // set stm in output mode

	HAL_GPIO_WritePin(hdht->port, hdht->pin,GPIO_PIN_RESET);  //  pull data line low
	HAL_Delay(DHT11_START_LOW_MS);                                            //  for 18 mili sec

	HAL_GPIO_WritePin(hdht->port, hdht->pin, GPIO_PIN_SET);   //  pull data line high
	delay_us(DHT11_START_HIGH_US);

	DHT11_SetPinInput(hdht);                                 //  set the stm to input mode
}


static DHT11_Status_t DHT11_CheckResponse(DHT11_Handle_t *hdht){
     uint32_t timeout = 1000;
	delay_us(DHT11_SAMPLE_TIME_US);

	if(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == GPIO_PIN_RESET){

		while(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == GPIO_PIN_RESET)
		{
		    if(--timeout == 0)
		        return DHT11_TIMEOUT;
		}


		while(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == GPIO_PIN_SET)
		{
		    if(--timeout == 0)
		        return DHT11_TIMEOUT;
		}


		return DHT11_OK;
	}

	return DHT11_NO_RESPONSE;
}


static uint8_t DHT11_ReadByte(DHT11_Handle_t *hdht){

	uint8_t data =0;

	for(uint8_t i=0 ; i<8 ; i++){

		uint32_t timeout=1000;
		while(HAL_GPIO_ReadPin(hdht->port, hdht->pin)==GPIO_PIN_RESET)
		{
		    if(--timeout == 0)
		        return DHT11_TIMEOUT;
		}
		delay_us(DHT11_SAMPLE_TIME_US);                                 //  sample after 40 micro second

		if(HAL_GPIO_ReadPin(hdht->port, hdht->pin)==GPIO_PIN_SET)
			data |= (1<<(7-i));

		while(HAL_GPIO_ReadPin(hdht->port, hdht->pin)==GPIO_PIN_SET)
		{
		    if(--timeout == 0)
		        return DHT11_TIMEOUT;
		}
	}
  return data;
}


DHT11_Status_t DHT11_ReadData(DHT11_Handle_t *hdht,DHT11_Data_t *data){

	uint8_t hum_int;
	uint8_t hum_dec;
	uint8_t temp_int;
	uint8_t temp_dec;
	uint8_t checksum;

	DHT11_Start(hdht);

	DHT11_Status_t status = DHT11_CheckResponse(hdht);

	if(status != DHT11_OK)
	{
	    return status;
	}

	hum_int=DHT11_ReadByte(hdht);
	hum_dec=DHT11_ReadByte(hdht);

	temp_int=DHT11_ReadByte(hdht);
	temp_dec=DHT11_ReadByte(hdht);

	checksum=DHT11_ReadByte(hdht);

	if(checksum !=(hum_int+hum_dec+temp_int+temp_dec))
		return DHT11_CHECKSUM_ERROR;

	data->humidity = hum_int;
	data->humiditydecimal=hum_dec;
	data->temperature = temp_int;
	data->temperaturedecimal=temp_dec;

	return DHT11_OK;

}
