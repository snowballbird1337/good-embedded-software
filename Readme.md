Purpose
======
- my own try at building an embedded software architecture that i myself define as good from my current experience.

Build the STM32L552 firmware with the GCC ARM Embedded toolchain:

```sh
cmake --preset Debug
cmake --build --preset Debug
```

This requires GNU Make and the `arm-none-eabi` GCC toolchain to be installed
and available on `PATH`. Files in `Core/Src` are C++; STM32 HAL and CMSIS
driver sources remain C.

Run the native GoogleTest suite separately from the firmware build:

```sh
cmake -S tests -B build/tests
cmake --build build/tests
ctest --test-dir build/tests --output-on-failure
```