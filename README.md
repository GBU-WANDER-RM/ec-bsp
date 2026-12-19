# EC-BSP

## 已实现
公用错误码（部分），微秒延时，LED，UART，TIM的绝大部分内容，SPI，CAN，FLASH, USB CDC, （预留需使用内容：ADC, WWDG和IWDG）

## 目前进度
完成

## 变更记录

* 更改了USART的部分实现，提权HAL状态函数至base
* 更改了TIM的部分错误码
* 删除了基层的Delay封装
* 更改了文件夹名称至C-Board
* 修改了TIM和SPI的已知BUG
* 更改了文件夹名
* 删除了TIM的冗余部分
* 删除了USB提交以修复添加部分已知函数
* AI生成了部分注释
* 增加了USB CDC、ADC（预留电容控制）、看门狗（预留控制）
* 更改了USB在BSP端的结构
* AI增加了全部注释

***