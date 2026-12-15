#include "defines.h"
#include "globals.h"
#include "Log.h"
#include "Sound.h"
#include "stub.h"
#include "Settings/Settings.h"
#include "Hardware/Timer.h"
#include "Utils/Math.h"
#include <math.h>


#define POINTS_IN_PERIOD_SOUND 10
#define PWM_SLOTS 64
#define PWM_BUFFER_SIZE (POINTS_IN_PERIOD_SOUND * PWM_SLOTS)

// PA4: младшие 16 бит BSRR устанавливают вывод, старшие - сбрасывают
#define PWM_PIN_MASK        0x0010u
#define PWM_SET_MASK        PWM_PIN_MASK
#define PWM_RESET_MASK      (PWM_PIN_MASK << 16)

static uint pwmBuffer[PWM_BUFFER_SIZE] = { 0 };
static float frequency = 0.0f;
static float amplitude = 0.0f;
static TypeWave typeWave = TypeWave_Sine;
static bool soundWarnIsBeep = false;
static bool buttonIsPressed = false;    ///< \brief Когда запускается звук нажатой кнопки, устанавливается этот флаг, чтобы знать,
                                        /// проигрывать ли знак отпускания
static volatile bool isBeep = false;


#ifndef GUI
static TIM_HandleTypeDef htim8 =
{
    TIM8, {}, HAL_TIM_ACTIVE_CHANNEL_1, {}, HAL_UNLOCKED, HAL_TIM_STATE_RESET
};

static DMA_HandleTypeDef hdmaSound =
{
    DMA2_Stream1,
    {
        DMA_CHANNEL_7,
        DMA_MEMORY_TO_PERIPH,
        DMA_PINC_DISABLE,
        DMA_MINC_ENABLE,
        DMA_PDATAALIGN_WORD,
        DMA_MDATAALIGN_WORD,
        DMA_CIRCULAR,
        DMA_PRIORITY_MEDIUM,
        DMA_FIFOMODE_DISABLE,
        DMA_FIFO_THRESHOLD_HALFFULL,
        DMA_MBURST_SINGLE,
        DMA_PBURST_SINGLE
    },
    HAL_UNLOCKED, HAL_DMA_STATE_RESET, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
#endif


static void SetDuty(int index, float value);
static void CalculateSine();
static void CalculateMeandr();
static void CalculateTriangle();
static void SetWave();
static void Stop();
static void StartOutput();
static void StopOutput();
#ifndef GUI
static uint GetTimerClock();
static void ConfigureTimer();
#endif


void Sound::Init()
{
#ifndef GUI
    __HAL_RCC_DMA2_CLK_ENABLE();
    __HAL_RCC_TIM8_CLK_ENABLE();

    GPIO_InitTypeDef gpio =
    {
        GPIO_PIN_4,
        GPIO_MODE_OUTPUT_PP,
        GPIO_NOPULL,
        GPIO_SPEED_HIGH,
        0
    };
    HAL_GPIO_Init(GPIOA, &gpio);
    GPIOA->BSRR = PWM_RESET_MASK;

    htim8.Instance = TIM8;
    htim8.Init.Prescaler = 0;
    htim8.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim8.Init.Period = 1000;
    htim8.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim8.Init.RepetitionCounter = 0;
    HAL_TIM_Base_Init(&htim8);

    hdmaSound.Instance = DMA2_Stream1;
    HAL_DMA_Init(&hdmaSound);

#endif
}


static void Stop()
{
    StopOutput();
    isBeep = false;
    soundWarnIsBeep = false;
}


#ifndef GUI
static uint GetTimerClock()
{
    uint pclk2 = HAL_RCC_GetPCLK2Freq();
    uint hclk = HAL_RCC_GetHCLKFreq();

    return (pclk2 == hclk) ? pclk2 : (pclk2 * 2);
}


static void ConfigureTimer()
{
    float freq = (frequency < 1.0f) ? 1.0f : frequency;
    uint slotRate = (uint)(freq * (float)(POINTS_IN_PERIOD_SOUND * PWM_SLOTS) + 0.5f);

    if (slotRate == 0)
    {
        slotRate = 1;
    }

    uint timerClock = GetTimerClock();
    uint prescaler = 0;
    uint period = timerClock / slotRate;

    while (period > 65536 && prescaler < 65535)
    {
        prescaler++;
        period = timerClock / (prescaler + 1) / slotRate;
    }

    if (period < 2)
    {
        period = 2;
    }

    htim8.Init.Prescaler = prescaler;
    htim8.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim8.Init.Period = period - 1;
    htim8.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim8.Init.RepetitionCounter = 0;
    HAL_TIM_Base_Init(&htim8);
}
#endif


static void StopOutput()
{
#ifndef GUI
    HAL_TIM_Base_Stop(&htim8);
    __HAL_TIM_DISABLE_DMA(&htim8, TIM_DMA_UPDATE);
    HAL_DMA_Abort(&hdmaSound);
    GPIOA->BSRR = PWM_RESET_MASK;
#endif
}


static void StartOutput()
{
#ifndef GUI
    __HAL_TIM_CLEAR_FLAG(&htim8, TIM_FLAG_UPDATE);
    __HAL_TIM_SET_COUNTER(&htim8, 0);

    HAL_DMA_Start(&hdmaSound, (uint32_t)(uint)pwmBuffer, (uint32_t)(uint)&GPIOA->BSRR, PWM_BUFFER_SIZE);

    __HAL_TIM_ENABLE_DMA(&htim8, TIM_DMA_UPDATE);
    HAL_TIM_Base_Start(&htim8);
#endif
}


static void SetDuty(int index, float value)
{
    if (value < 0.0f)
    {
        value = 0.0f;
    }
    if (value > 1.0f)
    {
        value = 1.0f;
    }

    int duty = (int)(value * amplitude * (float)PWM_SLOTS + 0.5f);

    if (duty < 0)
    {
        duty = 0;
    }
    if (duty > PWM_SLOTS)
    {
        duty = PWM_SLOTS;
    }

    int base = index * PWM_SLOTS;

    for (int i = 0; i < duty; i++)
    {
        pwmBuffer[base + i] = PWM_SET_MASK;
    }
    for (int i = duty; i < PWM_SLOTS; i++)
    {
        pwmBuffer[base + i] = PWM_RESET_MASK;
    }
}


static void CalculateSine()
{
    for (int i = 0; i < POINTS_IN_PERIOD_SOUND; i++)
    {
        float value = 0.5f * (sinf(2.0f * PI * (float)i / (float)POINTS_IN_PERIOD_SOUND) + 1.0f);
        SetDuty(i, value);
    }
}


static void CalculateMeandr()
{
    for (int i = 0; i < POINTS_IN_PERIOD_SOUND; i++)
    {
        float value = sinf(2.0f * PI * (float)i / (float)POINTS_IN_PERIOD_SOUND);
        SetDuty(i, value < 0.0f ? 0.0f : 1.0f);
    }
}


static void CalculateTriangle()
{
    const float peak = 1.0f - 1.0f / (float)(POINTS_IN_PERIOD_SOUND - 1);

    for (int i = 0; i < POINTS_IN_PERIOD_SOUND; i++)
    {
        float position = 2.0f * (float)i / (float)(POINTS_IN_PERIOD_SOUND - 1) - 1.0f;
        SetDuty(i, (1.0f - fabsf(position)) / peak);
    }
}


static void SetWave()
{
    if (typeWave == TypeWave_Sine)
    {
        CalculateSine();
    }
    else if (typeWave == TypeWave_Meandr)
    {
        CalculateMeandr();
    }
    else if (typeWave == TypeWave_Triangle)
    {
        CalculateTriangle();
    }

#ifndef GUI
    ConfigureTimer();
#endif
}


static void Sound_Beep(const TypeWave newTypeWave, const float newFreq, const float newAmpl, const int newDuration)
{
    if (soundWarnIsBeep)
    {
        return;
    }
    if (!SOUND_ENABLED)
    {
        return;
    }

    float newAmplitude = newAmpl * SOUND_VOLUME * 80.0f / 100.0f / 100.0f;

    if (frequency != newFreq || amplitude != newAmplitude || typeWave != newTypeWave)
    {
        frequency = newFreq;
        amplitude = newAmplitude;
        typeWave = newTypeWave;

        Stop();
        SetWave();
    }

    Stop();

    isBeep = true;

    StartOutput();

    Timer::SetAndStartOnce(kStopSound, Stop, (uint)newDuration);
}


void Sound::WaitForCompletion()
{
    while (isBeep)
    {
    };
}


void Sound::ButtonPress()
{
    Sound_Beep(TypeWave_Sine, 2000.0f, 0.75f, 50);
    buttonIsPressed = true;
}


void Sound::ButtonRelease()
{
    if (buttonIsPressed)
    {
        Sound_Beep(TypeWave_Sine, 1000.0f, 0.5f, 50);
        buttonIsPressed = false;
    }
}


void Sound::GovernorChangedValue()
{
    Sound_Beep(TypeWave_Sine, 1000.0f, 0.5f, 50);
    buttonIsPressed = false;
}


void Sound::RegulatorShiftRotate()
{
    Sound_Beep(TypeWave_Sine, 1000.0f, 0.05f, 3);
    buttonIsPressed = false;
}


void Sound::RegulatorSwitchRotate()
{
    Sound_Beep(TypeWave_Sine, 500.0f, 0.03f, 75);
    buttonIsPressed = false;
}


void Sound::WarnBeepBad()
{
    Sound_Beep(TypeWave_Meandr, 500.0f, 1.0f, 500);
    soundWarnIsBeep = isBeep;
    buttonIsPressed = false;
}


void Sound::WarnBeepGood()
{
    Sound_Beep(TypeWave_Triangle, 1000.0f, 1.0f, 500);
    soundWarnIsBeep = isBeep;
    buttonIsPressed = false;
}
