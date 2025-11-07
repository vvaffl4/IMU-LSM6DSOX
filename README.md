# IMU - LSM6DSOX

A small repository housing a class to communicate with the LSM6DSOX Inertia Measurement Unit (IMU) from Raspberry Pi 5 (possibly earlier versions) using the I2C. This project depends on WiringPi, but WiringPi can easily be replaced.

## Build (On RPI)

1. Install WiringPi (can be replaced by implementing a struct with the same functions as the WiringPi struct in `source/IMU.hpp`). [Install explanation](https://github.com/WiringPi/WiringPi/blob/master/INSTALL)
2. Configure Cmake: `cmake -B build -S .`
3. Move to build directory: `cd build`
4. Build source: `make`
4. Run program: `./imu`

## Notes
- Thanks to "Code on the Edge" for providing excellent explanation of the registers on the Datasheet of the LSM6DSOX. This tutorial is used to set up the communication with the IMU.
  - [ LSM6DSOX + Raspberry Pi Pico 2 + I2C: Motion Sensor Tutorial (I2C Setup + Code Walkthrough) ](https://www.youtube.com/watch?v=YzGr2Rgl9vg)
- Additionally, STM's repository is used to further flesh out support for remaining functionality (Currently still a work in progress). 
  - [Repository](https://github.com/STMicroelectronics/STMems_Standard_C_drivers/blob/master/lsm6dsox_STdC/examples/lsm6dsox_pedometer.c) 