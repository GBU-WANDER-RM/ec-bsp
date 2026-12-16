#ifndef BSP_DRIVER_BSP_CAN_H
#define BSP_DRIVER_BSP_CAN_H
#include <stdint.h>

/**
 * @note CAN 编号，BSP_CAN_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_CAN_0 = 0U,
    BSP_CAN_1,
    BSP_CAN_NUMBER
}BSP_CAN_t;

/**
 * @note 启动/停止 CAN（启动时开启 FIFO0 接收通知）
 */
int32_t BSP_CAN_Start(BSP_CAN_t can);
int32_t BSP_CAN_Stop(BSP_CAN_t can);

/**
 * @note 配置 32 位掩码滤波器：只收标准数据帧，绑定 FIFO0
 * @param can CAN 编号
 * @param id 标准 ID（0~0x7FF）
 * @param bank 滤波器组号（CAN1 0~13，CAN2 14~27）
 * @param mask 掩码（位为 1 表示必须匹配）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_CAN_FilterConfig(BSP_CAN_t can, uint32_t id, uint8_t bank, uint32_t mask);

/**
 * @note 发送标准数据帧
 * @param can CAN 编号
 * @param id 标准 ID（0~0x7FF）
 * @param data 数据
 * @param length 数据长度（DLC，<=8）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_CAN_Send(BSP_CAN_t can, uint16_t id, uint8_t *data, uint16_t length);

/**
 * @note 在别处可以重写（weak）：FIFO0 收到一帧合法标准数据帧
 * @param can CAN 编号
 * @param id 标准 ID
 * @param data 数据
 * @param dlc 数据长度
 */
void BSP_CAN_RxFrameCallback(BSP_CAN_t can, uint32_t id, const uint8_t *data, uint8_t dlc);

/**
 * @note 在别处可以重写（weak）：发送邮箱完成
 * @param can CAN 编号
 * @param mailbox 邮箱号 0/1/2
 */
void BSP_CAN_TxCpltCallback(BSP_CAN_t can, uint8_t mailbox);

#endif //BSP_DRIVER_BSP_CAN_H
