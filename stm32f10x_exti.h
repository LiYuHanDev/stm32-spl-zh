/**
  ******************************************************************************
  * @file    stm32f10x_exti.h  【译】文件标识行：说明本文件名为 stm32f10x_exti.h，是 EXTI 外部中断的头文件。
  * @author  MCD Application Team  【译】作者行：标明本文件由 ST 公司 MCD 应用团队编写，属官方标准库代码。
  * @version V3.5.0  【译】版本行：本库版本号为 V3.5.0，学习时注意与其他版本可能略有差异。
  * @date    11-March-2011  【译】日期行：发布于 2011 年 3 月 11 日，是 STM32F10x 标准外设库的经典版本。
  * @brief   This file contains all the functions prototypes for the EXTI firmware  【译】简要说明行：本文件包含 EXTI 外部中断固件库中全部函数的原型声明。
  *          library.  【译】承接上一行：说明这里是固件库函数原型所在之处，供用户工程调用。
  ******************************************************************************
  * @attention  【译】注意事项标记：提示下面紧跟着的是免责声明与版权信息，用户可了解。
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权标识行：声明本固件版权归 ST 公司所有，属法律条款的一部分。
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释分隔行：说明下面的宏用于防止本头文件被重复包含，避免重复定义。
#ifndef __STM32F10x_EXTI_H	// 条件编译判断：若未定义该宏则继续编译，保证头文件只被展开一次。
#define __STM32F10x_EXTI_H	// 定义头文件保护宏，与上一行的判断配对，形成只包含一次的机制。

#ifdef __cplusplus	// 判断是否由 C++ 编译器编译，以便让 C 语言函数能被 C++ 工程正确调用。
 extern "C" {	// C++ 环境下用 extern C 声明，告诉编译器按 C 语言规则生成函数名。
#endif	// 结束上面的 C++ 判断，C 编译器会跳过这一段，不影响正常编译。

/* Includes ------------------------------------------------------------------*/	// 注释分隔行：提示下面开始包含本库所依赖的其他头文件。
#include "stm32f10x.h"	// 包含主头文件，里面定义了寄存器结构体、数据类型和各类宏，必须先包含。

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组标记：把下面内容归入 STM32F10x 标准外设驱动这一文档分组。
  * @{
  */

/** @addtogroup EXTI  【译】分组标记：本节内容属于 EXTI 外部中断模块，方便按模块查阅文档。
  * @{
  */

/** @defgroup EXTI_Exported_Types  【译】分组标记：下面开始定义 EXTI 对外公开的类型，如枚举和结构体。
  * @{
  */

/** 
  * @brief  EXTI mode enumeration  【译】简要说明：定义一个枚举类型，用来选择 EXTI 工作在中断还是事件模式。
  */

typedef enum	// 开始定义 EXTI 模式枚举，枚举让模式取值有名字，比直接写数字更好读。
{
  EXTI_Mode_Interrupt = 0x00,	// 中断模式：取值为 0，触发后进入中断服务函数，由 CPU 执行用户代码。
  EXTI_Mode_Event = 0x04	// 事件模式：取值为 4，只产生事件脉冲去触发其他外设，不进入中断。
}EXTIMode_TypeDef;	// 结束枚举并取别名 EXTIMode_TypeDef，后面结构体成员就用这个类型。

#define IS_EXTI_MODE(MODE) (((MODE) == EXTI_Mode_Interrupt) || ((MODE) == EXTI_Mode_Event))	// 参数检查宏：判断传入的模式是否为上面两个合法值之一，否则报错定位。

/** 
  * @brief  EXTI Trigger enumeration  【译】简要说明：定义触发边沿枚举，用来选择上升沿、下降沿还是双边沿触发。
  */

typedef enum	// 开始定义 EXTI 触发边沿枚举，用于配置检测信号跳变极性的方式。
{
  EXTI_Trigger_Rising = 0x08,	// 上升沿触发：取值为 8，信号由低电平跳到高电平时产生中断请求。
  EXTI_Trigger_Falling = 0x0C,	// 下降沿触发：取值为 12，信号由高电平跳到低电平时产生中断请求。
  EXTI_Trigger_Rising_Falling = 0x10	// 双边沿触发：取值为 16，上升沿和下降沿都会触发，适合按键等场合。
}EXTITrigger_TypeDef;	// 结束枚举并取别名 EXTITrigger_TypeDef，供初始化结构体成员使用。

#define IS_EXTI_TRIGGER(TRIGGER) (((TRIGGER) == EXTI_Trigger_Rising) || /* 参数检查宏：判断触发边沿是否为三种合法取值之一，防止配错寄存器。 */ \
                                  ((TRIGGER) == EXTI_Trigger_Falling) || /* 参数检查的第二行：继续判断传入值是否等于下降沿触发这一合法选项。 */ \
                                  ((TRIGGER) == EXTI_Trigger_Rising_Falling))	// 参数检查的最后一行：再判断是否为双边沿触发，三者满足其一才通过。
/** 
  * @brief  EXTI Init Structure definition  【译】简要说明：定义初始化结构体，把配置参数打包后一次传给初始化函数。
  */

typedef struct	// 开始定义初始化结构体，四个成员依次描述线号、模式、边沿和使能状态。
{
  uint32_t EXTI_Line;               /*!< Specifies the EXTI lines to be enabled or disabled.  【译】成员一：指定要配置的 EXTI 线号，可用多条线按位组合成一个参数。
                                         This parameter can be any combination of @ref EXTI_Lines */	// 补充说明：该参数取值可参考 EXTI 线号定义，即 0 号线到 19 号线。
   
  EXTIMode_TypeDef EXTI_Mode;       /*!< Specifies the mode for the EXTI lines.  【译】成员二：指定这些线工作在中断模式还是事件模式，取模式枚举值。
                                         This parameter can be a value of @ref EXTIMode_TypeDef */	// 补充说明：该参数只能取模式枚举中的中断或事件这两个值之一。

  EXTITrigger_TypeDef EXTI_Trigger; /*!< Specifies the trigger signal active edge for the EXTI lines.  【译】成员三：指定触发信号的有效边沿，即上升沿、下降沿或双边沿。
                                         This parameter can be a value of @ref EXTIMode_TypeDef */	// 补充说明：该参数取触发枚举值，手册此处笔误写成了模式枚举。

  FunctionalState EXTI_LineCmd;     /*!< Specifies the new state of the selected EXTI lines.  【译】成员四：指定选中的 EXTI 线最终是打开还是关闭，即配置其新状态。
                                         This parameter can be set either to ENABLE or DISABLE */	// 补充说明：该参数只能填 ENABLE 打开或 DISABLE 关闭，不能填其他值。
}EXTI_InitTypeDef;	// 结束结构体并取别名 EXTI_InitTypeDef，初始化函数用它作参数类型。

/**
  * @}
  */

/** @defgroup EXTI_Exported_Constants  【译】分组标记：下面开始定义 EXTI 对外公开的常量，即各条线的位掩码。
  * @{
  */

/** @defgroup EXTI_Lines  【译】分组标记：下面集中列出 EXTI 全部线号对应的宏定义，共 0 到 19 号线。
  * @{
  */

#define EXTI_Line0       ((uint32_t)0x00001)  /*!< External interrupt line 0 */	// 外部中断线 0 的位掩码，最低位为 1，对应引脚 Px0 及部分内部信号。
#define EXTI_Line1       ((uint32_t)0x00002)  /*!< External interrupt line 1 */	// 外部中断线 1 的位掩码，值为 2，对应引脚 Px1 作为中断输入来源。
#define EXTI_Line2       ((uint32_t)0x00004)  /*!< External interrupt line 2 */	// 外部中断线 2 的位掩码，值为 4，对应引脚 Px2 作为中断输入来源。
#define EXTI_Line3       ((uint32_t)0x00008)  /*!< External interrupt line 3 */	// 外部中断线 3 的位掩码，值为 8，对应引脚 Px3 作为中断输入来源。
#define EXTI_Line4       ((uint32_t)0x00010)  /*!< External interrupt line 4 */	// 外部中断线 4 的位掩码，值为 16，对应引脚 Px4 作为中断输入来源。
#define EXTI_Line5       ((uint32_t)0x00020)  /*!< External interrupt line 5 */	// 外部中断线 5 的位掩码，值为 32，对应引脚 Px5 作为中断输入来源。
#define EXTI_Line6       ((uint32_t)0x00040)  /*!< External interrupt line 6 */	// 外部中断线 6 的位掩码，值为 64，对应引脚 Px6 作为中断输入来源。
#define EXTI_Line7       ((uint32_t)0x00080)  /*!< External interrupt line 7 */	// 外部中断线 7 的位掩码，值为 128，对应引脚 Px7 作为中断输入来源。
#define EXTI_Line8       ((uint32_t)0x00100)  /*!< External interrupt line 8 */	// 外部中断线 8 的位掩码，值为 256，对应引脚 Px8 作为中断输入来源。
#define EXTI_Line9       ((uint32_t)0x00200)  /*!< External interrupt line 9 */	// 外部中断线 9 的位掩码，值为 512，对应引脚 Px9，常用于按键唤醒。
#define EXTI_Line10      ((uint32_t)0x00400)  /*!< External interrupt line 10 */	// 外部中断线 10 的位掩码，值为 1024，对应引脚 Px10 作为中断来源。
#define EXTI_Line11      ((uint32_t)0x00800)  /*!< External interrupt line 11 */	// 外部中断线 11 的位掩码，值为 2048，对应引脚 Px11 作为中断来源。
#define EXTI_Line12      ((uint32_t)0x01000)  /*!< External interrupt line 12 */	// 外部中断线 12 的位掩码，值为 4096，对应引脚 Px12 作为中断来源。
#define EXTI_Line13      ((uint32_t)0x02000)  /*!< External interrupt line 13 */	// 外部中断线 13 的位掩码，值为 8192，对应引脚 Px13 作为中断来源。
#define EXTI_Line14      ((uint32_t)0x04000)  /*!< External interrupt line 14 */	// 外部中断线 14 的位掩码，值为 16384，对应引脚 Px14 作为中断来源。
#define EXTI_Line15      ((uint32_t)0x08000)  /*!< External interrupt line 15 */	// 外部中断线 15 的位掩码，值为 32768，对应引脚 Px15 作为中断来源。
#define EXTI_Line16      ((uint32_t)0x10000)  /*!< External interrupt line 16 Connected to the PVD Output */	// 外部中断线 16，接内部电源电压检测器输出，用于监测供电电压跌落。
#define EXTI_Line17      ((uint32_t)0x20000)  /*!< External interrupt line 17 Connected to the RTC Alarm event */	// 外部中断线 17，接 RTC 实时时钟的闹钟事件，可用于定时唤醒芯片。
#define EXTI_Line18      ((uint32_t)0x40000)  /*!< External interrupt line 18 Connected to the USB Device/USB OTG FS  【译】外部中断线 18 说明的第一行：它接 USB 设备的唤醒事件信号。
                                                   Wakeup from suspend event */	// 承接上一行：说明 18 号线用于 USB 从挂起状态唤醒，属内部信号线。
#define EXTI_Line19      ((uint32_t)0x80000)  /*!< External interrupt line 19 Connected to the Ethernet Wakeup event */	// 外部中断线 19，接以太网唤醒事件，仅带以太网外设的型号才可用。
                                          
#define IS_EXTI_LINE(LINE) ((((LINE) & (uint32_t)0xFFF00000) == 0x00) && ((LINE) != (uint16_t)0x00))	// 参数检查宏：高 12 位必须为 0 且线号非 0，保证传入的是合法位掩码。
#define IS_GET_EXTI_LINE(LINE) (((LINE) == EXTI_Line0) || ((LINE) == EXTI_Line1) || /* 参数检查的第一行：判断传入值是否恰好等于 0 号线，只能单独取一条线。 */ \
                            ((LINE) == EXTI_Line2) || ((LINE) == EXTI_Line3) || /* 参数检查的续行：判断是否等于 2 号线或 3 号线，查询标志时用来校验。 */ \
                            ((LINE) == EXTI_Line4) || ((LINE) == EXTI_Line5) || /* 参数检查的续行：判断是否等于 4 号线或 5 号线，防止传入非法线号。 */ \
                            ((LINE) == EXTI_Line6) || ((LINE) == EXTI_Line7) || /* 参数检查的续行：判断是否等于 6 号线或 7 号线，保证查询参数合法。 */ \
                            ((LINE) == EXTI_Line8) || ((LINE) == EXTI_Line9) || /* 参数检查的续行：判断是否等于 8 号线或 9 号线，继续核对线号取值。 */ \
                            ((LINE) == EXTI_Line10) || ((LINE) == EXTI_Line11) || /* 参数检查的续行：判断是否等于 10 号线或 11 号线，逐一排除错误取值。 */ \
                            ((LINE) == EXTI_Line12) || ((LINE) == EXTI_Line13) || /* 参数检查的续行：判断是否等于 12 号线或 13 号线，检查仍在继续。 */ \
                            ((LINE) == EXTI_Line14) || ((LINE) == EXTI_Line15) || /* 参数检查的续行：判断是否等于 14 号线或 15 号线，即普通引脚线。 */ \
                            ((LINE) == EXTI_Line16) || ((LINE) == EXTI_Line17) || /* 参数检查的续行：判断是否等于 16 号线或 17 号线，即内部信号线。 */ \
                            ((LINE) == EXTI_Line18) || ((LINE) == EXTI_Line19))	// 参数检查的最后一行：判断是否为 18 号或 19 号线，全不匹配则报错。

                    
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup EXTI_Exported_Macros  【译】分组标记：下面开始是 EXTI 对外公开的宏，本模块中该部分为空。
  * @{
  */

/**
  * @}
  */

/** @defgroup EXTI_Exported_Functions  【译】分组标记：下面开始列出 EXTI 对外公开的函数声明，即用户可调的接口。
  * @{
  */

void EXTI_DeInit(void);	// 函数声明：把 EXTI 全部配置恢复为复位后的默认值，重新配置前常先调用。
void EXTI_Init(EXTI_InitTypeDef* EXTI_InitStruct);	// 函数声明：按传入的结构体一次性配置线号、模式、触发边沿和开关状态。
void EXTI_StructInit(EXTI_InitTypeDef* EXTI_InitStruct);	// 函数声明：给初始化结构体各成员填入默认值，避免用到未初始化的随机值。
void EXTI_GenerateSWInterrupt(uint32_t EXTI_Line);	// 函数声明：用软件方式触发指定线产生中断，用于调试或纯软件事件模拟。
FlagStatus EXTI_GetFlagStatus(uint32_t EXTI_Line);	// 函数声明：读取指定线的标志位状态，返回置位或复位，判断事件是否发生。
void EXTI_ClearFlag(uint32_t EXTI_Line);	// 函数声明：清除指定线的标志位，处理完一次事件后必须调用，否则反复进入。
ITStatus EXTI_GetITStatus(uint32_t EXTI_Line);	// 函数声明：读取指定线的中断状态，会同时检查中断掩码位是否已使能。
void EXTI_ClearITPendingBit(uint32_t EXTI_Line);	// 函数声明：清除指定线的中断挂起位，中断服务函数末尾要清除以免重复响应。

#ifdef __cplusplus	// 再次判断是否处于 C++ 编译环境，与前面的声明配对，以结束链接约定。
}
#endif	// 结束前面的 C++ 条件编译块，C 编译器直接跳过这一小段内容。

#endif /* __STM32F10x_EXTI_H */	// 结束头文件保护判断，与开头的宏配对，防止本文件被重复包含。
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束行：再次声明 2011 年 ST 公司版权，并标记本文件到此结束。
