/******************************************************************************
 * @brief RoveComm Manifest
 *
 *        NOTICE! This file is auto generated and will be overwritten if edited
 *                and committed. To make changes edit the manifest.json file or
 *                edit parser.py if it is a formatting issue.
 *
 * @file RoveCommManifest.h
 * @author Missouri S&T - Mars Rover Design Team
 * @date 2026-12-30
 *
 * @copyright Copyright Mars Rover Design Team 2026 - All Rights Reserved
 ******************************************************************************/

#ifndef MANIFEST_H
#define MANIFEST_H

#include <algorithm>
#include <charconv>
#include <stdexcept>
#include <stdint.h>
#include <string>
#include <vector>

namespace manifest
{
    /******************************************************************************
     * @brief Enumeration of Data Types to be used in RoveComm
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    enum DataTypes
    {
        INT8_T,
        UINT8_T,
        INT16_T,
        UINT16_T,
        INT32_T,
        UINT32_T,
        FLOAT_T,
        DOUBLE_T,
        CHAR
    };

    /******************************************************************************
     * @brief Allows constraining templates to only RoveComm supported types
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    template<typename T>
    concept RoveCommType =
        std::same_as<T, int8_t> || std::same_as<T, uint8_t> || std::same_as<T, int16_t> || std::same_as<T, uint16_t> || std::same_as<T, int32_t> || std::same_as<T, uint32_t> || std::same_as<T, float> || std::same_as<T, double> || std::same_as<T, char>;

    /******************************************************************************
     * @brief IP Address Object for RoveComm. Default is 0.0.0.0
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    struct AddressEntry
    {
        public:
            int FIRST_OCTET{};
            int SECOND_OCTET{};
            int THIRD_OCTET{};
            int FOURTH_OCTET{};

            constexpr AddressEntry() noexcept = default;

            constexpr AddressEntry(int first, int second, int third, int fourth) noexcept :
                FIRST_OCTET(first), SECOND_OCTET(second), THIRD_OCTET(third), FOURTH_OCTET(fourth)
            {}

            template<std::convertible_to<std::string_view> T>
            AddressEntry(T tIP)
            {
                std::string_view svIP{tIP};
                size_t pos1 = svIP.find('.');
                size_t pos2 = svIP.find('.', pos1 + 1);
                size_t pos3 = svIP.find('.', pos2 + 1);
                std::from_chars(svIP.data(), svIP.data() + pos1, FIRST_OCTET);
                std::from_chars(svIP.data() + pos1 + 1, svIP.data() + pos2, SECOND_OCTET);
                std::from_chars(svIP.data() + pos2 + 1, svIP.data() + pos3, THIRD_OCTET);
                std::from_chars(svIP.data() + pos3 + 1, svIP.data() + svIP.size(), FOURTH_OCTET);
            }

            // clang-format off
            constexpr auto operator<=> (const AddressEntry&) const = default;
            // clang-format on

            std::string IP_STR() const
            {
                return std::to_string(FIRST_OCTET) + "." + std::to_string(SECOND_OCTET) + "." + std::to_string(THIRD_OCTET) + "." + std::to_string(FOURTH_OCTET);
            }
    };

    /******************************************************************************
     * @brief Manifest Entry Object for RoveComm.
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    struct ManifestEntry
    {
        public:
            int DATA_ID;
            int DATA_COUNT;
            DataTypes DATA_TYPE;
    };

    /******************************************************************************
     * @brief Board ID Enumeration for RoveComm.
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    enum class BoardID
    {
        BRIDGE1 = 1,
        BRIDGE2 = 2,
        CORE = 3,
        PMS = 4,
        DRIVE = 6,
        SIGNALSTACK = 7,
        ARM = 8,
        SCIENCE = 9,
        AUTONOMY = 11,
        CAMERA1 = 12,
        CAMERA2 = 13,
        CAMERASERVER = 14,
        ROVESOSIMULATOR = 18,
    };

    /******************************************************************************
     * @brief Board Entry Object for RoveComm.
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    struct BoardEntry
    {
        public:
            BoardID BOARD_ID;
            AddressEntry ADDRESS;
            std::vector<ManifestEntry> COMMANDS, TELEMETRY, ERRORS;
    };

    /******************************************************************************
     * @brief Bridge1 Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Bridge1
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 111};

        // Commands
        namespace Commands
        {
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry WATCHDOGMODE{1000, 1, DataTypes::UINT8_T};
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry DIAGNOSTICSMODE{1001, 1, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Core, PMS, Drive, Arm, Science] (ping time ms)
            constexpr ManifestEntry NODEPING{1100, 5, DataTypes::UINT8_T};
            // [Total, Core, PMS, Drive, Arm, Science]
            constexpr ManifestEntry DROPPEDPACKETS{1101, 6, DataTypes::UINT16_T};
            // [Bandwidth] (0 - 100) -> (0% - 100%)
            constexpr ManifestEntry CANBUSBANDWIDTH{1102, 1, DataTypes::FLOAT_T};
            // [Total, Core, PMS, Drive, Arm, Science]
            constexpr ManifestEntry RXCOUNT{1103, 6, DataTypes::UINT32_T};
            // [Total, Core, PMS, Drive, Arm, Science]
            constexpr ManifestEntry TXCOUNT{1104, 6, DataTypes::UINT32_T};
        }

        // Error
        namespace Errors
        {
            // [ErrorCode] (bitmasked error, LSB -> MSB)
            constexpr ManifestEntry CANBUSERROR{1200, 1, DataTypes::UINT16_T};
        }
        
        // Enums
        enum class CANBUSERRORCODE
        {
            NONE = 0,
            TIMEOUT = 1,
            NOT_INITIALIZED = 2,
            NOT_READY = 3,
            NOT_STARTED = 4,
            NOT_SUPPORTED = 5,
            PARAM = 6,
            PENDING = 7,
            RAM_ACCESS = 8,
            FIFO_EMPTY = 9,
            FIFO_FULL = 10
        }; 

    }    // namespace Bridge1

    /******************************************************************************
     * @brief Bridge2 Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Bridge2
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 112};

        // Commands
        namespace Commands
        {
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry WATCHDOGMODE{2000, 1, DataTypes::UINT8_T};
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry DIAGNOSTICSMODE{2001, 1, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Core, PMS, Drive, Arm, Science] (ping time ms)
            constexpr ManifestEntry NODEPING{2100, 5, DataTypes::UINT16_T};
            // [Total, Core, PMS, Drive, Arm, Science]
            constexpr ManifestEntry DROPPEDPACKETS{2101, 6, DataTypes::UINT32_T};
            // [Bandwidth] (0 - 100) -> (0% - 100%)
            constexpr ManifestEntry CANBUSBANDWIDTH{2102, 1, DataTypes::FLOAT_T};
            // [Total, Core, PMS, Drive, Arm, Science]
            constexpr ManifestEntry RXCOUNT{2103, 6, DataTypes::UINT32_T};
            // [Total, Core, PMS, Drive, Arm, Science]
            constexpr ManifestEntry TXCOUNT{2104, 6, DataTypes::UINT32_T};
        }

        // Error
        namespace Errors
        {
            // [ErrorCode] (bitmasked error, LSB -> MSB)
            constexpr ManifestEntry CANBUSERROR{2200, 1, DataTypes::UINT16_T};
        }
        
        // Enums
        enum class CANBUSERRORCODE
        {
            NONE = 0,
            TIMEOUT = 1,
            NOT_INITIALIZED = 2,
            NOT_READY = 3,
            NOT_STARTED = 4,
            NOT_SUPPORTED = 5,
            PARAM = 6,
            PENDING = 7,
            RAM_ACCESS = 8,
            FIFO_EMPTY = 9,
            FIFO_FULL = 10
        }; 

    }    // namespace Bridge2

    /******************************************************************************
     * @brief Core Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Core
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 110};

        // Commands
        namespace Commands
        {
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry WATCHDOGMODE{3000, 1, DataTypes::UINT8_T};
            // [LeftPan, LeftTilt, RightPan, RightTilt, BackPan, BackTilt] (deg)
            constexpr ManifestEntry GIMBALINCREMENT{3001, 6, DataTypes::INT8_T};
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry MASTSPEED{3002, 1, DataTypes::INT16_T};
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry WINCHSPEED{3003, 1, DataTypes::INT16_T};
            // [Position] (0 - 255)
            constexpr ManifestEntry GRIPPERSERVO{3004, 1, DataTypes::UINT8_T};
            // [Fan1, Fan2, Fan3] (0 - 255)
            constexpr ManifestEntry FANSPEED{3005, 3, DataTypes::UINT8_T};
            // [State] (Enum DisplayState)
            constexpr ManifestEntry BACKDISPLAYSTATE{3006, 1, DataTypes::UINT8_T};
            // [R, G, B] (brightness 0 - 255)
            constexpr ManifestEntry BACKRGB{3007, 3, DataTypes::UINT8_T};
            // [Color] (RGBA)
            constexpr ManifestEntry BACKIMAGE{3008, 256, DataTypes::UINT32_T};
            // [Message] (null terminated string)
            constexpr ManifestEntry BACKTEXT{3009, 256, DataTypes::CHAR};
            // [Mode] (Enum InternalLEDMode)
            constexpr ManifestEntry INTERNALMODE{3010, 1, DataTypes::UINT8_T};
            // [R, G, B] (brightness 0 - 255)
            constexpr ManifestEntry INTERNALRGB{3011, 3, DataTypes::UINT8_T};
            // [Color] (RGBA)
            constexpr ManifestEntry INTERNALIMAGE{3012, 256, DataTypes::UINT32_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [FanSpeed1, FanSpeed2, FanSpeed3, InternalTemperature] (rpm, rpm, rpm, C)
            constexpr ManifestEntry THERMAL{3100, 4, DataTypes::FLOAT_T};
            // [Mast, Winch] (A, A)
            constexpr ManifestEntry ACTUATIONMOTORCURRENT{3101, 2, DataTypes::FLOAT_T};
            // [Mast, Winch] (in, in)
            constexpr ManifestEntry ACTUATIONPOSITION{3102, 2, DataTypes::FLOAT_T};
            // [Mast+, Mast-, Winch+, Winch-] (bitmask triggered, LSB -> MSB)
            constexpr ManifestEntry ACTUATIONLIMITSWITCH{3103, 1, DataTypes::UINT8_T};
            // [LeftPan, LeftTilt, RightPan, RightTilt, BackPan, BackTilt] (0 - 360)
            constexpr ManifestEntry GIMBALPOSITION{3104, 6, DataTypes::UINT16_T};
            // [Mast, Winch] (ping time ms)
            constexpr ManifestEntry SMOCOPING{3105, 2, DataTypes::UINT16_T};
        }

        // Error
        namespace Errors
        {}
        
        // Enums
        enum class DISPLAYSTATE
        {
            TELEOP = 0,
            AUTONOMY = 1,
            REACHED_GOAL = 2
        }; 

        enum class INTERNALLEDMODE
        {
            OFF = 0,
            STATIC = 1,
            STROBE = 2,
            RAINBOW = 3,
            FADE = 4,
            FLASH = 5
        }; 

    }    // namespace Core

    /******************************************************************************
     * @brief PMS Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace PMS
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 102};

        // Commands
        namespace Commands
        {
            // Power off all systems except network (PMS will stay on)
            constexpr ManifestEntry ESTOP{4000, 0, DataTypes::UINT8_T};
            // Power off all systems including network, cannot recover without physical reboot (PMS will stay on)
            constexpr ManifestEntry SUICIDE{4001, 0, DataTypes::UINT8_T};
            // Cycle all systems including network off and back on (PMS will stay on)
            constexpr ManifestEntry REBOOT{4002, 0, DataTypes::UINT8_T};
            // [Core, Networking, Motors, Aux, Cameras] (bitmask enable, LSB -> MSB)
            constexpr ManifestEntry ENABLEBUS{4003, 1, DataTypes::UINT8_T};
            // [Core, Networking, Motors, Aux, Cameras] (bitmask disable, LSB -> MSB)
            constexpr ManifestEntry DISABLEBUS{4004, 1, DataTypes::UINT8_T};
            // [Core, Networking, Motors, Aux, Cameras] (bitmask enabled, LSB -> MSB)
            constexpr ManifestEntry SETBUS{4005, 1, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Pack, Core, Networking, Motors, Aux, Cameras] (A, A, A, A, A, A)
            constexpr ManifestEntry CURRENT{4100, 6, DataTypes::FLOAT_T};
            // [Pack, Cell1, Cell2, Cell3, Cell4, Cell5, Cell6] (V, V, V, V, V, V, V)
            constexpr ManifestEntry VOLTAGE{4101, 7, DataTypes::FLOAT_T};
            // [Core, Networking, Motors, Aux, Cameras] (bitmask enabled, LSB -> MSB)
            constexpr ManifestEntry BUSSTATUS{4102, 1, DataTypes::UINT8_T};
        }

        // Error
        namespace Errors
        {
            // Higher current draw than the battery can support. Rover will Reboot automatically
            constexpr ManifestEntry PACKOVERCURRENT{4200, 0, DataTypes::UINT8_T};
            // [Cell1, Cell2, Cell3, Cell4, Cell5, Cell6] (bitmask undervolt, LSB -> MSB) Rover will EStop automatically
            constexpr ManifestEntry CELLUNDERVOLTAGE{4201, 1, DataTypes::UINT8_T};
            // [Cell1, Cell2, Cell3, Cell4, Cell5, Cell6] (bitmask critical, LSB -> MSB) Rover will Suicide automatically
            constexpr ManifestEntry CELLCRITICAL{4202, 1, DataTypes::UINT8_T};
            // Aux system current draw too high. Rover will disable Aux bus automatically
            constexpr ManifestEntry AUXOVERCURRENT{4203, 0, DataTypes::UINT8_T};
        }
    }    // namespace PMS

    /******************************************************************************
     * @brief Drive Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Drive
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 104};

        // Commands
        namespace Commands
        {
            // [Timeout] (ms) (0: Disabled)
            constexpr ManifestEntry WATCHDOGTIMEOUT{6000, 1, DataTypes::UINT16_T};
            // [VX, VY, VR] (-1 - 1) -> (-100% - 100%) VX+/-: right/left speed, VY+/-: forward/backward speed, VR+/-: CW/CCW speed
            constexpr ManifestEntry SWERVEDRIVE{6001, 3, DataTypes::FLOAT_T};
            // [LeftSpeed, RightSpeed] (-1 - 1) -> (-100% - 100%)
            constexpr ManifestEntry TANKDRIVE{6002, 2, DataTypes::FLOAT_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Lat, Lon, Alt, HorizontalAccuracy, VerticalAccuracy, HeadingAccuracy] (deg, deg, m, m, m, deg)
            constexpr ManifestEntry GPSLATLONALT{6100, 6, DataTypes::DOUBLE_T};
            // [Heading] (0 - 360)
            constexpr ManifestEntry COMPASSHEADING{6101, 1, DataTypes::FLOAT_T};
            // [Satellites]
            constexpr ManifestEntry SATELLITECOUNT{6102, 1, DataTypes::UINT8_T};
            // [FL, FR, BL, BR] (-1 - 1) -> (-100% - 100%)
            constexpr ManifestEntry WHEELSPEED{6103, 4, DataTypes::FLOAT_T};
            // [FL, FR, BL, BR] (deg, deg, deg, deg)
            constexpr ManifestEntry WHEELPOSITION{6104, 4, DataTypes::FLOAT_T};
            // [FL, FR, BL, BR] (deg, deg, deg, deg)
            constexpr ManifestEntry WHEELTARGET{6105, 4, DataTypes::FLOAT_T};
            // [FL, FR, BL, BR] (bitmask depressed, LSB -> MSB)
            constexpr ManifestEntry LIMITSWITCH{6106, 1, DataTypes::UINT8_T};
            // [FLW, FLT, FRW, FRT, BLW, BLT, BRW, BRT] (A, A, A, A, A, A, A, A)
            constexpr ManifestEntry MOTORCURRENT{6107, 8, DataTypes::FLOAT_T};
            // [FLW, FLT, FRW, FRT, BLW, BLT, BRW, BRT] (A, A, A, A, A, A, A, A)
            constexpr ManifestEntry VESCCURRENT{6108, 8, DataTypes::FLOAT_T};
            // [Roll, Pitch] (deg)
            constexpr ManifestEntry IMUDATA{6109, 2, DataTypes::FLOAT_T};
            // [X, Y, Z] (m/s2)
            constexpr ManifestEntry ACCELEROMETERDATA{6110, 3, DataTypes::FLOAT_T};
            // [Speed] (m/s)
            constexpr ManifestEntry GPSVELOCITY{6111, 1, DataTypes::FLOAT_T};
        }

        // Error
        namespace Errors
        {
            // 
            constexpr ManifestEntry GPSLOCKERROR{6200, 0, DataTypes::UINT8_T};
            // [MotorID, VESCFaultCode]
            constexpr ManifestEntry VESCFAULT{6201, 2, DataTypes::UINT8_T};
        }
        
        // Enums
        enum class MOTORID
        {
            FRONT_LEFT_WHEEL = 0,
            FRONT_LEFT_TURN = 1,
            FRONT_RIGHT_WHEEL = 2,
            FRONT_RIGHT_TURN = 3,
            BACK_LEFT_WHEEL = 4,
            BACK_LEFT_TURN = 5,
            BACK_RIGHT_WHEEL = 6,
            BACK_RIGHT_TURN = 7
        }; 

        enum class VESCFAULTCODE
        {
            NONE = 0,
            OVER_VOLTAGE = 1,
            UNDER_VOLTAGE = 2,
            DRV = 3,
            ABS_OVER_CURRENT = 4,
            OVER_TEMP_FET = 5,
            OVER_TEMP_MOTOR = 6,
            GATE_DRIVER_OVER_VOLTAGE = 7,
            GATE_DRIVER_UNDER_VOLTAGE = 8,
            MCU_UNDER_VOLTAGE = 9,
            BOOTING_FROM_WATCHDOG_RESET = 10,
            ENCODER_SPI = 11,
            ENCODER_SINCOS_BELOW_MIN_AMPLITUDE = 12,
            ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE = 13,
            FLASH_CORRUPTION = 14,
            HIGH_OFFSET_CURRENT_SENSOR_1 = 15,
            HIGH_OFFSET_CURRENT_SENSOR_2 = 16,
            HIGH_OFFSET_CURRENT_SENSOR_3 = 17,
            UNBALANCED_CURRENTS = 18,
            BRK = 19,
            RESOLVER_LOT = 20,
            RESOLVER_DOS = 21,
            RESOLVER_LOS = 22,
            FLASH_CORRUPTION_APP_CFG = 23,
            FLASH_CORRUPTION_MC_CFG = 24,
            ENCODER_NO_MAGNET = 25,
            ENCODER_MAGNET_TOO_STRONG = 26,
            PHASE_FILTER = 27
        }; 

    }    // namespace Drive

    /******************************************************************************
     * @brief SignalStack Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace SignalStack
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 100, 101};

        // Commands
        namespace Commands
        {
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry WATCHDOGMODE{7000, 1, DataTypes::UINT8_T};
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry STACKSPEED{7001, 1, DataTypes::INT16_T};
            // [Heading] (0 - 360)
            constexpr ManifestEntry STACKTARGETANGLE{7002, 1, DataTypes::FLOAT_T};
            // [RoverLat, RoverLon, BasestationLat, BasestationLon] (-90 - 90, -180 - 180, -90 - 90, -180 - 180)
            constexpr ManifestEntry STACKGPSTARGET{7003, 4, DataTypes::FLOAT_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Heading] (0 - 360)
            constexpr ManifestEntry COMPASSHEADING{7100, 1, DataTypes::FLOAT_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace SignalStack

    /******************************************************************************
     * @brief Arm Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Arm
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 107};

        // Commands
        namespace Commands
        {
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry WATCHDOGMODE{8000, 1, DataTypes::UINT8_T};
            // [J1, J2, J3, J4, J5] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry JOINTSPEED{8001, 5, DataTypes::INT16_T};
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry GRIPPERSPEED{8002, 1, DataTypes::INT16_T};
            // [J1, J2, J3, J4, J5] (in, deg, deg, deg, deg)
            constexpr ManifestEntry SETJOINTTARGET{8003, 5, DataTypes::FLOAT_T};
            // [J1, J2, J3, J4, J5] (in, deg, deg, deg, deg)
            constexpr ManifestEntry JOINTTARGETINCREMENT{8004, 5, DataTypes::FLOAT_T};
            // [X, Y, Z, Pitch, Roll] (in, in, in, deg, deg)
            constexpr ManifestEntry IKPOSITION{8005, 5, DataTypes::FLOAT_T};
            // [X, Y, Z, Pitch, Roll] (in, in, in, deg, deg)
            constexpr ManifestEntry IKPOSITIONINCREMENT{8006, 5, DataTypes::FLOAT_T};
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry LASER{8007, 1, DataTypes::UINT8_T};
            // [Position] (0 - 255)
            constexpr ManifestEntry LINEARSERVO{8008, 1, DataTypes::UINT8_T};
            // [Position] (0 - 255)
            constexpr ManifestEntry CACHE{8009, 1, DataTypes::UINT8_T};
            // [J1+, J1-, J2+, J2-, J3+, J3-, J4+, J4-] (bitmask override enabled, LSB -> MSB)
            constexpr ManifestEntry LIMITSWITCHOVERRIDE{8010, 1, DataTypes::UINT8_T};
            // [J1+, J1-, J2+, J2-, J3+, J3-, J4+, J4-] (bitmask override enabled, LSB -> MSB)
            constexpr ManifestEntry SOFTLIMITOVERRIDE{8011, 1, DataTypes::UINT8_T};
            // [J1, J2, J3, J4, J5] (bitmask override enabled, LSB -> MSB)
            constexpr ManifestEntry CLOSEDLOOPOVERRIDE{8012, 1, DataTypes::UINT8_T};
            // [J1, J5] (bitmask start calibration, LSB -> MSB)
            constexpr ManifestEntry CALIBRATEJOINT{8013, 1, DataTypes::UINT8_T};
            // [Gimbal1Pan, Gimbal1Tilt, Gimbal2Pan, Gimbal2Tilt] (deg)
            constexpr ManifestEntry GIMBALINCREMENT{8014, 4, DataTypes::INT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [J1, J2, J3, J4, J5, J4toGround] (in, deg, deg, deg, deg, deg)
            constexpr ManifestEntry JOINTPOSITION{8100, 6, DataTypes::FLOAT_T};
            // [J1, J2, J3, J4, J5] (in, deg, deg, deg, deg)
            constexpr ManifestEntry JOINTTARGET{8101, 5, DataTypes::FLOAT_T};
            // [J1+, J1-, J2+, J2-, J3+, J3-, J4+, J4-] (bitmask depressed, LSB -> MSB)
            constexpr ManifestEntry LIMITSWITCH{8102, 1, DataTypes::UINT8_T};
            // [J1+, J1-, J2+, J2-, J3+, J3-, J4+, J4-] (bitmask triggered, LSB -> MSB)
            constexpr ManifestEntry SOFTLIMIT{8103, 1, DataTypes::UINT8_T};
            // [J1, J2, J3, J4, J5, Gripper] (ping time ms)
            constexpr ManifestEntry SMOCOPING{8104, 6, DataTypes::UINT16_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace Arm

    /******************************************************************************
     * @brief Science Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Science
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 108};

        // Commands
        namespace Commands
        {
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry WATCHDOGMODE{9000, 1, DataTypes::UINT8_T};
            // [ScienceGantry, AugerGantry] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry GANTRYSPEED{9001, 2, DataTypes::INT16_T};
            // [ScienceGantry+, ScienceGantry-, AugerGantry+, AugerGantry-] (bitmask override enabled, LSB -> MSB)
            constexpr ManifestEntry LIMITSWITCHOVERRIDE{9002, 1, DataTypes::UINT8_T};
            // [ScienceGantry, AugerGantry] (bitmask start calibration, LSB -> MSB)
            constexpr ManifestEntry CALIBRATEGANTRY{9003, 1, DataTypes::UINT8_T};
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry SETAUGERSPEED{9004, 1, DataTypes::INT16_T};
            // [State] (Enum AFLEDState)
            constexpr ManifestEntry AUTOFLUORESCENCELED{9005, 1, DataTypes::UINT8_T};
            // [Servo1, Servo2] (0 - 255)
            constexpr ManifestEntry SOILDISTRIBUTIONSERVOPOSITION{9006, 2, DataTypes::UINT8_T};
            // [Servo1, Servo2] (0 - 255)
            constexpr ManifestEntry CHEMICALWASHSERVOPOSITION{9007, 2, DataTypes::UINT8_T};
            // [Pan, Tilt] (deg)
            constexpr ManifestEntry GIMBALINCREMENT{9008, 2, DataTypes::INT8_T};
            // [0: None, 1: Amp1, 2: Amp2, 3: Amp3]
            constexpr ManifestEntry UVVISAMPLIFICATION{9009, 1, DataTypes::UINT8_T};
            // [0: Disabled, 1: Enabled]
            constexpr ManifestEntry UVVISLEDMODE{9010, 1, DataTypes::UINT8_T};
            // Request UV Vis reading of chemical absorbance
            constexpr ManifestEntry UVVISREADINGREQUEST{9011, 0, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [ScienceGantry, AugerGantry] (in, in)
            constexpr ManifestEntry POSITION{9100, 2, DataTypes::FLOAT_T};
            // [Speed] (rpm)
            constexpr ManifestEntry AUGERSPEED{9101, 1, DataTypes::FLOAT_T};
            // [ScienceGantry+, ScienceGantry-, AugerGantry+, AugerGantry-] (bitmask depressed, LSB -> MSB)
            constexpr ManifestEntry LIMITSWITCH{9102, 1, DataTypes::UINT8_T};
            // [Temperature, Humidity] (C, relative %)
            constexpr ManifestEntry SENSORHUBS{9103, 2, DataTypes::FLOAT_T};
            // [Absorption] (0 - 65535) -> (0% - 100%)
            constexpr ManifestEntry UVVISREADING{9104, 1, DataTypes::UINT16_T};
            // [Current] (A)
            constexpr ManifestEntry AUGERCURRENT{9105, 1, DataTypes::FLOAT_T};
            // [ScienceGantry, AugerGantry] (ping time ms)
            constexpr ManifestEntry SMOCOPING{9106, 2, DataTypes::UINT16_T};
        }

        // Error
        namespace Errors
        {}
        
        // Enums
        enum class AFLEDSTATE
        {
            OFF = 0,
            WHITE = 1,
            UV = 2
        }; 

    }    // namespace Science

    /******************************************************************************
     * @brief Autonomy Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Autonomy
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 3, 100};

        // Commands
        namespace Commands
        {
            // Start Autonomy_Software
            constexpr ManifestEntry STARTAUTONOMY{11000, 1, DataTypes::UINT8_T};
            // Return Autonomy_Software to Idle state
            constexpr ManifestEntry DISABLEAUTONOMY{11001, 1, DataTypes::UINT8_T};
            // [Lat, Lon, AUTONOMYWAYPOINTTYPES]
            constexpr ManifestEntry ADDPOSITIONLEG{11002, 3, DataTypes::DOUBLE_T};
            // [Lat, Lon, AUTONOMYWAYPOINTTYPES, MarkerRadius (meters)]
            constexpr ManifestEntry ADDMARKERLEG{11003, 4, DataTypes::DOUBLE_T};
            // [Lat, Lon, AUTONOMYWAYPOINTTYPES, ObjectRadius (meters)]
            constexpr ManifestEntry ADDOBJECTLEG{11004, 4, DataTypes::DOUBLE_T};
            // Clear queued positions, markers, and objects waypoints.
            constexpr ManifestEntry CLEARWAYPOINTS{11005, 1, DataTypes::UINT8_T};
            // A multiplier from 0.0 to 1.0 that will scale the max power effort of Autonomy.
            constexpr ManifestEntry SETMAXSPEED{11006, 1, DataTypes::FLOAT_T};
            // A multiplier from 0.0 to 1.0 that will filter points from the traversability map. Higher values will result in more conservative pathing.
            constexpr ManifestEntry SETMINTRAVSCORE{11007, 1, DataTypes::FLOAT_T};
            // A multiplier from 0.0 to 1.0 that will bias the pathing algorithm towards shorter paths (lower values) or safer paths (higher values).
            constexpr ManifestEntry SETBETABIAS{11008, 1, DataTypes::FLOAT_T};
            // [Enum (AUTONOMYLOG), Enum (AUTONOMYLOG), Enum (AUTONOMYLOG)] {Console, File, RoveComm}
            constexpr ManifestEntry SETLOGGINGLEVELS{11009, 3, DataTypes::UINT8_T};
            // [Lat, Lon, ObstacleRadius (meters)]
            constexpr ManifestEntry ADDOBSTACLE{11010, 3, DataTypes::DOUBLE_T};
            // Clear queued permanent obstacles.
            constexpr ManifestEntry CLEAROBSTACLES{11011, 1, DataTypes::UINT8_T};
            // [Motor Power] (-1.0 - 1.0)
            constexpr ManifestEntry DRIVECLAWAXIS{11012, 1, DataTypes::FLOAT_T};
            // [Motor Power] (-1.0 - 1.0)
            constexpr ManifestEntry DRIVECLAWENDEFFECTOR{11013, 1, DataTypes::FLOAT_T};
            // Boot Autonomy binary
            constexpr ManifestEntry BOOTAUTONOMY{11014, 1, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [State] (AUTONOMYSTATE)
            constexpr ManifestEntry CURRENTSTATE{11100, 1, DataTypes::UINT8_T};
            // [State] (0: Teleop 1: Autonomy 2: Reached Goal)
            constexpr ManifestEntry STATEDISPLAY{11101, 1, DataTypes::UINT8_T};
            // [Thread, FPS] (AUTONOMYTHREADS, fps)
            constexpr ManifestEntry THREADFPS{11103, 2, DataTypes::UINT32_T};
            // [Lat, Lon, Lat, Lon, ...] (deg, deg, deg, deg, ...)
            constexpr ManifestEntry PATHWAYPOINTS{11104, 1000, DataTypes::DOUBLE_T};
            // [EstimatedTimeToGoal] (s)
            constexpr ManifestEntry TIMEREMAINING{11105, 1, DataTypes::DOUBLE_T};
        }

        // Error
        namespace Errors
        {}
        
        // Enums
        enum class AUTONOMYSTATE
        {
            IDLE = 0,
            NAVIGATING = 1,
            SEARCHPATTERN = 2,
            APPROACHINGMARKER = 3,
            APPROACHINGOBJECT = 4,
            VERIFYINGGPS = 5,
            VERIFYINGMARKER = 6,
            VERIFYINGOBJECT = 7,
            REVERSING = 8,
            STUCK = 9
        }; 

        enum class AUTONOMYLOG
        {
            TRACEL3 = 0,
            TRACEL2 = 1,
            TRACEL1 = 2,
            DEBUG = 3,
            INFO = 4,
            NOTICE = 5,
            WARNING = 6,
            ERROR = 7,
            CRITICAL = 8
        }; 

        enum class AUTONOMYTHREADS
        {
            NOTSET = 0,
            MAINPROCESS = 1,
            MAINCAM = 2,
            REARCAM = 3,
            TAGDETECTOR = 4,
            OBJECTDETECTOR = 5,
            STATEMACHINE = 6,
            ROVECOMMUDP = 7,
            ROVECOMMTCP = 8
        }; 

        enum class AUTONOMYWAYPOINTTYPES
        {
            CONTINUOUSNAVIGATE = -99,
            ROCKPICK = -4,
            WATERBOTTLE = -3,
            MALLET = -2,
            ANY = -1,
            TAG0 = 0,
            TAG1 = 1,
            TAG2 = 2,
            TAG3 = 3
        }; 

    }    // namespace Autonomy

    /******************************************************************************
     * @brief Camera1 Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Camera1
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 4, 100};

        // Commands
        namespace Commands
        {
            // [Camera, Restart]
            constexpr ManifestEntry TAKEPICTURE{12000, 2, DataTypes::UINT8_T};
            // [Camera, Restart]
            constexpr ManifestEntry TOGGLESTREAM{12001, 2, DataTypes::UINT8_T};
            // [Arguments] (0x1f delimited, 0x00 terminated list with maximum length of 16383 characters for RPi-Camera/config.toml/ffmpeg_arguments, first byte is camera index. See RPI-Camera/config.toml for substitutions)
            constexpr ManifestEntry SETFFMPEGARGUMENTS{12002, 16384, DataTypes::CHAR};
            // [Arguments] (0x1f delimited, 0x00 terminated list with maximum length of 16383 characters for RPi-Camera/config.toml/picture_arguments, first byte is camera index. See RPI-Camera/config.toml for substitutions)
            constexpr ManifestEntry SETPICTUREARGUMENTS{12003, 16384, DataTypes::CHAR};
            // [Command] (0x1f delimited, 0x00 terminated list of commands, first byte is camera index)
            constexpr ManifestEntry ZMQCOMMANDS{12004, 16384, DataTypes::CHAR};
            // [Command] (0x00 terminated argument passed to v4l2-ctl --set-ctrl, first byte is camera index)
            constexpr ManifestEntry V4L2SETCONTROLS{12005, 16384, DataTypes::CHAR};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Connected, Streaming] (bitmask indexes, bitmask indexes)
            constexpr ManifestEntry AVAILABLECAMERAS{12100, 2, DataTypes::UINT8_T};
            // Picture has been taken.
            constexpr ManifestEntry PICTURETAKEN{12101, 0, DataTypes::UINT8_T};
            // [cpu0, cpu1, cpu2, cpu3, mem, storage, temp] (% usage, % usage, % usage, % usage, % usage, C)
            constexpr ManifestEntry UTILIZATION{12102, 7, DataTypes::UINT8_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace Camera1

    /******************************************************************************
     * @brief Camera2 Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Camera2
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 4, 101};

        // Commands
        namespace Commands
        {
            // [Camera, Restart]
            constexpr ManifestEntry TAKEPICTURE{13000, 2, DataTypes::UINT8_T};
            // [Camera, Restart]
            constexpr ManifestEntry TOGGLESTREAM{13001, 2, DataTypes::UINT8_T};
            // [Arguments] (0x1f delimited, 0x00 terminated list with maximum length of 16383 characters for RPi-Camera/config.toml/ffmpeg_arguments, first byte is camera index. See RPI-Camera/config.toml for substitutions)
            constexpr ManifestEntry SETFFMPEGARGUMENTS{13002, 16384, DataTypes::CHAR};
            // [Arguments] (0x1f delimited, 0x00 terminated list with maximum length of 16383 characters for RPi-Camera/config.toml/picture_arguments, first byte is camera index. See RPI-Camera/config.toml for substitutions)
            constexpr ManifestEntry SETPICTUREARGUMENTS{13003, 16384, DataTypes::CHAR};
            // [Command] (0x1f delimited, 0x00 terminated list of commands, first byte is camera index)
            constexpr ManifestEntry ZMQCOMMANDS{13004, 16384, DataTypes::CHAR};
            // [Command] (0x00 terminated argument passed to v4l2-ctl --set-ctrl, first byte is camera index)
            constexpr ManifestEntry V4L2SETCONTROLS{13005, 16384, DataTypes::CHAR};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Connected, Streaming] (bitmask indexes, bitmask indexes)
            constexpr ManifestEntry AVAILABLECAMERAS{13100, 2, DataTypes::UINT8_T};
            // Picture has been taken.
            constexpr ManifestEntry PICTURETAKEN{13101, 0, DataTypes::UINT8_T};
            // [cpu0, cpu1, cpu2, cpu3, mem, storage, temp] (% usage, % usage, % usage, % usage, % usage, C)
            constexpr ManifestEntry UTILIZATION{13102, 7, DataTypes::UINT8_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace Camera2

    /******************************************************************************
     * @brief CameraServer Board IP Address, Commands, Telemetry, and Error 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace CameraServer
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 4, 102};

        // Commands
        namespace Commands
        {
            // [Camera]
            constexpr ManifestEntry TAKEPHOTO{14000, 1, DataTypes::UINT8_T};
            // [Camera]
            constexpr ManifestEntry TAKEPANO{14001, 1, DataTypes::UINT8_T};
            // [Camera, Action] (id, 0: Shutdown 1: Startup 2: Restart)
            constexpr ManifestEntry TOGGLESTREAM{14002, 2, DataTypes::UINT8_T};
            // [Arguments] (0x1f delimited, 0x00 terminated list with maximum length of 16383 characters for RPi-Camera/config.toml/ffmpeg_arguments, first byte is camera index. See RPI-Camera/config.toml for substitutions)
            constexpr ManifestEntry SETSTREAMBINARYARGUMENTS{14011, 16384, DataTypes::CHAR};
            // [Arguments] (0x1f delimited, 0x00 terminated list with maximum length of 16383 characters for RPi-Camera/config.toml/picture_arguments, first byte is camera index. See RPI-Camera/config.toml for substitutions)
            constexpr ManifestEntry SETPICTUREARGUMENTS{14012, 16384, DataTypes::CHAR};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Camera0, Camera1, Camera2, Camera3, Camera4, Camera5, Camera6, Camera7] (bitmask able to stream)
            constexpr ManifestEntry AVAILABLECAMERAS{14100, 1, DataTypes::UINT8_T};
            // [Port0, Port1, Port2, Port3] (currently streaming on each port)
            constexpr ManifestEntry STREAMINGCAMERAS{14101, 4, DataTypes::UINT8_T};
            // Picture has been taken
            constexpr ManifestEntry PICTURETAKEN{14102, 0, DataTypes::UINT8_T};
        }

        // Error
        namespace Errors
        {
            // [Camera] (id) Camera has errored and stopped streaming
            constexpr ManifestEntry CAMERAUNAVAILABLE{14200, 1, DataTypes::UINT8_T};
        }
    }    // namespace CameraServer

    /******************************************************************************
     * @brief RoveSoSimulator Board IP Address, Commands, Telemetry, and Error 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace RoveSoSimulator
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{127, 0, 0, 1};

        // Commands
        namespace Commands
        {}
        // Telemetry
        namespace Telemetry
        {
            // [Accel X, Accel Y, Accel Z, Gyro X, Gyro Y, Gyro Z, Quat X, Quat Y, Quat Z, Quat W]
            constexpr ManifestEntry IMU{18100, 10, DataTypes::DOUBLE_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace RoveSoSimulator

    /******************************************************************************
     * @brief RoveComm General Information
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace General
    {
        const int UPDATE_RATE            = 100;
        const int ETHERNET_UDP_PORT      = 11000;
        const int ETHERNET_TCP_PORT      = 12000;
        const int SUBNET_MAC_FIRST_BYTE  = 222;
        const int SUBNET_MAC_SECOND_BYTE = 173;
    }    // namespace General

    /******************************************************************************
     * @brief RoveComm System Information
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace System
    {
        const int PING_DATA_ID            = 1;
        const int PING_REPLY_DATA_ID      = 2;
        const int SUBSCRIBE_DATA_ID       = 3;
        const int UNSUBSCRIBE_DATA_ID     = 4;
        const int INVALID_VERSION_DATA_ID = 5;
        const int NO_DATA_DATA_ID         = 6;
    }    // namespace System
        
    /******************************************************************************
     * @brief BoardEntry Map for Runtime Lookups
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    const std::vector<BoardEntry> BOARDS{
        {
            BoardID::BRIDGE1,
            Bridge1::IP_ADDRESS,
            {
                Bridge1::Commands::WATCHDOGMODE,
                Bridge1::Commands::DIAGNOSTICSMODE,
            },
            {
                Bridge1::Telemetry::NODEPING,
                Bridge1::Telemetry::DROPPEDPACKETS,
                Bridge1::Telemetry::CANBUSBANDWIDTH,
                Bridge1::Telemetry::RXCOUNT,
                Bridge1::Telemetry::TXCOUNT,
            },
            {
                Bridge1::Errors::CANBUSERROR,
            },
        },
        {
            BoardID::BRIDGE2,
            Bridge2::IP_ADDRESS,
            {
                Bridge2::Commands::WATCHDOGMODE,
                Bridge2::Commands::DIAGNOSTICSMODE,
            },
            {
                Bridge2::Telemetry::NODEPING,
                Bridge2::Telemetry::DROPPEDPACKETS,
                Bridge2::Telemetry::CANBUSBANDWIDTH,
                Bridge2::Telemetry::RXCOUNT,
                Bridge2::Telemetry::TXCOUNT,
            },
            {
                Bridge2::Errors::CANBUSERROR,
            },
        },
        {
            BoardID::CORE,
            Core::IP_ADDRESS,
            {
                Core::Commands::WATCHDOGMODE,
                Core::Commands::GIMBALINCREMENT,
                Core::Commands::MASTSPEED,
                Core::Commands::WINCHSPEED,
                Core::Commands::GRIPPERSERVO,
                Core::Commands::FANSPEED,
                Core::Commands::BACKDISPLAYSTATE,
                Core::Commands::BACKRGB,
                Core::Commands::BACKIMAGE,
                Core::Commands::BACKTEXT,
                Core::Commands::INTERNALMODE,
                Core::Commands::INTERNALRGB,
                Core::Commands::INTERNALIMAGE,
            },
            {
                Core::Telemetry::THERMAL,
                Core::Telemetry::ACTUATIONMOTORCURRENT,
                Core::Telemetry::ACTUATIONPOSITION,
                Core::Telemetry::ACTUATIONLIMITSWITCH,
                Core::Telemetry::GIMBALPOSITION,
                Core::Telemetry::SMOCOPING,
            },
            {
            },
        },
        {
            BoardID::PMS,
            PMS::IP_ADDRESS,
            {
                PMS::Commands::ESTOP,
                PMS::Commands::SUICIDE,
                PMS::Commands::REBOOT,
                PMS::Commands::ENABLEBUS,
                PMS::Commands::DISABLEBUS,
                PMS::Commands::SETBUS,
            },
            {
                PMS::Telemetry::CURRENT,
                PMS::Telemetry::VOLTAGE,
                PMS::Telemetry::BUSSTATUS,
            },
            {
                PMS::Errors::PACKOVERCURRENT,
                PMS::Errors::CELLUNDERVOLTAGE,
                PMS::Errors::CELLCRITICAL,
                PMS::Errors::AUXOVERCURRENT,
            },
        },
        {
            BoardID::DRIVE,
            Drive::IP_ADDRESS,
            {
                Drive::Commands::WATCHDOGTIMEOUT,
                Drive::Commands::SWERVEDRIVE,
                Drive::Commands::TANKDRIVE,
            },
            {
                Drive::Telemetry::GPSLATLONALT,
                Drive::Telemetry::COMPASSHEADING,
                Drive::Telemetry::SATELLITECOUNT,
                Drive::Telemetry::WHEELSPEED,
                Drive::Telemetry::WHEELPOSITION,
                Drive::Telemetry::WHEELTARGET,
                Drive::Telemetry::LIMITSWITCH,
                Drive::Telemetry::MOTORCURRENT,
                Drive::Telemetry::VESCCURRENT,
                Drive::Telemetry::IMUDATA,
                Drive::Telemetry::ACCELEROMETERDATA,
                Drive::Telemetry::GPSVELOCITY,
            },
            {
                Drive::Errors::GPSLOCKERROR,
                Drive::Errors::VESCFAULT,
            },
        },
        {
            BoardID::SIGNALSTACK,
            SignalStack::IP_ADDRESS,
            {
                SignalStack::Commands::WATCHDOGMODE,
                SignalStack::Commands::STACKSPEED,
                SignalStack::Commands::STACKTARGETANGLE,
                SignalStack::Commands::STACKGPSTARGET,
            },
            {
                SignalStack::Telemetry::COMPASSHEADING,
            },
            {
            },
        },
        {
            BoardID::ARM,
            Arm::IP_ADDRESS,
            {
                Arm::Commands::WATCHDOGMODE,
                Arm::Commands::JOINTSPEED,
                Arm::Commands::GRIPPERSPEED,
                Arm::Commands::SETJOINTTARGET,
                Arm::Commands::JOINTTARGETINCREMENT,
                Arm::Commands::IKPOSITION,
                Arm::Commands::IKPOSITIONINCREMENT,
                Arm::Commands::LASER,
                Arm::Commands::LINEARSERVO,
                Arm::Commands::CACHE,
                Arm::Commands::LIMITSWITCHOVERRIDE,
                Arm::Commands::SOFTLIMITOVERRIDE,
                Arm::Commands::CLOSEDLOOPOVERRIDE,
                Arm::Commands::CALIBRATEJOINT,
                Arm::Commands::GIMBALINCREMENT,
            },
            {
                Arm::Telemetry::JOINTPOSITION,
                Arm::Telemetry::JOINTTARGET,
                Arm::Telemetry::LIMITSWITCH,
                Arm::Telemetry::SOFTLIMIT,
                Arm::Telemetry::SMOCOPING,
            },
            {
            },
        },
        {
            BoardID::SCIENCE,
            Science::IP_ADDRESS,
            {
                Science::Commands::WATCHDOGMODE,
                Science::Commands::GANTRYSPEED,
                Science::Commands::LIMITSWITCHOVERRIDE,
                Science::Commands::CALIBRATEGANTRY,
                Science::Commands::SETAUGERSPEED,
                Science::Commands::AUTOFLUORESCENCELED,
                Science::Commands::SOILDISTRIBUTIONSERVOPOSITION,
                Science::Commands::CHEMICALWASHSERVOPOSITION,
                Science::Commands::GIMBALINCREMENT,
                Science::Commands::UVVISAMPLIFICATION,
                Science::Commands::UVVISLEDMODE,
                Science::Commands::UVVISREADINGREQUEST,
            },
            {
                Science::Telemetry::POSITION,
                Science::Telemetry::AUGERSPEED,
                Science::Telemetry::LIMITSWITCH,
                Science::Telemetry::SENSORHUBS,
                Science::Telemetry::UVVISREADING,
                Science::Telemetry::AUGERCURRENT,
                Science::Telemetry::SMOCOPING,
            },
            {
            },
        },
        {
            BoardID::AUTONOMY,
            Autonomy::IP_ADDRESS,
            {
                Autonomy::Commands::STARTAUTONOMY,
                Autonomy::Commands::DISABLEAUTONOMY,
                Autonomy::Commands::ADDPOSITIONLEG,
                Autonomy::Commands::ADDMARKERLEG,
                Autonomy::Commands::ADDOBJECTLEG,
                Autonomy::Commands::CLEARWAYPOINTS,
                Autonomy::Commands::SETMAXSPEED,
                Autonomy::Commands::SETMINTRAVSCORE,
                Autonomy::Commands::SETBETABIAS,
                Autonomy::Commands::SETLOGGINGLEVELS,
                Autonomy::Commands::ADDOBSTACLE,
                Autonomy::Commands::CLEAROBSTACLES,
                Autonomy::Commands::DRIVECLAWAXIS,
                Autonomy::Commands::DRIVECLAWENDEFFECTOR,
                Autonomy::Commands::BOOTAUTONOMY,
            },
            {
                Autonomy::Telemetry::CURRENTSTATE,
                Autonomy::Telemetry::STATEDISPLAY,
                Autonomy::Telemetry::THREADFPS,
                Autonomy::Telemetry::PATHWAYPOINTS,
                Autonomy::Telemetry::TIMEREMAINING,
            },
            {
            },
        },
        {
            BoardID::CAMERA1,
            Camera1::IP_ADDRESS,
            {
                Camera1::Commands::TAKEPICTURE,
                Camera1::Commands::TOGGLESTREAM,
                Camera1::Commands::SETFFMPEGARGUMENTS,
                Camera1::Commands::SETPICTUREARGUMENTS,
                Camera1::Commands::ZMQCOMMANDS,
                Camera1::Commands::V4L2SETCONTROLS,
            },
            {
                Camera1::Telemetry::AVAILABLECAMERAS,
                Camera1::Telemetry::PICTURETAKEN,
                Camera1::Telemetry::UTILIZATION,
            },
            {
            },
        },
        {
            BoardID::CAMERA2,
            Camera2::IP_ADDRESS,
            {
                Camera2::Commands::TAKEPICTURE,
                Camera2::Commands::TOGGLESTREAM,
                Camera2::Commands::SETFFMPEGARGUMENTS,
                Camera2::Commands::SETPICTUREARGUMENTS,
                Camera2::Commands::ZMQCOMMANDS,
                Camera2::Commands::V4L2SETCONTROLS,
            },
            {
                Camera2::Telemetry::AVAILABLECAMERAS,
                Camera2::Telemetry::PICTURETAKEN,
                Camera2::Telemetry::UTILIZATION,
            },
            {
            },
        },
        {
            BoardID::CAMERASERVER,
            CameraServer::IP_ADDRESS,
            {
                CameraServer::Commands::TAKEPHOTO,
                CameraServer::Commands::TAKEPANO,
                CameraServer::Commands::TOGGLESTREAM,
                CameraServer::Commands::SETSTREAMBINARYARGUMENTS,
                CameraServer::Commands::SETPICTUREARGUMENTS,
            },
            {
                CameraServer::Telemetry::AVAILABLECAMERAS,
                CameraServer::Telemetry::STREAMINGCAMERAS,
                CameraServer::Telemetry::PICTURETAKEN,
            },
            {
                CameraServer::Errors::CAMERAUNAVAILABLE,
            },
        },
        {
            BoardID::ROVESOSIMULATOR,
            RoveSoSimulator::IP_ADDRESS,
            {
            },
            {
                RoveSoSimulator::Telemetry::IMU,
            },
            {
            },
        },
    };
        
    /******************************************************************************
     * @brief RoveComm Helper Functions
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-30
     ******************************************************************************/
    namespace Helpers
    {
        inline const BoardEntry& FindBoardById(uint16_t unDataId)
        {
            switch (static_cast<BoardID>(unDataId / 1000))
            {
                case BoardID::BRIDGE1: return BOARDS[0];
                case BoardID::BRIDGE2: return BOARDS[1];
                case BoardID::CORE: return BOARDS[2];
                case BoardID::PMS: return BOARDS[3];
                case BoardID::DRIVE: return BOARDS[4];
                case BoardID::SIGNALSTACK: return BOARDS[5];
                case BoardID::ARM: return BOARDS[6];
                case BoardID::SCIENCE: return BOARDS[7];
                case BoardID::AUTONOMY: return BOARDS[8];
                case BoardID::CAMERA1: return BOARDS[9];
                case BoardID::CAMERA2: return BOARDS[10];
                case BoardID::CAMERASERVER: return BOARDS[11];
                case BoardID::ROVESOSIMULATOR: return BOARDS[12];
            }
            throw std::invalid_argument("Board ID not found in manifest");
        }

        inline const ManifestEntry& FindEntryById(uint16_t unDataId)
        {
            const BoardEntry& stBoard = FindBoardById(unDataId);
            if (auto it = std::find_if(stBoard.COMMANDS.begin(), stBoard.COMMANDS.end(), [unDataId](const auto& stBoard) { return stBoard.DATA_ID == unDataId; });
                it != stBoard.COMMANDS.end())
            {
                return *it;
            }
            if (auto it = std::find_if(stBoard.TELEMETRY.begin(), stBoard.TELEMETRY.end(), [unDataId](const auto& stBoard) { return stBoard.DATA_ID == unDataId; });
                it != stBoard.TELEMETRY.end())
            {
                return *it;
            }
            if (auto it = std::find_if(stBoard.ERRORS.begin(), stBoard.ERRORS.end(), [unDataId](const auto& stBoard) { return stBoard.DATA_ID == unDataId; });
                it != stBoard.ERRORS.end())
            {
                return *it;
            }
            throw std::invalid_argument("Data ID not found in manifest");
        }

        constexpr size_t DataTypeSize(DataTypes eDataType)
        {
            switch (eDataType)
            {
                case DataTypes::INT8_T: return 1;
                case DataTypes::UINT8_T: return 1;
                case DataTypes::INT16_T: return 2;
                case DataTypes::UINT16_T: return 2;
                case DataTypes::INT32_T: return 4;
                case DataTypes::UINT32_T: return 4;
                case DataTypes::FLOAT_T: return 4;
                case DataTypes::DOUBLE_T: return 8;
                case DataTypes::CHAR: return 1;
                default: return 1;
            }
        }
        
        template<typename T>
        struct CToRoveCommType
        {};

        template<>
        struct CToRoveCommType<int8_t>
        {
                static constexpr DataTypes TYPE = DataTypes::INT8_T;
                static constexpr size_t SIZE              = 1;
        };

        template<>
        struct CToRoveCommType<uint8_t>
        {
                static constexpr DataTypes TYPE = DataTypes::UINT8_T;
                static constexpr size_t SIZE              = 1;
        };

        template<>
        struct CToRoveCommType<int16_t>
        {
                static constexpr DataTypes TYPE = DataTypes::INT16_T;
                static constexpr size_t SIZE              = 2;
        };

        template<>
        struct CToRoveCommType<uint16_t>
        {
                static constexpr DataTypes TYPE = DataTypes::UINT16_T;
                static constexpr size_t SIZE              = 2;
        };

        template<>
        struct CToRoveCommType<int32_t>
        {
                static constexpr DataTypes TYPE = DataTypes::INT32_T;
                static constexpr size_t SIZE              = 4;
        };

        template<>
        struct CToRoveCommType<uint32_t>
        {
                static constexpr DataTypes TYPE = DataTypes::UINT32_T;
                static constexpr size_t SIZE              = 4;
        };

        template<>
        struct CToRoveCommType<float>
        {
                static constexpr DataTypes TYPE = DataTypes::FLOAT_T;
                static constexpr size_t SIZE              = 4;
        };

        template<>
        struct CToRoveCommType<double>
        {
                static constexpr DataTypes TYPE = DataTypes::DOUBLE_T;
                static constexpr size_t SIZE              = 8;
        };

        template<>
        struct CToRoveCommType<char>
        {
                static constexpr DataTypes TYPE = DataTypes::CHAR;
                static constexpr size_t SIZE              = 1;
        };

        
        template<DataTypes>
        struct RoveCommToCType
        {};

        template<>
        struct RoveCommToCType<DataTypes::INT8_T>
        {
                using c_type                 = int8_t;
                static constexpr size_t SIZE = 1;
        };

        template<>
        struct RoveCommToCType<DataTypes::UINT8_T>
        {
                using c_type                 = uint8_t;
                static constexpr size_t SIZE = 1;
        };

        template<>
        struct RoveCommToCType<DataTypes::INT16_T>
        {
                using c_type                 = int16_t;
                static constexpr size_t SIZE = 2;
        };

        template<>
        struct RoveCommToCType<DataTypes::UINT16_T>
        {
                using c_type                 = uint16_t;
                static constexpr size_t SIZE = 2;
        };

        template<>
        struct RoveCommToCType<DataTypes::INT32_T>
        {
                using c_type                 = int32_t;
                static constexpr size_t SIZE = 4;
        };

        template<>
        struct RoveCommToCType<DataTypes::UINT32_T>
        {
                using c_type                 = uint32_t;
                static constexpr size_t SIZE = 4;
        };

        template<>
        struct RoveCommToCType<DataTypes::FLOAT_T>
        {
                using c_type                 = float;
                static constexpr size_t SIZE = 4;
        };

        template<>
        struct RoveCommToCType<DataTypes::DOUBLE_T>
        {
                using c_type                 = double;
                static constexpr size_t SIZE = 8;
        };

        template<>
        struct RoveCommToCType<DataTypes::CHAR>
        {
                using c_type                 = char;
                static constexpr size_t SIZE = 1;
        };

    }    // namespace Helpers

}    // namespace manifest

#endif    // MANIFEST_H
