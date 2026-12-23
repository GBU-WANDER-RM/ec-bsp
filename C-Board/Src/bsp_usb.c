#include "bsp_usb.h"
#include "bsp_board.h"
#include "bsp_base.h"
#include <stdint.h>
#include <string.h>

/**
 * @note 本文件只负责 USB CDC 传输与接收环形缓冲，使用方式见 bsp_usb.h
 */

/**
 * @note 接收环形缓冲大小，必须是 2 的幂
 */
#define BSP_USB_CDC_RX_BUFFER_SIZE 1024U
#define BSP_USB_CDC_RX_BUFFER_MASK (BSP_USB_CDC_RX_BUFFER_SIZE - 1U)

#if (BSP_USB_CDC_RX_BUFFER_SIZE & BSP_USB_CDC_RX_BUFFER_MASK) != 0
#error "BSP_USB_CDC_RX_BUFFER_SIZE must be a power of two"
#endif

/**
 * @note 接收/发送缓冲与环形缓冲计数：
 *       接收中断写、主循环读；发送缓冲由主循环写入后交给 USB 栈
 */
static uint8_t rx_buffer[BSP_USB_CDC_RX_BUFFER_SIZE];
static uint8_t tx_buffer[BSP_USB_CDC_TX_MAX_SIZE];
static volatile uint32_t rx_write_count;
static volatile uint32_t rx_read_count;
static volatile uint32_t rx_dropped_bytes;

/**
 * @note 利用 USB_NUMBER 例化句柄表，顺序与 bsp_usb.h 的枚举一致
 */
static const struct
{
  USBD_HandleTypeDef *husbx;
} Usb[BSP_USB_NUMBER] =
{
  {BSP_USB_0_HANDLE},
};

/**
 * @note 清空 USB CDC 的软件状态，必须在 USB 设备栈启动前调用
 */
void BSP_USB_CDC_Init(void)
{
  rx_write_count = 0U;
  rx_read_count = 0U;
  rx_dropped_bytes = 0U;
}

/**
 * @note 将 USBD 状态码转成 BSP 状态码
 * @param status USBD 库函数返回值
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
static int32_t BSP_USB_CDC_PARAM_CK(uint8_t status)
{
  switch (status)
  {
    case USBD_OK: return BSP_OK;
    case USBD_BUSY: return BSP_BUSY;
    default: return BSP_ERROR;
  }
}

/**
 * @note 仅由 USB 接收中断回调调用，把数据写入接收环缓；环缓满时丢弃剩余字节
 * @param usb USB 编号
 * @param data 收到的数据
 * @param length 本次收到的字节数
 */
void BSP_USB_CDC_OnReceive(BSP_USB_t usb, const uint8_t *data, uint32_t length)
{
  uint32_t write_count;
  uint32_t read_count;
  uint32_t index;
  if ((data == NULL) || (length == 0U))
  {
    return;
  }
  if (usb >= BSP_USB_NUMBER)
  {
    return;
  };
  write_count = rx_write_count;
  read_count = rx_read_count;
  for (index = 0U; index < length; ++index)
  {
    if ((write_count - read_count) >= BSP_USB_CDC_RX_BUFFER_SIZE)
    {
      rx_dropped_bytes += length - index;
      break;
    }
    rx_buffer[write_count & BSP_USB_CDC_RX_BUFFER_MASK] = data[index];
    ++write_count;
  }
  __DMB();
  rx_write_count = write_count;
}

/**
 * @note 从接收环形缓冲读取数据（主循环或普通任务中调用）
 * @param usb USB 编号
 * @param data 接收缓冲
 * @param capacity 接收缓冲容量
 * @return 实际读到的字节数，0 表示暂无数据
 */
uint32_t BSP_USB_CDC_RX(BSP_USB_t usb, uint8_t *data, uint32_t capacity)
{
  uint32_t read_count;
  uint32_t write_count;
  uint32_t available;
  uint32_t count;
  uint32_t index;
  if (usb >= BSP_USB_NUMBER|| data == NULL || capacity == 0U)
  {
    return 0U;
  }
  read_count = rx_read_count;
  write_count = rx_write_count;
  __DMB();
  available = write_count - read_count;
  count = (available < capacity) ? available : capacity;
  for (index = 0U; index < count; ++index)
  {
    data[index] = rx_buffer[(read_count + index) & BSP_USB_CDC_RX_BUFFER_MASK];
  }
  __DMB();
  rx_read_count = read_count + count;
  return count;
}

/**
 * @note 拷贝到内部发送缓冲并提交 USB CDC 发送（主循环或普通任务中调用）
 * @param usb USB 编号
 * @param data 发送数据
 * @param length 发送字节数（最大 BSP_USB_CDC_TX_MAX_SIZE）
 * @return BSP_OK 已提交 / BSP_BUSY 未枚举或上一包仍在发送 / BSP_ERROR 参数或栈错误
 */
int32_t BSP_USB_CDC_TX(BSP_USB_t usb, const uint8_t *data, uint32_t length)
{
  USBD_CDC_HandleTypeDef *cdc_handle;
  if (usb >= BSP_USB_NUMBER || Usb[usb].husbx == NULL || data == NULL || length == 0U || length > BSP_USB_CDC_TX_MAX_SIZE)
  {
    return BSP_ERROR;
  }
  if (Usb[usb].husbx->dev_state != USBD_STATE_CONFIGURED)
  {
    return BSP_BUSY;
  }
  cdc_handle = (USBD_CDC_HandleTypeDef *)Usb[usb].husbx->pClassData;
  if (cdc_handle == NULL)
  {
    return BSP_ERROR;
  }
  if (cdc_handle->TxState != 0U)
  {
    return BSP_BUSY;
  }
  memcpy(tx_buffer, data, length);
  (void)USBD_CDC_SetTxBuffer(Usb[usb].husbx, tx_buffer, (uint16_t)length);
  return BSP_USB_CDC_PARAM_CK(USBD_CDC_TransmitPacket(Usb[usb].husbx));
}

/**
 * @note 查询 USB 是否已枚举并配置
 * @param usb USB 编号
 * @return BSP_OK 已就绪 / BSP_BUSY 未就绪 / BSP_ERROR 编号非法
 */
int32_t BSP_USB_CDC_IsReady(BSP_USB_t usb)
{
  if (usb >= BSP_USB_NUMBER || Usb[usb].husbx == NULL)
  {
    return BSP_ERROR;
  }
  return (Usb[usb].husbx->dev_state == USBD_STATE_CONFIGURED) ? BSP_OK : BSP_BUSY;
}

/**
 * @note 查询接收环形缓冲因写满而丢弃的字节数
 * @param usb USB 编号
 */
uint32_t BSP_USB_CDC_RX_GetDropped(BSP_USB_t usb)
{
  if (usb >= BSP_USB_NUMBER)
  {
    return 0U;
  }
  return rx_dropped_bytes;
}

/**
 * @note 查询接收环形缓冲中未读字节数
 * @param usb USB 编号
 */
uint32_t BSP_USB_CDC_RX_Available(BSP_USB_t usb)
{
  uint32_t write_count;
  uint32_t read_count;
  if (usb >= BSP_USB_NUMBER)
  {
    return 0U;
  }
  write_count = rx_write_count;
  read_count = rx_read_count;
  __DMB();
  return write_count - read_count;
}
