# «MyGreatFirmare»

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
* Build firmware : `cmake --build .build-rpi-pico-csdk-pico1 --target blinky--rpi-rp2040-pico1`


### Upload to microcontroller

#### Raspberry pico

Using `openocd` :

`openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "adapter speed 5000" -c "program .build-rpi-pico-csdk-pico1/x-rpi-pico-csdk/blinky--rpi-rp2040-pico1.elf verify reset exit"`
