#pragma once
#include <cstdint>

// Negative Response Codes (UDS)
enum class Nrc : uint8_t {
    PositiveResponse = 0x00,
    GeneralReject = 0x10,
    ServiceNotSupported = 0x11,
    SubFunctionNotSupported = 0x12,
    IncorrectMessageLength = 0x13,
    ConditionsNotCorrect = 0x22,
    SecurityAccessDenied = 0x33,
    RequestOutOfRange = 0x31,
    ServiceNotSupportedInActiveSession = 0x32,
};

// Diagnostic Session
enum class DiagnosticSession : uint8_t {
    Default = 0x01,
    Programming = 0x02,
    Extended = 0x03
};

// Security Level
enum class SecurityLevel : uint8_t {
    Locked = 0,
    Unlocked = 1
};

enum class EcuResetType : uint8_t {
    HardReset = 0x01,
    KeyOffOnReset = 0x02,
    SoftReset = 0x03,
    EnableRapidPowerShutdown = 0x04,
    DisableRapidPowerShutdown = 0x05
};

enum class CommunicationType : uint8_t {
    DefaultSession = 0x00,
    ProgrammingSession = 0x01,
    ExtendedSession = 0x02
};

enum class DtcFormat : uint8_t {
    Format0 = 0x00, // Standard format
    Format1 = 0x01, // Extended format with additional data
};

enum class DtcStatusMask : uint8_t {
    TestFailed = 0x01,
    TestFailedThisOperationCycle = 0x02,
    PendingDTC = 0x04,
    ConfirmedDTC = 0x08,
    TestNotCompletedSinceLastClear = 0x10,
    TestFailedSinceLastClear = 0x20,
    TestNotCompletedThisOperationCycle = 0x40,
    WarningIndicatorRequested = 0x80
};

enum class RoutineControlType : uint8_t {
    StartRoutine = 0x01,
    StopRoutine = 0x02,
    RequestRoutineResults = 0x03
};

enum class RoutineId : uint16_t {
    EraseMemory = 0xFF00,
    CheckProgrammingDependencies = 0xFF01,
    VerifyMemoryChecksum = 0xFF02
};

enum class DataIdentifier : uint16_t {
    VehicleSpeed = 0x0D,
    EngineRPM = 0x0C,
    ThrottlePosition = 0x11,
    BatteryVoltage = 0x42,
    BatteryTemperature = 0x43
};

enum class SecurityAccessType : uint8_t {
    RequestSeed = 0x01,
    SendKey = 0x02
};

enum class MemoryType : uint8_t {
    ProgramMemory = 0x01,
    DataMemory = 0x02,
    EEPROM = 0x03
};

enum class WriteMemoryType : uint8_t {
    NormalWrite = 0x00,
    VerifyWrite = 0x01
};

enum class IOControlType : uint8_t {
    EnableOperation = 0x00,
    DisableOperation = 0x01,
    FreeOperation = 0x02
};

enum class DtcSnapshotRecordType : uint8_t {
    FirstRecord = 0x01,
    SecondRecord = 0x02,
    ThirdRecord = 0x03
};

enum class DtcSnapshotRecordParameter : uint8_t {
    Speed = 0x01,
    Voltage = 0x02,
    EngineRPM = 0x03,
    ThrottlePosition = 0x04
};

enum class UploadDownloadType : uint8_t {
    RequestDownload = 0x34,
    RequestUpload = 0x35,
    TransferData = 0x36,
    RequestTransferExit = 0x37
};

enum class AddressAndLengthFormatIdentifier : uint8_t {
    ALFI_1_1 = 0x11, // 1 byte address, 1 byte length
    ALFI_2_1 = 0x21, // 2 byte address, 1 byte length
    ALFI_2_2 = 0x22, // 2 byte address, 2 byte length
    ALFI_4_2 = 0x42, // 4 byte address, 2 byte length
    ALFI_4_4 = 0x44  // 4 byte address, 4 byte length
};

enum class DtcEntry {
    None = 0x000000,
    OverTemperature = 0x123456,
    LowVoltage = 0x234567,
    HighSpeed = 0x345678
};
