/******************************************************************************
 * @brief RoveComm Manifest
 *
 *        NOTICE! This file is auto generated and will be overwritten if edited
 *                and committed. To make changes edit the manifest.json file or
 *                edit parser.py if it is a formatting issue.
 *
 * @file RoveCommManifest.h
 * @author Missouri S&T - Mars Rover Design Team
 * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @date 2026-12-07
     ******************************************************************************/
    template<typename T>
    concept RoveCommType =
        std::same_as<T, int8_t> || std::same_as<T, uint8_t> || std::same_as<T, int16_t> || std::same_as<T, uint16_t> || std::same_as<T, int32_t> || std::same_as<T, uint32_t> || std::same_as<T, float> || std::same_as<T, double> || std::same_as<T, char>;

    /******************************************************************************
     * @brief IP Address Object for RoveComm. Default is 0.0.0.0
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @date 2026-12-07
     ******************************************************************************/
    enum class BoardID
    {
        CORE = 3,
        PMS = 4,
        NAV = 6,
        SIGNALSTACK = 7,
        ARM = 8,
        AUGER = 9,
        AUTONOMY = 11,
        CAMERA1 = 12,
        CAMERA2 = 13,
        CAMERASERVER = 14,
        AF = 16,
        DRONEGPS = 17,
        ROVESOSIMULATOR = 18,
    };

    /******************************************************************************
     * @brief Board Entry Object for RoveComm.
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    struct BoardEntry
    {
        public:
            BoardID BOARD_ID;
            AddressEntry ADDRESS;
            std::vector<ManifestEntry> COMMANDS, TELEMETRY, ERRORS;
    };

    /******************************************************************************
     * @brief Core Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace Core
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 110};

        // Commands
        namespace Commands
        {
            // [LeftSpeed, RightSpeed] (-1 - 1) -> (-100% - 100%)
            constexpr ManifestEntry DRIVELEFTRIGHT{3000, 2, DataTypes::FLOAT_T};
            // [LF, LM, LR, RF, RM, RR] (-1 - 1) -> (-100% - 100%)
            constexpr ManifestEntry DRIVEINDIVIDUAL{3001, 6, DataTypes::FLOAT_T};
            // [Enabled]
            constexpr ManifestEntry WATCHDOGOVERRIDE{3002, 1, DataTypes::UINT8_T};
            // [Pan, Tilt] (0 - 180)
            constexpr ManifestEntry LEFTGIMBAL{3003, 2, DataTypes::INT16_T};
            // [Pan, Tilt] (0 - 180)
            constexpr ManifestEntry RIGHTGIMBAL{3004, 2, DataTypes::INT16_T};
            // [Pan, Tilt] (0 - 180)
            constexpr ManifestEntry BACKGIMBAL{3005, 2, DataTypes::INT16_T};
            // [R, G, B] (brightness 0 - 255)
            constexpr ManifestEntry LEDRGB{3006, 3, DataTypes::UINT8_T};
            // [Color] (RGBA)
            constexpr ManifestEntry BACKIMAGE{3007, 256, DataTypes::UINT32_T};
            // [R, G, B] (brightness 0 - 255)
            constexpr ManifestEntry INTERNALRGB{3008, 3, DataTypes::UINT8_T};
            // [Color] (RGBA)
            constexpr ManifestEntry INTERNALIMAGE{3009, 256, DataTypes::UINT32_T};
            // [State] (DisplayState)
            constexpr ManifestEntry STATEDISPLAY{3010, 1, DataTypes::UINT8_T};
            // [Brightness] (0 - 255)
            constexpr ManifestEntry BRIGHTNESS{3011, 1, DataTypes::UINT8_T};
            // [Mode] (0: Teleop 1: Autonomy)
            constexpr ManifestEntry SETWATCHDOGMODE{3012, 1, DataTypes::UINT8_T};
            // [Message] (null terminated string)
            constexpr ManifestEntry LEDTEXT{3013, 256, DataTypes::CHAR};
        }

        // Telemetry
        namespace Telemetry
        {
            // [FL, ML, BL, FR, MR, BR] (-1 - 1) -> (-100% - 100%)
            constexpr ManifestEntry MOTORSPEEDS{3100, 6, DataTypes::FLOAT_T};
            // [FL, ML, BL, FR, MR, BR] (A)
            constexpr ManifestEntry MOTORCURRENTS{3101, 6, DataTypes::FLOAT_T};
            // [FL, ML, BL, FR, MR, BR] (A battery side)
            constexpr ManifestEntry VESCCURRENTS{3102, 6, DataTypes::FLOAT_T};
            // [Roll, Pitch] (deg)
            constexpr ManifestEntry IMUDATA{3103, 2, DataTypes::FLOAT_T};
            // [X, Y, Z] (m/s2)
            constexpr ManifestEntry ACCELEROMETERDATA{3104, 3, DataTypes::FLOAT_T};
            // [FanSpeed, BoardTemperature, OtherTemperature] (rpm, C, C)
            constexpr ManifestEntry THERMAL{3105, 3, DataTypes::FLOAT_T};
        }

        // Error
        namespace Errors
        {
            // [MotorID, FaultCode]
            constexpr ManifestEntry VESCFAULT{3200, 2, DataTypes::UINT8_T};
        }
        
        // Enums
        enum class MOTORS
        {
            FRONT_LEFT = 0,
            MIDDLE_LEFT = 1,
            BACK_LEFT = 2,
            FRONT_RIGHT = 3,
            MIDDLE_RIGHT = 4,
            BACK_RIGHT = 5
        }; 

        enum class DISPLAYSTATE
        {
            TELEOP = 0,
            AUTONOMY = 1,
            REACHED_GOAL = 2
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

    }    // namespace Core

    /******************************************************************************
     * @brief PMS Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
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
            // [Motor, Core, Aux] (bitmask enable)
            constexpr ManifestEntry ENABLEBUS{4003, 1, DataTypes::UINT8_T};
            // [Motor, Core, Aux] (bitmask disable)
            constexpr ManifestEntry DISABLEBUS{4004, 1, DataTypes::UINT8_T};
            // [Motor, Core, Aux] (bitmask enabled)
            constexpr ManifestEntry SETBUS{4005, 1, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [PackCurrent, AuxCurrent, LowCurrent, NetworkCurrent, RadioM2Current, RadioM9Current, Cell1Voltage, Cell2Voltage, Cell3Voltage, Cell4Voltage, Cell5Voltage, Cell6Voltage] (A, A, A, A, A, A, V, V, V, V, V, V)
            constexpr ManifestEntry CURRENTANDVOLTAGE{4100, 12, DataTypes::FLOAT_T};
            // [Motor, Core, Aux, RadioM2, RadioM9, Network] (bitmask enabled)
            constexpr ManifestEntry BUSSTATUS{4101, 1, DataTypes::UINT8_T};
        }

        // Error
        namespace Errors
        {
            // Higher current draw than the battery can support. Rover will Reboot automatically
            constexpr ManifestEntry PACKOVERCURRENT{4200, 0, DataTypes::UINT8_T};
            // [C1, C2, C3, C4, C5, C6] (bitmask undervolt) Rover will EStop automatically
            constexpr ManifestEntry CELLUNDERVOLTAGE{4201, 1, DataTypes::UINT8_T};
            // [C1, C2, C3, C4, C5, C6] (bitmask critical) Rover will Suicide automatically
            constexpr ManifestEntry CELLCRITICAL{4202, 1, DataTypes::UINT8_T};
            // Aux system current draw too high. Rover will disable Aux bus automatically
            constexpr ManifestEntry AUXOVERCURRENT{4203, 0, DataTypes::UINT8_T};
        }
    }    // namespace PMS

    /******************************************************************************
     * @brief Nav Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace Nav
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 104};

        // Commands
        namespace Commands
        {}
        // Telemetry
        namespace Telemetry
        {
            // [Lat, Lon, Alt, HorizontalAccuracy, VerticalAccuracy, HeadingAccuracy, FixType, IsDifferential] (deg, deg, m, m, m, deg, ublox_navpvt fix type http://docs.ros.org/en/noetic/api/ublox_msgs/html/msg/NavPVT.html, bool)
            constexpr ManifestEntry GPSLATLONALT{6100, 8, DataTypes::DOUBLE_T};
            // [Heading] (0 - 360)
            constexpr ManifestEntry COMPASSDATA{6102, 1, DataTypes::FLOAT_T};
            // [Satellites]
            constexpr ManifestEntry SATELLITECOUNTDATA{6103, 1, DataTypes::UINT8_T};
        }

        // Error
        namespace Errors
        {
            // 
            constexpr ManifestEntry GPSLOCKERROR{6200, 0, DataTypes::UINT8_T};
        }
    }    // namespace Nav

    /******************************************************************************
     * @brief SignalStack Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace SignalStack
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 100, 101};

        // Commands
        namespace Commands
        {
            // [Speed] (-1000 - 1000) -> (-100% - 100%)
            constexpr ManifestEntry OPENLOOP{7000, 1, DataTypes::INT16_T};
            // [Heading] (0 - 360)
            constexpr ManifestEntry SETANGLETARGET{7001, 1, DataTypes::FLOAT_T};
            // [Rover Lat, Rover Lon, Basestation Lat, Basestation Lon] (-90 - 90, -180 - 180, -90 - 90, -180 - 180)
            constexpr ManifestEntry SETGPSTARGET{7002, 4, DataTypes::DOUBLE_T};
            // [Enabled]
            constexpr ManifestEntry WATCHDOGOVERRIDE{7003, 1, DataTypes::UINT8_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [Heading] (0 - 360)
            constexpr ManifestEntry COMPASSANGLE{7100, 1, DataTypes::FLOAT_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace SignalStack

    /******************************************************************************
     * @brief Arm Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace Arm
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 107};

        // Commands
        namespace Commands
        {
            // [X, J2, J3, J4, J5, J6] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry OPENLOOP{8000, 6, DataTypes::INT16_T};
            // [X, J2, J3, J4, J5, J6] (in, deg, deg, deg, deg, deg)
            constexpr ManifestEntry TARGETANGLE{8001, 6, DataTypes::FLOAT_T};
            // [X, J2, J3, J4, J5, J6] (in, deg, deg, deg, deg, deg)
            constexpr ManifestEntry TARGETANGLEINCREMENT{8002, 6, DataTypes::FLOAT_T};
            // [Gripper] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry GRIPPEROPENLOOP{8003, 1, DataTypes::INT16_T};
            // [X, Y, Z, J4, J5, J6] (in, in, in, deg, deg, deg)
            constexpr ManifestEntry IKPOSITION{8004, 6, DataTypes::FLOAT_T};
            // [X, Y, Z, J4, J5, J6] (in, in, in, deg, deg, deg)
            constexpr ManifestEntry IKWRISTINCREMENT{8005, 6, DataTypes::FLOAT_T};
            // [TX, TY, TZ, RX, RY, RZ] (in, in, in, deg, deg, deg)
            constexpr ManifestEntry IKWORLDINCREMENT{8006, 6, DataTypes::FLOAT_T};
            // [Enabled]
            constexpr ManifestEntry LASER{8007, 1, DataTypes::UINT8_T};
            // [Position] (0 - 180)
            constexpr ManifestEntry LINEARSERVO{8008, 1, DataTypes::UINT8_T};
            // [Position] (0 - 180)
            constexpr ManifestEntry CACHE{8009, 1, DataTypes::UINT8_T};
            // [Enabled]
            constexpr ManifestEntry WATCHDOGOVERRIDE{8010, 1, DataTypes::UINT8_T};
            // [X+, X-, J2+, J2-, J3+, J3-, J4+, J4-, J5+, J5-] (bitmask override enabled)
            constexpr ManifestEntry LIMITSWITCHOVERRIDE{8011, 1, DataTypes::UINT16_T};
            // [X, J2, J3, J4, J5, J6] (bitmask override enabled)
            constexpr ManifestEntry CLOSEDLOOPOVERRIDE{8012, 1, DataTypes::UINT8_T};
            // [X, Roll] (bitmask start calibration)
            constexpr ManifestEntry CALIBRATEENCODER{8013, 1, DataTypes::UINT8_T};
            // [X+, X-, J2+, J2-, J3+, J3-, J4+, J4-, J5+, J5-] (bitmask override enabled)
            constexpr ManifestEntry SOFTLIMITOVERRIDE{8014, 1, DataTypes::UINT16_T};
            // [Pan, Tilt] (0 - 180)
            constexpr ManifestEntry ARMGIMBAL1{8015, 2, DataTypes::INT16_T};
            // [Pan, Tilt] (0 - 180)
            constexpr ManifestEntry ARMGIMBAL2{8016, 2, DataTypes::INT16_T};
            // [TX, TY, TZ, RX, RY, RZ] (in, in, in, deg, deg, deg)
            constexpr ManifestEntry IKTOOLINCREMENT{8017, 6, DataTypes::FLOAT_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [X, J2, J3, J4, J5, J6, GX, GY, GZ] (in, deg, deg, deg, deg, deg, in, in, in)
            constexpr ManifestEntry POSITION{8100, 9, DataTypes::FLOAT_T};
            // [X+, X-, J2+, J2-, J3+, J3-, J4+, J4-, J5+, J5-] (bitmask depressed)
            constexpr ManifestEntry LIMITSWITCH{8101, 1, DataTypes::UINT16_T};
            // [X+, X-, J2+, J2-, J3+, J3-, J4+, J4-, J5+, J5-] (bitmask triggered)
            constexpr ManifestEntry SOFTLIMIT{8102, 1, DataTypes::UINT16_T};
            // [X, J2, J3, J4, J5, J6, G] (ping time ms)
            constexpr ManifestEntry SMOCOPING{8103, 7, DataTypes::UINT16_T};
            // [X, J2, J3, J4, J5, J6] (in, deg, deg, deg, deg, deg)
            constexpr ManifestEntry TARGET{8104, 6, DataTypes::FLOAT_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace Arm

    /******************************************************************************
     * @brief Auger Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace Auger
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 2, 108};

        // Commands
        namespace Commands
        {
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry AUGERAXIS{9000, 1, DataTypes::INT16_T};
            // [AugerAxis+, AugerAxis-] (bitmask override enabled)
            constexpr ManifestEntry LIMITSWITCHOVERRIDE{9001, 1, DataTypes::UINT8_T};
            // Request calibration of the AugerAxis encoder
            constexpr ManifestEntry CALIBRATEENCODER{9002, 0, DataTypes::UINT8_T};
            // [Speed] (-1000 - 1000) -> (-100% - 100%)
            constexpr ManifestEntry AUGER{9003, 1, DataTypes::INT16_T};
            // [Enabled]
            constexpr ManifestEntry WATCHDOGOVERRIDE{9004, 1, DataTypes::UINT8_T};
            // [Enum (LEDSTATE)] (0-2)
            constexpr ManifestEntry LED{9005, 1, DataTypes::UINT8_T};
            // [Servo Position] (0 - 180)
            constexpr ManifestEntry SOILWASHSERVO{9006, 1, DataTypes::INT16_T};
            // [Servo Position] (0 - 180)
            constexpr ManifestEntry CHEMICALWASHSERVO{9007, 2, DataTypes::INT16_T};
            // [Pan, Tilt] (0 - 180)
            constexpr ManifestEntry AUGERGIMBAL{9008, 2, DataTypes::INT16_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [AugerAxis] (in)
            constexpr ManifestEntry POSITION{9100, 1, DataTypes::FLOAT_T};
            // [AugerSpeed] (rpm)
            constexpr ManifestEntry AUGERSPEED{9101, 1, DataTypes::FLOAT_T};
            // [AugerAxis+, AugerAxis-] (bitmask depressed)
            constexpr ManifestEntry LIMITSWITCH{9102, 1, DataTypes::UINT8_T};
            // [Temperature, Humidity] (C, relative %)
            constexpr ManifestEntry ENVIRONMENTAL{9103, 2, DataTypes::FLOAT_T};
            // [AugerCurrent] (A)
            constexpr ManifestEntry AUGERCURRENT{9104, 1, DataTypes::FLOAT_T};
            // [AugerAxis] (ping time ms)
            constexpr ManifestEntry SMOCOPING{9105, 1, DataTypes::UINT16_T};
            // [LEDTimer] (ms)
            constexpr ManifestEntry LEDSTATUS{9106, 1, DataTypes::INT32_T};
        }

        // Error
        namespace Errors
        {}
        
        // Enums
        enum class LEDSTATE
        {
            OFF = 0,
            WHITE = 1,
            UV = 2
        }; 

    }    // namespace Auger

    /******************************************************************************
     * @brief Autonomy Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @brief AF Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace AF
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 3, 105};

        // Commands
        namespace Commands
        {
            // [Speed] (-32768 - 32767) -> (-100% - 100%)
            constexpr ManifestEntry INSTRUMENTSAXIS{16000, 1, DataTypes::INT16_T};
            // [InstrumentsAxis+, InstrumentsAxis-] (bitmask override enabled)
            constexpr ManifestEntry LIMITSWITCHOVERRIDE{16001, 1, DataTypes::UINT8_T};
            // Request calibration of the InstrumentsAxis encoder
            constexpr ManifestEntry CALIBRATEENCODER{16002, 0, DataTypes::UINT8_T};
            // [Enabled]
            constexpr ManifestEntry WATCHDOGOVERRIDE{16003, 1, DataTypes::UINT8_T};
            // [Enabled]
            constexpr ManifestEntry LASER{16004, 1, DataTypes::UINT8_T};
            // [Integration Time, Sample Count] (ms, n)
            constexpr ManifestEntry REQUESTRAMANREADING{16005, 2, DataTypes::UINT32_T};
        }

        // Telemetry
        namespace Telemetry
        {
            // [InstrumentsAxis, TOF] (mm, mm)
            constexpr ManifestEntry POSITION{16100, 2, DataTypes::UINT16_T};
            // [InstrumentsAxis+, InstrumentsAxis-] (bitmask depressed)
            constexpr ManifestEntry LIMITSWITCH{16101, 1, DataTypes::UINT8_T};
            // Raman CCD elements 0-511
            constexpr ManifestEntry RAMANREADING_PART1{16102, 512, DataTypes::UINT16_T};
            // Raman CCD elements 512-1023
            constexpr ManifestEntry RAMANREADING_PART2{16103, 512, DataTypes::UINT16_T};
            // Raman CCD elements 1024-1535
            constexpr ManifestEntry RAMANREADING_PART3{16104, 512, DataTypes::UINT16_T};
            // Raman CCD elements 1536-2047
            constexpr ManifestEntry RAMANREADING_PART4{16105, 512, DataTypes::UINT16_T};
            // Raman CCD elements 2048-2559
            constexpr ManifestEntry RAMANREADING_PART5{16106, 512, DataTypes::UINT16_T};
            // [InstrumentsAxis] (ping time ms)
            constexpr ManifestEntry SMOCOPING{16107, 1, DataTypes::UINT16_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace AF

    /******************************************************************************
     * @brief DroneGPS Board IP Address, Commands, Telemetry, and Error Packet 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
     ******************************************************************************/
    namespace DroneGPS
    {
        // IP Address
        constexpr AddressEntry IP_ADDRESS{192, 168, 100, 102};

        // Commands
        namespace Commands
        {}
        // Telemetry
        namespace Telemetry
        {
            // [Lat, Lon, Alt, HorizontalAccuracy, VerticalAccuracy, HeadingAccuracy, FixType, Heading, Satellites] (deg, deg, m, m, m, deg, Ardupilot GPS fix type https://mavlink.io/en/messages/common.html#GPS_FIX_TYPE, 0 - 360, Satellite number)
            constexpr ManifestEntry DRONEPOSE{17100, 9, DataTypes::DOUBLE_T};
        }

        // Error
        namespace Errors
        {}
    }    // namespace DroneGPS

    /******************************************************************************
     * @brief RoveSoSimulator Board IP Address, Commands, Telemetry, and Error 
     *
     * @author Missouri S&T - Mars Rover Design Team
     * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @date 2026-12-07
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
     * @date 2026-12-07
     ******************************************************************************/
    const std::vector<BoardEntry> BOARDS{
        {
            BoardID::CORE,
            Core::IP_ADDRESS,
            {
                Core::Commands::DRIVELEFTRIGHT,
                Core::Commands::DRIVEINDIVIDUAL,
                Core::Commands::WATCHDOGOVERRIDE,
                Core::Commands::LEFTGIMBAL,
                Core::Commands::RIGHTGIMBAL,
                Core::Commands::BACKGIMBAL,
                Core::Commands::LEDRGB,
                Core::Commands::BACKIMAGE,
                Core::Commands::INTERNALRGB,
                Core::Commands::INTERNALIMAGE,
                Core::Commands::STATEDISPLAY,
                Core::Commands::BRIGHTNESS,
                Core::Commands::SETWATCHDOGMODE,
                Core::Commands::LEDTEXT,
            },
            {
                Core::Telemetry::MOTORSPEEDS,
                Core::Telemetry::MOTORCURRENTS,
                Core::Telemetry::VESCCURRENTS,
                Core::Telemetry::IMUDATA,
                Core::Telemetry::ACCELEROMETERDATA,
                Core::Telemetry::THERMAL,
            },
            {
                Core::Errors::VESCFAULT,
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
                PMS::Telemetry::CURRENTANDVOLTAGE,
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
            BoardID::NAV,
            Nav::IP_ADDRESS,
            {
            },
            {
                Nav::Telemetry::GPSLATLONALT,
                Nav::Telemetry::COMPASSDATA,
                Nav::Telemetry::SATELLITECOUNTDATA,
            },
            {
                Nav::Errors::GPSLOCKERROR,
            },
        },
        {
            BoardID::SIGNALSTACK,
            SignalStack::IP_ADDRESS,
            {
                SignalStack::Commands::OPENLOOP,
                SignalStack::Commands::SETANGLETARGET,
                SignalStack::Commands::SETGPSTARGET,
                SignalStack::Commands::WATCHDOGOVERRIDE,
            },
            {
                SignalStack::Telemetry::COMPASSANGLE,
            },
            {
            },
        },
        {
            BoardID::ARM,
            Arm::IP_ADDRESS,
            {
                Arm::Commands::OPENLOOP,
                Arm::Commands::TARGETANGLE,
                Arm::Commands::TARGETANGLEINCREMENT,
                Arm::Commands::GRIPPEROPENLOOP,
                Arm::Commands::IKPOSITION,
                Arm::Commands::IKWRISTINCREMENT,
                Arm::Commands::IKWORLDINCREMENT,
                Arm::Commands::LASER,
                Arm::Commands::LINEARSERVO,
                Arm::Commands::CACHE,
                Arm::Commands::WATCHDOGOVERRIDE,
                Arm::Commands::LIMITSWITCHOVERRIDE,
                Arm::Commands::CLOSEDLOOPOVERRIDE,
                Arm::Commands::CALIBRATEENCODER,
                Arm::Commands::SOFTLIMITOVERRIDE,
                Arm::Commands::ARMGIMBAL1,
                Arm::Commands::ARMGIMBAL2,
                Arm::Commands::IKTOOLINCREMENT,
            },
            {
                Arm::Telemetry::POSITION,
                Arm::Telemetry::LIMITSWITCH,
                Arm::Telemetry::SOFTLIMIT,
                Arm::Telemetry::SMOCOPING,
                Arm::Telemetry::TARGET,
            },
            {
            },
        },
        {
            BoardID::AUGER,
            Auger::IP_ADDRESS,
            {
                Auger::Commands::AUGERAXIS,
                Auger::Commands::LIMITSWITCHOVERRIDE,
                Auger::Commands::CALIBRATEENCODER,
                Auger::Commands::AUGER,
                Auger::Commands::WATCHDOGOVERRIDE,
                Auger::Commands::LED,
                Auger::Commands::SOILWASHSERVO,
                Auger::Commands::CHEMICALWASHSERVO,
                Auger::Commands::AUGERGIMBAL,
            },
            {
                Auger::Telemetry::POSITION,
                Auger::Telemetry::AUGERSPEED,
                Auger::Telemetry::LIMITSWITCH,
                Auger::Telemetry::ENVIRONMENTAL,
                Auger::Telemetry::AUGERCURRENT,
                Auger::Telemetry::SMOCOPING,
                Auger::Telemetry::LEDSTATUS,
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
            BoardID::AF,
            AF::IP_ADDRESS,
            {
                AF::Commands::INSTRUMENTSAXIS,
                AF::Commands::LIMITSWITCHOVERRIDE,
                AF::Commands::CALIBRATEENCODER,
                AF::Commands::WATCHDOGOVERRIDE,
                AF::Commands::LASER,
                AF::Commands::REQUESTRAMANREADING,
            },
            {
                AF::Telemetry::POSITION,
                AF::Telemetry::LIMITSWITCH,
                AF::Telemetry::RAMANREADING_PART1,
                AF::Telemetry::RAMANREADING_PART2,
                AF::Telemetry::RAMANREADING_PART3,
                AF::Telemetry::RAMANREADING_PART4,
                AF::Telemetry::RAMANREADING_PART5,
                AF::Telemetry::SMOCOPING,
            },
            {
            },
        },
        {
            BoardID::DRONEGPS,
            DroneGPS::IP_ADDRESS,
            {
            },
            {
                DroneGPS::Telemetry::DRONEPOSE,
            },
            {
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
     * @date 2026-12-07
     ******************************************************************************/
    namespace Helpers
    {
        inline const BoardEntry& FindBoardById(uint16_t unDataId)
        {
            switch (static_cast<BoardID>(unDataId / 1000))
            {
                case BoardID::CORE: return BOARDS[0];
                case BoardID::PMS: return BOARDS[1];
                case BoardID::NAV: return BOARDS[2];
                case BoardID::SIGNALSTACK: return BOARDS[3];
                case BoardID::ARM: return BOARDS[4];
                case BoardID::AUGER: return BOARDS[5];
                case BoardID::AUTONOMY: return BOARDS[6];
                case BoardID::CAMERA1: return BOARDS[7];
                case BoardID::CAMERA2: return BOARDS[8];
                case BoardID::CAMERASERVER: return BOARDS[9];
                case BoardID::AF: return BOARDS[10];
                case BoardID::DRONEGPS: return BOARDS[11];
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
