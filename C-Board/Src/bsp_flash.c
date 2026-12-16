#include "bsp_flash.h"
#include "bsp_base.h"
#include "main.h"
#include <stddef.h>
#include "bsp_board.h"

/**
 * @note 擦写前需要清除的 FLASH 错误标志
 */
#define BSP_FLASH_ERROR_FLAGS (FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR | \
                               FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR)

/**
 * @note 扇区表项数（S12~S23 仅 2MB 器件可用，有效扇区数见 BSP_FLASH_SECTOR_NUMBER）
 */
#define BSP_FLASH_TABLE_SECTOR_NUMBER 24U

/**
 * @note 利用 TABLE_SECTOR_NUMBER 例化扇区表
 */
static const struct
{
    uint32_t addr;
    uint32_t size;
} Sector[BSP_FLASH_TABLE_SECTOR_NUMBER] =
{
    {BSP_FLASH_SECTOR_0_ADDR,  16U  * 1024U},
    {BSP_FLASH_SECTOR_1_ADDR,  16U  * 1024U},
    {BSP_FLASH_SECTOR_2_ADDR,  16U  * 1024U},
    {BSP_FLASH_SECTOR_3_ADDR,  16U  * 1024U},
    {BSP_FLASH_SECTOR_4_ADDR,  64U  * 1024U},
    {BSP_FLASH_SECTOR_5_ADDR,  128U * 1024U},
    {BSP_FLASH_SECTOR_6_ADDR,  128U * 1024U},
    {BSP_FLASH_SECTOR_7_ADDR,  128U * 1024U},
    {BSP_FLASH_SECTOR_8_ADDR,  128U * 1024U},
    {BSP_FLASH_SECTOR_9_ADDR,  128U * 1024U},
    {BSP_FLASH_SECTOR_10_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_11_ADDR, 128U * 1024U},
    /* 以下仅 2MB 器件（F42x/F43x）可用，本工程不可访问 */
    {BSP_FLASH_SECTOR_12_ADDR, 16U  * 1024U},
    {BSP_FLASH_SECTOR_13_ADDR, 16U  * 1024U},
    {BSP_FLASH_SECTOR_14_ADDR, 16U  * 1024U},
    {BSP_FLASH_SECTOR_15_ADDR, 16U  * 1024U},
    {BSP_FLASH_SECTOR_16_ADDR, 64U  * 1024U},
    {BSP_FLASH_SECTOR_17_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_18_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_19_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_20_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_21_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_22_ADDR, 128U * 1024U},
    {BSP_FLASH_SECTOR_23_ADDR, 128U * 1024U},
};

/**
 * @note 扇区号 -> 扇区起始地址
 * @param sector 扇区号
 * @return 起始地址，非法返回 0
 */
uint32_t BSP_FLASH_GetSectorAddr(uint8_t sector)
{
    if (sector >= BSP_FLASH_SECTOR_NUMBER) return 0U;
    return Sector[sector].addr;
}

/**
 * @note 扇区号 -> 扇区大小（字节）
 * @param sector 扇区号
 * @return 大小，非法返回 0
 */
uint32_t BSP_FLASH_GetSectorSize(uint8_t sector)
{
    if (sector >= BSP_FLASH_SECTOR_NUMBER) return 0U;
    return Sector[sector].size;
}

/**
 * @note 地址 -> 所在扇区号
 * @param addr Flash 地址
 * @return 扇区号，非法返回 BSP_FLASH_SECTOR_NUMBER
 */
uint8_t BSP_FLASH_FindSector(uint32_t addr)
{
    for (uint8_t i = 0; i < BSP_FLASH_SECTOR_NUMBER; i++)
    {
        if (addr >= Sector[i].addr &&
            addr < (Sector[i].addr + Sector[i].size))
        {
            return i;
        }
    }
    return BSP_FLASH_SECTOR_NUMBER;
}

/**
 * @note 地址 -> 下一扇区起始地址
 * @param addr Flash 地址
 * @return 下一扇区起址，末扇区/非法返回 BSP_FLASH_END_ADDR
 */
uint32_t BSP_FLASH_GetNextAddr(uint32_t addr)
{
    uint8_t sector = BSP_FLASH_FindSector(addr);
    if (sector >= BSP_FLASH_SECTOR_NUMBER) return BSP_FLASH_END_ADDR;
    return Sector[sector].addr + Sector[sector].size;
}

/**
 * @note 校验 [addr, addr + words*4) 落在有效 Flash 内（允许跨扇区）
 */
static int32_t BSP_FLASH_CheckArea(uint32_t addr, uint32_t words)
{
    if (words == 0U || (addr & 3U) != 0U) return BSP_ERROR;
    if (BSP_FLASH_FindSector(addr) >= BSP_FLASH_SECTOR_NUMBER) return BSP_ERROR;
    if (words > (BSP_FLASH_END_ADDR - addr) / 4U) return BSP_ERROR;
    return BSP_OK;
}

/**
 * @note 校验 [addr, addr + words*4) 落在同一个扇区内
 */
static int32_t BSP_FLASH_CheckRange(uint32_t addr, uint32_t words)
{
    if (words == 0U || (addr & 3U) != 0U) return BSP_ERROR;
    uint8_t sector = BSP_FLASH_FindSector(addr);
    if (sector >= BSP_FLASH_SECTOR_NUMBER) return BSP_ERROR;
    uint32_t offset = addr - Sector[sector].addr;
    if (words > (Sector[sector].size - offset) / 4U) return BSP_ERROR;
    return BSP_OK;
}

/**
 * @note 逐字编程：解锁、清错误标志、按 WORD 写、上锁
 */
static int32_t BSP_FLASH_ProgramWords(uint32_t addr, const uint32_t *data, uint32_t words)
{
    if (HAL_FLASH_Unlock() != HAL_OK) return BSP_ERROR;
    __HAL_FLASH_CLEAR_FLAG(BSP_FLASH_ERROR_FLAGS);
    HAL_StatusTypeDef buf = HAL_OK;
    for (uint32_t i = 0; i < words; i++)
    {
        buf = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr + i * 4U, data[i]);
        if (buf != HAL_OK) break;
    }
    HAL_FLASH_Lock();
    return BSP_PARAM_CK(buf);
}

/**
 * @note 按扇区号擦除
 * @param sector 起始扇区号
 * @param count 扇区数
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_FLASH_Erase(uint8_t sector, uint8_t count)
{
    if (sector >= BSP_FLASH_SECTOR_NUMBER) return BSP_ERROR;
    if (count == 0U)                       return BSP_ERROR;
    if ((uint32_t)sector + count > BSP_FLASH_SECTOR_NUMBER) return BSP_ERROR;
    if (HAL_FLASH_Unlock() != HAL_OK) return BSP_ERROR;
    __HAL_FLASH_CLEAR_FLAG(BSP_FLASH_ERROR_FLAGS);
    FLASH_EraseInitTypeDef erase = {0};
    erase.TypeErase    = FLASH_TYPEERASE_SECTORS;
    erase.Sector       = sector;
    erase.NbSectors    = count;
    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;   /* 2.7V ~ 3.6V */
    uint32_t error_sector = 0U;
    HAL_StatusTypeDef buf = HAL_FLASHEx_Erase(&erase, &error_sector);
    HAL_FLASH_Lock();
    return BSP_PARAM_CK(buf);
}

/**
 * @note 按地址擦除
 * @param addr Flash 地址
 * @param count 扇区数
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_FLASH_EraseByAddr(uint32_t addr, uint16_t count)
{
    uint8_t sector = BSP_FLASH_FindSector(addr);
    if (sector >= BSP_FLASH_SECTOR_NUMBER)            return BSP_ERROR;
    if (count == 0U)                                  return BSP_ERROR;
    if ((uint32_t)sector + count > BSP_FLASH_SECTOR_NUMBER) return BSP_ERROR;
    return BSP_FLASH_Erase(sector, (uint8_t)count);
}

/**
 * @note 按字写入（4 字节对齐，不跨扇区）
 * @param addr 起始地址
 * @param data 数据
 * @param words 字数
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_FLASH_Write(uint32_t addr, const uint32_t *data, uint32_t words)
{
    if (data == NULL) return BSP_ERROR;
    if (BSP_FLASH_CheckRange(addr, words) != BSP_OK) return BSP_ERROR;
    return BSP_FLASH_ProgramWords(addr, data, words);
}

/**
 * @note 按字写入并限制末端地址（含），允许跨扇区
 * @param start_addr 起始地址（4 字节对齐）
 * @param end_addr 末端上界
 * @param data 数据
 * @param words 字数
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_FLASH_WriteRange(uint32_t start_addr, uint32_t end_addr,
                             const uint32_t *data, uint32_t words)
{
    if (data == NULL || words == 0U) return BSP_ERROR;
    if ((start_addr & 3U) != 0U) return BSP_ERROR;
    if (end_addr < start_addr || end_addr > BSP_FLASH_END_ADDR) return BSP_ERROR;
    if (BSP_FLASH_CheckArea(start_addr, words) != BSP_OK) return BSP_ERROR;
    /* 最后一个字必须不超过 end_addr（含） */
    if (start_addr + (words - 1U) * 4U > end_addr) return BSP_ERROR;
    return BSP_FLASH_ProgramWords(start_addr, data, words);
}

/**
 * @note 按字读取（4 字节对齐，允许跨扇区）
 * @param addr 起始地址
 * @param data 输出缓冲
 * @param words 字数
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_FLASH_Read(uint32_t addr, uint32_t *data, uint32_t words)
{
    if (data == NULL) return BSP_ERROR;
    if (BSP_FLASH_CheckArea(addr, words) != BSP_OK) return BSP_ERROR;
    for (uint32_t i = 0; i < words; i++)
    {
        data[i] = *(const volatile uint32_t *)(addr + i * 4U);
    }
    return BSP_OK;
}
