//
// Created by Keijo Länsikunnas on 8.3.2024.
//
// Refactored to use spi_device abstraction.

#include <pico_display/epd154.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define Debug(...) {}

// Display resolution
#define EPD_1IN54_V2_WIDTH       200
#define EPD_1IN54_V2_HEIGHT      200

// waveform full refresh
unsigned char WF_Full_1IN54[159] =
        {
                0x80,	0x48,	0x40,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x40,	0x48,	0x80,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x80,	0x48,	0x40,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x40,	0x48,	0x80,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0xA,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x8,	0x1,	0x0,	0x8,	0x1,	0x0,	0x2,
                0xA,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x0,	0x0,	0x0,	0x0,	0x0,	0x0,	0x0,
                0x22,	0x22,	0x22,	0x22,	0x22,	0x22,	0x0,	0x0,	0x0,
                0x22,	0x17,	0x41,	0x0,	0x32,	0x20
        };

// waveform partial refresh(fast)
unsigned char WF_PARTIAL_1IN54_0[159] =
        {
                0x0,0x40,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x80,0x80,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x40,0x40,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x80,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0xF,0x0,0x0,0x0,0x0,0x0,0x0,
                0x1,0x1,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x0,0x0,0x0,0x0,0x0,0x0,0x0,
                0x22,0x22,0x22,0x22,0x22,0x22,0x0,0x0,0x0,
                0x02,0x17,0x41,0xB0,0x32,0x28,
        };

/******************************************************************************
function :	Helper functions
parameter:
******************************************************************************/
void epd154::DEV_Digital_Write(uint8_t pin, bool val) {
    gpio_put(pin, val);
};

bool epd154::DEV_Digital_Read(uint8_t pin) {
    return gpio_get(pin);
};

void epd154::DEV_SPI_WriteByte(uint8_t val) {
    spi->write(&val, 1);
};

void epd154::DEV_Delay_ms(uint32_t ms) {
    sleep_ms(ms);
};

/******************************************************************************
function :	Software reset
parameter:
******************************************************************************/
void epd154::EPD_1IN54_V2_Reset(void)
{
    DEV_Digital_Write(gpio_rst, 1);
    DEV_Delay_ms(200);
    DEV_Digital_Write(gpio_rst, 0);
    DEV_Delay_ms(2);
    DEV_Digital_Write(gpio_rst, 1);
    DEV_Delay_ms(200);
}

/******************************************************************************
function :	send command
parameter:
     Reg : Command register
******************************************************************************/
void epd154::EPD_1IN54_V2_SendCommand(UBYTE Reg)
{
    DEV_Digital_Write(gpio_dc, 0);
    spi->set_cs(false);
    DEV_SPI_WriteByte(Reg);
    spi->set_cs(true);
}

/******************************************************************************
function :	send data
parameter:
    Data : Write data
******************************************************************************/
void epd154::EPD_1IN54_V2_SendData(UBYTE Data)
{
    DEV_Digital_Write(gpio_dc, 1);
    spi->set_cs(false);
    DEV_SPI_WriteByte(Data);
    spi->set_cs(true);
}

/******************************************************************************
function :	Wait until the busy_pin goes LOW
parameter:
******************************************************************************/
void epd154::EPD_1IN54_V2_ReadBusy(void)
{
    Debug("e-Paper busy\r\n");
    while(DEV_Digital_Read(gpio_busy) == 1) {      //LOW: idle, HIGH: busy
        DEV_Delay_ms(10);
    }
    Debug("e-Paper busy release\r\n");
}

/******************************************************************************
function :	Turn On Display full
parameter:
******************************************************************************/
void epd154::EPD_1IN54_V2_TurnOnDisplay(void)
{
    EPD_1IN54_V2_SendCommand(0x22);
    EPD_1IN54_V2_SendData(0xc7);
    EPD_1IN54_V2_SendCommand(0x20);
    EPD_1IN54_V2_ReadBusy();
}

/******************************************************************************
function :	Turn On Display part
parameter:
******************************************************************************/
void epd154::EPD_1IN54_V2_TurnOnDisplayPart(void)
{
    EPD_1IN54_V2_SendCommand(0x22);
    EPD_1IN54_V2_SendData(0xcF);
    EPD_1IN54_V2_SendCommand(0x20);
    EPD_1IN54_V2_ReadBusy();
}

void epd154::EPD_1IN54_V2_Lut(UBYTE *lut)
{
    EPD_1IN54_V2_SendCommand(0x32);
    for(UBYTE i=0; i<153; i++)
        EPD_1IN54_V2_SendData(lut[i]);
    EPD_1IN54_V2_ReadBusy();
}

void epd154::EPD_1IN54_V2_SetLut(UBYTE *lut)
{
    EPD_1IN54_V2_Lut(lut);

    EPD_1IN54_V2_SendCommand(0x3f);
    EPD_1IN54_V2_SendData(lut[153]);

    EPD_1IN54_V2_SendCommand(0x03);
    EPD_1IN54_V2_SendData(lut[154]);

    EPD_1IN54_V2_SendCommand(0x04);
    EPD_1IN54_V2_SendData(lut[155]);
    EPD_1IN54_V2_SendData(lut[156]);
    EPD_1IN54_V2_SendData(lut[157]);

    EPD_1IN54_V2_SendCommand(0x2c);
    EPD_1IN54_V2_SendData(lut[158]);
}

void epd154::EPD_1IN54_V2_SetWindows(UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend)
{
    EPD_1IN54_V2_SendCommand(0x44); // SET_RAM_X_ADDRESS_START_END_POSITION
    EPD_1IN54_V2_SendData((Xstart>>3) & 0xFF);
    EPD_1IN54_V2_SendData((Xend>>3) & 0xFF);

    EPD_1IN54_V2_SendCommand(0x45); // SET_RAM_Y_ADDRESS_START_END_POSITION
    EPD_1IN54_V2_SendData(Ystart & 0xFF);
    EPD_1IN54_V2_SendData((Ystart >> 8) & 0xFF);
    EPD_1IN54_V2_SendData(Yend & 0xFF);
    EPD_1IN54_V2_SendData((Yend >> 8) & 0xFF);
}

void epd154::EPD_1IN54_V2_SetCursor(UWORD Xstart, UWORD Ystart)
{
    EPD_1IN54_V2_SendCommand(0x4E); // SET_RAM_X_ADDRESS_COUNTER
    EPD_1IN54_V2_SendData(Xstart & 0xFF);

    EPD_1IN54_V2_SendCommand(0x4F); // SET_RAM_Y_ADDRESS_COUNTER
    EPD_1IN54_V2_SendData(Ystart & 0xFF);
    EPD_1IN54_V2_SendData((Ystart >> 8) & 0xFF);
}


epd154::epd154(std::shared_ptr<spi_device> dev, uint32_t dc_pin, uint32_t rst_pin, uint32_t busy_pin, uint32_t pwr_pin) :
    mono_horiz(200, 200), spi(dev), gpio_dc(dc_pin), gpio_rst(rst_pin), gpio_busy(busy_pin), gpio_pwr(pwr_pin) {
    // Initialize GPIO pins
    gpio_init(gpio_dc);
    gpio_set_dir(gpio_dc, GPIO_OUT);

    gpio_init(gpio_busy);
    gpio_set_dir(gpio_busy, GPIO_IN);

    gpio_init(gpio_rst);
    gpio_set_dir(gpio_rst, GPIO_OUT);

    if(gpio_pwr != UINT_MAX) {
        gpio_init(gpio_pwr);
        gpio_set_dir(gpio_pwr, GPIO_OUT);
    }

    // Initialize power and reset sequence
    DEV_Digital_Write(gpio_dc, 0);
    spi->set_cs(false);
    if(gpio_pwr != UINT_MAX) DEV_Digital_Write(gpio_pwr, 1);
    DEV_Digital_Write(gpio_rst, 1);
    DEV_Delay_ms(100);

    EPD_1IN54_V2_Init();
}

void epd154::show() {
    EPD_1IN54_V2_SendCommand(0x24);
    auto buf = buffer.get();
    for(uint32_t i = 0; i < size; ++i) {
        EPD_1IN54_V2_SendData(buf[i]);
    }
    EPD_1IN54_V2_TurnOnDisplay();
}


void epd154::EPD_1IN54_V2_Init(void)
{
    EPD_1IN54_V2_Reset();

    EPD_1IN54_V2_ReadBusy();
    EPD_1IN54_V2_SendCommand(0x12);  //SWRESET
    EPD_1IN54_V2_ReadBusy();

    EPD_1IN54_V2_SendCommand(0x01); //Driver output control
    EPD_1IN54_V2_SendData(0xC7);
    EPD_1IN54_V2_SendData(0x00);
    EPD_1IN54_V2_SendData(0x01);

    EPD_1IN54_V2_SendCommand(0x11); //data entry mode
    EPD_1IN54_V2_SendData(0x01);

    EPD_1IN54_V2_SetWindows(0, EPD_1IN54_V2_HEIGHT-1, EPD_1IN54_V2_WIDTH-1, 0);

    EPD_1IN54_V2_SendCommand(0x3C); //BorderWavefrom
    EPD_1IN54_V2_SendData(0x01);

    EPD_1IN54_V2_SendCommand(0x18);
    EPD_1IN54_V2_SendData(0x80);

    EPD_1IN54_V2_SendCommand(0x22); // //Load Temperature and waveform setting.
    EPD_1IN54_V2_SendData(0XB1);
    EPD_1IN54_V2_SendCommand(0x20);

    EPD_1IN54_V2_SetCursor(0, EPD_1IN54_V2_HEIGHT-1);
    EPD_1IN54_V2_ReadBusy();

    EPD_1IN54_V2_SetLut(WF_Full_1IN54);
}
