/*
 * IO_EXPANDER_TCA9535.cpp
 *
 *  Created on: 11-Aug-2025
 *      Author: Software4
 */
#include "LPC55S16.h"
#include "stdio.h"
#include "fsl_clock.h"
#include "I2C_Driver.h"
#include "Driver_Timer.h"

uint8_t io_slave_add;
uint8_t IO_data[8]={0};
uint8_t IO_read[8]={0};

#define MOTOR_VOLTAGE_MAX()  	{IO_data[0]=1;IO_data[1]=0;IO_data[2]=0;}
#define MOTOR_VOLTAGE_MED()  	{IO_data[0]=1;IO_data[1]=1;IO_data[2]=0;}
#define MOTOR_VOLTAGE_MIN()  	{IO_data[0]=1;IO_data[1]=1;IO_data[2]=1;}

#define LOAD_SW_ENABLE		 	{IO_data[3]=1;}
#define LOAD_SW_DISABLE      	{IO_data[3]=0;}

#define FAST_CHARGE_ENABLE      {IO_data[4]=1;IO_data[5]=1;}
#define DEFAULT_CHARGE_ENABLE	{IO_data[4]=1;IO_data[5]=0;}

#define RED_LED_ENABLE			{IO_data[6]=1;}
#define RED_LED_DISABLE			{IO_data[6]=0;}

#define GREEN_LED_ENABLE		{IO_data[7]=1;}
#define GREEN_LED_DISABLE		{IO_data[7]=0;}


void init_IO_TCA9535();

uint32_t IO_TCA9535_datawrite(uint16_t addrs1, uint32_t data, uint16_t bytes_val);
uint32_t IO_TCA9535_dataread(uint16_t addrs, uint16_t byte_val);

void init_IO_TCA9535()
{
	  /*DEFAULT CONFIGURATION*/
// Configuration Port 0 & DIRECTION CONFIG  AS input
	IO_TCA9535_datawrite(0x06,0XFF,1);
	//Polarity Inversion Port 0
	IO_TCA9535_datawrite(0x04,0X00,1);
	//Input Port 0 //Read port
	IO_TCA9535_dataread(0x00,1);
	//Output Port 0 high/low control
	//IO_TCA9535_datawrite(0x02,1,1);
// Configuration Port 1 & DIRECTION CONFIG  AS OUTput
	IO_TCA9535_datawrite(0x07,0X00,1);
	//Polarity Inversion Port 1
	IO_TCA9535_datawrite(0x05,0X00,1);
	//Input Port 1 //Read port
	//IO_TCA9535_dataread(0x01,1);
	//Output Port 1 high/low control
	IO_TCA9535_datawrite(0x03,0x00,1);
}


uint32_t IO_TCA9535_datawrite(uint16_t addrs1, uint32_t data, uint16_t bytes_val)
{
	io_slave_add=I2C_SLAVE_ADD_2;

	uint8_t p_error_flag=0;
	uint8_t Error_flag;

	uint32_t device_addr1 = addrs1;
	uint16_t no_of_write_byte = 3;		//+2 count is for address bytes(msb and lsb)
	uint8_t re_write_count = 0;
	uint8_t byte_count = 0, total_bytes = 0;
	//uint8_t data_byte[6] = {0, 0, 0, 0, 0, 0};
	uint8_t data_write_byte[3] = {0, 0, 0};
	uint8_t Read_Write_Error = 0;
	uint32_t hold_time = 0;

	delay_100us(10);


	if((device_addr1 >= 255) && (bytes_val > 1))
			{
		    	Read_Write_Error = 1;
			    Error_flag=1;
			}
		//    Error_flag=0;
	for(total_bytes = 0; ((total_bytes < bytes_val) && !Read_Write_Error); total_bytes++)
			{
			//For consecutive write operation device address msb and lsb also send in data_byte buffer
					data_write_byte[0] = (device_addr1>> 0) & 0xFF;
					data_write_byte[1] = (data>> 0) & 0xFF;


			i2c_start_2(WRITE_BIT_2);

			for(byte_count = 1; ((byte_count < no_of_write_byte) && !Read_Write_Error); byte_count++)
					{
						hold_time = 0;
						//Waiting to enable the MSTPENDING bit to be set internally in status register
						//				then only write possible in MSTCTL register
						while((I2C5->STAT & 0x01U) == 0)
								{
								hold_time++;
								if(hold_time > 1000)
										{
										hold_time = 0;
										break;
										}
								}
						//			PRINTF("write hold_time %d\n", hold_time);
								if(I2C5->STAT == 0x805U)	//Checks MASTER ready to transmitt or not
								{
									I2C5->MSTDAT = data_write_byte[byte_count-1];
									I2C5->MSTCTL = 0x01U;
								}
								else
								{
									i2c_Stop_2();
									delay_100us(50);
									i2c_Init_2(I2C_SPEED_100_2);
									delay_100us(50);
									byte_count = 0;
									re_write_count++;				//For re-starting and writing the data_bytes from the start byte
									if(re_write_count > 4)
									{
										Read_Write_Error = 1;	//After attempting 5 re-writes return no_of_write_byte as 0

								//	Error_flag=1;
									}
									Error_flag=0;
									i2c_start_2(WRITE_BIT_2);
								}

						//This 25micro seconds delay is needed for writing sequential 4 byte data without skipping the data bytes
						//			in case 24LC516 IC has no pull up resisitor in it
						//					delay25us()
					}
			i2c_Stop_2();
			delay_100us(100);
			if(device_addr1 < 65535)
			//	if(device_addr1 < 4294967296)

					{
				device_addr1++;
					}
			else
					{
					Read_Write_Error = 1;
					Error_flag=1;
					}
		//	Error_flag=0;
			//This 3 milli seconds delay is needed for writing continuous i2c_datawrite (data with diff eeprom address)
			//			without skipping the next i2c_datawrite becaz of MSTPENDING bit in I2C->STAT register is disabled
			//			have to be enable then only I2C->MSTCTL send start makes an effect if not it return error
	//		delay3ms();
			}
	no_of_write_byte = byte_count;//no of bytes successfully written

//	GPIO->SET[1]|=1<<15;   		//Always set the CE pin for Charging otherwise it affect the EEPROM while Self Test

//	GPIO->SET[1]|=1<<22;


	//	GPIO->CLR[1]|=1<<22;
	return no_of_write_byte;
}


uint32_t IO_TCA9535_dataread(uint16_t addrs, uint16_t byte_val)
{
	slave_add=I2C_SLAVE_ADD_2;
	uint8_t p_error_flag=0;
		uint8_t Error_flag;

	uint8_t addrs_count = 2, re_read_limit = 0;
	uint8_t Read_Write_Error = 0;
	uint8_t byte_count = 0;
	uint8_t re_write_limit = 0;	//For re-writing address byte
	uint32_t read_value = 0, hold_time = 0;
	uint8_t data_byte[4] = {0, 0, 0, 0}, addr_byte[2] = {0, 0};

//	GPIO->CLR[1]|=1<<15;
	delay_100us(10);
	//addr_byte[0] = (addrs >> 8) & 0xFF;
	addr_byte[0] = (addrs >> 0) & 0xFF;

	if((addrs >= 255) && (byte_val > 1))
			{
			Read_Write_Error = 1;
			//Error_flag=1;
			}
	//	Error_flag=0;
	i2c_start_2(WRITE_BIT_2);

	for(byte_count = 1; ((byte_count < addrs_count) && !Read_Write_Error); byte_count++)
			{
			//Waiting to enable the MSTPENDING bit to be set internally in status register
			//				then only write possible in MSTCTL register
			while((I2C5->STAT & 0x01U) == 0)
					{
					hold_time++;
					if(hold_time > 50000)
							{
							hold_time = 0;
							break;
							}
					}
			//		PRINTF("write hold_time %d\n", hold_time);
			if(I2C5->STAT == 0x805U)	//Checks MASTER ready to transmitt or not
					{
					I2C5->MSTDAT = addr_byte[byte_count-1];		//Writing address bytes as msb and lsb
					I2C5->MSTCTL = 0x01U;
					p_error_flag=0;
					}
			else
					{
					i2c_Stop_2();
					delay_100us(50);
					i2c_Init_2(I2C_SPEED_100_2);
					delay_100us(50);
					re_write_limit++;
					byte_count = 0;
					if(re_write_limit > 4)
							{
							Read_Write_Error = 1;
						//	Error_flag=1;
							p_error_flag=1;
							}
				 //	Error_flag=0;
					 i2c_start_2(WRITE_BIT_2);
					}
			}

	i2c_start_2(READ_BIT_2);
	hold_time = 0;
	for(byte_count = 1; ((byte_count < (byte_val+1)) && !Read_Write_Error); byte_count++)
			{
			//Waiting to enable the MSTPENDING bit to be set internally in status register
			//then only write possible in MSTCTL register
			while((I2C5->STAT & 0x01U) == 0)
					{
					hold_time++;
					if(hold_time > 50000)
							{
							hold_time = 0;
							break;
							}
					}
			//		PRINTF("write hold_time %d\n", hold_time);
			if(I2C5->STAT == 0x803U)	//Checks MASTER ready to receive or not
					{
						data_byte[byte_count-1] = I2C5->MSTDAT;
						I2C5->MSTCTL = 0x01U;

					}
			else
					{
					i2c_Stop_2();
					delay_100us(10);
					delay_100us(50);
					i2c_Init_2(I2C_SPEED_100_2);
					delay_100us(50);
					if(re_read_limit > 4)
							{
								Read_Write_Error = 1;
								Error_flag=1;

							}
				//	Error_flag=0;
					re_read_limit++;
					byte_count = 0;
					//Re-send start condition with read bit if master is other than pending and receive status
					i2c_start_2(READ_BIT_2);
					}
			}
	i2c_Stop_2();
	read_value = 0;

	//(((byte_val-1)-byte_count)*8) - logic is for shifting data_byte values and retun as a complete no of  bytes readed
	//				here (bytes_val - 1) - is for 0 to 3(if 4 bytes) - no. of bytes - 1
	//				(- byte_count) - is for getting 0 when writing msb as first byte
	//				* 8 means left shifting 8 bytes from actual byte value
	for(byte_count = 0; byte_count < byte_val; byte_count++)
			{
			read_value = read_value + ((uint32_t)data_byte[byte_count]<<(((byte_val-1)-byte_count)*8));
			//		PRINTF("0x%2x\t", data_byte[byte_count]);
			}
	//	PRINTF("\r\n\r\n");



	return read_value;
}
void CONFIG_TCA9535()
{
	uint8_t data=0;
	for(uint8_t count=0;count<8;count++)
	{
		data|=IO_data[count];
	}
	IO_TCA9535_datawrite(0x03,data,1);
}

void READ_TCA9535(uint8_t IO_data[8])
{
    uint8_t data=IO_TCA9535_dataread(0x00,1);

   for (int count = 0; count < 8; count++)
	{
		IO_data[count] = (data >> count) & 0x01;   // Store each bit
	}
}
