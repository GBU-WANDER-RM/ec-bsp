#ifndef BSP_DRIVER_BSP_FLASH_H
#define BSP_DRIVER_BSP_FLASH_H

#include <stdint.h>

/**
 * @note 扇区起始地址（F407IG 1MB：S0~S11 有效，S12~S23 为 2MB 器件地址）
 */
#define BSP_FLASH_SECTOR_0_ADDR  ((uint32_t)0x08000000)
#define BSP_FLASH_SECTOR_1_ADDR  ((uint32_t)0x08004000)
#define BSP_FLASH_SECTOR_2_ADDR  ((uint32_t)0x08008000)
#define BSP_FLASH_SECTOR_3_ADDR  ((uint32_t)0x0800C000)
#define BSP_FLASH_SECTOR_4_ADDR  ((uint32_t)0x08010000)
#define BSP_FLASH_SECTOR_5_ADDR  ((uint32_t)0x08020000)
#define BSP_FLASH_SECTOR_6_ADDR  ((uint32_t)0x08040000)
#define BSP_FLASH_SECTOR_7_ADDR  ((uint32_t)0x08060000)
#define BSP_FLASH_SECTOR_8_ADDR  ((uint32_t)0x08080000)
#define BSP_FLASH_SECTOR_9_ADDR  ((uint32_t)0x080A0000)
#define BSP_FLASH_SECTOR_10_ADDR ((uint32_t)0x080C0000)
#define BSP_FLASH_SECTOR_11_ADDR ((uint32_t)0x080E0000)
#define BSP_FLASH_END_ADDR       ((uint32_t)0x08100000)

#define BSP_FLASH_SECTOR_12_ADDR ((uint32_t)0x08100000)
#define BSP_FLASH_SECTOR_13_ADDR ((uint32_t)0x08104000)
#define BSP_FLASH_SECTOR_14_ADDR ((uint32_t)0x08108000)
#define BSP_FLASH_SECTOR_15_ADDR ((uint32_t)0x0810C000)
#define BSP_FLASH_SECTOR_16_ADDR ((uint32_t)0x08110000)
#define BSP_FLASH_SECTOR_17_ADDR ((uint32_t)0x08120000)
#define BSP_FLASH_SECTOR_18_ADDR ((uint32_t)0x08140000)
#define BSP_FLASH_SECTOR_19_ADDR ((uint32_t)0x08160000)
#define BSP_FLASH_SECTOR_20_ADDR ((uint32_t)0x08180000)
#define BSP_FLASH_SECTOR_21_ADDR ((uint32_t)0x081A0000)
#define BSP_FLASH_SECTOR_22_ADDR ((uint32_t)0x081C0000)
#define BSP_FLASH_SECTOR_23_ADDR ((uint32_t)0x081E0000)

/**
 * @note 扇区号 -> 扇区起始地址
 * @param sector 扇区号
 * @return 起始地址，非法返回 0
 */
uint32_t BSP_FLASH_GetSectorAddr(uint8_t sector);

/**
 * @note 扇区号 -> 扇区大小（字节）
 * @param sector 扇区号
 * @return 大小，非法返回 0
 */
uint32_t BSP_FLASH_GetSectorSize(uint8_t sector);

/**
 * @note 地址 -> 所在扇区号
 * @param addr Flash 地址
 * @return 扇区号，非法返回 BSP_FLASH_SECTOR_NUMBER
 */
uint8_t  BSP_FLASH_FindSector(uint32_t addr);

/**
 * @note 地址 -> 下一扇区起始地址
 * @param addr Flash 地址
 * @return 下一扇区起址，末扇区/非法返回 BSP_FLASH_END_ADDR
 */
uint32_t BSP_FLASH_GetNextAddr(uint32_t addr);

/**
 * @note 按地址擦除：从 addr 所在扇区起连续擦 count 个扇区
 * @param addr Flash 地址
 * @param count 扇区数
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_FLASH_EraseByAddr(uint32_t addr, uint16_t count);

/**
 * @note 按扇区号擦除：从 sector 起连续擦 count 个扇区
 * @param sector 起始扇区号
 * @param count 扇区数
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_FLASH_Erase(uint8_t sector, uint8_t count);

/**
 * @note 按字写入（4 字节对齐，不跨扇区），写前扇区须先擦除
 * @param addr 起始地址
 * @param data 数据
 * @param words 字数（uint32_t）
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_FLASH_Write(uint32_t addr, const uint32_t *data, uint32_t words);

/**
 * @note 按字写入并限制末端地址（最后一个字不超过 end_addr，含），允许跨扇区
 * @param start_addr 起始地址（4 字节对齐）
 * @param end_addr 末端上界，可传 BSP_FLASH_END_ADDR
 * @param data 数据
 * @param words 字数（uint32_t）
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_FLASH_WriteRange(uint32_t start_addr, uint32_t end_addr,
                             const uint32_t *data, uint32_t words);

/**
 * @note 按字读取（4 字节对齐，允许跨扇区）
 * @param addr 起始地址
 * @param data 输出缓冲
 * @param words 字数（uint32_t）
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_FLASH_Read(uint32_t addr, uint32_t *data, uint32_t words);

#endif //BSP_DRIVER_BSP_FLASH_H
