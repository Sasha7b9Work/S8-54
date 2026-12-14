// 2024/01/05 21:42:18 (c) Aleksandr Shevchenko e-mail : Sasha7b9@tut.by
#include "defines.h"
#include "Hardware/FSMC.h"


unsigned int gMemoryBank[0x100000];      // 4 МБ под внешнюю шину FSMC в эмуляторе


void FSMC::Init()
{

}


void FSMC::SetMode(ModeFSMC)
{

}


ModeFSMC FSMC::GetMode()
{
    return ModeFSMC_None;
}


void FSMC::RestoreMode()
{

}


void FSMC::RemoveFunctionAfterSetMode()
{

}


void FSMC::SetFuncitonAfterSetMode(pFuncBV /*func*/)
{

}


bool FSMC::InSetStateMode()
{
    return false;
}
