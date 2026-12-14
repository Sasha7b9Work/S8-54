#include "defines.h"
#include "Tests/TestFramework.h"
#include "Display/DisplayTypes.h"
#include "Display/Grid.h"
#include "FPGA/FPGAMath.h"
#include "FPGA/FPGATypes.h"


TEST_CASE(FPGAMath_RShift)
{
    TEST_CHECK_EQ(MathFPGA::RShift2Rel(0, Range_500mV), RShiftZero);
    TEST_CHECK_EQ(MathFPGA::RShift2Pixels(RShiftZero, 100), 0);

    const int shifted = RShiftZero + (int)(STEP_RSHIFT * 200);
    TEST_CHECK_NEAR(MathFPGA::RShift2Pixels((uint16)shifted, 100), 100.0, 1.0);
}


TEST_CASE(FPGAMath_TimeCursor)
{
    const float one = MathFPGA::TimeCursor(1.0f, TBase_1ms);

    TEST_CHECK(one > 0.0f);
    TEST_CHECK_NEAR(MathFPGA::TimeCursor(2.0f, TBase_1ms), one * 2.0f, one * 1e-6f);
    TEST_CHECK_NEAR(MathFPGA::TimeCursor(0.0f, TBase_1ms), 0.0f, 1e-12);
}


TEST_CASE(FPGAMath_VoltagePointRoundTrip)
{
    const uint8 points[] = { 0, 64, 128, 192, 255 };

    for (size_t i = 0; i < sizeof(points) / sizeof(points[0]); i++)
    {
        const float voltage = MathFPGA::Point2Voltage(points[i], Range_1V, RShiftZero);
        const uint8 point = MathFPGA::Voltage2Point(voltage, Range_1V, RShiftZero);

        TEST_CHECK_NEAR(point, points[i], 1.0);
    }
}


TEST_CASE(FPGAMath_PointsRelToVoltage)
{
    const uint8 points[] = { MIN_VALUE, AVE_VALUE, MAX_VALUE };
    float voltage[3] = { 0.0f, 0.0f, 0.0f };

    MathFPGA::PointsRel2Voltage(points, 3, Range_1V, RShiftZero, voltage);

    TEST_CHECK(voltage[0] < voltage[1]);
    TEST_CHECK(voltage[1] < voltage[2]);
}