#include <gtest/gtest.h>

#include "crc.h"

CRC_TypeDef test_crc_instance{};
int test_hal_crc_init_calls = 0;
int test_error_handler_calls = 0;
int test_crc_clock_enable_calls = 0;
int test_crc_clock_disable_calls = 0;

extern "C" HAL_StatusTypeDef HAL_CRC_Init(CRC_HandleTypeDef *)
{
    ++test_hal_crc_init_calls;
    return HAL_OK;
}

extern "C" void Error_Handler(void)
{
    ++test_error_handler_calls;
}

TEST(CrcPeripheralInitTest, ConfiguresAndInitializesCrcPeripheral)
{
    test_hal_crc_init_calls = 0;
    test_error_handler_calls = 0;
    test_crc_clock_enable_calls = 0;
    test_crc_clock_disable_calls = 0;

    MX_CRC_Init();

    EXPECT_EQ(hcrc.Instance, CRC);
    EXPECT_EQ(hcrc.Init.DefaultPolynomialUse, DEFAULT_POLYNOMIAL_ENABLE);
    EXPECT_EQ(hcrc.Init.DefaultInitValueUse, DEFAULT_INIT_VALUE_ENABLE);
    EXPECT_EQ(hcrc.Init.InputDataInversionMode, CRC_INPUTDATA_INVERSION_NONE);
    EXPECT_EQ(hcrc.Init.OutputDataInversionMode, CRC_OUTPUTDATA_INVERSION_DISABLE);
    EXPECT_EQ(hcrc.InputDataFormat, CRC_INPUTDATA_FORMAT_BYTES);
    EXPECT_EQ(test_hal_crc_init_calls, 1);
    EXPECT_EQ(test_error_handler_calls, 0);

    HAL_CRC_MspInit(&hcrc);
    HAL_CRC_MspDeInit(&hcrc);
    EXPECT_EQ(test_crc_clock_enable_calls, 1);
    EXPECT_EQ(test_crc_clock_disable_calls, 1);
}
