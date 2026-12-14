// 2024/01/06 10:03:50 (c) Aleksandr Shevchenko e-mail : Sasha7b9@tut.by
#include "defines.h"
#include "LAN/TCP.h"
#include "GUI/ConsoleSCPI.h"
#include <stdarg.h>
#include <stdio.h>
#include <string>


static std::string rawBuffer;


static void FlushRawBuffer()
{
    if (!rawBuffer.empty())
    {
        ConsoleSCPI::Self()->AddText(rawBuffer.c_str());
        rawBuffer.clear();
    }
}


static void AddToSCPIConsole(char *format, va_list args)
{
    char buffer[4096];

    vsnprintf(buffer, sizeof(buffer), format, args);

    FlushRawBuffer();
    ConsoleSCPI::Self()->AddText(buffer);
}


static void AddRawToSCPIConsole(char *format, va_list args)
{
    char buffer[4096];

    vsnprintf(buffer, sizeof(buffer), format, args);

    rawBuffer += buffer;

    if (rawBuffer.find('\n') != std::string::npos)
    {
        FlushRawBuffer();
    }
}


void TCP::SendString(char *format, ...)
{
    va_list args;
    va_start(args, format);
    AddToSCPIConsole(format, args);
    va_end(args);

    ConsoleSCPI::Self()->AddText("\r\n");
}


void TCP::SendStringRAW(char *format, ...)
{
    va_list args;
    va_start(args, format);
    AddRawToSCPIConsole(format, args);
    va_end(args);
}


bool TCP::IsConnected()
{
    return false;
}
