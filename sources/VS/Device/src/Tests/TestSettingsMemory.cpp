#include "defines.h"
#include "Tests/TestFramework.h"
#include "Settings/SettingsMemory.h"
#include "Data/DataSettings.h"
#include "FPGA/FPGATypes.h"

#include <stdlib.h>


TEST_CASE(SettingsMemory_PointsConversions)
{
    TEST_CHECK_EQ(NumPoints_2_ENumPoints(512), ENumPointsFPGA::_512);
    TEST_CHECK_EQ(NumPoints_2_ENumPoints(1024), ENumPointsFPGA::_1k);
    TEST_CHECK_EQ(NumPoints_2_ENumPoints(16384), ENumPointsFPGA::_16k);
    TEST_CHECK_EQ(NumPoints_2_ENumPoints(32768), ENumPointsFPGA::_32k);
    TEST_CHECK_EQ(NumPoints_2_ENumPoints(1000), ENumPointsFPGA::_512);

    TEST_CHECK_EQ(ENumPoints_2_NumPoints(ENumPointsFPGA::_512), 512);
    TEST_CHECK_EQ(ENumPoints_2_NumPoints(ENumPointsFPGA::_1k), 1024);
    TEST_CHECK_EQ(ENumPoints_2_NumPoints(ENumPointsFPGA::_16k), 16384);
    TEST_CHECK_EQ(ENumPoints_2_NumPoints(ENumPointsFPGA::_32k), 32768);
}


TEST_CASE(SettingsMemory_RequestBytes)
{
    DataSettings settings = {};

    settings.enumPoints = ENumPointsFPGA::_1k;
    settings.peackDet = PeakDet_Disabled;
    TEST_CHECK_EQ(RequestBytesForChannel(A, &settings), FPGA_MAX_POINTS);
    TEST_CHECK_EQ(RequestBytesForChannel(B, &settings), FPGA_MAX_POINTS);

    settings.enumPoints = ENumPointsFPGA::_16k;
    settings.peackDet = PeakDet_Enabled;
    TEST_CHECK_EQ(RequestBytesForChannel(A, &settings), FPGA_MAX_POINTS * 2);
    TEST_CHECK_EQ(RequestBytesForChannel(B, &settings), 0);

    settings.enumPoints = ENumPointsFPGA::_16k;
    settings.peackDet = PeakDet_Disabled;
    TEST_CHECK_EQ(RequestBytesForChannel(A, &settings), FPGA_MAX_POINTS);

    settings.enumPoints = ENumPointsFPGA::_32k;
    settings.peackDet = PeakDet_Disabled;
    TEST_CHECK_EQ(RequestBytesForChannel(A, &settings), FPGA_MAX_POINTS * 2);
    TEST_CHECK_EQ(RequestBytesForChannel(B, &settings), 0);
}


TEST_CASE(SettingsMemory_AllocForChannel)
{
    DataSettings settings = {};
    settings.enumPoints = ENumPointsFPGA::_1k;
    settings.peackDet = PeakDet_Disabled;

    void *memory = AllocMemForChannelFromHeap(A, &settings);
    TEST_CHECK(memory != 0);
    free(memory);

    settings.enumPoints = ENumPointsFPGA::_32k;
    TEST_CHECK(AllocMemForChannelFromHeap(B, &settings) == 0);
}


TEST_CASE(SettingsMemory_CurrentSettingsFallback)
{
    Settings saved = set;

    set.mem_ENumPointsFPGA = ENumPointsFPGA::_1k;
    set.time_PeakDet = PeakDet_Disabled;
    TEST_CHECK_EQ(RequestBytesForChannel(A, 0), FPGA_MAX_POINTS);

    set.mem_ENumPointsFPGA = ENumPointsFPGA::_32k;
    TEST_CHECK_EQ(RequestBytesForChannel(A, 0), FPGA_MAX_POINTS * 2);
    TEST_CHECK_EQ(RequestBytesForChannel(B, 0), 0);

    set = saved;
}