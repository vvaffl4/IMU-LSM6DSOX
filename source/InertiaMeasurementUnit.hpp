#pragma once

#include <bitset>
#include <iostream>
#include <cstdint>
#include <cmath>
#include <wiringPiI2C.h>

#include "Types.hpp"

namespace IMU
{
  struct LSM6DSOX
  {
    static constexpr std::uint8_t deviceAddress = 0x6A; // 1101010 - 7 bit
    static constexpr std::uint8_t whoAmI = 0x0F;        // 00001111
    static constexpr std::uint8_t whoAmIResponse = 0x6C;

    // CTRL6_C
    // CTRL7_G

    // Data registers
    static constexpr std::uint8_t Temperature = 0x20;

    static constexpr std::uint8_t WakeUpDetection = 0x1B;
    static constexpr std::uint8_t TapEvents = 0x1C;
    static constexpr std::uint8_t ScreenRotationDetection = 0x1D;

    struct Config
    {
      // Control registers
      // 1 - 4: ODR_XL3 - ODR_XL0.    Report Hertz
      // 5 - 6: FS1_XL - FS0_XL.      Full-scale selection, Range of accelerometer, how many g's is detected
      // 7    : LPF2_XL_END.          Resolution selection
      // 8    : 0
      static constexpr std::uint8_t Accelerometer = 0x10; // CTRL1_XL, Accelerometer control (ODR, full-scale, bandwidth)
      typedef struct
      {
        uint8_t highResolution : 2;
        uint8_t fullScale : 2;
        uint8_t outputDataRate : 4;
      } AccelerometerRegister;

      // 1 - 4: ODR_G3 - ODR_G0.      Report Hertz
      // 5 - 6: FS1_G - FS0_G.        Full-scale selection, Range of gyroscope,
      // 7    : FS_125.               Full-scale selection, Smallest range.
      // 8    : 0
      static constexpr std::uint8_t Gyroscope = 0x11; // CTRL2_G, Gyroscope control (ODR, full-scale)
      typedef struct
      {
        // uint8_t notUsed01 : 1;
        uint8_t fullScale : 4; /* fs_125 + fs_g */
        uint8_t outputDataRate : 4;
      } GyroscopeRegister;

      static constexpr std::uint8_t TapDetection = 0x56; // TAP_CFG0
      typedef struct
      {
        std::uint8_t latchedInterrupt : 1;
        std::uint8_t tapZEnable : 1;
        std::uint8_t tapYEnable : 1;
        std::uint8_t tapXEnable : 1;
        std::uint8_t slopeFDS : 1;
        std::uint8_t sleepStatusOnInterupt : 1; /* fs_125 + fs_g */
        std::uint8_t interruptSignalClearOnRead : 2;
      } TapConfigRegister0;

      static constexpr std::uint8_t TapConfig1 = 0x57;
      static constexpr std::uint8_t TapConfig2 = 0x58;
      static constexpr std::uint8_t AccelerometerODR = 0x01;
      static constexpr std::uint8_t TAP_THS_6D = 0x59;
      typedef struct
      {
        std::uint8_t tresholdZTap : 5;
        std::uint8_t treshold4D_6D : 2;
        std::uint8_t orientation4DEnable : 1;
      } TAP_THS_6D_Register;
    };

    // Output Data Rate
    struct ODR
    {
      static constexpr std::uint8_t HZ1_6 = 0b1011;
      static constexpr std::uint8_t HZ12_5 = 0b0001;
      static constexpr std::uint8_t HZ26 = 0b0010;
      static constexpr std::uint8_t HZ52 = 0b0011;
      static constexpr std::uint8_t HZ104 = 0b0100;
      static constexpr std::uint8_t HZ208 = 0b0101;
      static constexpr std::uint8_t HZ416 = 0b0110;
      static constexpr std::uint8_t HZ833 = 0b0111;
      static constexpr std::uint8_t HZ1660 = 0b1000;
      static constexpr std::uint8_t HZ3330 = 0b1001;
      static constexpr std::uint8_t HZ6660 = 0b1010;
    };

    // Full-scale
    struct FS
    {
      // Accelerometer g's (1g = 9.8 m/s ^ 2)
      static constexpr std::uint8_t G2 = 0b00;
      static constexpr std::uint8_t G16 = 0b01;
      static constexpr std::uint8_t G4 = 0b10;
      static constexpr std::uint8_t G8 = 0b11;

      // Gyroscope degrees per second
      static constexpr std::uint8_t DPS125 = 0b0010;
      static constexpr std::uint8_t DPS250 = 0b0000;
      static constexpr std::uint8_t DPS500 = 0b0100;
      static constexpr std::uint8_t DPS1000 = 0b1000;
      static constexpr std::uint8_t DPS2000 = 0b1100;
    };

    struct LPF2
    {
      static constexpr std::uint8_t OFF = 0x00;
      static constexpr std::uint8_t ON = 0x10;
    };

    struct Tap
    {
      static constexpr std::uint8_t X_ENABLE = 0b1;
      static constexpr std::uint8_t Y_ENABLE = 0b1;
      static constexpr std::uint8_t Z_ENABLE = 0b1;
    };

    static constexpr std::uint8_t CommonControl = 0x12; // CTRL3_C, Common control (BDU, IF_INC, reset, etc.)

    struct Units
    {
      // MilliDegrees Per Second / Least Significant Bit / 1000 MDPS = Degrees Per Second
      static constexpr std::float_t UnitDPS125 = 4.375f / 1000.f;
      static constexpr std::float_t UnitDPS250 = 8.75f / 1000.f;
      static constexpr std::float_t UnitDPS500 = 17.5f / 1000.f;
      static constexpr std::float_t UnitDPS1000 = 35.f / 1000.f;
      static constexpr std::float_t UnitDPS2000 = 70.f / 1000.f;

      static constexpr std::float_t UnitG2 = .061f / 1000.f;
      static constexpr std::float_t UnitG4 = .122f / 1000.f;
      static constexpr std::float_t UnitG8 = .244f / 1000.f;
      static constexpr std::float_t UnitG16 = .488f / 1000.f;
    };
  };

  // template<IMU::LSM6DSOX::Accelerometer>
  // template bool LSM6DSOX::config<LSM6DSOX::Accelerometer>(const std::uint8_t setting);
}

namespace I2C
{

  // constexpr std::uint8_t DEVICE_ID = 0x6A; // 1101010 - 7 bit

  // // Identification register (should return 0x6C for LSM6DSOX)
  // constexpr std::uint8_t WHO_AM_I = 0x0F; // 00001111
  // constexpr std::uint8_t WHO_AM_I_RESPONSE = 0x6C;

  // Gyroscope output registers (Low and high bytes for each axis)
  constexpr std::uint8_t OUT_TEMP_L = 0x20; // Temperature low byte
  constexpr std::uint8_t OUTX_L_G = 0x22;   // Gyro X-axis low byte
  constexpr std::uint8_t OUTY_L_G = 0x24;   // Gyro Y-axis low byte
  constexpr std::uint8_t OUTZ_L_G = 0x26;   // Gyro Z-axis low byte

  constexpr std::uint8_t OUTX_L_A = 0x28; // Gyro X-axis low byte
  constexpr std::uint8_t OUTY_L_A = 0x2A; // Gyro Y-axis low byte
  constexpr std::uint8_t OUTZ_L_A = 0x2C; // Gyro Z-axis low byte

  constexpr std::uint8_t WIRING_PI_SUCCESS = 0;

  struct WiringPi
  {
    inline static std::int32_t initialize(In<std::uint8_t> deviceAddress)
    {
      return wiringPiI2CSetup(deviceAddress);
    }

    inline static bool registryWrite(In<std::int32_t> fileDescriptor, In<std::uint8_t> address, In<std::uint8_t *> value)
    {
      return wiringPiI2CWriteReg8(fileDescriptor, address, *value) != WIRING_PI_SUCCESS;
    }

    inline static void registryRead(In<std::int32_t> fileDescriptor, In<std::uint8_t> address, Out<std::uint8_t *> valueOut)
    {
      *valueOut = static_cast<std::uint8_t>(wiringPiI2CReadReg8(fileDescriptor, address));
    }

    inline static std::int32_t registryReadBurst(In<std::int32_t> fileDescriptor, In<std::uint8_t> address, Out<std::uint8_t *> buffer, In<std::uint8_t> size)
    {
      return wiringPiI2CReadBlockData(fileDescriptor, address, buffer, size);
    }
  };

  struct InertiaMeasurements
  {
    struct Gyroscope
    {
      float x;
      float y;
      float z;
    };

    struct Accelerometer
    {
      float x;
      float y;
      float z;
    };

    float temperature;
    Gyroscope gyroscope;
    Accelerometer accelerometer;
  };

  struct TapEvents
  {
    bool x;
    bool y;
    bool z;
    bool positive;
    bool doubleTap;
  };

  // Inertia Measurement Unit
  template <typename IMUType, typename I2CLibrary>
  class IMU
  {
  public:
    enum class Result : std::uint8_t
    {
      FailedInitializing,
      FailedConfiguration,
      FailedConfiguringAccelerometer,
      FailedConfiguringGyroscope,
      FailedRead,
      Failed,
      Success,
      SucceededInitializing,
      SucceededConfiguration,
      SucceededConfiguringAccelerometer,
      SucceededConfiguringGyroscope,
      SucceededConfiguringTapDetection,
      SucceededRead
    };

    IMU()
        : fileDescriptor(-1), gyroscopeUnit(8.75f)
    {
    }

    ~IMU()
    {
      if (this->fileDescriptor != -1)
      {
        std::cout << "Resetting sensor" << std::endl;

        // this->set<IMUType::Accelerometer>(0b00000000);
        // this->set<IMUType::Gyroscope>(0b00000000);
      }
    }

    inline Result initialize()
    {
      this->fileDescriptor = I2CLibrary::initialize(IMUType::deviceAddress);

      if (this->fileDescriptor == -1)
      {
        std::cout << "Failed to init I2C communication.\n";
        return Result::FailedInitializing;
      }
      std::cout << "I2C communication successfully setup.\n";

      std::uint8_t whoAmIResponse{0};
      I2CLibrary::registryRead(this->fileDescriptor, IMUType::whoAmI, &whoAmIResponse);
      if (whoAmIResponse != IMUType::whoAmIResponse)
      {
        std::cout << "Device address has different sensor with response code: " << whoAmIResponse << std::endl;
        return Result::FailedInitializing;
      }

      std::cout << "Found LSM6DSOX" << std::endl;

      // 6: IF_INC.                   Register address automatically during a multiple byte access with a serial interface, Allows burst reads
      constexpr std::uint8_t ControlSettings = 0b00000100;

      std::cout << "Setting Control Control (CTRL3_C) to: " << std::bitset<8>{ControlSettings} << std::endl;
      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::CommonControl,
              &ControlSettings))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedInitializing;
      }
      std::uint8_t controlControlResponse{0};
      I2CLibrary::registryRead(this->fileDescriptor, IMUType::CommonControl, &controlControlResponse);
      std::cout << "CTRL3_C: "
                << std::bitset<8>{controlControlResponse}
                << std::endl;

      std::cout << "Enabled burst reads" << std::endl;
      return Result::SucceededInitializing;
    }

    inline Result setOutputDataRate(In<std::uint8_t> outputDataRate)
    {
      // Accelerometer
      typename IMUType::Config::AccelerometerRegister accelerometerRegister{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::Accelerometer,
          reinterpret_cast<std::uint8_t *>(&accelerometerRegister));

      accelerometerRegister.outputDataRate = outputDataRate;

      std::cout << "Setting Accelerometer byte: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&accelerometerRegister)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::Accelerometer,
              reinterpret_cast<const std::uint8_t *>(&accelerometerRegister)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      // Gyroscope
      typename IMUType::Config::GyroscopeRegister gyroscopeRegister{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::Gyroscope,
          reinterpret_cast<std::uint8_t *>(&gyroscopeRegister));

      gyroscopeRegister.outputDataRate = outputDataRate;

      std::cout << "Setting Gyroscope byte: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&gyroscopeRegister)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::Gyroscope,
              reinterpret_cast<const std::uint8_t *>(&gyroscopeRegister)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      return Result::SucceededConfiguration;
    }

    inline Result setAccelerometerFullScale(In<std::uint8_t> fullScale)
    {
      // Accelerometer
      typename IMUType::Config::AccelerometerRegister accelerometerRegister{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::Accelerometer,
          reinterpret_cast<std::uint8_t *>(&accelerometerRegister));

      accelerometerRegister.fullScale = fullScale;
      switch (fullScale)
      { // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps
      case IMUType::FS::G2:
        this->accelerometerUnit = IMUType::Units::UnitG2;
        break;
      case IMUType::FS::G4:
        this->accelerometerUnit = IMUType::Units::UnitG4;
        break;
      case IMUType::FS::G8:
        this->accelerometerUnit = IMUType::Units::UnitG8;
        break;
      case IMUType::FS::G16:
        this->accelerometerUnit = IMUType::Units::UnitG16;
        break;
      default:
        return Result::FailedConfiguringAccelerometer;
      }

      std::cout << "Setting Accelerometer byte: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&accelerometerRegister)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::Accelerometer,
              reinterpret_cast<const std::uint8_t *>(&accelerometerRegister)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguringAccelerometer;
      }

      return Result::SucceededConfiguringAccelerometer;
    }

    inline Result setGyroscopeFullScale(In<std::uint8_t> fullScale)
    {
      // Gyroscope
      typename IMUType::Config::GyroscopeRegister gyroscopeRegister{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::Gyroscope,
          reinterpret_cast<std::uint8_t *>(&gyroscopeRegister));

      gyroscopeRegister.fullScale = fullScale;
      switch (fullScale)
      { // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps
      case IMUType::FS::DPS125:
        this->gyroscopeUnit = IMUType::Units::UnitDPS125;
        break;
      case IMUType::FS::DPS250:
        this->gyroscopeUnit = IMUType::Units::UnitDPS250;
        break;
      case IMUType::FS::DPS500:
        this->gyroscopeUnit = IMUType::Units::UnitDPS500;
        break;
      case IMUType::FS::DPS1000:
        this->gyroscopeUnit = IMUType::Units::UnitDPS1000;
        break;
      case IMUType::FS::DPS2000:
        this->gyroscopeUnit = IMUType::Units::UnitDPS2000;
        break;
      default:
        return Result::FailedConfiguringGyroscope;
      }

      std::cout << "Setting Gyroscope byte: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&gyroscopeRegister)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::Gyroscope,
              reinterpret_cast<const std::uint8_t *>(&gyroscopeRegister)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguringGyroscope;
      }

      return Result::SucceededConfiguringGyroscope;
    }

    inline Result setAccelerometerHighResolution(In<std::uint8_t> highResolution)
    {
      // Accelerometer
      typename IMUType::Config::AccelerometerRegister accelerometerRegister{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::Accelerometer,
          reinterpret_cast<std::uint8_t *>(&accelerometerRegister));

      accelerometerRegister.highResolution = highResolution;
      std::cout << "Setting Accelerometer byte: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&accelerometerRegister)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::Accelerometer,
              reinterpret_cast<const std::uint8_t *>(&accelerometerRegister)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      return Result::SucceededConfiguringAccelerometer;
    }

    inline Result enableXTapDirection(In<std::uint8_t> enable)
    {
      // Accelerometer
      typename IMUType::Config::TapConfigRegister0 tapConfigRegister0{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::TapDetection,
          reinterpret_cast<std::uint8_t *>(&tapConfigRegister0));

      tapConfigRegister0.tapXEnable = enable;
      std::cout << "TapConfigRegister0: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&tapConfigRegister0)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::TapDetection,
              reinterpret_cast<const std::uint8_t *>(&tapConfigRegister0)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      return Result::SucceededConfiguringTapDetection;
    }

    inline Result enableYTapDirection(In<std::uint8_t> enable)
    {
      // Accelerometer
      typename IMUType::Config::TapConfigRegister0 tapConfigRegister0{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::TapDetection,
          reinterpret_cast<std::uint8_t *>(&tapConfigRegister0));

      tapConfigRegister0.tapYEnable = enable;
      std::cout << "TapConfigRegister0: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&tapConfigRegister0)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::TapDetection,
              reinterpret_cast<const std::uint8_t *>(&tapConfigRegister0)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      return Result::SucceededConfiguringTapDetection;
    }

    inline Result enableZTapDirection(In<std::uint8_t> enable)
    {
      // Accelerometer
      typename IMUType::Config::TapConfigRegister0 tapConfigRegister0{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::TapDetection,
          reinterpret_cast<std::uint8_t *>(&tapConfigRegister0));

      tapConfigRegister0.tapZEnable = enable;
      std::cout << "TapConfigRegister0: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&tapConfigRegister0)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::TapDetection,
              reinterpret_cast<const std::uint8_t *>(&tapConfigRegister0)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      return Result::SucceededConfiguringTapDetection;
    }

    inline Result setZTapThreshold(In<std::uint8_t> threshold)
    {
      // Accelerometer
      typename IMUType::Config::TAP_THS_6D_Register tapTreshold6DRegister{0};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::Config::TapDetection,
          reinterpret_cast<std::uint8_t *>(&tapTreshold6DRegister));

      tapTreshold6DRegister.tresholdZTap = threshold;
      std::cout << "TapConfigRegister0: " << std::bitset<8>{*reinterpret_cast<const std::uint8_t *>(&tapTreshold6DRegister)} << std::endl;

      if (I2CLibrary::registryWrite(
              this->fileDescriptor,
              IMUType::Config::TapDetection,
              reinterpret_cast<const std::uint8_t *>(&tapTreshold6DRegister)))
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedConfiguration;
      }

      return Result::SucceededConfiguringTapDetection;
    }
    // template <std::uint8_t ControlAddress>
    // inline Result set(const std::uint8_t settings)
    // {
    //   // std::cout << "Setting Gyroscope Control (CTRL2_G) to: " << std::bitset<8>{settings} << std::endl;
    //   if (I2CLibrary::registryWrite(
    //           this->fileDescriptor,
    //           ControlAddress,
    //           settings))
    //   {
    //     std::cout << "Error: " << errno << std::endl;
    //     return Result::FailedConfiguration;
    //   }

    //   std::uint8_t controlResponse{0};
    //   I2CLibrary::registryRead(
    //       this->fileDescriptor,
    //       ControlAddress,
    //       controlResponse);
    //   if (settings != controlResponse)
    //   {
    //     std::cout << "Error: " << "Received settings values do not equal set settings values" << std::endl;
    //     return Result::FailedConfiguration;
    //   }

    // std::bitset<8> gyroscopeControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL2_G)};
    // std::cout << "CTRL2_G: "
    //           << std::bitset<8>{gyroscopeControlResponse}
    //           << std::endl;

    //   return Result::SucceededConfiguration;
    // }

    // inline Result configGyroscope(const std::uint8_t settings)
    // {
    //   // 1 - 4: ODR_G3 - ODR_G0.      Report Hertz
    //   // 5 - 6: FS1_G - FS0_G.        Full-scale selection, Range of gyroscope,
    //   // 7    : FS_25.                Resolution selection
    //   // 8    : 0
    //   // constexpr std::uint8_t GyroscopeSettings = 0b10001000; // 1.66 kHz, +- 1000 degrees per second, default resolution, 0
    //   // constexpr int GyroscopeSettings = 0b00111000; // 52 Hz, +- 1000 degrees per second, default resolution, 0

    //   std::cout << "Setting Gyroscope Control (CTRL2_G) to: " << std::bitset<8>{settings} << std::endl;
    //   if (I2CLibrary::registryWrite(
    //           this->fileDescriptor,
    //           IMUType::Gyroscope,
    //           settings))
    //   {
    //     std::cout << "Error: " << errno << std::endl;
    //     return Result::FailedConfiguringGyroscope;
    //   }

    //   std::uint8_t gyroscopeControlResponse{0};
    //   I2CLibrary::registryRead(this->fileDescriptor, CTRL1_XL, gyroscopeControlResponse);
    //   // std::bitset<8> gyroscopeControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL2_G)};
    //   std::cout << "CTRL2_G: "
    //             << std::bitset<8>{gyroscopeControlResponse}
    //             << std::endl;

    //   return Result::SucceededConfiguringGyroscope;
    // }

    // inline Result configAccelerometer(const std::uint8_t settings)
    // {
    //   // 1 - 4: ODR_XL3 - ODR_XL0.    Report Hertz
    //   // 5 - 6: FS1_XL - FS0_XL.      Full-scale selection, Range of accelerometer, how many g's is detected
    //   // 7    : LPF2_XL_END.          Resolution selection
    //   // 8    : 0
    //   // constexpr std::uint8_t AccelerometerSettings = 0b10001100; // 1.66 kHz, +-8g, default resolution, 0
    //   // constexpr int AccelerometerSettings = 0b00111100; // 52 Hz, +-8g, default resolution, 0

    //   std::cout << "Setting Accelerometer Control (CTRL1_XL) to: " << std::bitset<8>{settings} << std::endl;
    //   if (I2CLibrary::registryWrite(
    //           this->fileDescriptor,
    //           IMUType::Accelerometer,
    //           settings))
    //   {
    //     std::cout << "Error: " << errno << std::endl;
    //     return Result::FailedConfiguringAccelerometer;
    //   }

    //   std::uint8_t accelerometerControlResponse{0u};
    //   I2CLibrary::registryRead(this->fileDescriptor, CTRL1_XL, accelerometerControlResponse);
    //   // accelerometerControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL1_XL)};
    //   std::cout << "CTRL1_XL: "
    //             << std::bitset<8>{accelerometerControlResponse}
    //             << std::endl;

    //   return Result::SucceededConfiguringAccelerometer;
    // }

    inline Result readAll(Out<InertiaMeasurements> measurementsOut)
    {
      constexpr std::uint8_t ImuRawBufferSize = 14;
      std::uint8_t imuRawBuffer[ImuRawBufferSize];

      constexpr std::uint8_t TemperatureStartIndex = 0;
      constexpr std::uint8_t GyroscopeStartIndex = 2;
      constexpr std::uint8_t AccelerometerStartIndex = 8;

      if (I2CLibrary::registryReadBurst(
              this->fileDescriptor,
              OUT_TEMP_L,
              imuRawBuffer,
              ImuRawBufferSize) != ImuRawBufferSize)
      {
        std::cout << "Error: " << errno << std::endl;
        return Result::FailedRead;
      }

      measurementsOut.temperature =
          static_cast<std::int16_t>(imuRawBuffer[TemperatureStartIndex + 1] << 8 | imuRawBuffer[TemperatureStartIndex + 0]) / 256.f + 25.f;

      measurementsOut.gyroscope.x =
          static_cast<std::int16_t>(imuRawBuffer[GyroscopeStartIndex + 1] << 8 | imuRawBuffer[GyroscopeStartIndex + 0]) * this->gyroscopeUnit; // / 1000.f; // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps
      measurementsOut.gyroscope.y =
          static_cast<std::int16_t>(imuRawBuffer[GyroscopeStartIndex + 3] << 8 | imuRawBuffer[GyroscopeStartIndex + 2]) * this->gyroscopeUnit; // / 1000.f; // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps
      measurementsOut.gyroscope.z =
          static_cast<std::int16_t>(imuRawBuffer[GyroscopeStartIndex + 5] << 8 | imuRawBuffer[GyroscopeStartIndex + 4]) * this->gyroscopeUnit; // / 1000.f; // [LSB] * [mdps/LSB] = mdps, mdps / 1000 = dps

      measurementsOut.accelerometer.x =
          static_cast<std::int16_t>(imuRawBuffer[AccelerometerStartIndex + 1] << 8 | imuRawBuffer[AccelerometerStartIndex + 0]) * this->accelerometerUnit; // [LSB] * [mg/LSB] = mg, mg / 1000 = g, 1g = 9.8 m/s ^ 2
      measurementsOut.accelerometer.y =
          static_cast<std::int16_t>(imuRawBuffer[AccelerometerStartIndex + 3] << 8 | imuRawBuffer[AccelerometerStartIndex + 2]) * this->accelerometerUnit; // [LSB] * [mg/LSB] = mg, mg / 1000 = g
      measurementsOut.accelerometer.z =
          static_cast<std::int16_t>(imuRawBuffer[AccelerometerStartIndex + 5] << 8 | imuRawBuffer[AccelerometerStartIndex + 4]) * this->accelerometerUnit; // [LSB] * [mg/LSB] = mg, mg / 1000 = g

      return Result::SucceededRead;
    };

    inline Result detectTapEvents(Out<TapEvents> tapEventsOut)
    {
      std::uint8_t tapEventsResponse{0u};
      I2CLibrary::registryRead(
          this->fileDescriptor,
          IMUType::TapEvents,
          &tapEventsResponse);
      // accelerometerControlResponse{wiringPiI2CReadReg8(fileDescriptor, CTRL1_XL)};
      std::cout << "Tap: "
                << std::bitset<8>{tapEventsResponse}
                << std::endl;

      if (tapEventsResponse & 0x01000000 > 0)
      {
        std::cout << "Tap Event" << std::endl;
      }

      return Result::SucceededRead;
    }

  private:
    std::int32_t fileDescriptor;
    std::float_t accelerometerUnit;
    std::float_t gyroscopeUnit;
  };
}