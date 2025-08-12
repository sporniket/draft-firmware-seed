# A firmware targetting multiple microcontrollers

## Overview

This project has several goals :

* To establish how a project written for multiple microcontroller can be organized. Especially
  there is a constant effort in separating hardware independant code from hardware dependant code.
* To establish a workflow mainly based on `cmake` to lint or pretty-print the source code, as well
  as building the firmware
* To implements my ideas on a C++ hardware abstraction layer, little by little.

What has been done :

* For the end user, the firmware has the following features : 
  * a status led (usually the onboard one if it exists) blinks following a sequence of 2 short pulses per second.
  * a group of 4 push buttons (inputs) drive a group of 4 leds (outputs).
* Code specific to a microcontroller is placed in a subproject folder named `x-{Manufacturer trigram}-{microcontroller code name}-{toolchain code name}`
  * e.g. for Raspberry Pi (`rpi`), the "pico" board (`pico`), using the C SDK (`csdk`), the subfolder is named `x-rpi-pico-csdk`
  * e.g. for Espressif (`esp`), the ESP32 microcontroller (`esp32`), using the Iot Development Framework (`idf`), the subfolder is named `x-esp-esp32-idf`
* Concrete code exists for the raspberry pico
* abstraction for GPIO, individual as well as a group of binary pins, either input or output.

What has to be done :

* Concrete, buildable code for the ESP32 devkit board.
* a workflow to describe peripheral allocation and configuration, translated into a resource manager.
* a scheduling of "tasks" that deals with implementing the features.
* expanding the abstraction to implement
  * SPI links ; implement some displays (ST7789 based TFT displays, e-paper, oleds...)
  * I2C links ; implement some display (oled displays, 7/16 segments drivers, ...)
  * ...

## How to build

### Required before starting

* CMake, version 3.28 at least.
* Raspberry Pico firmware : the C SDK, and the environment variable `PICO_SDK_PATH` pointing to that SDK.
* Espressif firmware : the IdF SDK, and the environment variable `xxx` pointing to that SDK.

### Configure step

* List the available presets : `cmake --list-presets`

```
Available configure presets:

  "rpi-pico-csdk-pico1" - Raspberry Pico -- Pico 1
```

* Use the preset of interest, e.g. : `cmake --preset=rpi-pico-csdk-pico1`
* Use the preset of interest, remake the build directory : `cmake --preset=rpi-pico-csdk-pico1 --fresh`

**The build directory of a preset `x-y` WILL be `.build-x-y`**, otherwise this is a bug of the preset.

### Build step

Invoke cmake (e.g. with the build directory being `.build-rpi-pico-csdk-pico1`)

* List available the targets : `cmake --build .build-rpi-pico-csdk-pico1 --target help`
* Build all (TO BE VERIFIED) : `cmake --build .build-rpi-pico-csdk-pico1`
* Build firmware : `cmake --build .build-rpi-pico-csdk-pico1 -- blinky--rpi-rp2040-pico1`


### Upload to microcontroller

#### Raspberry pico

Using `openocd` :

`openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "adapter speed 5000" -c "program .build-rpi-pico-csdk-pico1/x-rpi-pico-csdk/blinky--rpi-rp2040-pico1.elf verify reset exit"`
