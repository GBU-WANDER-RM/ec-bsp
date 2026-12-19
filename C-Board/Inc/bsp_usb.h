#ifndef BSP_DRIVER_BSP_USB_H
#define BSP_DRIVER_BSP_USB_H

#define BSP_USB_CDC_TX_MAX_SIZE 512U
#include <stdint.h>

/**
 * @note USB 设备编号，BSP_USB_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_USB_FS = 0U,
    BSP_USB_NUMBER
}BSP_USB_t;

/**
 * @note 使用方式：
 *       1. USB 设备栈启动前调用 BSP_USB_CDC_Init()；
 *       2. USB 接收中断回调中调用 BSP_USB_CDC_OnReceive(BSP_USB_FS, data, length)；
 *       3. 主循环或普通任务中调用 BSP_USB_CDC_TX() 发送、BSP_USB_CDC_RX() 接收。
 *
 * @note 发送用法：
 *       const uint8_t msg[] = "hello\r\n";
 *       if (BSP_USB_CDC_TX(BSP_USB_FS, msg, sizeof(msg) - 1U) == BSP_BUSY)
 *       {
 *           // 未枚举或上一包尚未发送完成，稍后重试
 *       }
 *
 * @note 接收用法：
 *       uint8_t buf[64];
 *       uint32_t length = BSP_USB_CDC_RX(BSP_USB_FS, buf, sizeof(buf));
 *       if (length > 0U)
 *       {
 *           // 处理 buf 中的 length 字节数据
 *       }
 *
 * @note 注意：
 *       - BSP_USB_CDC_TX() 会先拷贝数据，返回 BSP_OK 后调用方缓冲可复用；
 *       - BSP_USB_CDC_TX()、BSP_USB_CDC_RX()、BSP_USB_CDC_IsReady() 在主循环或普通任务中调用；
 *       - BSP_USB_CDC_OnReceive() 只在 USB 接收中断回调中调用；
 *       - 返回 BSP_BUSY 时不要死等，稍后重试或保留待发送数据即可。
 */

/**
 * @note 清空 USB CDC 的软件状态（接收环缓计数、丢包计数）
 *       必须在 USB 设备栈启动前调用
 */
void BSP_USB_CDC_Init(void);

/**
 * @note 仅给 USB 接收中断回调调用：把收到的数据写入接收环缓
 * @param usb USB 编号
 * @param data 收到的数据
 * @param length 本次收到的字节数
 */
void BSP_USB_CDC_OnReceive(BSP_USB_t usb, const uint8_t *data, uint32_t length);

/**
 * @note 从接收环形缓冲读取数据（主循环或普通任务中调用）
 * @param usb USB 编号
 * @param data 接收缓冲
 * @param capacity 接收缓冲容量
 * @return 实际读到的字节数，0 表示暂无数据
 */
uint32_t BSP_USB_CDC_RX(BSP_USB_t usb, uint8_t *data, uint32_t capacity);

/**
 * @note 拷贝到内部发送缓冲并提交 USB CDC 发送（主循环或普通任务中调用）
 * @param usb USB 编号
 * @param data 发送数据
 * @param length 发送字节数（最大 BSP_USB_CDC_TX_MAX_SIZE）
 * @return BSP_OK 已提交 / BSP_BUSY 未枚举或上一包仍在发送 / BSP_ERROR 参数或栈错误
 *         BSP_BUSY 时不要死等，稍后重试或保留待发送数据
 */
int32_t BSP_USB_CDC_TX(BSP_USB_t usb, const uint8_t *data, uint32_t length);

/**
 * @note 查询 USB 是否已枚举并配置
 * @param usb USB 编号
 * @return BSP_OK 已就绪 / BSP_BUSY 未就绪 / BSP_ERROR 编号非法
 */
int32_t BSP_USB_CDC_IsReady(BSP_USB_t usb);

/**
 * @note 查询接收环形缓冲因写满而丢弃的字节数
 * @param usb USB 编号
 */
uint32_t BSP_USB_CDC_RX_GetDropped(BSP_USB_t usb);

/**
 * @note 查询接收环形缓冲中未读字节数
 * @param usb USB 编号
 */
uint32_t BSP_USB_CDC_RX_Available(BSP_USB_t usb);


#endif //BSP_DRIVER_BSP_USB_H
