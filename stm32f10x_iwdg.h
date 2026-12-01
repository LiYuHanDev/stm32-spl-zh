/**  【译】文件从这里开始一段文档注释，用来描述整个头文件的用途
  ******************************************************************************  【译】注释边框用的星号装饰行，只为美观，不含任何代码含义
  * @file    stm32f10x_iwdg.h  【译】文件名：独立看门狗 IWDG 的头文件，声明常量与函数原型
  * @author  MCD Application Team  【译】作者：MCD 应用团队，即 ST 公司负责编写标准库的部门
  * @version V3.5.0  【译】版本号 V3.5.0，对应 STM32F10x 标准外设库三点五版
  * @date    11-March-2011  【译】发布日期 2011 年 3 月 11 日，说明这是较早的官方版本
  * @brief   This file contains all the functions prototypes for the IWDG  【译】简介：本文件包含 IWDG 固件库全部函数原型，供用户调用
  *          firmware library.  【译】上一行简介的后半句：这里指独立看门狗固件库的函数原型
  ******************************************************************************  【译】注释边框装饰行，仅用于分隔，不含代码含义
  * @attention  【译】注意事项：下面是一段法律免责声明，阅读时可快速跳过
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权信息：2011 年 ST 半导体公司保留所有权利
  ******************************************************************************  【译】注释边框装饰行，仅用于分隔内容，不含代码含义
  */	// 文件头这段文档注释到此结束，下面开始预处理指令

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释：下面的宏用来防止本头文件被重复包含
#ifndef __STM32F10x_IWDG_H	// 如果没有定义过该宏，说明本文件还没被包含过，继续往下编译
#define __STM32F10x_IWDG_H	// 定义包含标志宏，第二次包含时条件不成立，内容被跳过

#ifdef __cplusplus	// 如果是 C++ 编译器，则按 C 语言的规则处理下面的函数
 extern "C" {	// 告诉 C++ 编译器按 C 规则链接，保证函数名不被改动
#endif	// C++ 专用处理到此结束，纯 C 编译时这几行不产生代码

/* Includes ------------------------------------------------------------------*/	// 注释：下面开始包含本文件需要用到的其他头文件
#include "stm32f10x.h"	// 包含芯片总头文件，里面定义了寄存器地址和数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组：把本文件归入标准外设库驱动这一大类
  * @{  【译】开始上述文档分组，供生成的帮助文档使用
  */

/** @addtogroup IWDG  【译】文档分组：本文件内容都属于独立看门狗 IWDG 模块
  * @{  【译】开始独立看门狗模块的文档分组，后面都是它的内容
  */

/** @defgroup IWDG_Exported_Types  【译】常量分组：IWDG 对外提供的类型定义，本文件里为空
  * @{  【译】开始类型定义分组，这里没有结构体，实际为空
  */

/**  【译】下面关闭类型分组，IWDG 的接口只用基本数据类型
  * @}
  */

/** @defgroup IWDG_Exported_Constants  【译】常量分组：IWDG 对外提供的全部宏常量从这里开始
  * @{  【译】开始常量分组，下面依次是写保护、分频、标志位取值
  */

/** @defgroup IWDG_WriteAccess  【译】写访问分组：控制是否允许修改看门狗的预分频和重装值
  * @{  【译】开始写访问分组，合法取值都在下面两个宏里
  */

#define IWDG_WriteAccess_Enable     ((uint16_t)0x5555)	// 写使能：向关键字寄存器写 0x5555 后才可改分频与重装值
#define IWDG_WriteAccess_Disable    ((uint16_t)0x0000)	// 写禁止：写 0x0000 关闭写保护，防止误改关键参数
#define IS_IWDG_WRITE_ACCESS(ACCESS) (((ACCESS) == IWDG_WriteAccess_Enable) || /* 参数检查宏：判断传入的写访问参数是否为规定的两个值之一 */ \
                                      ((ACCESS) == IWDG_WriteAccess_Disable))	// 上一行检查宏的后半段，与写禁止值比较，防止传错参数
/**
  * @}
  */

/** @defgroup IWDG_prescaler  【译】预分频分组：决定看门狗计数时钟的分频系数，影响溢出时间
  * @{
  */

#define IWDG_Prescaler_4            ((uint8_t)0x00)	// 4 分频：看门狗计数时钟为 10 千赫兹，溢出时间最短
#define IWDG_Prescaler_8            ((uint8_t)0x01)	// 8 分频：计数时钟 5 千赫兹，溢出时间约为 4 分频的两倍
#define IWDG_Prescaler_16           ((uint8_t)0x02)	// 16 分频：计数时钟 2.5 千赫兹，适合喂狗间隔较长的场合
#define IWDG_Prescaler_32           ((uint8_t)0x03)	// 32 分频：计数时钟 1.25 千赫兹，溢出时间进一步加长
#define IWDG_Prescaler_64           ((uint8_t)0x04)	// 64 分频：计数时钟约 625 赫兹，适合低功耗慢速喂狗
#define IWDG_Prescaler_128          ((uint8_t)0x05)	// 128 分频：计数时钟约 312 赫兹，溢出时间可达数十秒
#define IWDG_Prescaler_256          ((uint8_t)0x06)	// 256 分频：最大分频，配合最大重装值得到最长溢出时间
#define IS_IWDG_PRESCALER(PRESCALER) (((PRESCALER) == IWDG_Prescaler_4)  || /* 参数检查宏：确认分频系数只能是 4 到 256 之间的七种取值 */ \
                                      ((PRESCALER) == IWDG_Prescaler_8)  || /* 检查宏的一部分：判断分频系数是否等于 8，行末续行标记接下行 */ \
                                      ((PRESCALER) == IWDG_Prescaler_16) || /* 检查宏的一部分：判断分频系数是否等于 16，行末续行标记接下行 */ \
                                      ((PRESCALER) == IWDG_Prescaler_32) || /* 检查宏的一部分：判断分频系数是否等于 32，行末续行标记接下行 */ \
                                      ((PRESCALER) == IWDG_Prescaler_64) || /* 检查宏的一部分：判断分频系数是否等于 64，行末续行标记接下行 */ \
                                      ((PRESCALER) == IWDG_Prescaler_128)|| /* 检查宏的一部分：判断分频系数是否等于 128，行末续行标记接下行 */ \
                                      ((PRESCALER) == IWDG_Prescaler_256))	// 检查宏的最后一段：判断是否等于 256，至此七种取值全部列出
/**
  * @}
  */

/** @defgroup IWDG_Flag  【译】状态标志分组：用于查询预分频和重装值是否正在更新
  * @{
  */

#define IWDG_FLAG_PVU               ((uint16_t)0x0001)	// 预分频更新标志：该位为 1 表示预分频值正在同步，不能改
#define IWDG_FLAG_RVU               ((uint16_t)0x0002)	// 重装值更新标志：该位为 1 表示重装值正在同步，稍后再写
#define IS_IWDG_FLAG(FLAG) (((FLAG) == IWDG_FLAG_PVU) || ((FLAG) == IWDG_FLAG_RVU))	// 参数检查宏：确认查询的标志只能是预分频或重装值标志
#define IS_IWDG_RELOAD(RELOAD) ((RELOAD) <= 0xFFF)	// 参数检查宏：重装值不能超过 4095，因为计数寄存器只有 12 位
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup IWDG_Exported_Macros  【译】宏定义分组：本模块没有提供额外的宏，此分组为空
  * @{
  */

/**
  * @}
  */

/** @defgroup IWDG_Exported_Functions  【译】函数分组：下面列出 IWDG 对外提供的函数原型，共六个
  * @{
  */

void IWDG_WriteAccessCmd(uint16_t IWDG_WriteAccess);	// 函数声明：使能或关闭写访问，用于保护分频和重装值不被乱改
void IWDG_SetPrescaler(uint8_t IWDG_Prescaler);	// 函数声明：设置预分频系数，参数取 4 到 256 七个宏之一
void IWDG_SetReload(uint16_t Reload);	// 函数声明：设置重装值，取值 0 到 4095，决定溢出时间长短
void IWDG_ReloadCounter(void);	// 函数声明：喂狗，把计数器重新装入重装值，防止芯片复位
void IWDG_Enable(void);	// 函数声明：启动独立看门狗，使能后一旦停止喂狗就会复位
FlagStatus IWDG_GetFlagStatus(uint16_t IWDG_FLAG);	// 函数声明：查询更新标志，返回置位或复位，用于判断能否写参数

#ifdef __cplusplus	// 如果是 C++ 编译环境，下面要闭合前面打开的外部 C 声明块
}
#endif	// C++ 专用声明块结束，纯 C 编译时这一行不产生代码

#endif /* __STM32F10x_IWDG_H */	// 包含守卫结束，整个头文件的内容到此为止，防止重复包含
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记：2011 年 ST 半导体公司版权所有，本文件到此结束
