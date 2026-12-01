/**  【译】文件头注释从这里开始，用来描述整个头文件的基本信息
  ******************************************************************************
  * @file    stm32f10x_flash.h  【译】文件名称：STM32F10x 系列 FLASH 闪存固件库的头文件
  * @author  MCD Application Team  【译】作者：ST 公司 MCD 应用团队，即官方标准库的编写者
  * @version V3.5.0  【译】版本号 V3.5.0，这是 STM32F10x 标准外设库的最终版本
  * @date    11-March-2011  【译】日期为 2011 年 3 月 11 日，说明这个库已多年不再更新
  * @brief   This file contains all the functions prototypes for the FLASH  【译】本文件包含 FLASH 闪存固件库全部函数的原型声明
  *          firmware library.  【译】承上一行：这些原型就是各函数的声明形式与参数表
  ******************************************************************************
  * @attention  【译】注意事项，下面几条是法律免责声明，使用前应当知晓
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/	// 本行说明下面用条件编译，防止头文件被重复包含
#ifndef __STM32F10x_FLASH_H	// 若这个宏还没定义，说明本头文件是第一次被包含进来
#define __STM32F10x_FLASH_H	// 定义该宏作为已包含标记，第二次包含时就会被整体跳过

#ifdef __cplusplus	// 如果是 C++ 编译器在编译本文件，则按下面方式处理
 extern "C" {	// 告诉 C++ 编译器这些函数按 C 语言的规则参与链接
#endif	// 结束上面的 C++ 条件编译判断

/* Includes ------------------------------------------------------------------*/	// 以下是需要包含的文件，即包含区从这里开始
#include "stm32f10x.h"	// 包含芯片总头文件，里面定义了全部寄存器和基本类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把本文件归入标准外设驱动这一组文档中，便于查阅
  * @{
  */

/** @addtogroup FLASH  【译】把下面这些内容归入 FLASH 闪存这一组，便于查阅
  * @{
  */

/** @defgroup FLASH_Exported_Types  【译】定义对外公开的类型分组，本组放枚举类型定义
  * @{
  */

/** 
  * @brief  FLASH Status  【译】简要说明：下面这个类型表示 FLASH 闪存操作的状态
  */

typedef enum	// 用枚举定义闪存操作的各种状态，取值只能是列出的几个
{ 
  FLASH_BUSY = 1,	// 状态值 1，表示闪存正忙，上一次操作还没有结束
  FLASH_ERROR_PG,	// 状态值 2，表示编程错误，多为往没擦除的单元写数据
  FLASH_ERROR_WRP,	// 状态值 3，表示写保护错误，目标页被保护无法写入
  FLASH_COMPLETE,	// 状态值 4，表示操作成功完成，是最常见的正常返回
  FLASH_TIMEOUT	// 状态值 5，表示等待超时，规定时间内操作仍未完成
}FLASH_Status;	// 给这个枚举起别名 FLASH_Status，函数返回值都用它

/**
  * @}
  */

/** @defgroup FLASH_Exported_Constants  【译】定义对外公开的常量分组，本组放各种参数宏定义
  * @{
  */

/** @defgroup Flash_Latency  【译】闪存等待周期分组，决定读闪存时要插入几个空周期
  * @{
  */

#define FLASH_Latency_0                ((uint32_t)0x00000000)  /*!< FLASH Zero Latency cycle */	// 等待周期为 0，主频不高于 24 兆赫兹时使用，读取最快
#define FLASH_Latency_1                ((uint32_t)0x00000001)  /*!< FLASH One Latency cycle */	// 等待周期为 1，主频在 24 到 48 兆赫兹之间时使用
#define FLASH_Latency_2                ((uint32_t)0x00000002)  /*!< FLASH Two Latency cycles */	// 等待周期为 2，主频超过 48 兆赫兹时必须用这一档
#define IS_FLASH_LATENCY(LATENCY) (((LATENCY) == FLASH_Latency_0) || /* 参数合法性检查宏，判断等待周期是否为三个合法值之一 */ \
                                   ((LATENCY) == FLASH_Latency_1) || /* 第二个合法值判断，对应等待周期 1，不满足则报错 */ \
                                   ((LATENCY) == FLASH_Latency_2))	// 第三个合法值判断，对应等待周期 2，都不满足就报错
/**
  * @}
  */

/** @defgroup Half_Cycle_Enable_Disable  【译】半周期访问功能分组，用于控制闪存读取的快慢与功耗
  * @{
  */

#define FLASH_HalfCycleAccess_Enable   ((uint32_t)0x00000008)  /*!< FLASH Half Cycle Enable */	// 使能半周期访问，可缩短读闪存的时间但功耗会略微增加
#define FLASH_HalfCycleAccess_Disable  ((uint32_t)0x00000000)  /*!< FLASH Half Cycle Disable */	// 关闭半周期访问，功耗更低，这是芯片复位后的默认状态
#define IS_FLASH_HALFCYCLEACCESS_STATE(STATE) (((STATE) == FLASH_HalfCycleAccess_Enable) || /* 参数合法性检查宏，判断半周期参数只能取使能或关闭 */ \
                                               ((STATE) == FLASH_HalfCycleAccess_Disable))	// 第二个合法值判断，表示关闭半周期访问，不满足则报错
/**
  * @}
  */

/** @defgroup Prefetch_Buffer_Enable_Disable  【译】预取缓冲区分组，提前把指令取到缓冲区以提高运行速度
  * @{
  */

#define FLASH_PrefetchBuffer_Enable    ((uint32_t)0x00000010)  /*!< FLASH Prefetch Buffer Enable */	// 使能预取缓冲区，代码顺序执行时能明显提高读取效率
#define FLASH_PrefetchBuffer_Disable   ((uint32_t)0x00000000)  /*!< FLASH Prefetch Buffer Disable */	// 关闭预取缓冲区，一般只在调试或特殊场合才关闭
#define IS_FLASH_PREFETCHBUFFER_STATE(STATE) (((STATE) == FLASH_PrefetchBuffer_Enable) || /* 参数合法性检查宏，判断预取缓冲参数只能取使能或关闭 */ \
                                              ((STATE) == FLASH_PrefetchBuffer_Disable))	// 第二个合法值判断，表示关闭预取缓冲区，不满足则报错
/**
  * @}
  */

/** @defgroup Option_Bytes_Write_Protection  【译】选项字节写保护分组，用选项字节给闪存页加上写保护
  * @{
  */

/* Values to be used with STM32 Low and Medium density devices */	// 下面的值用于小容量和中容量芯片，每页大小为 1 千字节
#define FLASH_WRProt_Pages0to3         ((uint32_t)0x00000001) /*!< STM32 Low and Medium density devices: Write protection of page 0 to 3 */	// 第 0 到 3 页，最低位为 1 时表示这几页被写保护
#define FLASH_WRProt_Pages4to7         ((uint32_t)0x00000002) /*!< STM32 Low and Medium density devices: Write protection of page 4 to 7 */	// 第 4 到 7 页，对应第 1 位，为 1 时这四页不能写入
#define FLASH_WRProt_Pages8to11        ((uint32_t)0x00000004) /*!< STM32 Low and Medium density devices: Write protection of page 8 to 11 */	// 第 8 到 11 页，对应第 2 位，为 1 时这四页被保护
#define FLASH_WRProt_Pages12to15       ((uint32_t)0x00000008) /*!< STM32 Low and Medium density devices: Write protection of page 12 to 15 */	// 第 12 到 15 页，对应第 3 位，为 1 时禁止擦写
#define FLASH_WRProt_Pages16to19       ((uint32_t)0x00000010) /*!< STM32 Low and Medium density devices: Write protection of page 16 to 19 */	// 第 16 到 19 页，对应第 4 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages20to23       ((uint32_t)0x00000020) /*!< STM32 Low and Medium density devices: Write protection of page 20 to 23 */	// 第 20 到 23 页，对应第 5 位，为 1 时禁止修改
#define FLASH_WRProt_Pages24to27       ((uint32_t)0x00000040) /*!< STM32 Low and Medium density devices: Write protection of page 24 to 27 */	// 第 24 到 27 页，对应第 6 位，为 1 时这四页被保护
#define FLASH_WRProt_Pages28to31       ((uint32_t)0x00000080) /*!< STM32 Low and Medium density devices: Write protection of page 28 to 31 */	// 第 28 到 31 页，对应第 7 位，为 1 时不能被改写

/* Values to be used with STM32 Medium-density devices */	// 下面的值用于中容量芯片，从第 32 页继续按四页一组分组
#define FLASH_WRProt_Pages32to35       ((uint32_t)0x00000100) /*!< STM32 Medium-density devices: Write protection of page 32 to 35 */	// 第 32 到 35 页，对应第 8 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages36to39       ((uint32_t)0x00000200) /*!< STM32 Medium-density devices: Write protection of page 36 to 39 */	// 第 36 到 39 页，对应第 9 位，为 1 时禁止写入
#define FLASH_WRProt_Pages40to43       ((uint32_t)0x00000400) /*!< STM32 Medium-density devices: Write protection of page 40 to 43 */	// 第 40 到 43 页，对应第 10 位，为 1 时这四页被保护
#define FLASH_WRProt_Pages44to47       ((uint32_t)0x00000800) /*!< STM32 Medium-density devices: Write protection of page 44 to 47 */	// 第 44 到 47 页，对应第 11 位，为 1 时不能擦除
#define FLASH_WRProt_Pages48to51       ((uint32_t)0x00001000) /*!< STM32 Medium-density devices: Write protection of page 48 to 51 */	// 第 48 到 51 页，对应第 12 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages52to55       ((uint32_t)0x00002000) /*!< STM32 Medium-density devices: Write protection of page 52 to 55 */	// 第 52 到 55 页，对应第 13 位，为 1 时禁止修改
#define FLASH_WRProt_Pages56to59       ((uint32_t)0x00004000) /*!< STM32 Medium-density devices: Write protection of page 56 to 59 */	// 第 56 到 59 页，对应第 14 位，为 1 时写保护生效
#define FLASH_WRProt_Pages60to63       ((uint32_t)0x00008000) /*!< STM32 Medium-density devices: Write protection of page 60 to 63 */	// 第 60 到 63 页，对应第 15 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages64to67       ((uint32_t)0x00010000) /*!< STM32 Medium-density devices: Write protection of page 64 to 67 */	// 第 64 到 67 页，对应第 16 位，为 1 时禁止写入
#define FLASH_WRProt_Pages68to71       ((uint32_t)0x00020000) /*!< STM32 Medium-density devices: Write protection of page 68 to 71 */	// 第 68 到 71 页，对应第 17 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages72to75       ((uint32_t)0x00040000) /*!< STM32 Medium-density devices: Write protection of page 72 to 75 */	// 第 72 到 75 页，对应第 18 位，为 1 时不能擦写
#define FLASH_WRProt_Pages76to79       ((uint32_t)0x00080000) /*!< STM32 Medium-density devices: Write protection of page 76 to 79 */	// 第 76 到 79 页，对应第 19 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages80to83       ((uint32_t)0x00100000) /*!< STM32 Medium-density devices: Write protection of page 80 to 83 */	// 第 80 到 83 页，对应第 20 位，为 1 时禁止修改
#define FLASH_WRProt_Pages84to87       ((uint32_t)0x00200000) /*!< STM32 Medium-density devices: Write protection of page 84 to 87 */	// 第 84 到 87 页，对应第 21 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages88to91       ((uint32_t)0x00400000) /*!< STM32 Medium-density devices: Write protection of page 88 to 91 */	// 第 88 到 91 页，对应第 22 位，为 1 时不能写入
#define FLASH_WRProt_Pages92to95       ((uint32_t)0x00800000) /*!< STM32 Medium-density devices: Write protection of page 92 to 95 */	// 第 92 到 95 页，对应第 23 位，为 1 时这四页受保护
#define FLASH_WRProt_Pages96to99       ((uint32_t)0x01000000) /*!< STM32 Medium-density devices: Write protection of page 96 to 99 */	// 第 96 到 99 页，对应第 24 位，为 1 时禁止擦除
#define FLASH_WRProt_Pages100to103     ((uint32_t)0x02000000) /*!< STM32 Medium-density devices: Write protection of page 100 to 103 */	// 第 100 到 103 页，对应第 25 位，为 1 时受保护
#define FLASH_WRProt_Pages104to107     ((uint32_t)0x04000000) /*!< STM32 Medium-density devices: Write protection of page 104 to 107 */	// 第 104 到 107 页，对应第 26 位，为 1 时不能改写
#define FLASH_WRProt_Pages108to111     ((uint32_t)0x08000000) /*!< STM32 Medium-density devices: Write protection of page 108 to 111 */	// 第 108 到 111 页，对应第 27 位，为 1 时受保护
#define FLASH_WRProt_Pages112to115     ((uint32_t)0x10000000) /*!< STM32 Medium-density devices: Write protection of page 112 to 115 */	// 第 112 到 115 页，对应第 28 位，为 1 时禁止写入
#define FLASH_WRProt_Pages116to119     ((uint32_t)0x20000000) /*!< STM32 Medium-density devices: Write protection of page 115 to 119 */	// 第 116 到 119 页，对应第 29 位，为 1 时受保护
#define FLASH_WRProt_Pages120to123     ((uint32_t)0x40000000) /*!< STM32 Medium-density devices: Write protection of page 120 to 123 */	// 第 120 到 123 页，对应第 30 位，为 1 时不能擦写
#define FLASH_WRProt_Pages124to127     ((uint32_t)0x80000000) /*!< STM32 Medium-density devices: Write protection of page 124 to 127 */	// 第 124 到 127 页，对应第 31 位，为 1 时受保护

/* Values to be used with STM32 High-density and STM32F10X Connectivity line devices */	// 下面的值用于大容量和互联型芯片，每两页分成一组保护
#define FLASH_WRProt_Pages0to1         ((uint32_t)0x00000001) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 0 到 1 页，对应最低位，为 1 时这两页被写保护
                                                                   Write protection of page 0 to 1 */	// 这是注释续行，说明受保护的页范围是第 0 到第 1 页
#define FLASH_WRProt_Pages2to3         ((uint32_t)0x00000002) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 2 到 3 页，对应第 1 位，为 1 时这两页不能写入
                                                                   Write protection of page 2 to 3 */	// 这是注释续行，说明受保护的页范围是第 2 到第 3 页
#define FLASH_WRProt_Pages4to5         ((uint32_t)0x00000004) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 4 到 5 页，对应第 2 位，为 1 时这两页被保护
                                                                   Write protection of page 4 to 5 */	// 这是注释续行，说明受保护的页范围是第 4 到第 5 页
#define FLASH_WRProt_Pages6to7         ((uint32_t)0x00000008) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 6 到 7 页，对应第 3 位，为 1 时禁止擦写
                                                                   Write protection of page 6 to 7 */	// 这是注释续行，说明受保护的页范围是第 6 到第 7 页
#define FLASH_WRProt_Pages8to9         ((uint32_t)0x00000010) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 8 到 9 页，对应第 4 位，为 1 时这两页受保护
                                                                   Write protection of page 8 to 9 */	// 这是注释续行，说明受保护的页范围是第 8 到第 9 页
#define FLASH_WRProt_Pages10to11       ((uint32_t)0x00000020) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 10 到 11 页，对应第 5 位，为 1 时禁止修改
                                                                   Write protection of page 10 to 11 */	// 这是注释续行，说明受保护的页范围是第 10 到第 11 页
#define FLASH_WRProt_Pages12to13       ((uint32_t)0x00000040) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 12 到 13 页，对应第 6 位，为 1 时这两页被保护
                                                                   Write protection of page 12 to 13 */	// 这是注释续行，说明受保护的页范围是第 12 到第 13 页
#define FLASH_WRProt_Pages14to15       ((uint32_t)0x00000080) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 14 到 15 页，对应第 7 位，为 1 时不能被改写
                                                                   Write protection of page 14 to 15 */	// 这是注释续行，说明受保护的页范围是第 14 到第 15 页
#define FLASH_WRProt_Pages16to17       ((uint32_t)0x00000100) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 16 到 17 页，对应第 8 位，为 1 时这两页受保护
                                                                   Write protection of page 16 to 17 */	// 这是注释续行，说明受保护的页范围是第 16 到第 17 页
#define FLASH_WRProt_Pages18to19       ((uint32_t)0x00000200) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 18 到 19 页，对应第 9 位，为 1 时禁止写入
                                                                   Write protection of page 18 to 19 */	// 这是注释续行，说明受保护的页范围是第 18 到第 19 页
#define FLASH_WRProt_Pages20to21       ((uint32_t)0x00000400) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 20 到 21 页，对应第 10 位，为 1 时这两页被保护
                                                                   Write protection of page 20 to 21 */	// 这是注释续行，说明受保护的页范围是第 20 到第 21 页
#define FLASH_WRProt_Pages22to23       ((uint32_t)0x00000800) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 22 到 23 页，对应第 11 位，为 1 时不能擦除
                                                                   Write protection of page 22 to 23 */	// 这是注释续行，说明受保护的页范围是第 22 到第 23 页
#define FLASH_WRProt_Pages24to25       ((uint32_t)0x00001000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 24 到 25 页，对应第 12 位，为 1 时这两页受保护
                                                                   Write protection of page 24 to 25 */	// 这是注释续行，说明受保护的页范围是第 24 到第 25 页
#define FLASH_WRProt_Pages26to27       ((uint32_t)0x00002000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 26 到 27 页，对应第 13 位，为 1 时禁止修改
                                                                   Write protection of page 26 to 27 */	// 这是注释续行，说明受保护的页范围是第 26 到第 27 页
#define FLASH_WRProt_Pages28to29       ((uint32_t)0x00004000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 28 到 29 页，对应第 14 位，为 1 时写保护生效
                                                                   Write protection of page 28 to 29 */	// 这是注释续行，说明受保护的页范围是第 28 到第 29 页
#define FLASH_WRProt_Pages30to31       ((uint32_t)0x00008000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 30 到 31 页，对应第 15 位，为 1 时这两页受保护
                                                                   Write protection of page 30 to 31 */	// 这是注释续行，说明受保护的页范围是第 30 到第 31 页
#define FLASH_WRProt_Pages32to33       ((uint32_t)0x00010000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 32 到 33 页，对应第 16 位，为 1 时禁止写入
                                                                   Write protection of page 32 to 33 */	// 这是注释续行，说明受保护的页范围是第 32 到第 33 页
#define FLASH_WRProt_Pages34to35       ((uint32_t)0x00020000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 34 到 35 页，对应第 17 位，为 1 时这两页受保护
                                                                   Write protection of page 34 to 35 */	// 这是注释续行，说明受保护的页范围是第 34 到第 35 页
#define FLASH_WRProt_Pages36to37       ((uint32_t)0x00040000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 36 到 37 页，对应第 18 位，为 1 时不能擦写
                                                                   Write protection of page 36 to 37 */	// 这是注释续行，说明受保护的页范围是第 36 到第 37 页
#define FLASH_WRProt_Pages38to39       ((uint32_t)0x00080000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 38 到 39 页，对应第 19 位，为 1 时这两页受保护
                                                                   Write protection of page 38 to 39 */	// 这是注释续行，说明受保护的页范围是第 38 到第 39 页
#define FLASH_WRProt_Pages40to41       ((uint32_t)0x00100000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 40 到 41 页，对应第 20 位，为 1 时禁止修改
                                                                   Write protection of page 40 to 41 */	// 这是注释续行，说明受保护的页范围是第 40 到第 41 页
#define FLASH_WRProt_Pages42to43       ((uint32_t)0x00200000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 42 到 43 页，对应第 21 位，为 1 时这两页受保护
                                                                   Write protection of page 42 to 43 */	// 这是注释续行，说明受保护的页范围是第 42 到第 43 页
#define FLASH_WRProt_Pages44to45       ((uint32_t)0x00400000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 44 到 45 页，对应第 22 位，为 1 时不能写入
                                                                   Write protection of page 44 to 45 */	// 这是注释续行，说明受保护的页范围是第 44 到第 45 页
#define FLASH_WRProt_Pages46to47       ((uint32_t)0x00800000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 46 到 47 页，对应第 23 位，为 1 时这两页受保护
                                                                   Write protection of page 46 to 47 */	// 这是注释续行，说明受保护的页范围是第 46 到第 47 页
#define FLASH_WRProt_Pages48to49       ((uint32_t)0x01000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 48 到 49 页，对应第 24 位，为 1 时禁止擦除
                                                                   Write protection of page 48 to 49 */	// 这是注释续行，说明受保护的页范围是第 48 到第 49 页
#define FLASH_WRProt_Pages50to51       ((uint32_t)0x02000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 50 到 51 页，对应第 25 位，为 1 时这两页受保护
                                                                   Write protection of page 50 to 51 */	// 这是注释续行，说明受保护的页范围是第 50 到第 51 页
#define FLASH_WRProt_Pages52to53       ((uint32_t)0x04000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 52 到 53 页，对应第 26 位，为 1 时不能改写
                                                                   Write protection of page 52 to 53 */	// 这是注释续行，说明受保护的页范围是第 52 到第 53 页
#define FLASH_WRProt_Pages54to55       ((uint32_t)0x08000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 54 到 55 页，对应第 27 位，为 1 时这两页受保护
                                                                   Write protection of page 54 to 55 */	// 这是注释续行，说明受保护的页范围是第 54 到第 55 页
#define FLASH_WRProt_Pages56to57       ((uint32_t)0x10000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 56 到 57 页，对应第 28 位，为 1 时禁止写入
                                                                   Write protection of page 56 to 57 */	// 这是注释续行，说明受保护的页范围是第 56 到第 57 页
#define FLASH_WRProt_Pages58to59       ((uint32_t)0x20000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 58 到 59 页，对应第 29 位，为 1 时这两页受保护
                                                                   Write protection of page 58 to 59 */	// 这是注释续行，说明受保护的页范围是第 58 到第 59 页
#define FLASH_WRProt_Pages60to61       ((uint32_t)0x40000000) /*!< STM32 High-density, XL-density and Connectivity line devices:  【译】第 60 到 61 页，对应第 30 位，为 1 时不能被修改
                                                                   Write protection of page 60 to 61 */	// 这是注释续行，说明受保护的页范围是第 60 到第 61 页
#define FLASH_WRProt_Pages62to127      ((uint32_t)0x80000000) /*!< STM32 Connectivity line devices: Write protection of page 62 to 127 */	// 互联型芯片用最高位保护第 62 到 127 页，一次锁住一大片
#define FLASH_WRProt_Pages62to255      ((uint32_t)0x80000000) /*!< STM32 Medium-density devices: Write protection of page 62 to 255 */	// 中容量芯片用最高位保护第 62 到 255 页，同样锁一大片
#define FLASH_WRProt_Pages62to511      ((uint32_t)0x80000000) /*!< STM32 XL-density devices: Write protection of page 62 to 511 */	// 超大容量芯片用最高位保护第 62 到 511 页，范围最大

#define FLASH_WRProt_AllPages          ((uint32_t)0xFFFFFFFF) /*!< Write protection of all Pages */	// 所有位都置 1，表示对全部闪存页都加上写保护

#define IS_FLASH_WRPROT_PAGE(PAGE) (((PAGE) != 0x00000000))	// 参数合法性检查宏，写保护页参数不能为零，否则没有意义

#define IS_FLASH_ADDRESS(ADDRESS) (((ADDRESS) >= 0x08000000) && ((ADDRESS) < 0x080FFFFF))	// 参数合法性检查宏，地址必须落在主闪存从 0x08000000 起

#define IS_OB_DATA_ADDRESS(ADDRESS) (((ADDRESS) == 0x1FFFF804) || ((ADDRESS) == 0x1FFFF806))	// 参数合法性检查宏，选项字节数据地址只能是这两个偶数地址

/**
  * @}
  */

/** @defgroup Option_Bytes_IWatchdog  【译】选项字节中独立看门狗的分组，决定看门狗由谁启动
  * @{
  */

#define OB_IWDG_SW                     ((uint16_t)0x0001)  /*!< Software IWDG selected */	// 取值为 1 表示由软件启动独立看门狗，程序里要手动使能
#define OB_IWDG_HW                     ((uint16_t)0x0000)  /*!< Hardware IWDG selected */	// 取值为 0 表示由硬件自动启动，上电后看门狗就开始计时
#define IS_OB_IWDG_SOURCE(SOURCE) (((SOURCE) == OB_IWDG_SW) || ((SOURCE) == OB_IWDG_HW))	// 参数合法性检查宏，判断看门狗来源只能是软件或硬件

/**
  * @}
  */

/** @defgroup Option_Bytes_nRST_STOP  【译】选项字节中停止模式复位分组，决定进停止模式是否复位
  * @{
  */

#define OB_STOP_NoRST                  ((uint16_t)0x0002) /*!< No reset generated when entering in STOP */	// 取值为 2 表示进入停止模式时不产生复位，一般都这样选
#define OB_STOP_RST                    ((uint16_t)0x0000) /*!< Reset generated when entering in STOP */	// 取值为 0 表示进入停止模式时产生复位，程序会重新启动
#define IS_OB_STOP_SOURCE(SOURCE) (((SOURCE) == OB_STOP_NoRST) || ((SOURCE) == OB_STOP_RST))	// 参数合法性检查宏，判断停止模式的复位参数是否合法

/**
  * @}
  */

/** @defgroup Option_Bytes_nRST_STDBY  【译】选项字节中待机模式复位分组，控制进待机模式是否复位
  * @{
  */

#define OB_STDBY_NoRST                 ((uint16_t)0x0004) /*!< No reset generated when entering in STANDBY */	// 取值为 4 表示进入待机模式时不产生复位，唤醒后接着跑
#define OB_STDBY_RST                   ((uint16_t)0x0000) /*!< Reset generated when entering in STANDBY */	// 取值为 0 表示进入待机模式时产生复位，相当于重新上电
#define IS_OB_STDBY_SOURCE(SOURCE) (((SOURCE) == OB_STDBY_NoRST) || ((SOURCE) == OB_STDBY_RST))	// 参数合法性检查宏，判断待机模式的复位参数是否合法

#ifdef STM32F10X_XL	// 只有定义了超大容量芯片的宏，才编译下面这一段内容
/**
  * @}
  */
/** @defgroup FLASH_Boot  【译】闪存启动分组，超大容量芯片用它选择从哪块存储区启动
  * @{
  */
#define FLASH_BOOT_Bank1  ((uint16_t)0x0000) /*!< At startup, if boot pins are set in boot from user Flash position  【译】取值为 0 表示从存储区 1 启动，这是芯片默认的启动方式
                                                  and this parameter is selected the device will boot from Bank1(Default) */	// 当启动引脚设为从用户闪存启动且选此参数时，本行生效
#define FLASH_BOOT_Bank2  ((uint16_t)0x0001) /*!< At startup, if boot pins are set in boot from user Flash position  【译】取值为 1 表示可能从存储区 2 启动，要看那块区是否激活
                                                  and this parameter is selected the device will boot from Bank 2 or Bank 1,  【译】承上一行：启动引脚设为用户闪存后，由该参数决定走向
                                                  depending on the activation of the bank */	// 具体从存储区 2 还是 1 启动，取决于芯片存储区的激活情况
#define IS_FLASH_BOOT(BOOT) (((BOOT) == FLASH_BOOT_Bank1) || ((BOOT) == FLASH_BOOT_Bank2))	// 参数合法性检查宏，判断启动存储区参数只能是 0 或 1
#endif	// 结束超大容量芯片的条件编译，其他芯片看不到这些宏
/**
  * @}
  */
/** @defgroup FLASH_Interrupts  【译】闪存中断分组，本组定义操作结束和出错两类中断源
  * @{
  */
#ifdef STM32F10X_XL	// 超大容量芯片有两块存储区，下面分别定义两块的中断源
#define FLASH_IT_BANK2_ERROR                 ((uint32_t)0x80000400)  /*!< FPEC BANK2 error interrupt source */	// 存储区 2 的出错中断源，最高位为 1 表示选的是第二块
#define FLASH_IT_BANK2_EOP                   ((uint32_t)0x80001000)  /*!< End of FLASH BANK2 Operation Interrupt source */	// 存储区 2 的操作结束中断源，写或擦完成后会产生中断

#define FLASH_IT_BANK1_ERROR                 FLASH_IT_ERROR          /*!< FPEC BANK1 error interrupt source */	// 存储区 1 的出错中断源，直接借用通用的出错中断定义
#define FLASH_IT_BANK1_EOP                   FLASH_IT_EOP            /*!< End of FLASH BANK1 Operation Interrupt source */	// 存储区 1 的操作结束中断源，借用通用的操作结束定义

#define FLASH_IT_ERROR                 ((uint32_t)0x00000400)  /*!< FPEC BANK1 error interrupt source */	// 通用出错中断源，对应第 10 位，编程或写保护错时触发
#define FLASH_IT_EOP                   ((uint32_t)0x00001000)  /*!< End of FLASH BANK1 Operation Interrupt source */	// 通用操作结束中断源，对应第 12 位，写完或擦完触发
#define IS_FLASH_IT(IT) ((((IT) & (uint32_t)0x7FFFEBFF) == 0x00000000) && (((IT) != 0x00000000)))	// 参数合法性检查宏，屏蔽非法位后须为零且参数不能为零
#else	// 若不是超大容量芯片，则改用下面这套单存储区的定义
#define FLASH_IT_ERROR                 ((uint32_t)0x00000400)  /*!< FPEC error interrupt source */	// 出错中断源，使能后写保护错误或编程错误都会产生中断
#define FLASH_IT_EOP                   ((uint32_t)0x00001000)  /*!< End of FLASH Operation Interrupt source */	// 操作结束中断源，使能后每次写或擦完成都会产生中断
#define FLASH_IT_BANK1_ERROR           FLASH_IT_ERROR          /*!< FPEC BANK1 error interrupt source */	// 存储区 1 出错中断源，等同于通用的出错中断定义
#define FLASH_IT_BANK1_EOP             FLASH_IT_EOP            /*!< End of FLASH BANK1 Operation Interrupt source */	// 存储区 1 操作结束中断源，等同于通用操作结束定义

#define IS_FLASH_IT(IT) ((((IT) & (uint32_t)0xFFFFEBFF) == 0x00000000) && (((IT) != 0x00000000)))	// 参数合法性检查宏，检查中断源参数是否只含合法位
#endif	// 结束中断源定义的条件编译，两块芯片在这里又合流

/**
  * @}
  */

/** @defgroup FLASH_Flags  【译】闪存标志位分组，用于查询忙状态和各类错误标志
  * @{
  */
#ifdef STM32F10X_XL	// 超大容量芯片有两块存储区，标志位也按两块分别定义
#define FLASH_FLAG_BANK2_BSY                 ((uint32_t)0x80000001)  /*!< FLASH BANK2 Busy flag */	// 存储区 2 忙标志，最高位为 1 表示查的是第二块存储区
#define FLASH_FLAG_BANK2_EOP                 ((uint32_t)0x80000020)  /*!< FLASH BANK2 End of Operation flag */	// 存储区 2 操作结束标志，一次写或擦完成后硬件置 1
#define FLASH_FLAG_BANK2_PGERR               ((uint32_t)0x80000004)  /*!< FLASH BANK2 Program error flag */	// 存储区 2 编程错误标志，往未擦除单元写数据时置 1
#define FLASH_FLAG_BANK2_WRPRTERR            ((uint32_t)0x80000010)  /*!< FLASH BANK2 Write protected error flag */	// 存储区 2 写保护错误标志，向被保护的页写入时置 1

#define FLASH_FLAG_BANK1_BSY                 FLASH_FLAG_BSY       /*!< FLASH BANK1 Busy flag*/	// 存储区 1 忙标志，直接沿用通用的忙标志定义
#define FLASH_FLAG_BANK1_EOP                 FLASH_FLAG_EOP       /*!< FLASH BANK1 End of Operation flag */	// 存储区 1 操作结束标志，沿用通用的操作结束标志
#define FLASH_FLAG_BANK1_PGERR               FLASH_FLAG_PGERR     /*!< FLASH BANK1 Program error flag */	// 存储区 1 编程错误标志，沿用通用的编程错误标志
#define FLASH_FLAG_BANK1_WRPRTERR            FLASH_FLAG_WRPRTERR  /*!< FLASH BANK1 Write protected error flag */	// 存储区 1 写保护错误标志，沿用通用写保护错误标志

#define FLASH_FLAG_BSY                 ((uint32_t)0x00000001)  /*!< FLASH Busy flag */	// 忙标志，为 1 表示闪存正在写或擦，此时不能发新命令
#define FLASH_FLAG_EOP                 ((uint32_t)0x00000020)  /*!< FLASH End of Operation flag */	// 操作结束标志，为 1 表示上一次写或擦除已经完成
#define FLASH_FLAG_PGERR               ((uint32_t)0x00000004)  /*!< FLASH Program error flag */	// 编程错误标志，为 1 表示写入失败，多因没有先擦除
#define FLASH_FLAG_WRPRTERR            ((uint32_t)0x00000010)  /*!< FLASH Write protected error flag */	// 写保护错误标志，为 1 表示目标页被保护，写入被拒绝
#define FLASH_FLAG_OPTERR              ((uint32_t)0x00000001)  /*!< FLASH Option Byte error flag */	// 选项字节错误标志，为 1 表示选项字节装载或校验出错
 
#define IS_FLASH_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0x7FFFFFCA) == 0x00000000) && ((FLAG) != 0x00000000))	// 参数合法性检查宏，检查要清除的标志位是否合法且非零
#define IS_FLASH_GET_FLAG(FLAG)  (((FLAG) == FLASH_FLAG_BSY) || ((FLAG) == FLASH_FLAG_EOP) || /* 参数合法性检查宏，判断要查询的标志位是否合法 */ \
                                  ((FLAG) == FLASH_FLAG_PGERR) || ((FLAG) == FLASH_FLAG_WRPRTERR) || /* 继续判断，编程错误和写保护错误都属于允许的标志 */ \
                                  ((FLAG) == FLASH_FLAG_OPTERR)|| /* 继续判断，选项字节错误标志也算一个合法的标志 */ \
                                  ((FLAG) == FLASH_FLAG_BANK1_BSY) || ((FLAG) == FLASH_FLAG_BANK1_EOP) || /* 继续判断，存储区 1 的忙和操作结束标志也合法 */ \
                                  ((FLAG) == FLASH_FLAG_BANK1_PGERR) || ((FLAG) == FLASH_FLAG_BANK1_WRPRTERR) || /* 继续判断，存储区 1 的编程错误与写保护错误合法 */ \
                                  ((FLAG) == FLASH_FLAG_BANK2_BSY) || ((FLAG) == FLASH_FLAG_BANK2_EOP) || /* 继续判断，存储区 2 的忙和操作结束标志也合法 */ \
                                  ((FLAG) == FLASH_FLAG_BANK2_PGERR) || ((FLAG) == FLASH_FLAG_BANK2_WRPRTERR))	// 最后一个合法值，存储区 2 的编程错误和写保护错误
#else	// 若不是超大容量芯片，则改用下面这套单存储区定义
#define FLASH_FLAG_BSY                 ((uint32_t)0x00000001)  /*!< FLASH Busy flag */	// 忙标志，为 1 表示内部正在操作，软件要循环等待它清零
#define FLASH_FLAG_EOP                 ((uint32_t)0x00000020)  /*!< FLASH End of Operation flag */	// 操作结束标志，写完或擦除后由硬件自动置 1
#define FLASH_FLAG_PGERR               ((uint32_t)0x00000004)  /*!< FLASH Program error flag */	// 编程错误标志，只有先擦除过的单元才能正常写入
#define FLASH_FLAG_WRPRTERR            ((uint32_t)0x00000010)  /*!< FLASH Write protected error flag */	// 写保护错误标志，提示目标页在选项字节里已被保护
#define FLASH_FLAG_OPTERR              ((uint32_t)0x00000001)  /*!< FLASH Option Byte error flag */	// 选项字节错误标志，检查选项字节装载结果时使用

#define FLASH_FLAG_BANK1_BSY                 FLASH_FLAG_BSY       /*!< FLASH BANK1 Busy flag*/	// 存储区 1 忙标志，单存储区芯片直接等同通用的忙标志
#define FLASH_FLAG_BANK1_EOP                 FLASH_FLAG_EOP       /*!< FLASH BANK1 End of Operation flag */	// 存储区 1 操作结束标志，等同通用的操作结束标志
#define FLASH_FLAG_BANK1_PGERR               FLASH_FLAG_PGERR     /*!< FLASH BANK1 Program error flag */	// 存储区 1 编程错误标志，等同通用的编程错误标志
#define FLASH_FLAG_BANK1_WRPRTERR            FLASH_FLAG_WRPRTERR  /*!< FLASH BANK1 Write protected error flag */	// 存储区 1 写保护错误标志，等同通用写保护错误标志
 
#define IS_FLASH_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0xFFFFFFCA) == 0x00000000) && ((FLAG) != 0x00000000))	// 参数合法性检查宏，屏蔽非法位后为零并且参数不能为零
#define IS_FLASH_GET_FLAG(FLAG)  (((FLAG) == FLASH_FLAG_BSY) || ((FLAG) == FLASH_FLAG_EOP) || /* 参数合法性检查宏，判断要查询的标志是否在合法列表里 */ \
                                  ((FLAG) == FLASH_FLAG_PGERR) || ((FLAG) == FLASH_FLAG_WRPRTERR) || /* 继续判断，编程错误和写保护错误都属于合法标志 */ \
								  ((FLAG) == FLASH_FLAG_BANK1_BSY) || ((FLAG) == FLASH_FLAG_BANK1_EOP) || /* 继续判断，存储区 1 的忙和操作结束标志也合法 */ \
                                  ((FLAG) == FLASH_FLAG_BANK1_PGERR) || ((FLAG) == FLASH_FLAG_BANK1_WRPRTERR) || /* 继续判断，存储区 1 的编程错误与写保护错误合法 */ \
                                  ((FLAG) == FLASH_FLAG_OPTERR))	// 最后一个合法值，选项字节错误标志，判断到此处结束
#endif	// 结束标志位定义的条件编译，两块芯片此后代码相同

/**
  * @}
  */

/**
  * @}
  */

/** @defgroup FLASH_Exported_Macros  【译】对外公开的宏分组，本文件里这一组目前没有具体内容
  * @{
  */

/**
  * @}
  */

/** @defgroup FLASH_Exported_Functions  【译】对外公开的函数分组，下面列出全部可以调用的函数
  * @{
  */

/*------------ Functions used for all STM32F10x devices -----*/	// 以下函数所有 STM32F10x 芯片都能用，是最基本的操作
void FLASH_SetLatency(uint32_t FLASH_Latency);	// 设置闪存等待周期，参数取 0 到 2，主频越高取值越大
void FLASH_HalfCycleAccessCmd(uint32_t FLASH_HalfCycleAccess);	// 打开或关闭半周期访问，参数取使能或关闭两个宏之一
void FLASH_PrefetchBufferCmd(uint32_t FLASH_PrefetchBuffer);	// 打开或关闭预取缓冲区，一般上电后就打开以提高速度
void FLASH_Unlock(void);	// 解锁闪存，要依次往两个密钥寄存器写固定值才能改写
void FLASH_Lock(void);	// 锁定闪存，改完闪存后调用，防止误操作破坏程序区
FLASH_Status FLASH_ErasePage(uint32_t Page_Address);	// 擦除一页，参数是页内任意地址，擦完该页内容全变 1
FLASH_Status FLASH_EraseAllPages(void);	// 擦除全部页，相当于整片闪存恢复出厂状态，慎用
FLASH_Status FLASH_EraseOptionBytes(void);	// 擦除选项字节，只有在需要修改选项字节时才调用
FLASH_Status FLASH_ProgramWord(uint32_t Address, uint32_t Data);	// 按字写入 32 位数据，地址要 4 字节对齐且该处已擦除
FLASH_Status FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);	// 按半字写入 16 位数据，地址要 2 字节对齐，最常用
FLASH_Status FLASH_ProgramOptionByteData(uint32_t Address, uint8_t Data);	// 写选项字节的数据区，地址只能是规定的两个偶数地址
FLASH_Status FLASH_EnableWriteProtection(uint32_t FLASH_Pages);	// 使能写保护，参数是页掩码，可把多页对应的位或起来
FLASH_Status FLASH_ReadOutProtection(FunctionalState NewState);	// 设置读出保护，使能后调试器就读不出闪存里的程序
FLASH_Status FLASH_UserOptionByteConfig(uint16_t OB_IWDG, uint16_t OB_STOP, uint16_t OB_STDBY);	// 配置用户选项字节，一次设定看门狗来源和低功耗复位行为
uint32_t FLASH_GetUserOptionByte(void);	// 读回用户选项字节的值，用来判断当前看门狗等配置
uint32_t FLASH_GetWriteProtectionOptionByte(void);	// 读回写保护选项字节，每一位对应一组页的保护状态
FlagStatus FLASH_GetReadOutProtectionStatus(void);	// 查询读出保护是否已使能，返回置位或复位状态
FlagStatus FLASH_GetPrefetchBufferStatus(void);	// 查询预取缓冲区当前是打开还是关闭状态
void FLASH_ITConfig(uint32_t FLASH_IT, FunctionalState NewState);	// 使能或关闭闪存中断，参数是中断源和开关状态
FlagStatus FLASH_GetFlagStatus(uint32_t FLASH_FLAG);	// 查询指定标志位是置 1 还是清 0，常用于等待操作结束
void FLASH_ClearFlag(uint32_t FLASH_FLAG);	// 清除指定标志位，写 1 清零，处理完错误后要调用
FLASH_Status FLASH_GetStatus(void);	// 直接返回当前闪存状态，是忙还是成功或哪种错误
FLASH_Status FLASH_WaitForLastOperation(uint32_t Timeout);	// 等待上一次操作结束，参数是超时计数，超时则返回超时

/*------------ New function used for all STM32F10x devices -----*/	// 以下是新增函数，同样在所有 STM32F10x 芯片上都能用
void FLASH_UnlockBank1(void);	// 解锁存储区 1，作用与普通解锁相同，只是名字更明确
void FLASH_LockBank1(void);	// 锁定存储区 1，操作完成后调用可以保护程序区
FLASH_Status FLASH_EraseAllBank1Pages(void);	// 擦除存储区 1 的所有页，超大容量芯片只影响第一块
FLASH_Status FLASH_GetBank1Status(void);	// 返回存储区 1 的状态，用来判断上一次操作的结果
FLASH_Status FLASH_WaitForLastBank1Operation(uint32_t Timeout);	// 等待存储区 1 上一次操作结束，参数是超时计数值

#ifdef STM32F10X_XL	// 只有定义了超大容量芯片的宏，才编译下面的函数声明
/*---- New Functions used only with STM32F10x_XL density devices -----*/	// 以下函数仅超大容量芯片使用，用来操作第二块存储区
void FLASH_UnlockBank2(void);	// 解锁闪存第二存储区，写或擦除之前必须先解锁，否则硬件会拒绝操作
void FLASH_LockBank2(void);	// 锁定闪存第二存储区，操作完成后上锁可防止程序误改闪存中的内容
FLASH_Status FLASH_EraseAllBank2Pages(void);	// 擦除第二存储区所有页并返回状态，大容量产品才需要清空另一个存储区
FLASH_Status FLASH_GetBank2Status(void);	// 读取第二存储区当前状态，返回上次操作的结果以便判断是否执行成功
FLASH_Status FLASH_WaitForLastBank2Operation(uint32_t Timeout);	// 等待第二存储区上次操作结束，超时参数是循环次数，超时后返回超时状态
FLASH_Status FLASH_BootConfig(uint16_t FLASH_BOOT);	// 配置启动引脚与存储区的对应关系，参数取闪存启动配置相关的宏定义值
#endif	// 结束大容量产品专用函数的条件编译，容量较小的芯片不会声明这些函数

#ifdef __cplusplus	// 判断当前是否由 C 加加 编译器编译，以便后面的声明按 C 语言规则链接
}
#endif	// 结束 C 加加 兼容判断，普通 C 编译器会跳过上面用于配对的花括号

#endif /* __STM32F10x_FLASH_H */	// 结束头文件防重复包含判断，保证同一个头文件只被编译器展开一次
/**  【译】开始一段文档注释，用来标明前面那一大组函数说明到此已经结束
  * @}  【译】文档注释中的分组结束标记，表示上面那一层函数分组到此闭合
  */	// 结束这段文档注释，它与上面的起始标记成对出现以保证语法正确

/**  【译】再开启一段文档注释，用于对应文件末尾出现的多个分组结束标记
  * @}  【译】分组结束标记，闭合上一层文档分组，让说明文档的层次保持完整
  */	// 结束这段文档注释块，标记这一层文档分组已经正常收尾

/**  【译】开始最后一段文档注释，用于收尾最外层的那个分组结构
  * @}  【译】最外层分组的结束标记，把前面所有说明分组一并完整地闭合
  */	// 结束最后这段文档注释，注释语法到此完全配对没有遗漏

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权声明与文件结束标记，表示整个头文件的内容到此全部结束
