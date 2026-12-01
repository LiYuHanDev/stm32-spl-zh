/**  【译】文件头注释块开始，这里采用 Doxygen 文档注释格式
  ******************************************************************************  【译】文件头内的分隔装饰线，只起排版美化作用无代码含义
  * @file    stm32f10x_flash.c  【译】文件标识，本文件名为 stm32f10x_flash.c 即闪存驱动源文件
  * @author  MCD Application Team  【译】作者标识，本文件由 ST 公司的 MCD 应用团队编写
  * @version V3.5.0  【译】版本标识，本驱动库的版本号为 V3.5.0，是常用稳定版
  * @date    11-March-2011  【译】日期标识，本版本正式发布于 2011 年 3 月 11 日，属老版本
  * @brief   This file provides all the FLASH firmware functions.  【译】简要说明，本文件提供全部 FLASH 闪存固件函数的实现
  ******************************************************************************
  * @attention  【译】注意事项标识，下面开始版权与免责声明文字
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】文件头注释块的底部装饰线，标示本段说明到此结束
  */

/* Includes ------------------------------------------------------------------*/	// 小节分隔注释，下面开始引入本文件所需要用到的头文件
#include "stm32f10x_flash.h"	// 引入闪存驱动头文件，取得函数声明与各寄存器位定义的宏

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记，把本文件归入标准外设驱动这个大组里
  * @{  【译】大组开始的符号，与后面出现的右花括号配对表示范围
  */

/** @defgroup FLASH  【译】定义 FLASH 闪存驱动模块子组，方便在文档中分类查阅
  * @brief FLASH driver modules  【译】子组简要说明，本组的内容就是 FLASH 闪存驱动模块
  * @{  【译】该子组开始的符号，标记子组内的成员从这里开始算
  */ 

/** @defgroup FLASH_Private_TypesDefinitions  【译】定义私有类型定义分组，本驱动实际没有自定义私有类型
  * @{  【译】私有类型定义分组开始，此处是空的占位说明没有内容
  */

/**
  * @}  【译】私有类型分组结束，下面换到另一个分组继续写
  */ 

/** @defgroup FLASH_Private_Defines  【译】定义私有宏定义分组，下面开始罗列各寄存器位掩码
  * @{  【译】私有宏定义分组开始，标记从这里起算组内所有宏
  */ 

/* Flash Access Control Register bits */	// 小标题注释，下面开始定义闪存访问控制寄存器 ACR 的位
#define ACR_LATENCY_Mask         ((uint32_t)0x00000038)	// ACR 延迟等待周期掩码，取第 3 到 5 位用于先清零延迟位
#define ACR_HLFCYA_Mask          ((uint32_t)0xFFFFFFF7)	// ACR 半周期访问位掩码，只把第 3 位清零其余位保持不变
#define ACR_PRFTBE_Mask          ((uint32_t)0xFFFFFFEF)	// ACR 预取缓冲区使能位掩码，只把第 4 位清零其余位保留

/* Flash Access Control Register bits */	// 再次说明下面定义的仍是访问控制寄存器 ACR 的相关位
#define ACR_PRFTBS_Mask          ((uint32_t)0x00000020)	// 预取缓冲区状态位掩码，取第 5 位为只读用于读回预取状态

/* Flash Control Register bits */	// 小标题注释，下面开始定义闪存控制寄存器 CR 的各个位
#define CR_PG_Set                ((uint32_t)0x00000001)	// 控制寄存器编程位置一，写成该值即进入闪存编程模式
#define CR_PG_Reset              ((uint32_t)0x00001FFE)	// 清除编程位用的掩码，只把第零位清零其余位保持原样
#define CR_PER_Set               ((uint32_t)0x00000002)	// 页擦除位置一，置位后按页为单位启动擦除流程
#define CR_PER_Reset             ((uint32_t)0x00001FFD)	// 清除页擦除位用的掩码，只把第 1 位清成零
#define CR_MER_Set               ((uint32_t)0x00000004)	// 全片擦除位置一，置位后可一次擦掉整个存储体内容
#define CR_MER_Reset             ((uint32_t)0x00001FFB)	// 清除全片擦除位用的掩码，只把第 2 位清零
#define CR_OPTPG_Set             ((uint32_t)0x00000010)	// 选项字节编程位置一，用于改写选项字节中的内容
#define CR_OPTPG_Reset           ((uint32_t)0x00001FEF)	// 清除选项字节编程位用的掩码，只把第 4 位清零
#define CR_OPTER_Set             ((uint32_t)0x00000020)	// 选项字节擦除位置一，用于擦掉选项字节区的旧内容
#define CR_OPTER_Reset           ((uint32_t)0x00001FDF)	// 清除选项字节擦除位用的掩码，只把第 5 位清零
#define CR_STRT_Set              ((uint32_t)0x00000040)	// 启动位置一，置位后硬件才开始执行擦除或编程动作
#define CR_LOCK_Set              ((uint32_t)0x00000080)	// 上锁位置一，置位后禁止再改控制寄存器以防止误写

/* FLASH Mask */	// 小标题注释，下面开始定义选项字节与写保护相关掩码
#define RDPRT_Mask               ((uint32_t)0x00000002)	// 读出保护状态位掩码，取选项字节第 1 位判断保护开关
#define WRP0_Mask                ((uint32_t)0x000000FF)	// 写保护字节零的掩码，取低八位对应前面的一组扇区
#define WRP1_Mask                ((uint32_t)0x0000FF00)	// 写保护字节一的掩码，取第 8 到 15 位对应第二组扇区
#define WRP2_Mask                ((uint32_t)0x00FF0000)	// 写保护字节二的掩码，取第 16 到 23 位对应第三组扇区
#define WRP3_Mask                ((uint32_t)0xFF000000)	// 写保护字节三的掩码，取最高八位对应第四组扇区
#define OB_USER_BFB2             ((uint16_t)0x0008)	// 用户选项字节的启动选择位，决定从哪个存储体启动程序

/* FLASH Keys */	// 小标题注释，下面开始定义闪存解锁所要写的密钥值
#define RDP_Key                  ((uint16_t)0x00A5)	// 读出保护的解除密钥值，配合选项字节操作用来关掉保护
#define FLASH_KEY1               ((uint32_t)0x45670123)	// 解锁密钥一，必须先写它再写密钥二才可能打开锁
#define FLASH_KEY2               ((uint32_t)0xCDEF89AB)	// 解锁密钥二，与密钥一配对使用，写错顺序会重新上锁

/* FLASH BANK address */	// 小标题注释，下面开始定义闪存存储体的边界地址
#define FLASH_BANK1_END_ADDRESS   ((uint32_t)0x807FFFF)	// 存储体一的结束地址，用来判断待操作页属于哪个存储体

/* Delay definition */	// 小标题注释，下面开始定义等待超时用的计数值
#define EraseTimeout          ((uint32_t)0x000B0000)	// 擦除操作的超时计数上限，计数值用完即判超时失败
#define ProgramTimeout        ((uint32_t)0x00002000)	// 编程操作的超时计数上限，编程比擦除快所以取值更小
/**
  * @}  【译】私有宏定义分组结束，本文件不再有宏定义内容
  */ 

/** @defgroup FLASH_Private_Macros  【译】定义私有宏分组，本驱动没有用宏来封装函数调用
  * @{  【译】私有宏分组开始，标记该组内容从这一行开始计算
  */

/**
  * @}  【译】私有宏分组结束，此处是空组没有任何宏内容
  */ 

/** @defgroup FLASH_Private_Variables  【译】定义私有变量分组，本驱动不使用全局私有变量
  * @{  【译】私有变量分组开始，标记该组变量从这里起算
  */

/**
  * @}  【译】私有变量分组结束，此处为空组没有定义任何变量
  */ 

/** @defgroup FLASH_Private_FunctionPrototypes  【译】定义私有函数声明分组，本文件没有需要前置声明的内部函数
  * @{  【译】私有函数声明分组开始，标记该组范围自此行起算
  */
  
/**
  * @}  【译】私有函数声明分组结束，此处为空组没有内部函数
  */

/** @defgroup FLASH_Private_Functions  【译】定义私有函数分组，下面开始全部对外函数的实现代码
  * @{  【译】私有函数分组开始，标记函数实现的起始位置
  */

/**
@code  【译】代码说明块开始，下面用表格说明各函数的适用型号
 
 This driver provides functions to configure and program the Flash memory of all STM32F10x devices,  【译】本驱动提供配置与编程全部 STM32F10x 器件闪存的函数
 including the latest STM32F10x_XL density devices.  【译】其中也包含最新的 XL 大容量型号，其闪存可达一兆字节

 STM32F10x_XL devices feature up to 1 Mbyte with dual bank architecture for read-while-write (RWW) capability:  【译】XL 型号采用双存储体结构，可边读边写即读的同时擦写另一体
    - bank1: fixed size of 512 Kbytes (256 pages of 2Kbytes each)  【译】存储体一固定为五百一十二千字节，共二百五十六页每页二千字节
    - bank2: up to 512 Kbytes (up to 256 pages of 2Kbytes each)  【译】存储体二最多也是五百一十二千字节，页大小与页数同存储体一
 While other STM32F10x devices features only one bank with memory up to 512 Kbytes.  【译】其余 STM32F10x 型号只有一个存储体，容量最大五百一十二千字节

 In version V3.3.0, some functions were updated and new ones were added to support  【译】从 V3.3.0 版本起部分函数被改写，并新增函数支持 XL 型号
 STM32F10x_XL devices. Thus some functions manages all devices, while other are  【译】因此有的函数兼容全部型号，有的则专供给 XL 型号使用
 dedicated for XL devices only.  【译】专供 XL 大容量双体型号的那些函数，换其它型号就无法调用
 
 The table below presents the list of available functions depending on the used STM32F10x devices.  【译】下表列出各个函数分别适用于哪种型号的芯片，请按型号选用
      
   ***************************************************
   * Legacy functions used for all STM32F10x devices *  【译】表格分区标题，以下为所有 STM32F10x 型号通用的旧版函数
   ***************************************************
   +----------------------------------------------------------------------------------------------------------------------------------+
   |       Functions prototypes         |STM32F10x_XL|Other STM32F10x|    Comments                                                    |  【译】表头：依次是函数原型、XL 型号是否支持、其它型号是否支持、备注
   |                                    |   devices  |  devices      |                                                                |
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_SetLatency                    |    Yes     |      Yes      | No change                                                      |  【译】FLASH_SetLatency 设置闪存等待周期，两种型号都支持且未改动
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_HalfCycleAccessCmd            |    Yes     |      Yes      | No change                                                      |  【译】FLASH_HalfCycleAccessCmd 开关半周期访问，两种型号都支持未改
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_PrefetchBufferCmd             |    Yes     |      Yes      | No change                                                      |  【译】FLASH_PrefetchBufferCmd 开关预取缓冲区，两种型号都支持未改
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_Unlock                        |    Yes     |      Yes      | - For STM32F10X_XL devices: unlock Bank1 and Bank2.            |  【译】FLASH_Unlock 解锁闪存，对 XL 型号会把两个存储体一起解锁
   |                                    |            |               | - For other devices: unlock Bank1 and it is equivalent         |  【译】对其余型号只解锁存储体一，效果等同单独解锁存储体一的函数
   |                                    |            |               |   to FLASH_UnlockBank1 function.                               |  【译】所以旧工程继续使用本函数即可，不必改写成按体解锁的写法
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_Lock                          |    Yes     |      Yes      | - For STM32F10X_XL devices: lock Bank1 and Bank2.              |  【译】FLASH_Lock 给闪存上锁，对 XL 型号会把两个存储体一起锁住
   |                                    |            |               | - For other devices: lock Bank1 and it is equivalent           |  【译】对其余型号只锁存储体一，效果等同单独锁定存储体一的函数
   |                                    |            |               |   to FLASH_LockBank1 function.                                 |  【译】因此旧工程沿用本函数即可，不必换成只锁定存储体一的写法
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ErasePage                     |    Yes     |      Yes      | - For STM32F10x_XL devices: erase a page in Bank1 and Bank2    |  【译】FLASH_ErasePage 按页擦除，XL 型号两个存储体中的页都能擦
   |                                    |            |               | - For other devices: erase a page in Bank1                     |  【译】其余型号只能擦存储体一中的页，地址必须落在该体范围
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_EraseAllPages                 |    Yes     |      Yes      | - For STM32F10x_XL devices: erase all pages in Bank1 and Bank2 |  【译】FLASH_EraseAllPages 擦除全部页，XL 型号会连两个体一起擦
   |                                    |            |               | - For other devices: erase all pages in Bank1                  |  【译】其余型号只擦存储体一的所有页，不要指望它擦到存储体二
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_EraseOptionBytes              |    Yes     |      Yes      | No change                                                      |  【译】FLASH_EraseOptionBytes 擦除选项字节，两种型号都支持且未改
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ProgramWord                   |    Yes     |      Yes      | Updated to program up to 1MByte (depending on the used device) |  【译】FLASH_ProgramWord 按字编程，已升级为支持最大一兆字节地址
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ProgramHalfWord               |    Yes     |      Yes      | Updated to program up to 1MByte (depending on the used device) |  【译】FLASH_ProgramHalfWord 按半字编程，同样升级支持一兆字节地址
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ProgramOptionByteData         |    Yes     |      Yes      | No change                                                      |  【译】FLASH_ProgramOptionByteData 编程选项字节数据，两种型号都支持
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_EnableWriteProtection         |    Yes     |      Yes      | No change                                                      |  【译】FLASH_EnableWriteProtection 开启写保护功能，两种型号都支持未改
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ReadOutProtection             |    Yes     |      Yes      | No change                                                      |  【译】FLASH_ReadOutProtection 开或关读出保护，防止程序被从芯片读出
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_UserOptionByteConfig          |    Yes     |      Yes      | No change                                                      |  【译】FLASH_UserOptionByteConfig 配置用户选项字节，如看门狗与复位方式
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_GetUserOptionByte             |    Yes     |      Yes      | No change                                                      |  【译】FLASH_GetUserOptionByte 读回用户选项字节的值，供程序判断当前配置
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_GetWriteProtectionOptionByte  |    Yes     |      Yes      | No change                                                      |  【译】FLASH_GetWriteProtectionOptionByte 读回写保护选项字节，核对哪些页被保护
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_GetReadOutProtectionStatus    |    Yes     |      Yes      | No change                                                      |  【译】FLASH_GetReadOutProtectionStatus 查询当前是否处于读出保护状态，防止程序被读出
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_GetPrefetchBufferStatus       |    Yes     |      Yes      | No change                                                      |  【译】FLASH_GetPrefetchBufferStatus 查询预取缓冲区当前是打开还是关闭
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ITConfig                      |    Yes     |      Yes      | - For STM32F10x_XL devices: enable Bank1 and Bank2's interrupts|  【译】FLASH_ITConfig 开关闪存操作中断，XL 型号两个体都能单独开
   |                                    |            |               | - For other devices: enable Bank1's interrupts                 |  【译】其余型号只开存储体一的中断，中断入口也只有一个
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_GetFlagStatus                 |    Yes     |      Yes      | - For STM32F10x_XL devices: return Bank1 and Bank2's flag status|  【译】FLASH_GetFlagStatus 读操作标志，XL 型号会同时看两个体的标志
   |                                    |            |               | - For other devices: return Bank1's flag status                |  【译】其余型号只返回存储体一的标志状态，用法与原来一致
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_ClearFlag                     |    Yes     |      Yes      | - For STM32F10x_XL devices: clear Bank1 and Bank2's flag       |  【译】FLASH_ClearFlag 清除操作标志，XL 型号把两个体的标志都清掉
   |                                    |            |               | - For other devices: clear Bank1's flag                        |  【译】其余型号只清存储体一的标志，标志清完才能等下一次操作
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_GetStatus                     |    Yes     |      Yes      | - Return the status of Bank1 (for all devices)                 |  【译】FLASH_GetStatus 返回存储体一的操作状态，所有型号都适用
   |                                    |            |               |   equivalent to FLASH_GetBank1Status function                  |  【译】功能等同查询存储体一状态的新函数，旧名字保留以兼容
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_WaitForLastOperation          |    Yes     |      Yes      | - Wait for Bank1 last operation (for all devices)              |  【译】FLASH_WaitForLastOperation 等待存储体一上次操作结束，靠轮询状态位实现
   |                                    |            |               |   equivalent to: FLASH_WaitForLastBank1Operation function      |  【译】功能等同等待存储体一上次操作的新函数，旧代码可直接沿用
   +----------------------------------------------------------------------------------------------------------------------------------+

   ************************************************************************************************************************
   * New functions used for all STM32F10x devices to manage Bank1:                                                        *  【译】表格分区标题，以下为管理存储体一的新版函数说明
   *   - These functions are mainly useful for STM32F10x_XL density devices, to have separate control for Bank1 and bank2 *  【译】这些函数主要给 XL 双体型号用，可分别单独控制两个存储体
   *   - For other devices, these functions are optional (covered by functions listed above)                              *  【译】对其余型号它们是可选的，因为上面的旧函数已覆盖同样功能
   ************************************************************************************************************************
   +----------------------------------------------------------------------------------------------------------------------------------+
   |       Functions prototypes         |STM32F10x_XL|Other STM32F10x|    Comments                                                    |  【译】表头：依次是函数原型、XL 型号是否支持、其它型号是否支持、备注
   |                                    |   devices  |  devices      |                                                                |
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_UnlockBank1                  |    Yes     |      Yes      | - Unlock Bank1                                                 |  【译】FLASH_UnlockBank1 单独解锁存储体一，两种型号都可以调用
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_LockBank1                     |    Yes     |      Yes      | - Lock Bank1                                                   |  【译】FLASH_LockBank1 单独锁定存储体一，两种型号都可以调用
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_EraseAllBank1Pages           |    Yes     |      Yes      | - Erase all pages in Bank1                                     |  【译】FLASH_EraseAllBank1Pages 擦除存储体一里的全部页，其它体不受影响
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_GetBank1Status               |    Yes     |      Yes      | - Return the status of Bank1                                   |  【译】FLASH_GetBank1Status 返回存储体一的操作状态供上层判断
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_WaitForLastBank1Operation    |    Yes     |      Yes      | - Wait for Bank1 last operation                                |  【译】FLASH_WaitForLastBank1Operation 等待存储体一上次操作结束，内部轮询状态位
   +----------------------------------------------------------------------------------------------------------------------------------+

   *****************************************************************************
   * New Functions used only with STM32F10x_XL density devices to manage Bank2 *  【译】表格分区标题，以下函数只在 XL 双体型号上管理存储体二
   *****************************************************************************
   +----------------------------------------------------------------------------------------------------------------------------------+
   |       Functions prototypes         |STM32F10x_XL|Other STM32F10x|    Comments                                                    |  【译】表头：依次是函数原型、XL 型号是否支持、其它型号是否支持、备注
   |                                    |   devices  |  devices      |                                                                |
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_UnlockBank2                  |    Yes     |      No       | - Unlock Bank2                                                 |  【译】FLASH_UnlockBank2 单独解锁存储体二，仅 XL 大容量型号有此体
   |----------------------------------------------------------------------------------------------------------------------------------|
   |FLASH_LockBank2                     |    Yes     |      No       | - Lock Bank2                                                   |  【译】FLASH_LockBank2 单独锁定存储体二，其它型号没有这个存储体
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_EraseAllBank2Pages           |    Yes     |      No       | - Erase all pages in Bank2                                     |  【译】FLASH_EraseAllBank2Pages 擦除存储体二的全部页，仅 XL 型号可用
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_GetBank2Status               |    Yes     |      No       | - Return the status of Bank2                                   |  【译】FLASH_GetBank2Status 返回存储体二的操作状态，仅 XL 型号可用
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_WaitForLastBank2Operation    |    Yes     |      No       | - Wait for Bank2 last operation                                |  【译】FLASH_WaitForLastBank2Operation 等待存储体二上次操作完成，仅 XL 有意义
   |----------------------------------------------------------------------------------------------------------------------------------|
   | FLASH_BootConfig                   |    Yes     |      No       | - Configure to boot from Bank1 or Bank2                        |  【译】FLASH_BootConfig 配置从存储体一还是存储体二启动，仅 XL 可用
   +----------------------------------------------------------------------------------------------------------------------------------+
@endcode  【译】代码说明块结束，上面的型号对照表格到此为止
*/


/**
  * @brief  Sets the code latency value.  【译】函数说明：设置闪存读取所需的等待周期数，即代码延迟值
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数在所有 STM32F10x 型号上都能使用，不受型号限制
  * @param  FLASH_Latency: specifies the FLASH Latency value.  【译】参数 FLASH_Latency 指定闪存延迟值，即读一次要等几个周期
  *   This parameter can be one of the following values:  【译】该参数只能取下面列出的三个值之一，不可随意填其它数字
  *     @arg FLASH_Latency_0: FLASH Zero Latency cycle  【译】取值 FLASH_Latency_0 表示零等待，主频较低时才允许这样设
  *     @arg FLASH_Latency_1: FLASH One Latency cycle  【译】取值 FLASH_Latency_1 表示一个等待周期，四十八兆主频时用
  *     @arg FLASH_Latency_2: FLASH Two Latency cycles  【译】取值 FLASH_Latency_2 表示两个等待周期，七十二兆主频时必须用
  * @retval None  【译】返回值：无，本函数只写寄存器不返回任何结果
  */
void FLASH_SetLatency(uint32_t FLASH_Latency)	// 函数定义 FLASH_SetLatency，形参是三十二位无符号的延迟值
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用来先读寄存器再改位后写回
  
  /* Check the parameters */	// 参数合法性检查小段，先在调试阶段拦住非法的入参
  assert_param(IS_FLASH_LATENCY(FLASH_Latency));	// 检查延迟值是否合法，不合法时触发断言便于定位错误
  
  /* Read the ACR register */	// 先读出访问控制寄存器 ACR 的当前值，避免破坏其它配置位
  tmpreg = FLASH->ACR;	// 把 ACR 的值暂存到临时变量，后续都在这份副本上改位
  
  /* Sets the Latency value */	// 开始设置延迟位，采用先清旧值再填新值的两步做法
  tmpreg &= ACR_LATENCY_Mask;	// 按掩码把第 3 到 5 位清零，其余位原样保留不动
  tmpreg |= FLASH_Latency;	// 把调用者给的延迟值按位或进去，完成新值的装配
  
  /* Write the ACR register */	// 最后把整理好的值写回访问控制寄存器，让设置正式生效
  FLASH->ACR = tmpreg;	// 写回 ACR 寄存器，硬件随即按新的等待周期取指令
}

/**
  * @brief  Enables or disables the Half cycle flash access.  【译】函数说明：打开或关闭闪存的半周期访问方式，改变读速度
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数同样适用于全部 STM32F10x 型号的器件
  * @param  FLASH_HalfCycleAccess: specifies the FLASH Half cycle Access mode.  【译】参数 FLASH_HalfCycleAccess 指定半周期访问是打开还是关闭的状态
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一，分别代表开启与关闭
  *     @arg FLASH_HalfCycleAccess_Enable: FLASH Half Cycle Enable  【译】取值 FLASH_HalfCycleAccess_Enable 表示打开半周期访问模式，读得更快
  *     @arg FLASH_HalfCycleAccess_Disable: FLASH Half Cycle Disable  【译】取值 FLASH_HalfCycleAccess_Disable 表示关闭半周期访问模式，恢复完整周期
  * @retval None  【译】返回值：无，函数只修改控制寄存器不返回数据
  */
void FLASH_HalfCycleAccessCmd(uint32_t FLASH_HalfCycleAccess)	// 函数定义 FLASH_HalfCycleAccessCmd，形参是半周期访问的开关状态值
{
  /* Check the parameters */	// 参数合法性检查小段，确认传入的是允许的两个状态值之一
  assert_param(IS_FLASH_HALFCYCLEACCESS_STATE(FLASH_HalfCycleAccess));	// 检查半周期访问状态是否合法，非法则触发断言报警
  
  /* Enable or disable the Half cycle access */	// 根据传入的状态值改写半周期访问位，实现打开或关闭
  FLASH->ACR &= ACR_HLFCYA_Mask;	// 先按掩码把第 3 位清零，只清这一位不会影响其它配置
  FLASH->ACR |= FLASH_HalfCycleAccess;	// 再把新状态按位或进去，使能位据此变为一或保持零
}

/**
  * @brief  Enables or disables the Prefetch Buffer.  【译】函数说明：打开或关闭闪存的预取缓冲区功能，加快取指
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数可以安全用于所有 STM32F10x 系列器件
  * @param  FLASH_PrefetchBuffer: specifies the Prefetch buffer status.  【译】参数 FLASH_PrefetchBuffer 指定预取缓冲区的打开或关闭状态
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一，分别对应开启与关闭
  *     @arg FLASH_PrefetchBuffer_Enable: FLASH Prefetch Buffer Enable  【译】取值 FLASH_PrefetchBuffer_Enable 表示使能预取缓冲区，顺序取指更快
  *     @arg FLASH_PrefetchBuffer_Disable: FLASH Prefetch Buffer Disable  【译】取值 FLASH_PrefetchBuffer_Disable 表示关闭预取缓冲区，去掉该加速功能
  * @retval None  【译】返回值：无，只修改访问控制寄存器中的对应位
  */
void FLASH_PrefetchBufferCmd(uint32_t FLASH_PrefetchBuffer)	// 函数定义 FLASH_PrefetchBufferCmd，形参是预取缓冲区的开关状态值
{
  /* Check the parameters */	// 参数合法性检查小段，先确认状态值在允许的范围内
  assert_param(IS_FLASH_PREFETCHBUFFER_STATE(FLASH_PrefetchBuffer));	// 检查预取缓冲状态是否合法，防止误传其它数值进来
  
  /* Enable or disable the Prefetch Buffer */	// 按传入值改写预取使能位，完成打开或关闭这个动作
  FLASH->ACR &= ACR_PRFTBE_Mask;	// 先按掩码把第 4 位清零，确保旧的预取状态被彻底清除
  FLASH->ACR |= FLASH_PrefetchBuffer;	// 再写入新状态，置一表示使能，置零表示关闭预取
}

/**
  * @brief  Unlocks the FLASH Program Erase Controller.  【译】函数说明：解锁闪存编程擦除控制器，解锁之后才能擦写
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数可以在全部 STM32F10x 型号的器件上调用
  *         - For STM32F10X_XL devices this function unlocks Bank1 and Bank2.  【译】对 XL 双体型号而言，本函数会把存储体一与体二同时解锁
  *         - For all other devices it unlocks Bank1 and it is equivalent  【译】对其余的单体型号而言只解锁存储体一，效果实际等同于
  *           to FLASH_UnlockBank1 function..  【译】调用单独解锁存储体一的那个函数，两者行为完全一样
  * @param  None  【译】参数：无，解锁只需要固定的两个密钥不需要外部传入
  * @retval None  【译】返回值：无，是否成功只能靠后续擦写操作是否报错判断
  */
void FLASH_Unlock(void)	// 函数定义 FLASH_Unlock，无参数，用于给闪存控制器开锁
{
  /* Authorize the FPEC of Bank1 Access */	// 第一步授权访问存储体一的编程擦除控制器
  FLASH->KEYR = FLASH_KEY1;	// 先向密钥寄存器写第一个密钥，这是解锁的第一步动作
  FLASH->KEYR = FLASH_KEY2;	// 紧接着写第二个密钥，两键顺序写对硬件才会真正开锁

#ifdef STM32F10X_XL	// 条件编译：只有定义了 XL 宏即大容量双体型号才编译下面代码
  /* Authorize the FPEC of Bank2 Access */	// 第二步授权访问存储体二的编程擦除控制器
  FLASH->KEYR2 = FLASH_KEY1;	// 向存储体二的密钥寄存器写入第一个密钥值
  FLASH->KEYR2 = FLASH_KEY2;	// 再写入第二个密钥值，存储体二也随之上锁解除
#endif /* STM32F10X_XL */	// 条件编译结束，单体型号不会编译这段存储体二的解锁代码
}
/**
  * @brief  Unlocks the FLASH Bank1 Program Erase Controller.  【译】函数说明：只解锁存储体一的编程擦除控制器，不动体二
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数在所有 STM32F10x 型号上都可以调用
  *         - For STM32F10X_XL devices this function unlocks Bank1.  【译】对 XL 双体型号而言本函数只负责解锁存储体一
  *         - For all other devices it unlocks Bank1 and it is  【译】对其余单体型号而言它的效果与总解锁函数相同
  *           equivalent to FLASH_Unlock function.  【译】两者都只解锁存储体一，因此这两种写法可以互相替换
  * @param  None  【译】参数：无，解锁用的密钥固定写在函数内部不开放
  * @retval None  【译】返回值：无，只能靠后续擦写是否成功来间接判断
  */
void FLASH_UnlockBank1(void)	// 函数定义 FLASH_UnlockBank1，专门用于解锁存储体一的控制器
{
  /* Authorize the FPEC of Bank1 Access */	// 授权访问存储体一的编程擦除控制器，开始写密钥
  FLASH->KEYR = FLASH_KEY1;	// 向存储体一的密钥寄存器写入第一个密钥值
  FLASH->KEYR = FLASH_KEY2;	// 再写入第二个密钥值完成开锁，先后顺序不可颠倒
}

#ifdef STM32F10X_XL	// 条件编译：以下函数只在大容量双体型号下才会被编译
/**
  * @brief  Unlocks the FLASH Bank2 Program Erase Controller.  【译】函数说明：解锁存储体二的编程擦除控制器，让它可擦写
  * @note   This function can be used only for STM32F10X_XL density devices.  【译】注意：本函数仅适用于 XL 大容量双体型号的器件
  * @param  None  【译】参数：无，密钥值固定在函数内部不开放给调用者
  * @retval None  【译】返回值：无，通过后续操作的结果间接判断解锁成败
  */
void FLASH_UnlockBank2(void)	// 函数定义 FLASH_UnlockBank2，只负责解锁存储体二的控制器
{
  /* Authorize the FPEC of Bank2 Access */	// 授权访问存储体二的编程擦除控制器，开始写密钥
  FLASH->KEYR2 = FLASH_KEY1;	// 向存储体二的密钥寄存器写入第一个密钥值
  FLASH->KEYR2 = FLASH_KEY2;	// 再写入第二个密钥值，存储体二的解锁随即完成

}
#endif /* STM32F10X_XL */	// 条件编译结束，单体型号里不会存在解锁存储体二的函数

/**
  * @brief  Locks the FLASH Program Erase Controller.  【译】函数说明：锁定闪存编程擦除控制器，锁上后禁止再擦写
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数适用于全部 STM32F10x 系列的型号器件
  *         - For STM32F10X_XL devices this function Locks Bank1 and Bank2.  【译】对 XL 双体型号而言本函数会把两个存储体一起上锁
  *         - For all other devices it Locks Bank1 and it is equivalent  【译】对其余单体型号而言只锁存储体一，效果实际等同于
  *           to FLASH_LockBank1 function.  【译】单独锁定存储体一的那个函数，两种写法可以互相替换
  * @param  None  【译】参数：无，上锁只需要把控制寄存器里的锁位置一即可
  * @retval None  【译】返回值：无，锁位写一立即生效不需要回读确认
  */
void FLASH_Lock(void)	// 函数定义 FLASH_Lock，无参数，给闪存控制器重新上锁
{
  /* Set the Lock Bit to lock the FPEC and the CR of  Bank1 */	// 置位上锁位，锁住存储体一的控制器与控制寄存器
  FLASH->CR |= CR_LOCK_Set;	// 用或运算写入锁位，不清除其它位以免破坏当前配置

#ifdef STM32F10X_XL	// 条件编译：双体型号才需要把存储体二也一起上锁
  /* Set the Lock Bit to lock the FPEC and the CR of  Bank2 */	// 置位上锁位，锁住存储体二的控制器与控制寄存器
  FLASH->CR2 |= CR_LOCK_Set;	// 存储体二的控制寄存器同样置锁位，完成上锁动作
#endif /* STM32F10X_XL */	// 条件编译结束，单体型号在这里不生成任何代码
}

/**
  * @brief  Locks the FLASH Bank1 Program Erase Controller.  【译】函数说明：只锁定存储体一的编程擦除控制器，不动体二
  * @note   this function can be used for all STM32F10x devices.  【译】注意：本函数在所有 STM32F10x 型号的器件上都能调用
  *         - For STM32F10X_XL devices this function Locks Bank1.  【译】对 XL 型号而言本函数仅锁定存储体一，体二仍保持解锁
  *         - For all other devices it Locks Bank1 and it is equivalent  【译】对其余单体型号而言它的效果与总上锁函数相同
  *           to FLASH_Lock function.  【译】因此旧代码直接调用本函数也是可以的，无需修改
  * @param  None  【译】参数：无，上锁动作全由函数内部固定完成
  * @retval None  【译】返回值：无，调用后立即生效不需要等待或回读
  */
void FLASH_LockBank1(void)	// 函数定义 FLASH_LockBank1，专门用于锁定存储体一的控制器
{
  /* Set the Lock Bit to lock the FPEC and the CR of  Bank1 */	// 置位锁位，锁住存储体一的控制器与控制寄存器
  FLASH->CR |= CR_LOCK_Set;	// 用或运算写入锁位，保护现有控制位不被这次写入改动
}

#ifdef STM32F10X_XL	// 条件编译：以下函数只在大容量双体型号下才编译
/**
  * @brief  Locks the FLASH Bank2 Program Erase Controller.  【译】函数说明：锁定存储体二的编程擦除控制器，让它不能再擦写
  * @note   This function can be used only for STM32F10X_XL density devices.  【译】注意项：本函数只能用于带双存储体的 XL 大容量器件，其他型号没有第二存储体
  * @param  None  【译】参数项：无，本函数不需要调用者传入任何参数
  * @retval None  【译】返回值项：无，调用后不会返回任何状态信息，只能自己读寄存器判断
  */	// 文档注释块到此结束，下一行开始是真正的函数定义
void FLASH_LockBank2(void)	// 函数定义：锁定第二存储体，禁止对它的闪存进行编程和擦除
{
  /* Set the Lock Bit to lock the FPEC and the CR of  Bank2 */	// 原文注释：置位锁定位，把第二存储体的闪存控制寄存器锁住
  FLASH->CR2 |= CR_LOCK_Set;	// 向第二存储体控制寄存器写入锁定值，锁定后必须先解锁才能再操作
}
#endif /* STM32F10X_XL */	// 条件编译结束：只有 XL 器件才会编译上面这段第二存储体代码

/**  【译】函数说明注释块开始，下面逐行说明用途、参数和返回值
  * @brief  Erases a specified FLASH page.  【译】简要说明：擦除指定的一页闪存，擦除后该页内容全部变成全一
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数适用于所有 STM32F10x 系列器件，没有型号限制
  * @param  Page_Address: The page address to be erased.  【译】参数 Page_Address：要擦除那一页的起始地址，必须按页大小对齐
  * @retval FLASH Status: The returned value can be: FLASH_BUSY, FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是忙、编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回值补充：超时表示等待超时，通常说明闪存被写保护或硬件异常
  */	// 注释块结束，下面是擦除单页函数的定义
FLASH_Status FLASH_ErasePage(uint32_t Page_Address)	// 函数定义：擦除指定地址所在的那一页，并把执行状态返回给调用者
{
  FLASH_Status status = FLASH_COMPLETE;	// 先假定操作成功，后面任何一步出错都会把这个状态改写成错误码
  /* Check the parameters */	// 原文注释：调用参数合法性检查宏，地址非法时会在此处触发断言
  assert_param(IS_FLASH_ADDRESS(Page_Address));	// 检查地址是否落在闪存允许的范围内，防止误擦其他区域的数据

#ifdef STM32F10X_XL	// 条件编译开始：只有带双存储体的 XL 器件才走下面两条分支
  if(Page_Address < FLASH_BANK1_END_ADDRESS)	// 判断地址属于第一存储体，第一存储体的地址从零地址开始排列
  {
    /* Wait for last operation to be completed */	// 原文注释：等待上一次闪存操作结束，新操作必须在空闲时才能发起
    status = FLASH_WaitForLastBank1Operation(EraseTimeout);	// 等待第一存储体空闲，超时时间取页擦除的典型值
    if(status == FLASH_COMPLETE)	// 如果上一次操作成功完成，才允许继续执行本次擦除动作
    { 
      /* if the previous operation is completed, proceed to erase the page */	// 原文注释：若上一次操作已经完成，则继续擦除这一页
      FLASH->CR|= CR_PER_Set;	// 置位页擦除标志位，告诉闪存控制器接下来要擦除一页而不是整片
      FLASH->AR = Page_Address;	// 把要擦除页的起始地址写入地址寄存器，硬件按此地址定位到页
      FLASH->CR|= CR_STRT_Set;	// 置位启动位，硬件立即开始擦除，此后软件必须等待操作完成
    
      /* Wait for last operation to be completed */	// 原文注释：再次等待本次擦除操作结束，擦一页通常需要几十毫秒
      status = FLASH_WaitForLastBank1Operation(EraseTimeout);	// 等待第一存储体擦除完成，把本次操作的结果写回状态变量

      /* Disable the PER Bit */	// 原文注释：清零页擦除标志位，恢复默认值避免下次误擦
      FLASH->CR &= CR_PER_Reset;	// 清零页擦除位，擦除结束后必须复位该位，否则控制寄存器状态异常
    }
  }
  else	// 地址不在第一存储体，因此按第二存储体处理，两条存储体逻辑完全对称
  {
    /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，第二存储体拥有独立的忙标志
    status = FLASH_WaitForLastBank2Operation(EraseTimeout);	// 等待第二存储体空闲，超时参数同样取页擦除时间
    if(status == FLASH_COMPLETE)	// 上一次操作成功才继续，失败则保留错误状态直接向下走
    { 
      /* if the previous operation is completed, proceed to erase the page */	// 原文注释：若上一次操作完成，则继续擦除第二存储体的这一页
      FLASH->CR2|= CR_PER_Set;	// 置位第二存储体的页擦除位，操作对象换成第二存储体
      FLASH->AR2 = Page_Address;	// 把页地址写入第二存储体的地址寄存器，两套寄存器彼此独立
      FLASH->CR2|= CR_STRT_Set;	// 置位第二存储体的启动位，硬件开始在第二存储体上擦除
    
      /* Wait for last operation to be completed */	// 原文注释：等待本次擦除结束，擦除期间不能对闪存做任何访问
      status = FLASH_WaitForLastBank2Operation(EraseTimeout);	// 等待第二存储体操作完成，得到本次擦除的最终结果
      
      /* Disable the PER Bit */	// 原文注释：清零页擦除位，操作完成后复位控制寄存器
      FLASH->CR2 &= CR_PER_Reset;	// 清零第二存储体的页擦除位，防止下一次操作被误触发
    }
  }
#else	// 条件编译的另一半：非 XL 器件只有单个存储体，流程简单得多
  /* Wait for last operation to be completed */	// 原文注释：等待上一次闪存操作结束，这是所有擦写前的固定步骤
  status = FLASH_WaitForLastOperation(EraseTimeout);	// 等待闪存空闲，超时值用页擦除时间，超时就会返回超时状态
  
  if(status == FLASH_COMPLETE)	// 只有上一次操作成功返回，才继续执行本次的页擦除
  { 
    /* if the previous operation is completed, proceed to erase the page */	// 原文注释：若上一次操作完成，则继续擦除这一页
    FLASH->CR|= CR_PER_Set;	// 置位页擦除位，选择擦除单页模式而不是整片擦除模式
    FLASH->AR = Page_Address;	// 写入目标页起始地址，硬件用它算出究竟要擦哪一页
    FLASH->CR|= CR_STRT_Set;	// 置位启动位，硬件开始执行擦除，软件必须等待其结束
    
    /* Wait for last operation to be completed */	// 原文注释：等待本次擦除操作结束，期间闪存一直处于忙状态
    status = FLASH_WaitForLastOperation(EraseTimeout);	// 轮询忙标志直到擦除结束，把返回结果保存到状态变量
    
    /* Disable the PER Bit */	// 原文注释：清零页擦除位，让控制寄存器回到安全的默认值
    FLASH->CR &= CR_PER_Reset;	// 清零页擦除位，擦除完成后必须关闭这个模式位
  }
#endif /* STM32F10X_XL */	// 条件编译结束，两种器件的擦除流程在这里重新汇合

  /* Return the Erase Status */	// 原文注释：返回擦除状态，调用者据此判断本次擦除是否成功
  return status;	// 把状态返回给调用者，成功是完成，失败是对应的错误码
}

/**  【译】新函数的说明注释开始，这个函数用于整片擦除闪存
  * @brief  Erases all FLASH pages.  【译】简要说明：擦除全部闪存页，相当于把芯片恢复成空片状态
  * @note   This function can be used for all STM32F10x devices.  【译】注意：所有 STM32F10x 器件都可以调用本函数，不限制型号
  * @param  None  【译】参数：无，整片擦除不需要指定任何地址范围
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回值补充：整片擦除没有忙状态，因为调用前已经等待过空闲
  */	// 注释块结束，下面是整片擦除函数的定义
FLASH_Status FLASH_EraseAllPages(void)	// 函数定义：擦除全部页，XL 器件会依次擦除两个存储体
{
  FLASH_Status status = FLASH_COMPLETE;	// 先假定成功，后续任何一步出错都会覆盖这个初值

#ifdef STM32F10X_XL	// 条件编译开始：XL 器件需要分别擦除两个存储体才算整片擦除
  /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，先处理第一存储体
  status = FLASH_WaitForLastBank1Operation(EraseTimeout);	// 等待第一存储体空闲，超时时间取页擦除的典型值
  
  if(status == FLASH_COMPLETE)	// 第一存储体空闲才继续，否则保留等待到的错误状态
  {
    /* if the previous operation is completed, proceed to erase all pages */	// 原文注释：若上一次操作完成，则继续执行整片擦除
     FLASH->CR |= CR_MER_Set;	// 置位整片擦除位，选择批量擦除模式而不是单页擦除模式
     FLASH->CR |= CR_STRT_Set;	// 置位启动位，硬件开始擦除第一存储体的所有页
    
    /* Wait for last operation to be completed */	// 原文注释：等待整片擦除结束，整片擦除需要较长时间
    status = FLASH_WaitForLastBank1Operation(EraseTimeout);	// 等待第一存储体擦完，把结果存入状态变量
    
    /* Disable the MER Bit */	// 原文注释：清零整片擦除位，恢复控制寄存器默认状态
    FLASH->CR &= CR_MER_Reset;	// 清零整片擦除位，一次擦除结束就关闭这个模式位
  }    
  if(status == FLASH_COMPLETE)	// 第一存储体成功之后才擦第二存储体，失败则直接跳过
  {
    /* if the previous operation is completed, proceed to erase all pages */	// 原文注释：若上一次操作完成，则继续擦除第二存储体的全部页
     FLASH->CR2 |= CR_MER_Set;	// 置位第二存储体的整片擦除位，操作对象换成第二存储体
     FLASH->CR2 |= CR_STRT_Set;	// 置位第二存储体的启动位，硬件开始批量擦除第二存储体
    
    /* Wait for last operation to be completed */	// 原文注释：等待第二存储体的擦除操作结束
    status = FLASH_WaitForLastBank2Operation(EraseTimeout);	// 等待第二存储体空闲，得到本次擦除的最终状态
    
    /* Disable the MER Bit */	// 原文注释：清零第二存储体的整片擦除位
    FLASH->CR2 &= CR_MER_Reset;	// 清零第二存储体的整片擦除位，防止下一次操作误触发
  }
#else	// 条件编译的另一半：普通器件只有一个存储体，擦一次即可
  /* Wait for last operation to be completed */	// 原文注释：等待上一次闪存操作结束，擦除前必须确认空闲
  status = FLASH_WaitForLastOperation(EraseTimeout);	// 等待闪存空闲，超时值取整片擦除的默认时间
  if(status == FLASH_COMPLETE)	// 空闲才继续，否则把等待到的错误状态直接返回给调用者
  {
    /* if the previous operation is completed, proceed to erase all pages */	// 原文注释：若上一次操作完成，则继续整片擦除所有页
     FLASH->CR |= CR_MER_Set;	// 置位整片擦除位，进入批量擦除模式
     FLASH->CR |= CR_STRT_Set;	// 置位启动位，硬件开始擦除芯片内的全部闪存页
    
    /* Wait for last operation to be completed */	// 原文注释：等待整片擦除结束，返回最终状态
    status = FLASH_WaitForLastOperation(EraseTimeout);	// 等待擦除完成，把结果保存到状态变量

    /* Disable the MER Bit */	// 原文注释：清零整片擦除位，结束批量擦除模式
    FLASH->CR &= CR_MER_Reset;	// 清零整片擦除位，保证控制寄存器回到安全状态
  }
#endif /* STM32F10X_XL */	// 条件编译结束，XL 与非 XL 两条路径在此汇合

  /* Return the Erase Status */	// 原文注释：返回擦除状态，调用者据此决定如何继续
  return status;	// 把状态返回给调用者，完成表示整片擦除成功
}

/**  【译】新函数说明注释开始，本函数只擦除第一存储体
  * @brief  Erases all Bank1 FLASH pages.  【译】简要说明：擦除第一存储体的全部页，第二存储体不受影响
  * @note   This function can be used for all STM32F10x devices.  【译】注意：所有器件都可调用，普通器件等价于整片擦除
  *         - For STM32F10X_XL devices this function erases all Bank1 pages.  【译】注意第一条：XL 器件只擦第一存储体，第二存储体内容保留
  *         - For all other devices it erases all Bank1 pages and it is equivalent  【译】注意第二条：其他器件没有第二存储体，效果等同于整片擦除
  *           to FLASH_EraseAllPages function.  【译】注意第二条续：所以普通器件调用本函数就是整片擦除
  * @param  None  【译】参数：无，本函数不需要地址等任何输入
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回值补充：超时一般说明闪存被写保护或者硬件出现异常
  */	// 注释块结束，下面是擦除第一存储体的函数定义
FLASH_Status FLASH_EraseAllBank1Pages(void)	// 函数定义：只擦第一存储体，XL 器件用它保留第二存储体内容
{
  FLASH_Status status = FLASH_COMPLETE;	// 先假定操作成功，后续任何一步出错都会把它覆盖
  /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，避免与正在进行的操作冲突
  status = FLASH_WaitForLastBank1Operation(EraseTimeout);	// 等待第一存储体空闲，超时时间取页擦除时间
  
  if(status == FLASH_COMPLETE)	// 空闲才继续，否则直接返回等待到的错误状态
  {
    /* if the previous operation is completed, proceed to erase all pages */	// 原文注释：若上一次操作完成，则继续擦除全部页
     FLASH->CR |= CR_MER_Set;	// 置位整片擦除位，该位只作用于第一存储体
     FLASH->CR |= CR_STRT_Set;	// 置位启动位，硬件开始擦除第一存储体的全部页
    
    /* Wait for last operation to be completed */	// 原文注释：等待第一存储体擦除结束
    status = FLASH_WaitForLastBank1Operation(EraseTimeout);	// 轮询忙标志直到擦完，把结果存入状态变量
    
    /* Disable the MER Bit */	// 原文注释：清零整片擦除位，结束本次批量擦除
    FLASH->CR &= CR_MER_Reset;	// 清零整片擦除位，结束批量擦除模式
  }    
  /* Return the Erase Status */	// 原文注释：把本次擦除的结果状态返回给调用者
  return status;	// 返回状态，成功为完成，失败为具体的错误码
}

#ifdef STM32F10X_XL	// 条件编译开始：第二存储体只有 XL 大容量器件才有
/**  【译】新函数说明注释开始，本函数只擦除第二存储体
  * @brief  Erases all Bank2 FLASH pages.  【译】简要说明：擦除第二存储体的全部页，第一存储体不动
  * @note   This function can be used only for STM32F10x_XL density devices.  【译】注意：只有 STM32F10X_XL 大容量器件才有第二存储体
  * @param  None  【译】参数：无，调用本函数不需要任何输入参数
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回值补充：超时说明等待超时，需要检查硬件或保护状态
  */	// 注释块结束，下面是擦除第二存储体的函数定义
FLASH_Status FLASH_EraseAllBank2Pages(void)	// 函数定义：擦除第二存储体的全部页
{
  FLASH_Status status = FLASH_COMPLETE;	// 先假定成功，后面任何一步出错都会改写这个状态值
  /* Wait for last operation to be completed */	// 原文注释：等待上一次闪存操作结束，新操作必须等空闲
  status = FLASH_WaitForLastBank2Operation(EraseTimeout);	// 等待第二存储体空闲，第二存储体拥有独立的忙标志
  
  if(status == FLASH_COMPLETE)	// 空闲才继续擦除，否则保留等待到的错误码
  {
    /* if the previous operation is completed, proceed to erase all pages */	// 原文注释：若上一次操作完成，则继续整片擦除
     FLASH->CR2 |= CR_MER_Set;	// 置位第二存储体的整片擦除位，选择批量擦除第二存储体
     FLASH->CR2 |= CR_STRT_Set;	// 置位第二存储体的启动位，硬件开始擦除
    
    /* Wait for last operation to be completed */	// 原文注释：等待第二存储体擦除结束
    status = FLASH_WaitForLastBank2Operation(EraseTimeout);	// 等待第二存储体操作完成，把结果存入状态变量

    /* Disable the MER Bit */	// 原文注释：清零第二存储体的整片擦除位
    FLASH->CR2 &= CR_MER_Reset;	// 清零第二存储体的整片擦除位，退出批量擦除模式
  }    
  /* Return the Erase Status */	// 原文注释：返回擦除状态，让调用者判断本次擦除成败
  return status;	// 把最终状态返回给调用者，完成表示擦除成功
}
#endif /* STM32F10X_XL */	// 条件编译结束：第二存储体代码只对 XL 器件有效

/**  【译】新函数说明注释开始，本函数擦除选项字节
  * @brief  Erases the FLASH option bytes.  【译】简要说明：擦除选项字节区域，选项字节保存读保护等配置
  * @note   This functions erases all option bytes except the Read protection (RDP).  【译】注意：除读保护位以外，其余选项字节都会被擦成默认值
  * @note   This function can be used for all STM32F10x devices.  【译】注意：所有 STM32F10x 器件都可以调用本函数，不受型号限制
  * @param  None  【译】参数：无，擦除选项字节不需要指定地址或数据
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回值补充：擦选项字节同样可能失败，必须检查返回值
  */	// 注释块结束，下面是擦除选项字节函数的定义
FLASH_Status FLASH_EraseOptionBytes(void)	// 函数定义：擦除选项字节，同时保留原来的读保护设置
{
  uint16_t rdptmp = RDP_Key;	// 默认要写回的读保护值，取解除读保护用的固定键值

  FLASH_Status status = FLASH_COMPLETE;	// 先假定成功，后面任何一步失败都会覆盖这个初值

  /* Get the actual read protection Option Byte value */	// 原文注释：读取当前的读保护选项字节值，决定最终写回什么
  if(FLASH_GetReadOutProtectionStatus() != RESET)	// 如果当前已经开启读保护，那么擦除时不能顺手解除保护
  {
    rdptmp = 0x00;	// 已开启读保护时写回零，表示继续保持读保护状态
  }

  /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，擦选项字节前必须确认空闲
  status = FLASH_WaitForLastOperation(EraseTimeout);	// 等待闪存空闲，超时时间取页擦除操作的默认值
  if(status == FLASH_COMPLETE)	// 空闲才继续，否则返回等待到的错误状态
  {
    /* Authorize the small information block programming */	// 原文注释：解锁小信息块，只有解锁后才能修改选项字节
    FLASH->OPTKEYR = FLASH_KEY1;	// 写第一个解锁键，按正确顺序写入才能打开选项字节编程权限
    FLASH->OPTKEYR = FLASH_KEY2;	// 写第二个解锁键，两次都写对后选项字节寄存器才允许写入
    
    /* if the previous operation is completed, proceed to erase the option bytes */	// 原文注释：若上一次操作完成，则继续擦除选项字节
    FLASH->CR |= CR_OPTER_Set;	// 置位选项字节擦除位，进入选项字节擦除模式
    FLASH->CR |= CR_STRT_Set;	// 置位启动位，硬件开始擦除选项字节
    /* Wait for last operation to be completed */	// 原文注释：等待本次擦除结束，擦除期间闪存处于忙状态
    status = FLASH_WaitForLastOperation(EraseTimeout);	// 等待擦除完成，把结果存入状态变量
    
    if(status == FLASH_COMPLETE)	// 只有擦除成功，才继续把原来的读保护值重新写回去
    {
      /* if the erase operation is completed, disable the OPTER Bit */	// 原文注释：擦除完成后清零选项字节擦除位
      FLASH->CR &= CR_OPTER_Reset;	// 清零选项字节擦除位，结束擦除模式
       
      /* Enable the Option Bytes Programming operation */	// 原文注释：打开选项字节编程模式，准备写回读保护值
      FLASH->CR |= CR_OPTPG_Set;	// 置位选项字节编程位，允许向选项字节写入数据
      /* Restore the last read protection Option Byte value */	// 原文注释：把原来的读保护值写回，保证保护状态不被改变
      OB->RDP = (uint16_t)rdptmp;	// 通过选项字节结构体写入读保护值，硬件自动完成编程
      /* Wait for last operation to be completed */	// 原文注释：等待本次选项字节编程结束，编程需要较长时间
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 等待编程完成，编程的超时时间比擦除更长一些
 
      if(status != FLASH_TIMEOUT)	// 只要不是超时，说明编程正常结束，可以关掉编程位
      {
        /* if the program operation is completed, disable the OPTPG Bit */	// 原文注释：编程完成后清零选项字节编程位
        FLASH->CR &= CR_OPTPG_Reset;	// 清零选项字节编程位，退出编程模式
      }
    }
    else	// 擦除失败时的分支，这里只做必要的异常收尾
    {
      if (status != FLASH_TIMEOUT)	// 不是超时才需要清理，超时说明硬件已经自动复位
      {
        /* Disable the OPTPG Bit */	// 原文注释：清零选项字节编程位，退出编程模式
        FLASH->CR &= CR_OPTPG_Reset;	// 清零选项字节编程位，保证寄存器状态可控
      }
    }  
  }
  /* Return the erase status */	// 原文注释：把选项字节擦除的状态返回给调用者
  return status;	// 返回状态，调用者据此判断选项字节是否擦除成功
}

/**  【译】新函数说明注释开始，本函数按字编程
  * @brief  Programs a word at a specified address.  【译】简要说明：在指定地址写入一个字，也就是三十二位数据
  * @note   This function can be used for all STM32F10x devices.  【译】注意：所有 STM32F10x 器件都可以调用本函数，任何型号都行
  * @param  Address: specifies the address to be programmed.  【译】参数 Address：要写入的目标地址，必须落在闪存范围内
  * @param  Data: specifies the data to be programmed.  【译】参数 Data：要写入的数据，一个字共三十二位
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回值补充：写保护错误说明目标页被保护，需要先解除保护
  */	// 注释块结束，下面是按字编程函数的定义
FLASH_Status FLASH_ProgramWord(uint32_t Address, uint32_t Data)	// 函数定义：按字编程，内部拆成两个半字分别写入闪存
{
  FLASH_Status status = FLASH_COMPLETE;	// 先假定成功，编程失败时状态会被改写
  __IO uint32_t tmp = 0;	// 临时变量，用来保存第二个半字所在的目标地址

  /* Check the parameters */	// 原文注释：调用参数合法性检查，确认地址在闪存范围内
  assert_param(IS_FLASH_ADDRESS(Address));	// 检查写入地址是否合法，防止把数据写到别的地方

#ifdef STM32F10X_XL	// 条件编译开始：XL 器件要先判断目标属于哪个存储体
  if(Address < FLASH_BANK1_END_ADDRESS - 2)	// 地址在第一存储体内，并且后面还留有两个字节的空间
  { 
    /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，确认闪存处于空闲状态
    status = FLASH_WaitForLastBank1Operation(ProgramTimeout);	// 等待第一存储体空闲，编程超时时间比擦除短一些
    if(status == FLASH_COMPLETE)	// 空闲才继续，否则直接返回等待到的错误
    {
      /* if the previous operation is completed, proceed to program the new first  【译】原文注释：若上一次操作完成，则继续写第一个半字
        half word */	// 原文注释续：上一行的下半句，说明接下来要写第一个半字
      FLASH->CR |= CR_PG_Set;	// 置位编程位，进入编程模式准备写入半字
  
      *(__IO uint16_t*)Address = (uint16_t)Data;	// 向目标地址写入低十六位，闪存一次只能编程半个字
      /* Wait for last operation to be completed */	// 原文注释：等待本次编程结束，编程期间闪存处于忙
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 等待编程完成，这一步只写了低半字
 
      if(status == FLASH_COMPLETE)	// 低半字写成功，才允许继续写高半字
      {
        /* if the previous operation is completed, proceed to program the new second  【译】原文注释：若上一次操作完成，则继续写第二个半字
        half word */	// 原文注释续：上一行的下半句，说明接下来要写第二个半字
        tmp = Address + 2;	// 地址加二，算出高半字所在的目标地址

        *(__IO uint16_t*) tmp = Data >> 16;	// 向高半字地址写入数据的高十六位
    
        /* Wait for last operation to be completed */	// 等待编程完成，一个字的两半至此都写完
        status = FLASH_WaitForLastOperation(ProgramTimeout);	// 等待高半字编程完成，把结果存入状态变量
        
        /* Disable the PG Bit */	// 清零编程位，退出编程模式，恢复默认状态
        FLASH->CR &= CR_PG_Reset;	// 清零编程位，关闭编程模式，一个字写完
      }
      else	// 第一个半字写失败时的分支，做收尾处理
      {
        /* Disable the PG Bit */	// 原文注释：编程失败后同样要清零编程位
        FLASH->CR &= CR_PG_Reset;	// 清零编程位，编程失败也要把控制寄存器复位
       }
    }
  }
  else if(Address == (FLASH_BANK1_END_ADDRESS - 1))	// 地址正好等于第一存储体末尾减一，属于跨存储体的边界情况
  {
    /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，准备写边界地址
    status = FLASH_WaitForLastBank1Operation(ProgramTimeout);	// 等待第一存储体空闲，确认没有正在进行的操作

    if(status == FLASH_COMPLETE)	// 空闲才继续写第一个半字，否则直接返回错误
    {
      /* if the previous operation is completed, proceed to program the new first  【译】原文注释：若上一次操作完成，则继续写第一个半字
        half word */	// 原文注释续：这是上一行注释的下半句，说明先写第一个半字
      FLASH->CR |= CR_PG_Set;	// 置位第一存储体的编程位，准备写入低半字
  
      *(__IO uint16_t*)Address = (uint16_t)Data;	// 写入低半字，这是第一存储体的最后一个半字

      /* Wait for last operation to be completed */	// 原文注释：等待本次编程结束，确认低半字写入成功
      status = FLASH_WaitForLastBank1Operation(ProgramTimeout);	// 等待第一存储体编程完成，再看是否继续写高半字
      
	  /* Disable the PG Bit */	// 原文注释：清零编程位，第一存储体操作结束
      FLASH->CR &= CR_PG_Reset;	// 清零编程位，第一存储体的写入到此结束
    }
    else	// 第一存储体写失败时的分支，做必要的收尾处理
    {
      /* Disable the PG Bit */	// 原文注释：清零编程位，恢复控制寄存器默认状态
      FLASH->CR &= CR_PG_Reset;	// 清零编程位，失败也要复位控制寄存器
    }

    /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，准备写第二存储体
    status = FLASH_WaitForLastBank2Operation(ProgramTimeout);	// 等待第二存储体空闲，跨体编程要分两次等待

    if(status == FLASH_COMPLETE)	// 第二存储体空闲才可以写高半字，否则直接返回错误
    {
      /* if the previous operation is completed, proceed to program the new second  【译】原文注释：若上一次操作完成，则继续写第二个半字
      half word */	// 原文注释续：这是上一行注释的下半句，说明要写第二个半字
      FLASH->CR2 |= CR_PG_Set;	// 置位第二存储体的编程位，准备写入高半字
      tmp = Address + 2;	// 地址加二，高半字就位于第二存储体的起始处

      *(__IO uint16_t*) tmp = Data >> 16;	// 写入高半字，数据右移十六位取出高半部
    
      /* Wait for last operation to be completed */	// 原文注释：等待第二存储体编程结束
      status = FLASH_WaitForLastBank2Operation(ProgramTimeout);	// 等待第二存储体完成编程，得到最终状态
        
      /* Disable the PG Bit */	// 原文注释：清零编程位，退出编程模式
      FLASH->CR2 &= CR_PG_Reset;	// 清零第二存储体的编程位，恢复默认状态
    }
    else	// 第二存储体写失败时的分支，做收尾处理
    {
      /* Disable the PG Bit */	// 原文注释：清零编程位，保证寄存器状态可控
      FLASH->CR2 &= CR_PG_Reset;	// 清零第二存储体的编程位，失败也要复位
    }
  }
  else	// 地址完全落在第二存储体内的一般情况
  {
    /* Wait for last operation to be completed */	// 原文注释：等待上一次操作结束，确认存储体空闲
    status = FLASH_WaitForLastBank2Operation(ProgramTimeout);	// 等待第二存储体空闲，确认没有正在进行的操作

    if(status == FLASH_COMPLETE)	// 空闲才继续编程，否则直接返回等待到的错误
    {
      /* if the previous operation is completed, proceed to program the new first  【译】原文注释：若上一次操作完成，则继续写第一个半字
        half word */	// 原文注释续：这是上一行注释的下半句，说明先写低半字
      FLASH->CR2 |= CR_PG_Set;	// 置位第二存储体的编程位，准备写入低半字
  
      *(__IO uint16_t*)Address = (uint16_t)Data;	// 写入低半字到目标地址，一次只能写十六位
      /* Wait for last operation to be completed */	// 原文注释：等待本次编程结束，确认低半字成功
      status = FLASH_WaitForLastBank2Operation(ProgramTimeout);	// 等待编程完成，结果存入状态变量供后续判断
 
      if(status == FLASH_COMPLETE)	// 低半字成功才写高半字，失败就跳过第二部分
      {
        /* if the previous operation is completed, proceed to program the new second  【译】原文注释：若上一次操作完成，则继续写第二个半字
        half word */	// 原文注释续：这是上一行注释的下半句，高半字随后写入
        tmp = Address + 2;	// 地址加二，算出第二个半字所在的具体地址

        *(__IO uint16_t*) tmp = Data >> 16;	// 写入高半字，整个三十二位数据的编程到此完成
    
        /* Wait for last operation to be completed */	// 原文注释：等待高半字编程结束，整字写完
        status = FLASH_WaitForLastBank2Operation(ProgramTimeout);	// 等待编程完成，第二存储体的两半都写完
        
        /* Disable the PG Bit */	// 原文注释：清零编程位，退出编程模式
        FLASH->CR2 &= CR_PG_Reset;	// 第二存储体编程收尾，把控制寄存器二的编程位清零，结束本次写入
      }
      else	// 地址不属于第一存储体时走这个分支，说明要写的是第二存储体
      {
        /* Disable the PG Bit */	// 原注释：关闭编程位；这一步把编程使能位清掉，防止误写闪存
        FLASH->CR2 &= CR_PG_Reset;	// 对第二存储体的控制寄存器二清零编程位，让编程状态可靠复位
      }
    }
  }
#else	// 预处理分支：不满足大容量存储体条件时，改走下面的通用编程流程
  /* Wait for last operation to be completed */	// 原注释：等待上一次操作完成，因为闪存同一时间只能做一个操作
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传入编程超时值，避免死等，返回状态供后面判断
  
  if(status == FLASH_COMPLETE)	// 如果上一次操作已正常完成，才允许继续编程，否则整段直接跳过
  {
    /* if the previous operation is completed, proceed to program the new first  【译】原注释：若上一次操作完成，就开始写入新的第一个半字即低十六位
    half word */	// 原注释的结尾部分，说明上面一行讲的是第一个半字的写入前提
    FLASH->CR |= CR_PG_Set;	// 把控制寄存器一的编程使能位置一，告诉闪存接下来要写数据
  
    *(__IO uint16_t*)Address = (uint16_t)Data;	// 向目标地址写入数据的低十六位，闪存按半字编程，指针必须先强制转换
    /* Wait for last operation to be completed */	// 原注释：继续等待这次写入完成，才能接着写下一个半字
    status = FLASH_WaitForLastOperation(ProgramTimeout);	// 再次调用等待函数，用编程超时做保护，返回状态用于判断成败
 
    if(status == FLASH_COMPLETE)	// 判断第一个半字是否写入成功，只有成功才继续写第二个半字
    {
      /* if the previous operation is completed, proceed to program the new second  【译】原注释：若上一步完成，就开始写入新的第二个半字即高十六位
      half word */	// 原注释结尾，说明这一行在讲第二个半字的编程前提条件
      tmp = Address + 2;	// 地址加二得到下一个半字的位置，因为半字占两个字节，必须对齐

      *(__IO uint16_t*) tmp = Data >> 16;	// 把三十二位数据右移十六位取出高半字，写入刚才算出的地址
    
      /* Wait for last operation to be completed */	// 原注释：等待第二个半字写入完成，保证两次写不会互相打断
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，返回结果用于最后判断整体成败
        
      /* Disable the PG Bit */	// 原注释：关闭编程位；写完必须清掉，否则闪存一直保持编程模式
      FLASH->CR &= CR_PG_Reset;	// 把控制寄存器一的编程使能位清零，恢复到正常的只读访问状态
    }
    else	// 如果第二个半字没有写成功，也要走下面的清理分支再返回
    {
      /* Disable the PG Bit */	// 原注释：关闭编程位；出错时同样要先退出编程模式才能返回
      FLASH->CR &= CR_PG_Reset;	// 控制寄存器一编程位清零，防止出错后闪存长期停在编程状态
    }
  }         
#endif /* STM32F10X_XL */	// 预处理结束：上面的分支只对超大容量芯片编译，其余芯片不编译
   
  /* Return the Program Status */	// 原注释：返回编程状态，调用者据此判断是完成、出错还是超时
  return status;	// 把最终状态返回给调用者，例如完成、写保护错误或者超时
}

/**  【译】函数说明注释块开始，下面逐行翻译功能、注意事项与参数含义
  * @brief  Programs a half word at a specified address.  【译】说明本函数的功能：在指定地址编程一个半字，也就是十六位数据
  * @note   This function can be used for all STM32F10x devices.  【译】注意事项：本函数对所有容量的 STM32F10x 芯片都可以使用
  * @param  Address: specifies the address to be programmed.  【译】参数 Address 表示要写入数据的目标地址，必须是合法的闪存地址
  * @param  Data: specifies the data to be programmed.  【译】参数 Data 表示要写入的数据，类型为十六位，正好是一个半字
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值是闪存状态，可能是编程错误、写保护错误、完成或者超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回状态还可能为写保护错误、操作完成或超时，需要逐个判断处理
  */	// 函数说明块到此结束，下一行开始就是真正的函数定义代码
FLASH_Status FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data)	// 函数定义：返回闪存状态；地址三十二位，数据十六位即一个半字
{
  FLASH_Status status = FLASH_COMPLETE;	// 定义状态变量并先赋值为完成，用来保存每一步的操作结果
  /* Check the parameters */	// 原注释：检查参数；用断言确认调用者没有传错地址范围
  assert_param(IS_FLASH_ADDRESS(Address));	// 参数合法性检查：地址必须落在闪存允许编程的范围里，否则报错

#ifdef STM32F10X_XL	// 如果芯片定义了大容量存储体，就编译下面这套双存储体分支代码
  /* Wait for last operation to be completed */	// 原注释：等待上一次操作完成，避免与正在进行的擦除或编程冲突
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传入编程超时，把结果存进状态变量备用
  
  if(Address < FLASH_BANK1_END_ADDRESS)	// 地址小于第一存储体末尾时，说明要写的是第一存储体，走上面分支
  {
    if(status == FLASH_COMPLETE)	// 先确认上一次操作已经完成，成功后才允许开始新的编程动作
    {
      /* if the previous operation is completed, proceed to program the new data */	// 原注释：若上一次操作完成，就开始把新数据写入闪存
      FLASH->CR |= CR_PG_Set;	// 置位控制寄存器一的编程使能位，让闪存进入可以写入的状态
  
      *(__IO uint16_t*)Address = Data;	// 向该地址写入数据，闪存以半字为单位，强制类型转换是标准写法
      /* Wait for last operation to be completed */	// 原注释：等待这次写入完成，编程需要时间，不能立刻读回数据
      status = FLASH_WaitForLastBank1Operation(ProgramTimeout);	// 使用第一存储体专用的等待函数，超时值同样取编程超时宏

      /* Disable the PG Bit */	// 原注释：关闭编程位；写完立即退出编程模式，保护闪存内容
      FLASH->CR &= CR_PG_Reset;	// 控制寄存器一的编程使能位清零，防止后续操作被当成编程动作
    }
  }
  else	// 地址在第一存储体之后，说明目标属于第二存储体，要换另一套寄存器
  {
    if(status == FLASH_COMPLETE)	// 同样先检查上一次操作状态，成功才继续往下执行编程
    {
      /* if the previous operation is completed, proceed to program the new data */	// 原注释：若上一次操作完成，就开始把新数据写入第二存储体
      FLASH->CR2 |= CR_PG_Set;	// 置位控制寄存器二的编程使能位，第二存储体有独立的控制寄存器
  
      *(__IO uint16_t*)Address = Data;	// 向地址写入十六位数据，第二存储体的写入方式和第一存储体相同
      /* Wait for last operation to be completed */	// 原注释：等待第二存储体的写入完成，写入需要一段固定时间
      status = FLASH_WaitForLastBank2Operation(ProgramTimeout);	// 调用第二存储体专用等待函数，超时仍用编程超时宏，保持统一

      /* Disable the PG Bit */	// 原注释：关闭编程位；结束第二存储体的编程，恢复正常读取状态
      FLASH->CR2 &= CR_PG_Reset;	// 控制寄存器二的编程使能位清零，避免闪存停留在编程模式
    }
  }
#else	// 对于不是超大容量的芯片，改为编译下面这套单存储体通用代码
  /* Wait for last operation to be completed */	// 原注释：等待上一次操作完成，保证闪存空闲后再发起新的编程
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用通用等待函数并传编程超时，把返回状态保存到变量里
  
  if(status == FLASH_COMPLETE)	// 只有上一次操作顺利完成，才继续执行真正的写入动作
  {
    /* if the previous operation is completed, proceed to program the new data */	// 原注释：若上一次操作完成，就开始把新数据写入目标地址
    FLASH->CR |= CR_PG_Set;	// 置位控制寄存器一的编程使能位，单存储体芯片只有这一个控制寄存器
  
    *(__IO uint16_t*)Address = Data;	// 把十六位数据写到目标地址，指针必须先转成指向半字的类型
    /* Wait for last operation to be completed */	// 原注释：等待这次写入结束，编程期间不能从闪存读取指令
    status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，返回值决定函数最后返回什么状态
    
    /* Disable the PG Bit */	// 原注释：关闭编程位；无论成败都要清掉，避免影响下一次操作
    FLASH->CR &= CR_PG_Reset;	// 控制寄存器一的编程位清零，写入流程到这里就算全部结束
  } 
#endif  /* STM32F10X_XL */	// 预处理结束：上面的代码只对超大容量芯片编译，其他芯片跳过
  
  /* Return the Program Status */	// 原注释：返回编程状态，调用者可根据返回值决定是否重试
  return status;	// 把状态变量作为函数结果返回，例如完成、写保护错误或超时
}

/**  【译】函数说明注释块开始，下面逐行说明参数、返回值和适用芯片
  * @brief  Programs a half word at a specified Option Byte Data address.  【译】说明本函数功能：在选项字节的数据地址处编程一个半字
  * @note   This function can be used for all STM32F10x devices.  【译】注意事项：本函数同样适用于所有容量的 STM32F10x 芯片
  * @param  Address: specifies the address to be programmed.  【译】参数 Address 是要编程的目标地址，注意它位于选项字节区域
  *   This parameter can be 0x1FFFF804 or 0x1FFFF806.  【译】这个地址只能是两个固定值之一，也就是信息块里的两个数据地址
  * @param  Data: specifies the data to be programmed.  【译】参数 Data 是要写入的数据，八位，写入时由硬件按半字方式组织
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值是闪存状态，可能是编程错误、写保护错误、完成或者超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回状态还可能为写保护错误、操作完成或超时，需要调用者判断
  */	// 函数说明块结束，下一行开始是函数定义，参数为地址和数据
FLASH_Status FLASH_ProgramOptionByteData(uint32_t Address, uint8_t Data)	// 函数定义：地址三十二位，数据八位，返回值是闪存操作状态
{
  FLASH_Status status = FLASH_COMPLETE;	// 定义状态变量并先设为完成，用来记录每一步操作的结果
  /* Check the parameters */	// 原注释：检查参数；确认地址确实落在选项字节的数据地址上
  assert_param(IS_OB_DATA_ADDRESS(Address));	// 参数合法性检查：只允许两个固定数据地址，防止误写到普通闪存
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 先等待上一次操作结束，避免擦写冲突导致写进去的数据出错

  if(status == FLASH_COMPLETE)	// 只有上一次操作正常完成，才允许解锁并写入选项字节
  {
    /* Authorize the small information block programming */	// 原注释：解锁小信息块的编程权限，选项字节属于小信息块
    FLASH->OPTKEYR = FLASH_KEY1;	// 向选项字节的钥匙寄存器写入第一把钥匙，开始解锁序列
    FLASH->OPTKEYR = FLASH_KEY2;	// 紧接着写入第二把钥匙，两把钥匙顺序正确才会真正解锁
    /* Enables the Option Bytes Programming operation */	// 原注释：使能选项字节编程操作，这是写选项字节的前置条件
    FLASH->CR |= CR_OPTPG_Set;	// 置位控制寄存器里的选项字节编程位，表示接下来写选项字节
    *(__IO uint16_t*)Address = Data;	// 向选项字节数据地址写入八位数据，硬件会按半字方式完成编程
    
    /* Wait for last operation to be completed */	// 原注释：等待这次选项字节编程完成，写选项字节耗时比较长
    status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，结果存入状态变量供后面判断
    if(status != FLASH_TIMEOUT)	// 只要不是超时错误，就说明硬件已结束操作，可以关闭编程位
    {
      /* if the program operation is completed, disable the OPTPG Bit */	// 原注释：若编程结束，就关闭选项字节编程位，退出编程模式
      FLASH->CR &= CR_OPTPG_Reset;	// 选项字节编程位清零，保证后续操作不会被误认为编程
    }
  }
  /* Return the Option Byte Data Program Status */	// 原注释：返回选项字节数据的编程状态，供调用者判断成败
  return status;	// 把状态变量返回给调用者，完成表示写入成功，其他表示出错
}

/**  【译】函数说明注释块开始，下面逐行说明写保护函数的用途与参数范围
  * @brief  Write protects the desired pages  【译】说明本函数功能：对指定的闪存页开启写保护，防止被擦除或改写
  * @note   This function can be used for all STM32F10x devices.  【译】注意事项：本函数对所有容量的 STM32F10x 芯片都适用
  * @param  FLASH_Pages: specifies the address of the pages to be write protected.  【译】参数 FLASH_Pages 指定要写保护的页，取值是一组页的位组合
  *   This parameter can be:  【译】这个参数可以是下面列出的任意一种取值，不同容量芯片范围不同
  *     @arg For @b STM32_Low-density_devices: value between FLASH_WRProt_Pages0to3 and FLASH_WRProt_Pages28to31  【译】对于小容量芯片，取值在页零到三和页二十八到三十一之间
  *     @arg For @b STM32_Medium-density_devices: value between FLASH_WRProt_Pages0to3  【译】对于中容量芯片，页范围从页零到三开始，一共三十二个页
  *       and FLASH_WRProt_Pages124to127  【译】中容量芯片的页范围一直延伸到页一百二十四到一百二十七
  *     @arg For @b STM32_High-density_devices: value between FLASH_WRProt_Pages0to1 and  【译】对于高容量芯片，取值从页零到一开始，页数比中容量更多
  *       FLASH_WRProt_Pages60to61 or FLASH_WRProt_Pages62to255  【译】高容量芯片还包括页六十到六十一，以及页六十二到二百五十五
  *     @arg For @b STM32_Connectivity_line_devices: value between FLASH_WRProt_Pages0to1 and  【译】对于互联型芯片，取值从页零到一开始，与高容量的起始相同
  *       FLASH_WRProt_Pages60to61 or FLASH_WRProt_Pages62to127  【译】互联型芯片还包括页六十到六十一，以及页六十二到一百二十七
  *     @arg For @b STM32_XL-density_devices: value between FLASH_WRProt_Pages0to1 and  【译】对于超大容量芯片，取值同样从页零到一开始，页数最多
  *       FLASH_WRProt_Pages60to61 or FLASH_WRProt_Pages62to511  【译】超大容量芯片还包括页六十到六十一，以及页六十二到五百一十一
  *     @arg FLASH_WRProt_AllPages  【译】最后一个可选值是所有页都写保护，调试时可用来防止误擦
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值是闪存状态，可能是编程错误、写保护错误、完成或者超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回状态还可能为写保护错误、操作完成或超时，需要调用者判断
  */	// 函数说明块结束，下一行是函数定义，参数是页的选择位组合
FLASH_Status FLASH_EnableWriteProtection(uint32_t FLASH_Pages)	// 函数定义：参数是页选择位组合，返回值是闪存的操作状态
{
  uint16_t WRP0_Data = 0xFFFF, WRP1_Data = 0xFFFF, WRP2_Data = 0xFFFF, WRP3_Data = 0xFFFF;	// 定义四个十六位变量保存写保护寄存器的值，先初始化为全一
  
  FLASH_Status status = FLASH_COMPLETE;	// 定义状态变量并先设为完成，用来记录每一步写保护操作的结果
  
  /* Check the parameters */	// 原注释：检查参数；确认页的选择值在芯片允许的范围内
  assert_param(IS_FLASH_WRPROT_PAGE(FLASH_Pages));	// 参数合法性检查：页选择值必须匹配当前芯片容量对应的合法掩码
  
  FLASH_Pages = (uint32_t)(~FLASH_Pages);	// 把页选择值按位取反，因为写保护寄存器里零表示保护、一表示不保护
  WRP0_Data = (uint16_t)(FLASH_Pages & WRP0_Mask);	// 取出页零到七对应的位，保留在低八位，作为写保护寄存器零的值
  WRP1_Data = (uint16_t)((FLASH_Pages & WRP1_Mask) >> 8);	// 取出页八到十五对应的位，右移八位后放进十六位变量保存
  WRP2_Data = (uint16_t)((FLASH_Pages & WRP2_Mask) >> 16);	// 取出页十六到二十三对应的位，右移十六位后作为第三个寄存器的值
  WRP3_Data = (uint16_t)((FLASH_Pages & WRP3_Mask) >> 24);	// 取出页二十四到三十一对应的位，右移二十四位得到最后一个值
  
  /* Wait for last operation to be completed */	// 原注释：等待上一次操作完成，保证闪存空闲后再改选项字节
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，把结果保存起来供后面判断
  
  if(status == FLASH_COMPLETE)	// 只有上一次操作正常完成，才允许解锁并修改写保护选项字节
  {
    /* Authorizes the small information block programming */	// 原注释：解锁小信息块的编程权限，选项字节位于小信息块中
    FLASH->OPTKEYR = FLASH_KEY1;	// 向钥匙寄存器写入第一把钥匙，开始选项字节的解锁流程
    FLASH->OPTKEYR = FLASH_KEY2;	// 紧跟其后写入第二把钥匙，顺序正确才能解锁，防止误操作
    FLASH->CR |= CR_OPTPG_Set;	// 置位选项字节编程位，表示接下来要修改的是选项字节内容
    if(WRP0_Data != 0xFF)	// 如果页零到七需要保护，就单独写一次寄存器零，不为全一才写
    {
      OB->WRP0 = WRP0_Data;	// 把计算好的值写入选项字节的写保护寄存器零，完成这组页的设置
      
      /* Wait for last operation to be completed */	// 原注释：等待本次写入完成，写选项字节比普通闪存更慢
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 再次调用等待函数并传编程超时，状态用于判断能否继续下一组
    }
    if((status == FLASH_COMPLETE) && (WRP1_Data != 0xFF))	// 上一组成功且页八到十五也要保护时，才继续写寄存器一
    {
      OB->WRP1 = WRP1_Data;	// 把第二组页的保护值写入写保护寄存器一，逐组写入更安全
      
      /* Wait for last operation to be completed */	// 原注释：等待写入完成，每改一个选项字节都要等硬件结束
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，把最新状态保存到变量中
    }
    if((status == FLASH_COMPLETE) && (WRP2_Data != 0xFF))	// 若前面都成功且页十六到二十三需要保护，才写寄存器二
    {
      OB->WRP2 = WRP2_Data;	// 把第三组页的保护值写入写保护寄存器二，继续扩大保护范围
      
      /* Wait for last operation to be completed */	// 原注释：等待写入结束，避免连续写造成硬件忙错误
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，用返回值判断是否还要继续
    }
    
    if((status == FLASH_COMPLETE)&& (WRP3_Data != 0xFF))	// 最后一组也成功且页二十四到三十一需要保护时，才写寄存器三
    {
      OB->WRP3 = WRP3_Data;	// 把第四组页的保护值写入写保护寄存器三，到这里写完四组页
     
      /* Wait for last operation to be completed */	// 原注释：等待最后一次写入完成，之后就可以退出编程模式
      status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，得到整体是否成功的结果
    }
          
    if(status != FLASH_TIMEOUT)	// 只要不是超时，就说明硬件已经收尾，可以安全关闭编程位
    {
      /* if the program operation is completed, disable the OPTPG Bit */	// 原注释：若编程结束，就关闭选项字节编程位，退出编程模式
      FLASH->CR &= CR_OPTPG_Reset;	// 选项字节编程位清零，防止后续误写选项字节导致芯片配置丢失
    }
  } 
  /* Return the write protection operation Status */	// 原注释：返回写保护操作的状态，调用者据此判断是否成功
  return status;	// 把状态返回给调用者，完成表示写保护已写入，复位后才真正生效
}

/**  【译】函数说明注释块开始，下面逐行说明读保护函数的用途与注意点
  * @brief  Enables or disables the read out protection.  【译】说明本函数功能：开启或关闭闪存的读出保护，防止程序被读出
  * @note   If the user has already programmed the other option bytes before calling  【译】重要提醒：调用前如果已经写过其他选项字节，必须先记住原值
  *   this function, he must re-program them since this function erases all option bytes.  【译】原因是本函数会先擦除全部选项字节，其他设置会被一起清掉
  * @note   This function can be used for all STM32F10x devices.  【译】注意事项：本函数对所有容量的 STM32F10x 芯片都适用
  * @param  Newstate: new state of the ReadOut Protection.  【译】参数 NewState 表示读出保护的新状态，取使能或者失能
  *   This parameter can be: ENABLE or DISABLE.  【译】这个参数只能是使能或失能两个值之一，传其他数会被断言拦下
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值是闪存状态，可能是编程错误、写保护错误、完成或者超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回状态还可能为写保护错误、操作完成或超时，需要调用者判断
  */	// 函数说明块结束，下一行是函数定义，参数为功能状态枚举值
FLASH_Status FLASH_ReadOutProtection(FunctionalState NewState)	// 函数定义：参数 NewState 指定开启还是关闭读保护，返回操作状态
{
  FLASH_Status status = FLASH_COMPLETE;	// 定义状态变量并先设为完成，用来记录每一步操作的结果
  /* Check the parameters */	// 原注释：检查参数；确认调用者只传了使能或失能两个值
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查：功能状态只能是使能或失能，其他值直接报错
  status = FLASH_WaitForLastOperation(EraseTimeout);	// 先等待上一次操作完成，擦选项字节要求闪存处于空闲状态
  if(status == FLASH_COMPLETE)	// 只有上一次操作正常完成，才允许解锁并修改读保护选项字节
  {
    /* Authorizes the small information block programming */	// 原注释：解锁小信息块的编程权限，读保护位就在小信息块里
    FLASH->OPTKEYR = FLASH_KEY1;	// 向钥匙寄存器写入第一把钥匙，开始解锁选项字节的流程
    FLASH->OPTKEYR = FLASH_KEY2;	// 紧接着写入第二把钥匙，两把钥匙都正确才会真正解锁
    FLASH->CR |= CR_OPTER_Set;	// 置位选项字节擦除位，先要把整个选项字节区域擦干净
    FLASH->CR |= CR_STRT_Set;	// 置位开始位，硬件收到这个位以后才真正启动擦除动作
    /* Wait for last operation to be completed */	// 原注释：等待擦除完成，擦选项字节比普通页擦除慢很多
    status = FLASH_WaitForLastOperation(EraseTimeout);	// 调用等待函数并传擦除超时，擦除用专门的超时值更保险
    if(status == FLASH_COMPLETE)	// 擦除成功后才继续写新的读保护值，否则保持原状直接退出
    {
      /* if the erase operation is completed, disable the OPTER Bit */	// 原注释：若擦除完成，就关闭选项字节擦除位，避免重复擦除
      FLASH->CR &= CR_OPTER_Reset;	// 选项字节擦除位清零，擦除动作到这里结束
      /* Enable the Option Bytes Programming operation */	// 原注释：使能选项字节编程操作，为写入读保护位做准备
      FLASH->CR |= CR_OPTPG_Set;	// 置位选项字节编程位，表示接下来要写入新的读保护值
      if(NewState != DISABLE)	// 如果要求开启读保护，就把读保护寄存器写成零
      {
        OB->RDP = 0x00;	// 读保护寄存器写零表示开启保护，芯片将无法被读出程序
      }
      else	// 否则说明要求关闭读保护，需要写入一个特定的解锁键值
      {
        OB->RDP = RDP_Key;	// 写入读保护解锁键值，只有这个特定值才能取消读出保护
      }
      /* Wait for last operation to be completed */	// 原注释：等待读保护位写入完成，这一步决定保护是否生效
      status = FLASH_WaitForLastOperation(EraseTimeout);	// 调用等待函数并传擦除超时，写选项字节的耗时与擦除相当
    
      if(status != FLASH_TIMEOUT)	// 只要不是超时，就说明硬件已经结束，可以关闭编程位
      {
        /* if the program operation is completed, disable the OPTPG Bit */	// 原注释：若编程结束，就关闭选项字节编程位，退出编程模式
        FLASH->CR &= CR_OPTPG_Reset;	// 选项字节编程位清零，防止后续误改选项字节里的其他配置
      }
    }
    else	// 擦除没有成功时走这个分支，需要把擦除位清理干净再返回
    {
      if(status != FLASH_TIMEOUT)	// 只要不是超时错误，说明硬件仍在可控状态，可以清标志位
      {
        /* Disable the OPTER Bit */	// 原注释：关闭选项字节擦除位，异常退出也要恢复寄存器状态
        FLASH->CR &= CR_OPTER_Reset;	// 选项字节擦除位清零，保证下次调用时不会残留错误状态
      }
    }
  }
  /* Return the protection operation Status */	// 原注释：返回读保护操作的状态，调用者据此判断是否成功
  return status;	// 把状态返回给调用者，完成后要复位芯片读保护才真正生效
}

/**  【译】函数说明注释块开始，下面逐行说明用户选项字节的配置参数
  * @brief  Programs the FLASH User Option Byte: IWDG_SW / RST_STOP / RST_STDBY.  【译】说明本函数功能：编程用户选项字节，包括看门狗与复位行为
  * @note   This function can be used for all STM32F10x devices.  【译】注意事项：本函数对所有容量的 STM32F10x 芯片都适用
  * @param  OB_IWDG: Selects the IWDG mode  【译】参数 OB_IWDG 选择独立看门狗由软件启动还是由硬件启动
  *   This parameter can be one of the following values:  【译】这个参数可以是下面两个取值之一，决定看门狗的控制方式
  *     @arg OB_IWDG_SW: Software IWDG selected  【译】取软件模式时，独立看门狗由程序里的代码来启动
  *     @arg OB_IWDG_HW: Hardware IWDG selected  【译】取硬件模式时，芯片上电就自动启动独立看门狗
  * @param  OB_STOP: Reset event when entering STOP mode.  【译】参数 OB_STOP 决定进入停止模式时是否产生复位
  *   This parameter can be one of the following values:  【译】这个参数可以是下面两个取值之一，控制停止模式的复位行为
  *     @arg OB_STOP_NoRST: No reset generated when entering in STOP  【译】选择不复位时，进入停止模式不会触发复位，唤醒后继续运行
  *     @arg OB_STOP_RST: Reset generated when entering in STOP  【译】选择复位时，进入停止模式会产生复位，程序从头开始执行
  * @param  OB_STDBY: Reset event when entering Standby mode.  【译】参数 OB_STDBY 决定进入待机模式时是否产生复位
  *   This parameter can be one of the following values:  【译】这个参数可以是下面两个取值之一，控制待机模式的复位行为
  *     @arg OB_STDBY_NoRST: No reset generated when entering in STANDBY  【译】选择不复位时，进入待机模式不触发复位，功耗降到最低
  *     @arg OB_STDBY_RST: Reset generated when entering in STANDBY  【译】选择复位时，进入待机模式会产生复位，相当于一次冷启动
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值是闪存状态，可能是编程错误、写保护错误、完成或者超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回状态还可能为写保护错误、操作完成或超时，需要调用者判断
  */	// 函数说明块结束，下一行是函数定义，参数为三个选项位
FLASH_Status FLASH_UserOptionByteConfig(uint16_t OB_IWDG, uint16_t OB_STOP, uint16_t OB_STDBY)	// 函数定义：三个参数分别是看门狗、停止模式与待机模式的选项位
{
  FLASH_Status status = FLASH_COMPLETE;	// 定义状态变量并先设为完成，用来记录选项字节的编程结果

  /* Check the parameters */	// 原注释：检查参数；三个参数都要在各自允许的取值范围内
  assert_param(IS_OB_IWDG_SOURCE(OB_IWDG));	// 参数合法性检查：看门狗来源只能是软件或者硬件两种取值
  assert_param(IS_OB_STOP_SOURCE(OB_STOP));	// 参数合法性检查：停止模式复位选项只能是复位或者不复位
  assert_param(IS_OB_STDBY_SOURCE(OB_STDBY));	// 参数合法性检查：待机模式复位选项也只能是复位或者不复位

  /* Authorize the small information block programming */	// 原注释：解锁小信息块的编程权限，用户选项字节也在其中
  FLASH->OPTKEYR = FLASH_KEY1;	// 向钥匙寄存器写入第一把钥匙，开始解锁选项字节的流程
  FLASH->OPTKEYR = FLASH_KEY2;	// 紧接着写入第二把钥匙，保证解锁序列完整，否则写入无效
  
  /* Wait for last operation to be completed */	// 原注释：等待上一次操作完成，闪存空闲后才能修改选项字节
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，把结果保存起来供后面判断
  
  if(status == FLASH_COMPLETE)	// 只有上一次操作正常完成，才允许真正写入用户选项字节
  {  
    /* Enable the Option Bytes Programming operation */	// 原注释：使能选项字节编程操作，这是写用户选项字节的前提
    FLASH->CR |= CR_OPTPG_Set;	// 置位选项字节编程位，告诉硬件接下来写的是选项字节
           
    OB->USER = OB_IWDG | (uint16_t)(OB_STOP | (uint16_t)(OB_STDBY | ((uint16_t)0xF8)));	// 把三个选项位拼成一个字节写入，高位补一保持出厂的默认值
  
    /* Wait for last operation to be completed */	// 原注释：等待用户选项字节写入完成，编程需要一段时间
    status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，得到本次操作最终的状态值
    if(status != FLASH_TIMEOUT)	// 只要不是超时，就说明硬件已经收尾，可以关闭编程位
    {
      /* if the program operation is completed, disable the OPTPG Bit */	// 原注释：若编程结束，就关闭选项字节编程位，退出编程模式
      FLASH->CR &= CR_OPTPG_Reset;	// 选项字节编程位清零，恢复到正常的只读访问状态
    }
  }    
  /* Return the Option Byte program Status */	// 原注释：返回用户选项字节的编程状态，供调用者判断成败
  return status;	// 把状态返回给调用者，完成后要复位芯片新设置才真正生效
}

#ifdef STM32F10X_XL	// 以下启动配置函数只有超大容量芯片才有，其他芯片不编译这一段
/**  【译】函数说明注释块开始，下面逐行说明启动存储体的选择方法
  * @brief  Configures to boot from Bank1 or Bank2.  【译】说明本函数功能：配置芯片从第一存储体还是第二存储体启动
  * @note   This function can be used only for STM32F10x_XL density devices.  【译】注意事项：本函数只能用于超大容量的 STM32F10x 芯片
  * @param  FLASH_BOOT: select the FLASH Bank to boot from.  【译】参数 FLASH_BOOT 选择上电时从哪一个存储体开始启动
  *   This parameter can be one of the following values:  【译】这个参数可以是下面两个取值之一，决定启动存储体的优先顺序
  *     @arg FLASH_BOOT_Bank1: At startup, if boot pins are set in boot from user Flash  【译】参数取第一存储体时，启动引脚设在用户闪存位置就从它启动
  *        position and this parameter is selected the device will boot from Bank1(Default).  【译】这是芯片出厂默认的启动方式，不配置选项字节时也这样启动
  *     @arg FLASH_BOOT_Bank2: At startup, if boot pins are set in boot from user Flash  【译】参数取第二存储体时，同样要求启动引脚设在用户闪存位置
  *        position and this parameter is selected the device will boot from Bank2 or Bank1,  【译】这个取值下芯片可能从第二存储体启动，也可能回退到第一存储体
  *        depending on the activation of the bank. The active banks are checked in  【译】具体由存储体的激活状态决定，没被激活的存储体不会被选中
  *        the following order: Bank2, followed by Bank1.  【译】硬件检查激活状态的顺序固定为：先查第二存储体，再查第一存储体
  *        The active bank is recognized by the value programmed at the base address  【译】判断存储体是否激活，依据它起始地址处事先写入的那个数值
  *        of the respective bank (corresponding to the initial stack pointer value  【译】这个数值对应中断向量表的第一个字，也就是上电时的初始栈顶指针
  *        in the interrupt vector table).  【译】如果该位置的值有效，硬件就认为这个存储体已被激活可以使用
  *        For more information, please refer to AN2606 from www.st.com.  【译】想了解更完整的启动判断流程，请查阅 ST 官网的应用笔记 AN2606
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值是闪存状态，可能是编程错误、写保护错误、完成或者超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】返回状态还可能为写保护错误、操作完成或超时，需要调用者判断
  */	// 函数说明块结束，下一行是函数定义，参数为启动存储体选择
FLASH_Status FLASH_BootConfig(uint16_t FLASH_BOOT)	// 函数定义：参数选择从哪个存储体启动，返回值是闪存操作状态
{ 
  FLASH_Status status = FLASH_COMPLETE;	// 定义状态变量并先设为完成，用来记录选项字节的编程结果
  assert_param(IS_FLASH_BOOT(FLASH_BOOT));	// 参数合法性检查：启动存储体选择只能是第一或者第二存储体的宏
  /* Authorize the small information block programming */	// 原注释：解锁小信息块的编程权限，启动配置也存在选项字节中
  FLASH->OPTKEYR = FLASH_KEY1;	// 向钥匙寄存器写入第一把钥匙，开始解锁选项字节的流程
  FLASH->OPTKEYR = FLASH_KEY2;	// 紧接着写入第二把钥匙，两把钥匙顺序正确才会真正解锁
  
  /* Wait for last operation to be completed */	// 原注释：等待上一次操作完成，闪存空闲后才能修改启动选项
  status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，把结果保存起来供后面判断
  
  if(status == FLASH_COMPLETE)	// 只有上一次操作正常完成，才允许真正修改启动存储体配置
  {  
    /* Enable the Option Bytes Programming operation */	// 原注释：使能选项字节编程操作，这是写启动配置的前提
    FLASH->CR |= CR_OPTPG_Set;	// 置位选项字节编程位，告诉硬件接下来要改的是选项字节

    if(FLASH_BOOT == FLASH_BOOT_Bank1)	// 如果要求从第一存储体启动，就把启动标志位设置成对应状态
    {
      OB->USER |= OB_USER_BFB2;	// 把用户选项字节里的启动标志位置一，表示优先使用第一存储体
    }
    else	// 否则说明要求从第二存储体启动，需要把这个标志位清零
    {
      OB->USER &= (uint16_t)(~(uint16_t)(OB_USER_BFB2));	// 用按位与取反的方式清掉启动标志位，其他选项位保持不变
    }
    /* Wait for last operation to be completed */	// 原注释：等待启动配置写入完成，编程需要一段固定时间
    status = FLASH_WaitForLastOperation(ProgramTimeout);	// 调用等待函数并传编程超时，得到本次配置操作最终的状态
    if(status != FLASH_TIMEOUT)	// 只要不是超时，就说明硬件已经收尾，可以关闭编程位
    {
      /* if the program operation is completed, disable the OPTPG Bit */	// 原注释：若编程结束，就关闭选项字节编程位，退出编程模式
      FLASH->CR &= CR_OPTPG_Reset;	// 把控制寄存器中的选项字节编程位清零，结束本次写入并释放编程开关。
    }
  }    
  /* Return the Option Byte program Status */	// 返回选项字节的编程状态给调用者，让上层判断这次写入成功还是失败。
  return status;	// 返回保存的状态变量，结束本函数并把结果交给调用者使用。
}
#endif /* STM32F10X_XL */	// 结束大容量产品型号的条件编译分支，此段代码只对特定型号生效。

/**  【译】下面开始一段函数说明注释块，用来讲清功能、参数与返回值含义。
  * @brief  Returns the FLASH User Option Bytes values.  【译】函数功能：读回闪存用户选项字节的值，取出看门狗与复位相关配置位。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数对全部 STM32F10x 型号都能用，不必区分芯片容量大小。
  * @param  None  【译】参数：无，本函数不需要传入任何参数，直接读寄存器即可。
  * @retval The FLASH User Option Bytes values:IWDG_SW(Bit0), RST_STOP(Bit1)  【译】返回值是用户选项字节，最低位是独立看门狗使能选择，其余位是复位配置。
  *         and RST_STDBY(Bit2).  【译】接着上面说明，第 2 位是待机复位配置，低位依次对应前面的选项。
  */	// 函数说明注释块到此结束，下一行就是真正的函数定义。
uint32_t FLASH_GetUserOptionByte(void)	// 函数名意为读取用户选项字节，无形参，返回一个 32 位无符号整数。
{
  /* Return the User Option Byte */	// 注释：把用户选项字节的内容返回出去，供上层程序读取配置。
  return (uint32_t)(FLASH->OBR >> 2);	// 读取选项字节寄存器并右移 2 位，跳过最低两位的只读状态位后返回。
}

/**  【译】下面开始一段函数说明注释块，说明写保护选项字节的读取函数。
  * @brief  Returns the FLASH Write Protection Option Bytes Register value.  【译】函数功能：读出闪存写保护选项字节寄存器的值，用来查看哪些扇区被保护。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：本函数适用于所有 STM32F10x 型号，读的是公共写保护寄存器。
  * @param  None  【译】参数：无，函数不需要外部传入数据，直接访问寄存器。
  * @retval The FLASH Write Protection  Option Bytes Register value  【译】返回值：写保护选项字节寄存器的原始内容，每一位对应一个扇区。
  */	// 函数说明注释块结束，下面开始写保护查询函数的定义。
uint32_t FLASH_GetWriteProtectionOptionByte(void)	// 函数声明：读取写保护选项字节，无形参，返回 32 位寄存器原始值。
{
  /* Return the Flash write protection Register value */	// 注释：把闪存写保护寄存器的值原样返回，不做任何位处理。
  return (uint32_t)(FLASH->WRPR);	// 直接读写保护寄存器并强转成 32 位无符号数，每位代表一个扇区。
}

/**  【译】下面开始一段函数说明注释块，说明读出保护状态的查询方法。
  * @brief  Checks whether the FLASH Read Out Protection Status is set or not.  【译】函数功能：检查闪存的读出保护是否已经开启，开启后无法读出程序。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：全部 STM32F10x 型号通用，读的是选项字节里的读出保护位。
  * @param  None  【译】参数：无，只需读寄存器判断标志位，不需要传入参数。
  * @retval FLASH ReadOut Protection Status(SET or RESET)  【译】返回值：读出保护状态，已开启返回置位，未开启返回复位。
  */	// 函数说明注释块结束，下面开始读出保护状态查询函数的实现。
FlagStatus FLASH_GetReadOutProtectionStatus(void)	// 函数声明：查询读出保护状态，返回枚举类型的状态标志而不是数字。
{
  FlagStatus readoutstatus = RESET;	// 先定义状态变量并默认赋值为复位，表示假定保护没有开启。
  if ((FLASH->OBR & RDPRT_Mask) != (uint32_t)RESET)	// 用掩码取出选项字节中的读出保护位，判断它是否被置成一。
  {
    readoutstatus = SET;	// 条件成立说明保护已开启，把状态变量改成置位表示已保护。
  }
  else	// 否则分支，表示读出的保护位为零，即当前没有开启保护。
  {
    readoutstatus = RESET;	// 未开启保护时把状态明确写成复位，保证变量一定有确定值。
  }
  return readoutstatus;	// 返回最终判断结果，调用者用置位或复位判断保护是否开启。
}

/**  【译】下面开始一段函数说明注释块，说明预取缓冲区状态的查询函数。
  * @brief  Checks whether the FLASH Prefetch Buffer status is set or not.  【译】函数功能：检查闪存预取缓冲区当前是否有效，预取能加快取指速度。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：所有 STM32F10x 型号都能调用，属于访问控制寄存器里的状态位。
  * @param  None  【译】参数：无，函数只读取状态位，不需要任何输入数据。
  * @retval FLASH Prefetch Buffer Status (SET or RESET).  【译】返回值：预取缓冲区状态，有效返回置位，无效返回复位。
  */	// 函数说明注释块结束，下面开始预取缓冲区状态查询函数的实现。
FlagStatus FLASH_GetPrefetchBufferStatus(void)	// 函数声明：查询预取缓冲区状态，无形参，返回置位或复位的状态值。
{
  FlagStatus bitstatus = RESET;	// 定义状态变量并默认赋复位值，防止后面分支漏赋值导致随机结果。
  
  if ((FLASH->ACR & ACR_PRFTBS_Mask) != (uint32_t)RESET)	// 用掩码从访问控制寄存器中取出预取状态位，判断是否为一。
  {
    bitstatus = SET;	// 状态位为一说明预取缓冲区已生效，把变量改为置位。
  }
  else	// 否则说明预取缓冲区当前无效，需要走下面的复位分支。
  {
    bitstatus = RESET;	// 缓冲区无效时把状态变量写成复位，与判断结果保持一致。
  }
  /* Return the new state of FLASH Prefetch Buffer Status (SET or RESET) */	// 返回预取缓冲区的最新状态，让调用者知道预取是否正在起作用。
  return bitstatus;	// 返回状态变量，结束函数并把结论交给上层程序使用。
}

/**  【译】下面开始一段函数说明注释块，说明闪存中断的开启与关闭函数。
  * @brief  Enables or disables the specified FLASH interrupts.  【译】函数功能：根据传入的参数打开或关闭闪存的指定中断源。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：全部 STM32F10x 型号通用，本函数同时支持两块闪存区域的中断。
  *         - For STM32F10X_XL devices, enables or disables the specified FLASH interrupts  【译】说明：大容量型号下可分别控制第一块和第二块闪存的中断开关。
              for Bank1 and Bank2.  【译】承接上行说明，也就是同时管理第一块与第二块闪存的中断。
  *         - For other devices it enables or disables the specified FLASH interrupts for Bank1.  【译】说明：其他型号只有一块闪存，所以只操作第一块的中断开关。
  * @param  FLASH_IT: specifies the FLASH interrupt sources to be enabled or disabled.  【译】参数一：闪存中断源，用来指定要打开或关闭的具体中断。
  *   This parameter can be any combination of the following values:  【译】该参数可以取下面几个值的任意组合，多个中断源可同时打开。
  *     @arg FLASH_IT_ERROR: FLASH Error Interrupt  【译】取值之一：闪存错误中断，发生编程错误或写保护错误时触发。
  *     @arg FLASH_IT_EOP: FLASH end of operation Interrupt  【译】取值之一：操作结束中断，闪存编程或擦除完成时触发一次。
  * @param  NewState: new state of the specified Flash interrupts.  【译】参数二：新的中断状态，决定是打开还是关闭选中的中断源。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取使能或禁止两个值，填别的会被参数检查拦下。
  * @retval None  【译】返回值：无，函数只改寄存器，不返回任何结果数据。
  */	// 函数说明注释块结束，下面开始中断配置函数的条件编译实现。
void FLASH_ITConfig(uint32_t FLASH_IT, FunctionalState NewState)	// 函数声明：两个参数分别是中断源掩码和新状态，无返回值。
{
#ifdef STM32F10X_XL	// 只有大容量型号才编译下面这段，用来区分两块闪存的寄存器。
  /* Check the parameters */	// 注释提醒：下面两行用来做参数合法性检查，把错误配置挡在外面。
  assert_param(IS_FLASH_IT(FLASH_IT));	// 参数合法性检查，确认中断源掩码只包含手册允许的位。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认新状态只能是使能或禁止两个值。

  if((FLASH_IT & 0x80000000) != 0x0)	// 最高位是一说明选的是第二块闪存，需要操作第二套控制寄存器。
  {
    if(NewState != DISABLE)	// 新状态不是禁止就当作使能处理，进入打开中断的分支。
    {
      /* Enable the interrupt sources */	// 注释：把中断源对应的使能位写一，打开第二块闪存的中断。
      FLASH->CR2 |= (FLASH_IT & 0x7FFFFFFF);	// 先用掩码去掉最高位，再按位或进第二块控制寄存器打开中断。
    }
    else	// 否则表示要关闭中断，走下面的清除使能位分支。
    {
      /* Disable the interrupt sources */	// 注释：把中断源对应的使能位清零，关闭第二块闪存的中断。
      FLASH->CR2 &= ~(uint32_t)(FLASH_IT & 0x7FFFFFFF);	// 先取反再按位与，把第二块控制寄存器里对应的使能位清零。
    }
  }
  else	// 否则最高位为零，说明用户要操作的是第一块闪存的中断。
  {
    if(NewState != DISABLE)	// 同样是判断新状态，不是禁止就按打开中断处理。
    {
      /* Enable the interrupt sources */	// 注释：把第一块闪存对应中断使能位置一，允许中断上报。
      FLASH->CR |= FLASH_IT;	// 直接按位或到第一块控制寄存器，打开选中的中断源。
    }
    else	// 否则表示要关闭，进入清除中断使能位的分支。
    {
      /* Disable the interrupt sources */	// 注释：把第一块闪存对应中断使能位清零，屏蔽这些中断。
      FLASH->CR &= ~(uint32_t)FLASH_IT;	// 取反后按位与，清掉第一块控制寄存器中的中断使能位。
    }
  }
#else	// 如果不是大容量型号，就编译下面这段只处理单一闪存的代码。
  /* Check the parameters */	// 注释提醒：这里同样先做参数检查，检查合格后再动寄存器。
  assert_param(IS_FLASH_IT(FLASH_IT));	// 参数合法性检查，确保中断源掩码落在允许的取值范围内。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确保状态参数只能是使能或禁止。

  if(NewState != DISABLE)	// 状态不是禁止就按打开中断处理，进入置位分支。
  {
    /* Enable the interrupt sources */	// 注释：把闪存控制寄存器里的中断使能位写一，允许中断产生。
    FLASH->CR |= FLASH_IT;	// 按位或写入控制寄存器，一次可打开多个选中的中断源。
  }
  else	// 否则表示用户要关闭中断，进入下面的清零分支。
  {
    /* Disable the interrupt sources */	// 注释：把闪存控制寄存器里对应的中断使能位清掉，停止上报。
    FLASH->CR &= ~(uint32_t)FLASH_IT;	// 取反再按位与，只清选中的位而不影响其他配置。
  }
#endif /* STM32F10X_XL */	// 条件编译结束，两种型号的代码在这里重新会合到一处。
}

/**  【译】下面开始一段函数说明注释块，说明闪存标志位查询函数。
  * @brief  Checks whether the specified FLASH flag is set or not.  【译】函数功能：检查指定的闪存标志位有没有被硬件置起来。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：所有 STM32F10x 型号都能调用，内部按型号区分闪存块。
  *         - For STM32F10X_XL devices, this function checks whether the specified  【译】说明：大容量型号下可以分别查询第一块或第二块闪存的标志位。
  *           Bank1 or Bank2 flag is set or not.  【译】承接上行说明，也就是按参数选择查询哪一块闪存的状态。
  *         - For other devices, it checks whether the specified Bank1 flag is  【译】说明：普通型号只有第一块闪存，因此只查询第一块的状态位。
  *           set or not.  【译】承接上行说明，这里补全句子，表示判断该位是否置起。
  * @param  FLASH_FLAG: specifies the FLASH flag to check.  【译】参数：要检查的闪存标志，从下面列出的取值中挑一个填入。
  *   This parameter can be one of the following values:  【译】该参数只能取下面多个取值中的一个，不能同时传两个标志。
  *     @arg FLASH_FLAG_BSY: FLASH Busy flag  【译】取值之一：忙标志，闪存正在编程或擦除时该位为一。
  *     @arg FLASH_FLAG_PGERR: FLASH Program error flag  【译】取值之一：编程错误标志，往没有擦除的地址写数据时置起。
  *     @arg FLASH_FLAG_WRPRTERR: FLASH Write protected error flag  【译】取值之一：写保护错误标志，向被保护的扇区写数据时置起。
  *     @arg FLASH_FLAG_EOP: FLASH End of Operation flag  【译】取值之一：操作结束标志，一次编程或擦除正常完成时置起。
  *     @arg FLASH_FLAG_OPTERR:  FLASH Option Byte error flag  【译】取值之一：选项字节错误标志，选项字节内容不合法时置起。
  * @retval The new state of FLASH_FLAG (SET or RESET).  【译】返回值：该标志的新状态，置起返回置位，未置起返回复位。
  */	// 函数说明注释块结束，下面开始标志查询函数的具体实现。
FlagStatus FLASH_GetFlagStatus(uint32_t FLASH_FLAG)	// 函数声明：查询闪存标志，形参是标志掩码，返回状态枚举值。
{
  FlagStatus bitstatus = RESET;	// 先定义状态变量并默认写成复位，避免后面漏赋值。

#ifdef STM32F10X_XL	// 大容量型号才编译这段，因为它要额外判断第二块闪存。
  /* Check the parameters */	// 注释提醒：下面一行检查标志参数是否在允许的范围内。
  assert_param(IS_FLASH_GET_FLAG(FLASH_FLAG)) ;	// 参数合法性检查，确认传入的标志是宏允许的那几个之一。
  if(FLASH_FLAG == FLASH_FLAG_OPTERR)	// 选项字节错误标志在别的寄存器里，所以要单独走一条分支。
  {
    if((FLASH->OBR & FLASH_FLAG_OPTERR) != (uint32_t)RESET)	// 到选项字节寄存器里取这一位，判断选项字节是否出错。
    {
      bitstatus = SET;	// 该位为一说明选项字节不合法，把状态记成置位。
    }
    else	// 否则说明选项字节正常，走下面的复位分支。
    {
      bitstatus = RESET;	// 选项字节正常时状态写成复位，与判断结论一致。
    }
  }
  else	// 其余标志不在选项字节寄存器里，需要按闪存块分别读取。
  {
    if((FLASH_FLAG & 0x80000000) != 0x0)	// 最高位为一表示要查第二块闪存，所以读第二套状态寄存器。
    {
      if((FLASH->SR2 & FLASH_FLAG) != (uint32_t)RESET)	// 用掩码在第二块状态寄存器里取位，判断是否非零。
      {
        bitstatus = SET;	// 结果非零说明标志已置起，把状态变量改成置位。
      }
      else	// 否则说明该标志没有置起，进入复位赋值分支。
      {
        bitstatus = RESET;	// 标志未置起时写复位值，保证返回值确定。
      }
    }
    else	// 最高位为零说明查的是第一块闪存，改读第一套状态寄存器。
    {
      if((FLASH->SR & FLASH_FLAG) != (uint32_t)RESET)	// 在第一块状态寄存器里按位取出标志，判断是否非零。
      {
        bitstatus = SET;	// 取到的位非零，说明标志已置起，记为置位。
      }
      else	// 否则说明标志未置起，转入复位赋值分支。
      {
        bitstatus = RESET;	// 标志未置起时把状态变量明确写成复位值。
      }
    }
  }
#else	// 如果不是大容量型号，编译下面这段只查第一块闪存的代码。
  /* Check the parameters */	// 注释提醒：这里同样要做参数检查，防止传入非法标志。
  assert_param(IS_FLASH_GET_FLAG(FLASH_FLAG)) ;	// 参数合法性检查，确认标志掩码在允许的取值范围内。
  if(FLASH_FLAG == FLASH_FLAG_OPTERR)	// 选项字节错误位在别的寄存器，所以要单独分出一条分支。
  {
    if((FLASH->OBR & FLASH_FLAG_OPTERR) != (uint32_t)RESET)	// 到选项字节寄存器中取这一位，判断选项字节是否出错。
    {
      bitstatus = SET;	// 该位为一说明选项字节不合法，把状态记成置位。
    }
    else	// 否则说明选项字节正常，转到复位赋值分支。
    {
      bitstatus = RESET;	// 选项字节正常时把状态写成复位，与前面判断对应。
    }
  }
  else	// 其余标志都在闪存状态寄存器里，可以直接读取判断。
  {
   if((FLASH->SR & FLASH_FLAG) != (uint32_t)RESET)	// 在状态寄存器里按掩码取位，判断该标志是否非零。
    {
      bitstatus = SET;	// 取到的位非零说明标志已置起，把结果记为置位。
    }
    else	// 否则说明标志还没有置起，进入复位分支。
    {
      bitstatus = RESET;	// 标志未置起时把状态变量写成复位值。
    }
  }
#endif /* STM32F10X_XL */	// 条件编译结束，两种型号的查询代码在这里合并，继续返回结果。

  /* Return the new state of FLASH_FLAG (SET or RESET) */	// 注释：把查到的标志状态返回给调用者，供上层判断流程走向。
  return bitstatus;	// 返回状态变量的值，结束本次标志查询函数。
}

/**  【译】下面开始一段函数说明注释块，说明闪存标志清除函数。
  * @brief  Clears the FLASH's pending flags.  【译】函数功能：清除闪存已经置起的标志，为下一次操作重新做准备。
  * @note   This function can be used for all STM32F10x devices.  【译】注意：全部 STM32F10x 型号通用，写一就能清标志是硬件特性。
  *         - For STM32F10X_XL devices, this function clears Bank1 or Bank2�s pending flags  【译】说明：大容量型号下可以清除第一块或第二块闪存的待处理标志。
  *         - For other devices, it clears Bank1�s pending flags.  【译】说明：普通型号只有第一块闪存，所以只清第一块的标志位。
  * @param  FLASH_FLAG: specifies the FLASH flags to clear.  【译】参数：要清除的标志，可以一次传多个标志的组合值。
  *   This parameter can be any combination of the following values:  【译】该参数可以取下面几个值的任意组合，多个标志能同时清除。
  *     @arg FLASH_FLAG_PGERR: FLASH Program error flag  【译】取值之一：编程错误标志，清除后才能进行下一次编程操作。
  *     @arg FLASH_FLAG_WRPRTERR: FLASH Write protected error flag  【译】取值之一：写保护错误标志，清除后错误状态才会复位。
  *     @arg FLASH_FLAG_EOP: FLASH End of Operation flag  【译】取值之一：操作结束标志，清除后等待下一次操作完成事件。
  * @retval None  【译】返回值：无，本函数只写寄存器，不回传任何数据。
  */	// 函数说明注释块结束，下面开始标志清除函数的具体实现。
void FLASH_ClearFlag(uint32_t FLASH_FLAG)	// 函数声明：清除闪存标志，形参是标志掩码，函数没有返回值。
{
#ifdef STM32F10X_XL	// 只有大容量型号才编译这段，因为它要处理两块闪存。
  /* Check the parameters */	// 注释提醒：下面一行检查要清除的标志是否合法。
  assert_param(IS_FLASH_CLEAR_FLAG(FLASH_FLAG)) ;	// 参数合法性检查，确认掩码只含允许清除的标志位。

  if((FLASH_FLAG & 0x80000000) != 0x0)	// 最高位为一说明要清第二块闪存的标志，走对应分支。
  {
    /* Clear the flags */	// 注释：下面写寄存器把选中的标志位清掉，写一清零。
    FLASH->SR2 = FLASH_FLAG;	// 直接向第二块状态寄存器写掩码，硬件会把这些位清零。
  }
  else	// 最高位为零说明清的是第一块闪存的标志，改走另一分支。
  {
    /* Clear the flags */	// 注释：向第一块状态寄存器写值来清除选中的标志位。
    FLASH->SR = FLASH_FLAG;	// 把掩码直接写入状态寄存器，对应位被硬件自动清零。
  }  

#else	// 如果不是大容量型号，编译下面这段只清第一块闪存的代码。
  /* Check the parameters */	// 注释提醒：这里同样先做参数检查再操作寄存器。
  assert_param(IS_FLASH_CLEAR_FLAG(FLASH_FLAG)) ;	// 参数合法性检查，确认传入的清除掩码符合宏的要求。
  
  /* Clear the flags */	// 注释：向状态寄存器写一，把选中的标志位全部清除。
  FLASH->SR = FLASH_FLAG;	// 把掩码写入状态寄存器，硬件按位清零，无需先读。
#endif /* STM32F10X_XL */	// 条件编译结束，两种型号的清除代码在此汇合到一处。
}

/**  【译】下面开始一段函数说明注释块，说明闪存整体状态查询函数。
  * @brief  Returns the FLASH Status.  【译】函数功能：返回闪存当前的工作状态，判断它忙不忙或是否出错。
  * @note   This function can be used for all STM32F10x devices, it is equivalent  【译】注意：全部型号通用，本函数与查询第一块闪存状态的函数等价。
  *         to FLASH_GetBank1Status function.  【译】承接上行，说明两者功能完全相同，只是名字不同而已。
  * @param  None  【译】参数：无，函数直接读状态寄存器，不需要外部输入。
  * @retval FLASH Status: The returned value can be: FLASH_BUSY, FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是忙、编程错误或下面还要说明的几种。
  *         FLASH_ERROR_WRP or FLASH_COMPLETE  【译】接着上行，返回值还可能是写保护错误或者操作完成。
  */	// 函数说明注释块结束，下面开始闪存状态查询函数的实现。
FLASH_Status FLASH_GetStatus(void)	// 函数声明：查询闪存状态，无形参，返回状态枚举值。
{
  FLASH_Status flashstatus = FLASH_COMPLETE;	// 先定义状态变量并假定操作已经完成，后面再按实际改写。
  
  if((FLASH->SR & FLASH_FLAG_BSY) == FLASH_FLAG_BSY)	// 先判断忙标志，只要它为一说明闪存还在干活。
  {
    flashstatus = FLASH_BUSY;	// 忙标志有效时把状态记为忙，让上层继续等待。
  }
  else	// 不忙时才去检查错误标志，顺序不能颠倒。
  {  
    if((FLASH->SR & FLASH_FLAG_PGERR) != 0)	// 再判断编程错误标志，非零说明上一次写操作失败。
    { 
      flashstatus = FLASH_ERROR_PG;	// 编程错误成立时把状态记成编程错误，供上层识别。
    }
    else	// 没有编程错误，继续检查是不是写保护引起的错误。
    {
      if((FLASH->SR & FLASH_FLAG_WRPRTERR) != 0 )	// 判断写保护错误标志，非零说明写过被保护的扇区。
      {
        flashstatus = FLASH_ERROR_WRP;	// 写保护错误成立时把状态记成写保护错误。
      }
      else	// 三个标志都正常，说明本次操作已经顺利完成。
      {
        flashstatus = FLASH_COMPLETE;	// 没有任何错误时把状态明确写成完成，便于上层判断。
      }
    }
  }
  /* Return the Flash Status */	// 注释：把判断出来的闪存状态返回，供调用者决定下一步。
  return flashstatus;	// 返回状态变量，结束函数并把结论交给上层程序。
}

/**  【译】下面开始一段函数说明注释块，说明第一块闪存的状态查询函数。
  * @brief  Returns the FLASH Bank1 Status.  【译】函数功能：返回第一块闪存的状态，判断忙闲与错误情况。
  * @note   This function can be used for all STM32F10x devices, it is equivalent  【译】注意：全部型号通用，本函数与通用状态查询函数功能等价。
  *         to FLASH_GetStatus function.  【译】承接上行，说明两个函数互相等价，调用哪个都可以。
  * @param  None  【译】参数：无，只读寄存器判断状态，不需要传入数据。
  * @retval FLASH Status: The returned value can be: FLASH_BUSY, FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是忙或编程错误，也可能是下面两种。
  *         FLASH_ERROR_WRP or FLASH_COMPLETE  【译】接着上行，返回值还可能是写保护错误或操作完成。
  */	// 函数说明注释块结束，下面开始第一块闪存状态查询函数的实现。
FLASH_Status FLASH_GetBank1Status(void)	// 函数声明：查询第一块闪存状态，无形参，返回状态枚举值。
{
  FLASH_Status flashstatus = FLASH_COMPLETE;	// 先定义状态变量并默认写成完成，后面按实际标志改写。
  
  if((FLASH->SR & FLASH_FLAG_BANK1_BSY) == FLASH_FLAG_BSY)	// 用第一块的忙标志掩码判断，结果与忙标志相等说明正忙。
  {
    flashstatus = FLASH_BUSY;	// 忙标志有效时把状态记成忙，提示上层继续等待。
  }
  else	// 不忙才继续查错误标志，保证判断顺序正确。
  {  
    if((FLASH->SR & FLASH_FLAG_BANK1_PGERR) != 0)	// 判断第一块的编程错误标志，非零说明上次编程失败。
    { 
      flashstatus = FLASH_ERROR_PG;	// 编程错误标志有效时把状态记成编程错误。
    }
    else	// 没有编程错误，继续往下检查写保护错误标志。
    {
      if((FLASH->SR & FLASH_FLAG_BANK1_WRPRTERR) != 0 )	// 判断第一块的写保护错误标志，非零说明写到保护区。
      {
        flashstatus = FLASH_ERROR_WRP;	// 写保护错误成立时把状态记成写保护错误。
      }
      else	// 三个标志都没有问题，说明本次操作完整结束。
      {
        flashstatus = FLASH_COMPLETE;	// 一切正常时把状态明确写成完成，方便上层继续。
      }
    }
  }
  /* Return the Flash Status */	// 注释：返回第一块闪存的状态，让调用者决定后续动作。
  return flashstatus;	// 返回状态变量，结束函数并把结果交给调用者。
}

#ifdef STM32F10X_XL	// 只有大容量型号才编译下面这段，普通型号没有第二块闪存。
/**  【译】下面开始一段函数说明注释块，说明第二块闪存的状态查询函数。
  * @brief  Returns the FLASH Bank2 Status.  【译】函数功能：返回第二块闪存的状态，判断忙闲和错误情况。
  * @note   This function can be used for STM32F10x_XL density devices.  【译】注意：本函数只适用于大容量型号，其他型号没有第二块闪存。
  * @param  None  【译】参数：无，函数直接读第二块状态寄存器，无需入参。
  * @retval FLASH Status: The returned value can be: FLASH_BUSY, FLASH_ERROR_PG,  【译】返回值：第二块闪存的状态，可能是忙或编程错误等取值。
  *        FLASH_ERROR_WRP or FLASH_COMPLETE  【译】接着上行，还可能是写保护错误或者操作完全完成。
  */	// 函数说明注释块结束，下面开始第二块闪存状态查询函数的实现。
FLASH_Status FLASH_GetBank2Status(void)	// 函数声明：查询第二块闪存状态，无形参，返回状态枚举值。
{
  FLASH_Status flashstatus = FLASH_COMPLETE;	// 先定义状态变量并默认写成完成，后面再按标志改写。
  
  if((FLASH->SR2 & (FLASH_FLAG_BANK2_BSY & 0x7FFFFFFF)) == (FLASH_FLAG_BANK2_BSY & 0x7FFFFFFF))	// 先去掉最高位的区域标记，再用剩余掩码判断第二块是否正忙。
  {
    flashstatus = FLASH_BUSY;	// 忙标志有效时把状态记成忙，提示上层继续等待。
  }
  else	// 不忙才继续检查错误标志，顺序不能颠倒。
  {  
    if((FLASH->SR2 & (FLASH_FLAG_BANK2_PGERR & 0x7FFFFFFF)) != 0)	// 去掉最高位后取编程错误位，非零说明第二块编程失败。
    { 
      flashstatus = FLASH_ERROR_PG;	// 编程错误有效时把第二块状态记成编程错误。
    }
    else	// 没有编程错误，继续检查写保护错误标志位。
    {
      if((FLASH->SR2 & (FLASH_FLAG_BANK2_WRPRTERR & 0x7FFFFFFF)) != 0 )	// 去掉最高位后取写保护错误位，非零说明写到了保护区。
      {
        flashstatus = FLASH_ERROR_WRP;	// 写保护错误成立时把状态记成写保护错误。
      }
      else	// 三个标志都干净，说明第二块的操作已经顺利完成。
      {
        flashstatus = FLASH_COMPLETE;	// 全部正常时把状态写成完成，让上层继续后续步骤。
      }
    }
  }
  /* Return the Flash Status */	// 注释：返回第二块闪存的状态，供调用者判断下一步操作。
  return flashstatus;	// 返回状态变量，结束函数并把结论交给上层程序。
}
#endif /* STM32F10X_XL */	// 条件编译结束，只有大容量型号才会包含这段代码。
/**  【译】下面开始一段函数说明注释块，说明等待上次操作完成的函数。
  * @brief  Waits for a Flash operation to complete or a TIMEOUT to occur.  【译】函数功能：等待闪存操作结束，或者等到超时后主动放弃等待。
  * @note   This function can be used for all STM32F10x devices,  【译】注意：全部 STM32F10x 型号通用，内部会调用状态查询函数。
  *         it is equivalent to FLASH_WaitForLastBank1Operation.  【译】承接上行，说明它与等待第一块操作的函数功能相同。
  *         - For STM32F10X_XL devices this function waits for a Bank1 Flash operation  【译】说明：大容量型号下本函数等待的是第一块闪存的操作结束。
  *           to complete or a TIMEOUT to occur.  【译】承接上行，也就是等待完成或者等待到超时时间用完。
  *         - For all other devices it waits for a Flash operation to complete  【译】说明：其他型号只有一块闪存，所以等待的就是唯一的闪存操作。
  *           or a TIMEOUT to occur.  【译】承接上行，补全句子，表示等到完成或者超时为止。
  * @param  Timeout: FLASH programming Timeout  【译】参数：超时计数值，表示最多等待多少个循环，防止程序卡死。
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误，也可能是下面的几种。
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】接着上行，还可能是写保护错误、操作完成或等待超时。
  */	// 函数说明注释块结束，下面开始等待操作完成函数的实现。
FLASH_Status FLASH_WaitForLastOperation(uint32_t Timeout)	// 函数声明：形参是超时计数，返回等待结束后的闪存状态。
{ 
  FLASH_Status status = FLASH_COMPLETE;	// 先定义状态变量并假定已完成，后面用实际状态覆盖它。
   
  /* Check for the Flash Status */	// 注释：下面先调用状态查询函数，取回闪存当前的状态。
  status = FLASH_GetBank1Status();	// 调用第一块状态查询函数，把当前状态先存进变量备用。
  /* Wait for a Flash operation to complete or a TIMEOUT to occur */	// 注释含义：等待闪存操作执行完毕，或者等到超时计数用完再退出循环
  while((status == FLASH_BUSY) && (Timeout != 0x00))	// 当闪存仍处于忙状态而且超时计数还没减到零时，继续循环等待
  {
    status = FLASH_GetBank1Status();	// 读取闪存第一存储区的状态寄存器，取出当前的忙标志与错误标志
    Timeout--;	// 超时计数每次减一，用来限制最多的等待轮数，防止程序死等
  }
  if(Timeout == 0x00 )	// 如果超时计数已经减到零，说明等待超时，要按超时情况处理
  {
    status = FLASH_TIMEOUT;	// 把返回状态改成闪存操作超时，告诉上层本次操作没有按时完成
  }
  /* Return the operation status */	// 注释含义：把闪存操作的状态返回给调用者
  return status;	// 返回状态变量，调用者据此判断写入或擦除是否成功
}

/**  【译】函数说明注释块开始，下面逐条说明用途、参数与返回值
  * @brief  Waits for a Flash operation on Bank1 to complete or a TIMEOUT to occur.  【译】简要说明：等待第一存储区的闪存操作完成，或者等待超时
  * @note   This function can be used for all STM32F10x devices,  【译】注意事项：本函数适用于所有 STM32F10x 系列器件
  *         it is equivalent to FLASH_WaitForLastOperation.  【译】它与 FLASH_WaitForLastOperation 功能完全等价，只是函数名字不同
  * @param  Timeout: FLASH programming Timeout  【译】参数 Timeout：闪存编程的超时计数值，由调用者给出
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】也就是写保护错误、操作完成、等待超时这几种可能结果
  */	// 函数说明注释块到此结束，紧接着写函数定义本体
FLASH_Status FLASH_WaitForLastBank1Operation(uint32_t Timeout)	// 定义函数，参数是 32 位超时计数，返回值为闪存状态枚举
{ 
  FLASH_Status status = FLASH_COMPLETE;	// 先假设操作成功，把状态变量初始化为闪存操作完成
   
  /* Check for the Flash Status */	// 注释含义：先检查闪存当前是忙还是空闲的状态
  status = FLASH_GetBank1Status();	// 调用底层状态函数读取第一存储区状态，把结果存入状态变量
  /* Wait for a Flash operation to complete or a TIMEOUT to occur */	// 注释含义：等待闪存操作完成，或者超时发生
  while((status == FLASH_FLAG_BANK1_BSY) && (Timeout != 0x00))	// 只要仍是第一存储区忙标志而且超时计数非零，就继续循环
  {
    status = FLASH_GetBank1Status();	// 每轮循环重新读取状态，忙标志消失说明操作已经结束
    Timeout--;	// 超时计数递减，循环次数用完即视为本次等待超时
  }
  if(Timeout == 0x00 )	// 超时计数归零表示已经等够时间，需要按超时处理
  {
    status = FLASH_TIMEOUT;	// 把状态改成超时，避免上层把未完成的操作误判为成功
  }
  /* Return the operation status */	// 注释含义：把本次操作的状态返回出去
  return status;	// 返回状态变量，供上层判断本次闪存操作的结果
}

#ifdef STM32F10X_XL	// 条件编译开始：只有超大容量产品定义了该宏才编译后面的函数
/**  【译】第二存储区等待函数的说明注释块开始
  * @brief  Waits for a Flash operation on Bank2 to complete or a TIMEOUT to occur.  【译】简要说明：等待第二存储区的闪存操作完成，或者等待超时
  * @note   This function can be used only for STM32F10x_XL density devices.  【译】注意事项：本函数只适用于 STM32F10x 超大容量器件
  * @param  Timeout: FLASH programming Timeout  【译】参数 Timeout：闪存编程的超时计数值，由调用者传入
  * @retval FLASH Status: The returned value can be: FLASH_ERROR_PG,  【译】返回值：闪存状态，可能是编程错误、写保护错误、完成或超时
  *         FLASH_ERROR_WRP, FLASH_COMPLETE or FLASH_TIMEOUT.  【译】也就是写保护错误、操作完成、等待超时这几种结果之一
  */	// 第二存储区函数的说明注释块到此结束
FLASH_Status FLASH_WaitForLastBank2Operation(uint32_t Timeout)	// 定义函数，参数为 32 位超时计数，返回闪存状态
{ 
  FLASH_Status status = FLASH_COMPLETE;	// 先把状态变量设为操作完成，作为默认的成功结果
   
  /* Check for the Flash Status */	// 注释含义：先检查闪存当前处于什么状态
  status = FLASH_GetBank2Status();	// 取第二存储区的状态作为初值，后续循环据此判断忙闲
  /* Wait for a Flash operation to complete or a TIMEOUT to occur */	// 注释含义：等待操作完成，或者超时发生
  while((status == (FLASH_FLAG_BANK2_BSY & 0x7FFFFFFF)) && (Timeout != 0x00))	// 状态为第二存储区忙标志而且超时未到时继续循环，掩码去掉最高位
  {
    status = FLASH_GetBank2Status();	// 再次读取第二存储区状态，忙标志清零就代表写完了
    Timeout--;	// 每轮把超时计数减一，减到零就停止等待
  }
  if(Timeout == 0x00 )	// 如果超时计数为零，说明等待超时，改按超时结果处理
  {
    status = FLASH_TIMEOUT;	// 状态置为超时，让调用者知道本次操作没有按时完成
  }
  /* Return the operation status */	// 注释含义：把最终的操作状态返回给上层
  return status;	// 把最终的操作状态返回给调用者，由其判断成败
}
#endif /* STM32F10X_XL */	// 条件编译结束，和前面的宏判断配对，注释说明针对超大容量

/**  【译】分组说明注释块开始，用于收尾当前这一功能分组
  * @}  【译】分组结束标记，表示这一组函数的说明到此为止
  */	// 分组注释块的结束符号，标记该注释块已经写完

/**  【译】又一层分组说明注释块开始，逐层收起文档分组
  * @}  【译】分组结束标记，把上一层文档分组关闭
  */	// 该层分组注释块到此结束，继续向外收拢

/**  【译】最外层分组说明注释块开始，准备关闭整个模块分组
  * @}  【译】最外层分组结束标记，把文档分组全部关闭
  */	// 最外层注释块结束，整个模块的说明收尾完毕

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件末尾版权声明，说明代码版权归 ST 公司所有，文件到此结束
