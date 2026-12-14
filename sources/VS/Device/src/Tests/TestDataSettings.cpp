#include "defines.h"
#include "Tests/TestFramework.h"
#include "Data/DataSettings.h"
#include "Settings/Settings.h"


TEST_CASE(DataSettings_BytesInChannel)
{
    struct Case
    {
        ENumPointsFPGA::E points;
        PeakDetMode peakDet;
        int expected;
    };

    const Case cases[] =
    {
        { ENumPointsFPGA::_512, PeakDet_Disabled, 512 },
        { ENumPointsFPGA::_512, PeakDet_Enabled, 1024 },
        { ENumPointsFPGA::_512, PeakDet_Average, 1024 },
        { ENumPointsFPGA::_1k, PeakDet_Disabled, 1024 },
        { ENumPointsFPGA::_1k, PeakDet_Enabled, 2048 },
        { ENumPointsFPGA::_1k, PeakDet_Average, 2048 },
        { ENumPointsFPGA::_2k, PeakDet_Disabled, 2048 },
        { ENumPointsFPGA::_2k, PeakDet_Enabled, 4096 },
        { ENumPointsFPGA::_2k, PeakDet_Average, 4096 },
        { ENumPointsFPGA::_4k, PeakDet_Disabled, 4096 },
        { ENumPointsFPGA::_4k, PeakDet_Enabled, 8192 },
        { ENumPointsFPGA::_4k, PeakDet_Average, 8192 },
        { ENumPointsFPGA::_8k, PeakDet_Disabled, 8192 },
        { ENumPointsFPGA::_8k, PeakDet_Enabled, 16384 },
        { ENumPointsFPGA::_8k, PeakDet_Average, 16384 },
        { ENumPointsFPGA::_16k, PeakDet_Disabled, 16384 },
        { ENumPointsFPGA::_16k, PeakDet_Enabled, 32768 },
        { ENumPointsFPGA::_16k, PeakDet_Average, 16384 },
        { ENumPointsFPGA::_32k, PeakDet_Disabled, 32768 },
        { ENumPointsFPGA::_32k, PeakDet_Enabled, 32768 },
        { ENumPointsFPGA::_32k, PeakDet_Average, 32768 }
    };

    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++)
    {
        DataSettings settings = {};
        settings.enumPoints = cases[i].points;
        settings.peackDet = cases[i].peakDet;

        TEST_CHECK_EQ(settings.BytesInChannel(), cases[i].expected);
    }
}


TEST_CASE(DataSettings_Fill)
{
    Settings saved = set;

    set.chan_Enable[A] = true;
    set.chan_Enable[B] = false;
    set.chan_Inverse[A] = true;
    set.chan_Range[A] = Range_1V;
    set.chan_RShiftRel[A] = 1234;
    set.time_TBase = TBase_1ms;
    set.time_TShiftRel = -25;
    set.time_PeakDet = PeakDet_Enabled;
    set.mem_ENumPointsFPGA = ENumPointsFPGA::_2k;

    DataSettings settings;
    settings.Fill();

    TEST_CHECK_EQ(settings.enableA, 1u);
    TEST_CHECK_EQ(settings.enableB, 0u);
    TEST_CHECK_EQ(settings.inverseA, 1u);
    TEST_CHECK_EQ(settings.range[A], (uint8)Range_1V);
    TEST_CHECK_EQ(settings.rShift[A], 1234u);
    TEST_CHECK_EQ(settings.tBase, (uint)TBase_1ms);
    TEST_CHECK_EQ(settings.tShift, -25);
    TEST_CHECK_EQ(settings.peackDet, (uint)PeakDet_Enabled);
    TEST_CHECK_EQ(settings.enumPoints, (uint)ENumPointsFPGA::_2k);

    set = saved;
}