#include <cerrno>
#include <bitset>
#include <iomanip>
#include <iostream>
#include <thread>
#include <chrono>
#include <wiringPiI2C.h>
#include <sys/ioctl.h>
#include <asm/ioctl.h>
#include <cmath>

#include "InertiaMeasurementUnit.hpp"

// #define DEVICE_ID 0x6A // 1101010 - 7 bit

// // Identification register (should return 0x6C for LSM6DSOX)
// #define WHO_AM_I 0x0F // 00001111

// // Control registers
// #define CTRL1_XL 0x10 // Accelerometer control (ODR, full-scale, bandwidth)
// #define CTRL2_G 0x11  // Gyroscope control (ODR, full-scale)
// #define CTRL3_C 0x12  // Common control (BDU, IF_INC, reset, etc.)

// // Gyroscope output registers (Low and high bytes for each axis)
// #define OUT_TEMP_L 0x20 // Temperature low byte
// #define OUTX_L_G 0x22   // Gyro X-axis low byte
// #define OUTY_L_G 0x24   // Gyro Y-axis low byte
// #define OUTZ_L_G 0x26   // Gyro Z-axis low byte

// #define OUTX_L_A 0x28 // Gyro X-axis low byte
// #define OUTY_L_A 0x2A // Gyro Y-axis low byte
// #define OUTZ_L_A 0x2C // Gyro Z-axis low byte

// #define WIRING_PI_SUCCESS 0

// bool i2c_init(int &fileDescriptor)
// {
//     fileDescriptor = wiringPiI2CSetup(DEVICE_ID);

//     if (fileDescriptor == -1)
//     {
//         std::cout << "Failed to init I2C communication.\n";
//         return false;
//     }
//     std::cout << "I2C communication successfully setup.\n";
//     return true;
// }

// bool imu_init(int fileDescriptor)
// {
//     int whoAmIResponse = wiringPiI2CReadReg8(fileDescriptor, WHO_AM_I);
//     std::cout << "WHO_AM_I : "
//               << std::hex << whoAmIResponse
//               << std::endl;

//     constexpr std::uint8_t AccelerometerSettings = 0b10001100; // 1.66 kHz, +-8g, default resolution, 0
//     // constexpr int AccelerometerSettings = 0b00111100; // 52 Hz, +-8g, default resolution, 0

//     std::cout << "Setting Accelerometer Control (CTRL1_XL) to: " << std::bitset<8>{AccelerometerSettings} << std::endl;
//     if (wiringPiI2CWriteReg8(fileDescriptor, CTRL1_XL, AccelerometerSettings) != WIRING_PI_SUCCESS)
//     {
//         std::cout << "Error: " << errno << std::endl;
//         return false;
//     }
//     std::bitset<8> accelerometerControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL1_XL)};
//     std::cout << "CTRL1_XL: "
//               << accelerometerControlResponse
//               << std::endl;

//     constexpr std::uint8_t GyroscopeSettings = 0b10001000; // 1.66 kHz, +- 1000 degrees per second, default resolution, 0
//     // constexpr int GyroscopeSettings = 0b00111000; // 52 Hz, +- 1000 degrees per second, default resolution, 0

//     std::cout << "Setting Gyroscope Control (CTRL2_G) to: " << std::bitset<8>{GyroscopeSettings} << std::endl;
//     if (wiringPiI2CWriteReg8(fileDescriptor, CTRL2_G, GyroscopeSettings) != WIRING_PI_SUCCESS)
//     {
//         std::cout << "Error: " << errno << std::endl;
//         return false;
//     }
//     std::bitset<8> gyroscopeControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL2_G)};
//     std::cout << "CTRL2_G: "
//               << gyroscopeControlResponse
//               << std::endl;

//     // 6: IF_INC.                   Register address automatically during a multiple byte access with a serial interface, Allows burst reads
//     constexpr std::uint8_t ControlSettings = 0b00000100;

//     std::cout << "Setting Control Control (CTRL3_C) to: " << std::bitset<8>{ControlSettings} << std::endl;
//     if (wiringPiI2CWriteReg8(fileDescriptor, CTRL3_C, ControlSettings) != WIRING_PI_SUCCESS)
//     {
//         std::cout << "Error: " << errno << std::endl;
//         return false;
//     }
//     std::bitset<8> controlControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL3_C)};
//     std::cout << "CTRL3_C: "
//               << controlControlResponse
//               << std::endl;

//     return true;
// }

// constexpr std::uint8_t imuRawBufferSize = 14;
// std::uint8_t imuRawBuffer[imuRawBufferSize];

// constexpr std::uint8_t temperatureStartIndex = 0;
// std::int16_t temperatureRaw;
// float temperature;

// constexpr std::uint8_t gyroscopeAxisCount = 3;
// constexpr std::uint8_t gyroscopeStartIndex = 2;
// std::int16_t gyroscopeRaw[gyroscopeAxisCount];
// float gyroscope[gyroscopeAxisCount];

// constexpr std::uint8_t accelerometerAxisCount = 3;
// constexpr std::uint8_t accelerometerStartIndex = 8;
// std::int16_t accelerometerRaw[accelerometerAxisCount];
// float accelerometer[accelerometerAxisCount];

// bool read_imu(int fileDescriptor)
// {
//     if (wiringPiI2CReadBlockData(fileDescriptor, OUT_TEMP_L, imuRawBuffer, imuRawBufferSize) != imuRawBufferSize)
//     {
//         std::cout << "Error: " << errno << std::endl;
//         return false;
//     }

//     temperatureRaw = static_cast<std::int16_t>(imuRawBuffer[temperatureStartIndex + 1] << 8 | imuRawBuffer[temperatureStartIndex + 0]); // temperature

//     gyroscopeRaw[0] = static_cast<std::int16_t>(imuRawBuffer[gyroscopeStartIndex + 1] << 8 | imuRawBuffer[gyroscopeStartIndex + 0]); // x roll
//     gyroscopeRaw[1] = static_cast<std::int16_t>(imuRawBuffer[gyroscopeStartIndex + 3] << 8 | imuRawBuffer[gyroscopeStartIndex + 2]); // y pitch
//     gyroscopeRaw[2] = static_cast<std::int16_t>(imuRawBuffer[gyroscopeStartIndex + 5] << 8 | imuRawBuffer[gyroscopeStartIndex + 4]); // z yaw
//     // gyroscopeRaw[0] = wiringPiI2CReadReg16(fileDescriptor, OUTX_L_G); // static_cast<std::uint16_t>(imuRawBuffer[1] << 8 | imuRawBuffer[0]); // x roll
//     // gyroscopeRaw[1] = wiringPiI2CReadReg16(fileDescriptor, OUTY_L_G); // static_cast<std::uint16_t>(imuRawBuffer[3] << 8 | imuRawBuffer[2]); // y pitch
//     // gyroscopeRaw[2] = wiringPiI2CReadReg16(fileDescriptor, OUTZ_L_G); // static_cast<std::uint16_t>(imuRawBuffer[5] << 8 | imuRawBuffer[4]); // z yaw

//     accelerometerRaw[0] = static_cast<std::int16_t>(imuRawBuffer[accelerometerStartIndex + 1] << 8 | imuRawBuffer[accelerometerStartIndex + 0]); // x roll
//     accelerometerRaw[1] = static_cast<std::int16_t>(imuRawBuffer[accelerometerStartIndex + 3] << 8 | imuRawBuffer[accelerometerStartIndex + 2]); // y pitch
//     accelerometerRaw[2] = static_cast<std::int16_t>(imuRawBuffer[accelerometerStartIndex + 5] << 8 | imuRawBuffer[accelerometerStartIndex + 4]); // z yaw
//     // accelerometerRaw[0] = wiringPiI2CReadReg16(fileDescriptor, OUTX_L_A); // static_cast<std::uint16_t>(imuRawBuffer[7] << 8 | imuRawBuffer[6]);   // x roll
//     // accelerometerRaw[1] = wiringPiI2CReadReg16(fileDescriptor, OUTY_L_A); // static_cast<std::uint16_t>(imuRawBuffer[9] << 8 | imuRawBuffer[8]);   // y pitch
//     // accelerometerRaw[2] = wiringPiI2CReadReg16(fileDescriptor, OUTZ_L_A); // static_cast<std::uint16_t>(imuRawBuffer[11] << 8 | imuRawBuffer[10]); // z yaw

//     temperature = static_cast<std::float_t>(temperatureRaw) / 256.f + 25.f;

//     gyroscope[0] = gyroscopeRaw[0] * 35.f / 1000.f; // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps
//     gyroscope[1] = gyroscopeRaw[1] * 35.f / 1000.f; // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps
//     gyroscope[2] = gyroscopeRaw[2] * 35.f / 1000.f; // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps

//     accelerometer[0] = accelerometerRaw[0] * .244f / 1000.f; // [LSB] * [mg/LSB] = mg, mg / 1000 = g, 1g = 9.8 m/s ^ 2
//     accelerometer[1] = accelerometerRaw[1] * .244f / 1000.f; // [LSB] * [mg/LSB] = mg, mg / 1000 = g
//     accelerometer[2] = accelerometerRaw[2] * .244f / 1000.f; // [LSB] * [mg/LSB] = mg, mg / 1000 = g

//     std::cout
//         << std::dec
//         << "Temperature: " << temperature
//         << std::endl;
//     std::cout
//         << "Gx: " << gyroscope[0]
//         << std::endl;
//     std::cout
//         << "Cy: " << gyroscope[1]
//         << std::endl;
//     std::cout
//         << "Cz: " << gyroscope[2]
//         << std::endl;
//     std::cout
//         << "Ax: " << accelerometer[0]
//         << std::endl;
//     std::cout
//         << "Ay: " << accelerometer[1]
//         << std::endl;
//     std::cout
//         << "Az: " << accelerometer[2]
//         << std::endl;

//     return true;
// }

int main(int, char **)
{
    I2C::IMU<IMU::LSM6DSOX, I2C::WiringPi> imu;
    imu.initialize();

    imu.setOutputDataRate(IMU::LSM6DSOX::ODR::HZ52);
    imu.setAccelerometerFullScale(IMU::LSM6DSOX::FS::G8);
    imu.setAccelerometerHighResolution(IMU::LSM6DSOX::LPF2::OFF);
    imu.setGyroscopeFullScale(IMU::LSM6DSOX::FS::DPS1000);

    // imu.enableZTapDirection(
    //     IMU::LSM6DSOX::Tap::Z_ENABLE
    // );
    // imu.setZTapThreshold(
    //     0x08
    // );
    // imu.set<IMU::LSM6DSOX::Accelerometer>(
    //     IMU::LSM6DSOX::ODR::HZ52 | IMU::LSM6DSOX::FS::G8 | IMU::LSM6DSOX::LPF2::OFF
    // ); // 0b10001100
    // imu.set<IMU::LSM6DSOX::Gyroscope>(
    //     IMU::LSM6DSOX::ODR::HZ52 | IMU::LSM6DSOX::FS::DPS1000
    // ); // 0b10001000
    // imu.set<IMU::LSM6DSOX::TapDetection>(
    //     IMU::LSM6DSOX::Tap::X_ENABLE
    // );
    // imu.config<IMU::LSM6DSOX::TapConfig1>(
    //     0x00011111
    // );
    // imu.config<IMU::LSM6DSOX::TapConfig2>(
    //     0x10000000
    // );

    I2C::InertiaMeasurements measurements;
    I2C::TapEvents tapEvents;

    while (true)
    {
        imu.readAll(measurements);

        std::cout
            << std::dec
            << "Temperature: " << measurements.temperature
            << std::endl;
        std::cout
            << "Gx: " << measurements.gyroscope.x
            << std::endl;
        std::cout
            << "Gy: " << measurements.gyroscope.y
            << std::endl;
        std::cout
            << "Gz: " << measurements.gyroscope.z
            << std::endl;
        std::cout
            << "Ax: " << measurements.accelerometer.x
            << std::endl;
        std::cout
            << "Ay: " << measurements.accelerometer.y
            << std::endl;
        std::cout
            << "Az: " << measurements.accelerometer.z
            << std::endl;

        // imu.detectTapEvents(tapEvents);

        std::this_thread::sleep_for(std::chrono::milliseconds(17)); // +- 60hertz
    }
}