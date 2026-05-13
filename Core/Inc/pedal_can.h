#ifndef __PEDAL_CAN_H
#define __PEDAL_CAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

HAL_StatusTypeDef PedalCan_Init(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef PedalCan_Send(CAN_HandleTypeDef *hcan, uint16_t throttle, uint16_t brake, uint16_t clutch);
HAL_StatusTypeDef PedalCan_SendRaw(CAN_HandleTypeDef *hcan, uint16_t throttle, uint16_t brake, uint16_t clutch);

#ifdef __cplusplus
}
#endif

#endif /* __PEDAL_CAN_H */
