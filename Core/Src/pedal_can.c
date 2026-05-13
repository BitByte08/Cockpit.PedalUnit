#include "pedal_can.h"

#define PEDAL_CAN_STATUS_ID  0x200U
#define PEDAL_CAN_RAW_ID     0x201U
#define PEDAL_CAN_DLC        6U

static HAL_StatusTypeDef PedalCan_FilterConfig_AllPass(CAN_HandleTypeDef *hcan)
{
  CAN_FilterTypeDef filter = {0};

  filter.FilterActivation = CAN_FILTER_ENABLE;
  filter.FilterBank = 0;
  filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
  filter.FilterIdHigh = 0x0000;
  filter.FilterIdLow = 0x0000;
  filter.FilterMaskIdHigh = 0x0000;
  filter.FilterMaskIdLow = 0x0000;
  filter.FilterMode = CAN_FILTERMODE_IDMASK;
  filter.FilterScale = CAN_FILTERSCALE_32BIT;

  return HAL_CAN_ConfigFilter(hcan, &filter);
}

HAL_StatusTypeDef PedalCan_Init(CAN_HandleTypeDef *hcan)
{
  if (PedalCan_FilterConfig_AllPass(hcan) != HAL_OK)
  {
    return HAL_ERROR;
  }

  return HAL_CAN_Start(hcan);
}

HAL_StatusTypeDef PedalCan_Send(CAN_HandleTypeDef *hcan, uint16_t throttle, uint16_t brake, uint16_t clutch)
{
  CAN_TxHeaderTypeDef txHeader = {0};
  uint8_t txData[PEDAL_CAN_DLC] = {0};
  uint32_t txMailbox = 0U;

  txHeader.StdId = PEDAL_CAN_STATUS_ID;
  txHeader.ExtId = 0U;
  txHeader.IDE = CAN_ID_STD;
  txHeader.RTR = CAN_RTR_DATA;
  txHeader.DLC = PEDAL_CAN_DLC;
  txHeader.TransmitGlobalTime = DISABLE;

  txData[0] = (uint8_t)(throttle & 0xFFU);
  txData[1] = (uint8_t)((throttle >> 8) & 0xFFU);
  txData[2] = (uint8_t)(brake & 0xFFU);
  txData[3] = (uint8_t)((brake >> 8) & 0xFFU);
  txData[4] = (uint8_t)(clutch & 0xFFU);
  txData[5] = (uint8_t)((clutch >> 8) & 0xFFU);

  return HAL_CAN_AddTxMessage(hcan, &txHeader, txData, &txMailbox);
}

HAL_StatusTypeDef PedalCan_SendRaw(CAN_HandleTypeDef *hcan, uint16_t throttle, uint16_t brake, uint16_t clutch)
{
  CAN_TxHeaderTypeDef txHeader = {0};
  uint8_t txData[PEDAL_CAN_DLC] = {0};
  uint32_t txMailbox = 0U;

  txHeader.StdId = PEDAL_CAN_RAW_ID;
  txHeader.ExtId = 0U;
  txHeader.IDE = CAN_ID_STD;
  txHeader.RTR = CAN_RTR_DATA;
  txHeader.DLC = PEDAL_CAN_DLC;
  txHeader.TransmitGlobalTime = DISABLE;

  txData[0] = (uint8_t)(throttle & 0xFFU);
  txData[1] = (uint8_t)((throttle >> 8) & 0xFFU);
  txData[2] = (uint8_t)(brake & 0xFFU);
  txData[3] = (uint8_t)((brake >> 8) & 0xFFU);
  txData[4] = (uint8_t)(clutch & 0xFFU);
  txData[5] = (uint8_t)((clutch >> 8) & 0xFFU);

  return HAL_CAN_AddTxMessage(hcan, &txHeader, txData, &txMailbox);
}
