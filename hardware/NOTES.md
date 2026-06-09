Using ST-Link v2
================

Pinout:

```
* VCC from app
* SWCLK
* GND
* SWDIO
* NRST (for reset)
* Reserved
```

On current board
----------------

BMS v0.1.

Pinout of STM32F405RGTX:

```
* 7 NRST
* 46 SWDIO
* 49 SWCLK
```

Pinout of the connector on the board:

```
* 3V3
* SWDIO
* GND
* SWCLK
* NRST
```

Build and run software
======================

Depends:

* GCC (arm-none-eabi)
* OpenOCD




