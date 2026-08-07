#include "dac8565.h"
#include "MUV_SPI.h"

// Write to buffer
#define LOAD_COMMAND_SINGLE_CHANNEL_STORE    0b00
// Write to buffer and load DAC
#define LOAD_COMMAND_SINGLE_CHANNEL_UPDATE   0b01
// Write to buffer with and then load all DACs
// simultaneously from their corresponding buffers
#define LOAD_COMMAND_SIMULTANEOUS_UPDATE     0b10
// Write to all channels and load all DACs or
// simultaneously update all channels of DAC8565 with
// data stored in each channels temporary register
#define LOAD_COMMAND_BROADCAST_UPDATE        0b11

/* Input shift registers */
typedef union
{
  struct
  {
    // byte 1: D16-D23
    uint8_t pd0            : 1;
    uint8_t channel_select : 2;
    uint8_t                : 1; // D19 should always be 0
    uint8_t load_command   : 2;
    uint8_t                : 2; // D23-D22 should always be 0
    // byte 2: D8-D15
    uint8_t data1          : 8;
    // byte 3: D0-D7
    uint8_t data2          : 8;
  };
  uint8_t buffer[3];
} dac16_input_t;

typedef union
{
  struct
  {
    // byte 1: D16-D23
    uint8_t pd0            : 1;
    uint8_t channel_select : 2;
    uint8_t                : 1; // D19 should always be 0
    uint8_t load_command   : 2;
    uint8_t                : 2; // D23-D22 should always be 0
    // byte 2: D8-D15
    uint8_t data1          : 8;
    // byte 3: D0-D7
    uint8_t                : 2; // Don't care bits
    uint8_t data2          : 6;
  };
  uint8_t buffer[3];
} dac14_input_t;

typedef union
{
  struct
  {
    // byte 1: D16-D23
    uint8_t pd0            : 1;
    uint8_t channel_select : 2;
    uint8_t                : 1; // D19 should always be 0
    uint8_t load_command   : 2;
    uint8_t                : 2; // D23-D22 should always be 0
    // byte 2: D8-D15
    uint8_t data1          : 8;
    // byte 3: D0-D7
    uint8_t                : 4; // Don't care bits
    uint8_t data2          : 4;
  };
  uint8_t buffer[3];
} dac12_input_t;

static void DAC8565_WriteInputRegister16(uint8_t pd0, uint8_t channel, uint8_t load_command, uint16_t data)
{
  dac16_input_t input;
  input.buffer[0] = 0;
  input.buffer[1] = 0;
  input.buffer[2] = 0;
  input.load_command = load_command;
  input.channel_select = channel;
  input.pd0 = pd0;
  input.data1 = (data & 0xff00) >> 8;
  input.data2 = (data & 0x00ff);
  SPI_Send(input.buffer, 3);
}

static void DAC8565_WriteInputRegister14(uint8_t pd0, uint8_t channel, uint8_t load_command, uint16_t data)
{
  dac14_input_t input;
  input.buffer[0] = 0;
  input.buffer[1] = 0;
  input.buffer[2] = 0;
  input.load_command = load_command;
  input.channel_select = channel;
  input.pd0 = pd0;
  input.data1 = (data & 0x3fC0) >> 6;
  input.data2 = (data & 0x003f);
  SPI_Send(input.buffer, 3);
}

static void DAC8565_WriteInputRegister12(uint8_t pd0, uint8_t channel, uint8_t load_command, uint16_t data)
{
  dac12_input_t input;
  input.buffer[0] = 0;
  input.buffer[1] = 0;
  input.buffer[2] = 0;
  input.load_command = load_command;
  input.channel_select = channel;
  input.pd0 = pd0;
  input.data1 = (data & 0x0ff0) >> 4;
  input.data2 = (data & 0x000f);
  SPI_Send(input.buffer, 3);
}

uint16_t TwosComplement(uint16_t usb)
{
  /*
   * 16 bit USB (unsigned straight binary)
   * to 16 bit BTC (binary two's complement)
   */
  uint32_t btc = (usb & 0x8000) ? (usb & 0x7fff) : (usb | 0x8000);
  return btc;
}

/*
 * Single-channel store. Write to temporary register (data buffer)
 * corresponding to the selecred DAC channel
 */
void DAC8565_WriteBuffer16(uint8_t channel, uint16_t data)
{
  DAC8565_WriteInputRegister16(0, channel, LOAD_COMMAND_SINGLE_CHANNEL_STORE, data);
}

void DAC8565_WriteBuffer14(uint8_t channel, uint16_t data)
{
  DAC8565_WriteInputRegister14(0, channel, LOAD_COMMAND_SINGLE_CHANNEL_STORE, data);
}

void DAC8565_WriteBuffer12(uint8_t channel, uint16_t data)
{
  DAC8565_WriteInputRegister12(0, channel, LOAD_COMMAND_SINGLE_CHANNEL_STORE, data);
}

/*
 * Single-channel update. Write to buffer with data and load DAC
 * (Both the temporary register and DAC register are updated)
 */
void DAC8565_WriteData16(uint8_t channel, uint16_t data)
{
  DAC8565_WriteInputRegister16(0, channel, LOAD_COMMAND_SINGLE_CHANNEL_UPDATE, data);
}

void DAC8565_WriteData14(uint8_t channel, uint16_t data)
{
  DAC8565_WriteInputRegister14(0, channel, LOAD_COMMAND_SINGLE_CHANNEL_UPDATE, data);
}

void DAC8565_WriteData12(uint8_t channel, uint16_t data)
{
  DAC8565_WriteInputRegister12(0, channel, LOAD_COMMAND_SINGLE_CHANNEL_UPDATE, data);
}

/*
 * Power-down single-channel store.
 * Write to buffer with power-down command.
 */
void DAC8565_WritePowerDown(uint8_t channel, uint8_t pd_command)
{
  DAC8565_WriteInputRegister16(1, channel, LOAD_COMMAND_SINGLE_CHANNEL_STORE, pd_command);
}

/*
 * Power-down single-channel update.
 * Write to buffer with power-down command and load selected DAC.
 */
void DAC8565_WritePowerDownAndLoad(uint8_t channel, uint8_t pd_command)
{
  DAC8565_WriteInputRegister16(1, channel, LOAD_COMMAND_SINGLE_CHANNEL_UPDATE, pd_command);
}

/*
 * Simultaneously update all channels with data stored
 * in each channels temporary register
 */
void DAC8565_LoadAllChannels(void)
{
  DAC8565_WriteInputRegister16(0, 0, LOAD_COMMAND_BROADCAST_UPDATE, 0);
}

/*
 * Write to all channels and load all DACs with SR data
 */
void DAC8565_WriteDataAllChannels16(uint16_t data)
{
  DAC8565_WriteInputRegister16(0, 2, LOAD_COMMAND_BROADCAST_UPDATE, data);
}

void DAC8565_WriteDataAllChannels14(uint16_t data)
{
  DAC8565_WriteInputRegister14(0, 2, LOAD_COMMAND_BROADCAST_UPDATE, data);
}

void DAC8565_WriteDataAllChannels12(uint16_t data)
{
  DAC8565_WriteInputRegister12(0, 2, LOAD_COMMAND_BROADCAST_UPDATE, data);
}

/*
 * Write to all channels and load all DACs with power-down command in SR
 */
void DAC8565_WritePowerDownAllChannels(uint8_t pd_command)
{
  DAC8565_WriteInputRegister16(1, 2, LOAD_COMMAND_BROADCAST_UPDATE, pd_command);
}

/*
 * Write sequence to enable/disable internal reference.
 */
void DAC8565_SetInternalReference(uint32_t reference)
{
  uint8_t buffer[3] = {0};
  buffer[0] = (reference & 0xff0000) >> 16;
  buffer[1] = (reference & 0xff00) >> 8;
  buffer[2] = (reference & 0x00ff);
  SPI_Send(buffer, 3);
}