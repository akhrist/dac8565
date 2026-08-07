/*
 * C library for DAC8565 and compatible DACs:
 * 16-bit: DAC8565, DAC8564
 * 14-bit: DAC8165, DAC8164
 * 12-bit: DAC7565, DAC7564
 */

#ifndef __DAC8565_H
#define __DAC8565_H

#include "stdint.h"

/* Channel selection */
#define DAC_CHANNEL_SELECT_A 0
#define DAC_CHANNEL_SELECT_B 1
#define DAC_CHANNEL_SELECT_C 2
#define DAC_CHANNEL_SELECT_D 3

/* Pins PD15-PD14 for power down mode */
#define DAC_POWER_DOWN_1K   0x40
#define DAC_POWER_DOWN_100K 0x80
#define DAC_POWER_DOWN_HI   0xC0

/* Write sequence for changing internal reference */
#define DAC_REFERENCE_ALWAYS_POWERED_DOWN  0x012000
#define DAC_REFERENCE_POWERED_TO_DEFAULT   0x010000
#define DAC_REFERENCE_ALWAYS_POWERED_UP    0x011000

/* Commands for 16-bit DAC */
void DAC8565_WriteBuffer16(uint8_t channel, uint16_t data);
void DAC8565_WriteData16(uint8_t channel, uint16_t data);
void DAC8565_WriteDataAllChannels16(uint16_t data);

/* Commands for 14-bit DAC */
void DAC8565_WriteBuffer14(uint8_t channel, uint16_t data);
void DAC8565_WriteData14(uint8_t channel, uint16_t data);
void DAC8565_WriteDataAllChannels14(uint16_t data);

/* Commands for 12-bit DAC */
void DAC8565_WriteBuffer12(uint8_t channel, uint16_t data);
void DAC8565_WriteData12(uint8_t channel, uint16_t data);
void DAC8565_WriteDataAllChannels12(uint16_t data);

/* Commands for any DAC */
void DAC8565_WritePowerDown(uint8_t channel, uint8_t pd_command);
void DAC8565_WritePowerDownAndLoad(uint8_t channel, uint8_t pd_command);
void DAC8565_WritePowerDownAllChannels(uint8_t pd_command);
void DAC8565_LoadAllChannels(void);
void DAC8565_SetInternalReference(uint32_t reference);

/* Helper function */
uint16_t TwosComplement(uint16_t usb);

#endif /* __DAC8565_H */