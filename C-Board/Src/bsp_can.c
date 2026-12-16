#include "bsp_can.h"
#include "bsp_base.h"
#include "bsp_board.h"
#include "main.h"

/**
 * @note 标准帧 ID 上限、单帧最大字节数
 */
#define BSP_CAN_ID_MAX  0x7FFU
#define BSP_CAN_DLC_MAX 8U

/**
 * @note F407 滤波器组总数
 */
#define BSP_CAN_FILTER_BANK_NUMBER 28U

/**
 * @note FilterIdHigh 的 bit4=RTR、bit3=IDE；掩码置 1 强制这两位为 0（标准数据帧）
 */
#define BSP_CAN_FILTER_RTR_IDE_MASK 0x0018U

/**
 * @note 利用 CAN_NUMBER 例化句柄表
 */
static const struct
{
    CAN_HandleTypeDef *hcanx;
} Can[BSP_CAN_NUMBER] =
{
    {BSP_CAN_0_HANDLE},
    {BSP_CAN_1_HANDLE},
};

/**
 * @note 两个 weak 回调，业务层写同名强符号覆盖
 */
__weak void BSP_CAN_RxFrameCallback(BSP_CAN_t can, uint32_t id, const uint8_t *data, uint8_t dlc) {(void)can; (void)id; (void)data; (void)dlc;}
__weak void BSP_CAN_TxCpltCallback(BSP_CAN_t can, uint8_t mailbox) {(void)can; (void)mailbox;}

/**
 * @note 用 HAL 句柄反查 CAN 编号
 * @param hcan HAL CAN 句柄
 * @return CAN 编号，找不到返回 BSP_CAN_NUMBER
 */
static BSP_CAN_t BSP_CAN_Find(CAN_HandleTypeDef *hcan)
{
    for (BSP_CAN_t i = 0; i < BSP_CAN_NUMBER; i++)
    {
        if (Can[i].hcanx == hcan) return i;
    }
    return BSP_CAN_NUMBER;
};

/**
 * @note 启动 CAN，并开启 FIFO0 接收通知
 * @param can CAN 编号
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_CAN_Start(BSP_CAN_t can)
{
    if (can >= BSP_CAN_NUMBER || Can[can].hcanx == NULL || Can[can].hcanx->Instance == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_CAN_Start(Can[can].hcanx);
    __HAL_CAN_ENABLE_IT(Can[can].hcanx, CAN_IT_RX_FIFO0_MSG_PENDING);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止 CAN，并关闭 FIFO0 接收通知
 * @param can CAN 编号
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_CAN_Stop(BSP_CAN_t can)
{
    if (can >= BSP_CAN_NUMBER || Can[can].hcanx == NULL || Can[can].hcanx->Instance == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_CAN_Stop(Can[can].hcanx);
    __HAL_CAN_DISABLE_IT(Can[can].hcanx, CAN_IT_RX_FIFO0_MSG_PENDING);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 配置滤波器：32 位掩码模式，ID 左移 5 位对齐，硬件层拒绝遥控帧/扩展帧，绑定 FIFO0
 * @param can CAN 编号
 * @param id 标准 ID
 * @param bank 滤波器组号
 * @param mask 掩码
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_CAN_FilterConfig(BSP_CAN_t can, uint32_t id, uint8_t bank, uint32_t mask)
{
    if (can >= BSP_CAN_NUMBER || Can[can].hcanx == NULL) return BSP_ERROR;
    if (id > BSP_CAN_ID_MAX) return BSP_ERROR;
    if (mask > BSP_CAN_ID_MAX) return BSP_ERROR;
    if (bank >= BSP_CAN_FILTER_BANK_NUMBER)    return BSP_ERROR;
    CAN_FilterTypeDef filter = {0};
    filter.FilterBank           = bank;
    filter.FilterMode           = CAN_FILTERMODE_IDMASK;
    filter.FilterScale          = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh         = (uint16_t)((id << 5) & 0xFFFFU);
    filter.FilterIdLow          = 0U;
    filter.FilterMaskIdHigh     = (uint16_t)(((mask << 5) & 0xFFFFU) | BSP_CAN_FILTER_RTR_IDE_MASK);
    filter.FilterMaskIdLow      = 0U;
    filter.FilterFIFOAssignment = CAN_RX_FIFO0; //有需要改这里
    filter.FilterActivation     = ENABLE;
    filter.SlaveStartFilterBank = BSP_CAN_FILTER_SPLIT;
    HAL_StatusTypeDef buf = HAL_CAN_ConfigFilter(Can[can].hcanx, &filter);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 发送标准数据帧；短帧先拷进 8 字节缓冲，避免 HAL 按 32 位越界读源数据
 * @param can CAN 编号
 * @param id 标准 ID
 * @param data 数据
 * @param length 数据长度
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_CAN_Send(BSP_CAN_t can, uint16_t id, uint8_t *data, uint16_t length)
{
    uint8_t padded[BSP_CAN_DLC_MAX] = {0};
    if (can >= BSP_CAN_NUMBER || Can[can].hcanx == NULL) return BSP_ERROR;
    if (id > BSP_CAN_ID_MAX || data == NULL || length > BSP_CAN_DLC_MAX) return BSP_ERROR;
    for (uint16_t i = 0; i < length; i++) padded[i] = data[i];
    CAN_TxHeaderTypeDef tx_header = {0};
    uint32_t used_mailbox;
    tx_header.StdId = id;
    tx_header.ExtId = 0;
    tx_header.IDE = CAN_ID_STD;
    tx_header.RTR = CAN_RTR_DATA;
    tx_header.DLC = length;
    HAL_StatusTypeDef buf = HAL_CAN_AddTxMessage(Can[can].hcanx, &tx_header, padded, &used_mailbox);
    return BSP_PARAM_CK(buf);
}

/*-----------------------------------回调区--------------------------------------*/

/**
 * @note 覆盖 HAL weak：FIFO0 收到帧，while 排空后校验帧格式并转交 BSP 回调
 */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    BSP_CAN_t can = BSP_CAN_Find(hcan);
    if (can >= BSP_CAN_NUMBER) return;
    CAN_RxHeaderTypeDef header;
    uint8_t data[BSP_CAN_DLC_MAX] = {0};
    while (HAL_CAN_GetRxFifoFillLevel(Can[can].hcanx, CAN_RX_FIFO0) > 0U)
    {
        if (HAL_CAN_GetRxMessage(Can[can].hcanx, CAN_RX_FIFO0, &header, data) != HAL_OK) break;
        if (header.IDE != CAN_ID_STD || header.RTR != CAN_RTR_DATA || header.DLC > BSP_CAN_DLC_MAX) continue;
        BSP_CAN_RxFrameCallback(can, header.StdId, data, (uint8_t)header.DLC);
    }
}

/**
 * @note 覆盖 HAL weak：发送邮箱 0 完成，转交 BSP 回调
 */
void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan)
{
    BSP_CAN_t can = BSP_CAN_Find(hcan);
    if (can < BSP_CAN_NUMBER) BSP_CAN_TxCpltCallback(can, 0U);
}

/**
 * @note 覆盖 HAL weak：发送邮箱 1 完成，转交 BSP 回调
 */
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan)
{
    BSP_CAN_t can = BSP_CAN_Find(hcan);
    if (can < BSP_CAN_NUMBER) BSP_CAN_TxCpltCallback(can, 1U);
}

/**
 * @note 覆盖 HAL weak：发送邮箱 2 完成，转交 BSP 回调
 */
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan)
{
    BSP_CAN_t can = BSP_CAN_Find(hcan);
    if (can < BSP_CAN_NUMBER) BSP_CAN_TxCpltCallback(can, 2U);
}
