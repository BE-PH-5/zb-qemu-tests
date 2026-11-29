#pragma once                    // only include this header once per file
#include <stdint.h>             // int32_t, uint8_t, ...
#include <stddef.h>             // size_t
#include <stdbool.h>            // bool

int32_t zb_hx711_sign_extend(uint32_t raw24);                      /* Hx711Mcp::readRaw */
float   zb_hx711_units(int32_t avg, int32_t offset, float scale);   /* Hx711Mcp::readUnits */
float   zb_sonar_cm(int64_t echo_us);                               /* SonarMcp: us / 58 */
uint8_t zb_mcp_reg(uint8_t port, uint8_t reg);                      /* Mcp23017::reg, BANK=1 */
size_t  zb_mcp_pulse_bytes(uint8_t olat, uint8_t mask, bool level, uint16_t ticks,
                           uint8_t *buf, size_t cap);               /* Mcp23017::pulse */