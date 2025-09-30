#include "stdint.h"
#include "pins_ext.h"
#include "soft_spi1.h"

uint8_t clock_polar1;
uint8_t clock_phase1;

uint32_t _delay1;
uint8_t _order1;

void delay_tics1(uint32_t tics)
{
  uint32_t count=0;
  for(count=0;count<tics;count++)
  {
    __asm volatile ("nop");
  }
}

void soft_spi_init1(void)
{
  _delay1 = 2;
  clock_phase1 = 0;
  clock_polar1 = 0;
}

void soft_spi_begin1(void)
{
  pin_mode(MOSI1_GPIO_Port, MOSI1_Pin, GPIO_MODE_OUTPUT_PP);
  pin_mode(MISO1_GPIO_Port, MISO1_Pin, GPIO_MODE_INPUT);
  pin_mode(CLK1_GPIO_Port, CLK1_Pin, GPIO_MODE_OUTPUT_PP);
  pin_mode(CS1_GPIO_Port, CS1_Pin, GPIO_MODE_OUTPUT_PP);
}

void soft_spi_end1(void)
{
  // pin_mode(MOSI_GPIO_Port, MOSI_Pin, GPIO_MODE_INPUT);
  // pin_mode(MISO_GPIO_Port, MISO_Pin, GPIO_MODE_INPUT);
  // pin_mode(CLK_GPIO_Port, CLK_Pin, GPIO_MODE_INPUT);
  // pin_mode(CS_GPIO_Port, CS_Pin, GPIO_MODE_INPUT);
  HAL_GPIO_DeInit(MOSI1_GPIO_Port, MOSI1_Pin);
  HAL_GPIO_DeInit(MISO1_GPIO_Port, MISO1_Pin);
  HAL_GPIO_DeInit(CLK1_GPIO_Port, CLK1_Pin);
  //HAL_GPIO_DeInit(CS_GPIO_Port, CS_Pin);
}

void soft_spi_set_bit_order1(uint8_t order)
{
  switch (order)
  {
    case SPI_LSB_FIRST:
    _order1 = SPI_LSB_FIRST;
    break;
    case SPI_MSB_FIRST:
    _order1 = SPI_MSB_FIRST;
    break;
  }
}

void soft_spi_set_data_mode1(uint8_t mode)
{
  switch (mode)
  {
    case SPI_MODE0:
    clock_polar1 = 0;
    clock_phase1 = 0;
    break;
    case SPI_MODE1:
    clock_polar1 = 0;
    clock_phase1 = 1;
    break;
    case SPI_MODE2:
    clock_polar1 = 1;
    clock_phase1 = 0;
    break;
    case SPI_MODE3:
    clock_polar1 = 1;
    clock_phase1 = 1;
    break;
  }
}

void soft_spi_set_clock_divider1(uint32_t div)
{
    _delay1 = div;
}

uint8_t soft_spi_transfer1(uint8_t val)
{
  uint8_t out = 0;
  if (_order1 == SPI_MSB_FIRST)
  {
    uint8_t v2 =
    ((val & 0x01) << 7) |
    ((val & 0x02) << 5) |
    ((val & 0x04) << 3) |
    ((val & 0x08) << 1) |
    ((val & 0x10) >> 1) |
    ((val & 0x20) >> 3) |
    ((val & 0x40) >> 5) |
    ((val & 0x80) >> 7);
    val = v2;
  }
  uint32_t del = _delay1 >> 1;
  uint8_t bval = 0;
  for (uint8_t bit = 0; bit < 8; bit++)
  {
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? HIGH : LOW);
    delay_tics1(del);
    if (clock_phase1)
    {
      bval = pin_read(MISO1_GPIO_Port, MISO1_Pin);
      if (_order1 == SPI_MSB_FIRST)
      {
        out <<= 1;
        out |= bval;
      }
      else
      {
        out >>= 1;
        out |= bval << 7;
      }
    }
    else
    {
      pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    }
    delay_tics1(del);
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? LOW : HIGH);
    delay_tics1(del);
    if (clock_phase1)
    {
      pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    }
    else
    {
      bval = pin_read(MISO1_GPIO_Port, MISO1_Pin);
      if (_order1 == SPI_MSB_FIRST)
      {
        out <<= 1;
        out |= bval;
      }
      else
      {
        out >>= 1;
        out |= bval << 7;
      }
    }
    delay_tics1(del);
  }
  return out;
}

uint16_t soft_spi1_transfer16(uint16_t val)
{
  uint16_t out = 0;
  if (_order1 == SPI_MSB_FIRST)
  {
    uint16_t v2 =
    ((val & 0x01) << 15)  |
    ((val & 0x02) << 13)  |
    ((val & 0x04) << 11)  |
    ((val & 0x08) << 9)   |
    ((val & 0x10) << 7)   |
    ((val & 0x20) << 5)   |
    ((val & 0x40) << 3)   |
    ((val & 0x80) << 1)   |
    ((val & 0x100) >> 1)  |
    ((val & 0x200) >> 3)  |
    ((val & 0x400) >> 5)  |
    ((val & 0x800) >> 7)  |
    ((val & 0x1000) >> 9) |
    ((val & 0x2000) >> 11)|
    ((val & 0x4000) >> 13)|
    ((val & 0x8000) >> 15);
    val = v2;
  }
  uint32_t del = _delay1 >> 1;
  uint16_t bval = 0;
  for (uint16_t bit = 0; bit < 16; bit++)
  {
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? HIGH : LOW);
    delay_tics1(del);
    if (clock_phase1)
    {
      bval = pin_read(MISO1_GPIO_Port, MISO1_Pin);
      if (_order1 == SPI_MSB_FIRST)
      {
        out <<= 1;
        out |= bval;
      }
      else
      {
        out >>= 1;
        out |= bval << 15;
      }
    }
    else
    {
      pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    }
    delay_tics1(del);
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? LOW : HIGH);
    delay_tics1(del);
    if (clock_phase1)
    {
      pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    }
    else
    {
      bval = pin_read(MISO1_GPIO_Port, MISO1_Pin);
      if (_order1 == SPI_MSB_FIRST)
      {
        out <<= 1;
        out |= bval;
      }
      else
      {
        out >>= 1;
        out |= bval << 15;
      }
    }
    delay_tics1(del);
  }
  return out;
}

void soft_spi_write1(uint16_t val)
{
  if (_order1 == SPI_MSB_FIRST)
  {
    uint16_t v2 =
    ((val & 0x01) << 7) |
    ((val & 0x02) << 5) |
    ((val & 0x04) << 3) |
    ((val & 0x08) << 1) |
    ((val & 0x10) >> 1) |
    ((val & 0x20) >> 3) |
    ((val & 0x40) >> 5) |
    ((val & 0x80) >> 7);
    val = v2;
  }
  uint32_t del = _delay1 >> 1;
  for (uint16_t bit = 0; bit < 8; bit++)
  {
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? HIGH : LOW);
    delay_tics1(del);
    pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    delay_tics1(del);
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? LOW : HIGH);
    delay_tics1(del);
    pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    delay_tics1(del);
  }
}

void soft_spi1_write16(uint16_t val)
{
  if (_order1 == SPI_MSB_FIRST)
  {
    uint16_t v2 =
    ((val & 0x01) << 15)  |
    ((val & 0x02) << 13)  |
    ((val & 0x04) << 11)  |
    ((val & 0x08) << 9)   |
    ((val & 0x10) << 7)   |
    ((val & 0x20) << 5)   |
    ((val & 0x40) << 3)   |
    ((val & 0x80) << 1)   |
    ((val & 0x100) >> 1)  |
    ((val & 0x200) >> 3)  |
    ((val & 0x400) >> 5)  |
    ((val & 0x800) >> 7)  |
    ((val & 0x1000) >> 9) |
    ((val & 0x2000) >> 11)|
    ((val & 0x4000) >> 13)|
    ((val & 0x8000) >> 15);
    val = v2;
  }
  uint32_t del = _delay1 >> 1;
  for (uint16_t bit = 0; bit < 16; bit++)
  {
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? HIGH : LOW);
    delay_tics1(del);
    pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    delay_tics1(del);
    pin_write(CLK1_GPIO_Port, CLK1_Pin, clock_polar1 ? LOW : HIGH);
    delay_tics1(del);
    pin_write(MOSI1_GPIO_Port, MOSI1_Pin, val & (1<<bit) ? HIGH : LOW);
    delay_tics1(del);
  }
}
