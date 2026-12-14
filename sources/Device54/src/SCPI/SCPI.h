#pragma once
#include "LAN/TCP.h"
#include "Settings/SettingsTypes.h"


#define ENTER_ANALYSIS                                  \
    Word parameter;                                     \
    if (SU::GetWord((pchar)buffer, &parameter, 0)) {    \
        uint8 value = GetValueFromMap(map, &parameter); \
        if (value < 255) {

#define LEAVE_ANALYSIS   }                              \
        else SCPI_SEND(":DATA ERROR")                   \
        }


#ifdef GUI
// В эмуляторе единственный приёмник — окно консоли SCPI.
#define SCPI_SEND(...)                                  \
    VCP::SendStringAsynch(__VA_ARGS__);

#define SCPI_SEND_RAW(...)                              \
    VCP::SendStringAsynchRAW(__VA_ARGS__);
#else
#define SCPI_SEND(...)                                  \
    VCP::SendStringAsynch(__VA_ARGS__);                 \
    TCP::SendString(__VA_ARGS__);

#define SCPI_SEND_RAW(...)                              \
    VCP::SendStringAsynchRAW(__VA_ARGS__);              \
    TCP::SendStringRAW(__VA_ARGS__);
#endif

#define ENTER_PARSE_FUNC(funcName)                      \
void funcName(uint8 *buffer)                            \
{                                                       \
    static const StructCommand commands[] =             \
    {

#define LEAVE_PARSE_FUNC                                \
        {0, 0}                                          \
    };                                                  \
    SCPI::ProcessingCommand(commands, buffer);          \
}



struct StructCommand
{
    char        *name;
    pFuncVU8    func;
};



namespace SCPI
{
    void AddNewData(uint8 *buffer, uint length);
    void Update();
    void ProcessingCommand(const StructCommand *commands, uint8 *buffer);
    bool FirstIsInt(uint8 *buffer, int *value, int min, int max);
    void SendDataChannel(Channel);

    namespace INPUT
    {
        extern bool needRunFPGA;        // Признак того, что нужно запустить процесс сбора информации
        extern bool needStopFPGA;       // Признак того, что нужно оставновить процесс собра информации
        extern bool needReset;          // Признак того, что нужно сбросить настройки
        extern bool needAutoscale;      // Признак того, что нужно найти сигнал
        extern bool needSendData[2];    // Признак того, что нужно отослать данные канала
    };
};
