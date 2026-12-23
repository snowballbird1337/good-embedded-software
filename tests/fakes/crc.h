#ifndef TEST_CRC_H
#define TEST_CRC_H

#include <stdint.h>

typedef struct
{
    uint32_t unused;
} CRC_TypeDef;

typedef struct
{
    uint32_t DefaultPolynomialUse;
    uint32_t DefaultInitValueUse;
    uint32_t InputDataInversionMode;
    uint32_t OutputDataInversionMode;
} CRC_InitTypeDef;

typedef struct
{
    CRC_TypeDef *Instance;
    CRC_InitTypeDef Init;
    uint32_t InputDataFormat;
} CRC_HandleTypeDef;

typedef enum
{
    HAL_OK = 0,
    HAL_ERROR = 1
} HAL_StatusTypeDef;

extern CRC_TypeDef test_crc_instance;
extern int test_hal_crc_init_calls;
extern int test_error_handler_calls;
extern int test_crc_clock_enable_calls;
extern int test_crc_clock_disable_calls;

#define CRC (&test_crc_instance)
#define DEFAULT_POLYNOMIAL_ENABLE 1U
#define DEFAULT_INIT_VALUE_ENABLE 2U
#define CRC_INPUTDATA_INVERSION_NONE 3U
#define CRC_OUTPUTDATA_INVERSION_DISABLE 4U
#define CRC_INPUTDATA_FORMAT_BYTES 5U

#define __HAL_RCC_CRC_CLK_ENABLE() (++test_crc_clock_enable_calls)
#define __HAL_RCC_CRC_CLK_DISABLE() (++test_crc_clock_disable_calls)

#ifdef __cplusplus
extern "C" {
#endif

extern CRC_HandleTypeDef hcrc;
void MX_CRC_Init(void);
void HAL_CRC_MspInit(CRC_HandleTypeDef *crcHandle);
void HAL_CRC_MspDeInit(CRC_HandleTypeDef *crcHandle);
HAL_StatusTypeDef HAL_CRC_Init(CRC_HandleTypeDef *crcHandle);
void Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif
