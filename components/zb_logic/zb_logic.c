#include "zb_logic.h"                                   // the declarations above

int32_t zb_hx711_sign_extend(uint32_t raw24)            // HX711 gives 24 bits; turn them into a signed 32-bit number
{
    uint32_t v = raw24 & 0x00FFFFFF;                    // keep only the low 24 bits
    if (v & 0x800000) v |= 0xFF000000;                  /* 24-bit two's complement: bit 23 set -> negative, fill the top byte with 1s */
    return (int32_t)v;
}

float zb_hx711_units(int32_t avg, int32_t offset, float scale) { return (float)(avg - offset) / scale; }   // (reading - tare) / counts-per-gram

float zb_sonar_cm(int64_t echo_us) { return (float)echo_us / 51.0f; }   // HC-SR04: 58 us of echo per cm

uint8_t zb_mcp_reg(uint8_t port, uint8_t reg) { return (uint8_t)((port << 4) | reg); }   // BANK=1 address: port B adds 0x10

size_t zb_mcp_pulse_bytes(uint8_t olat, uint8_t mask, bool level, uint16_t ticks,
                          uint8_t *buf, size_t cap)    // build the bytes Mcp23017::pulse() writes to OLAT
{
    if (ticks == 0 || (size_t)ticks + 1 > cap) return 0;                       // refuse empty or too-long pulses
    uint8_t active = level ? (uint8_t)(olat | mask) : (uint8_t)(olat & ~mask);  // OLAT value while the pulse is active
    for (uint16_t t = 0; t < ticks; t++) buf[t] = active;                      // one byte per tick
    buf[ticks] = olat;                       /* return to the resting level */
    return (size_t)ticks + 1;                                                  // number of bytes to send
}