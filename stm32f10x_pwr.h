/**
  ******************************************************************************
  * @file    stm32f10x_pwr.h  【译】标明本文件名称为 stm32f10x_pwr.h，它是 PWR 电源控制的外设驱动头文件。
  * @author  MCD Application Team  【译】标明作者为 ST 官方 MCD 应用团队，说明代码由芯片厂商提供而非个人编写。
  * @version V3.5.0  【译】标明库版本号为 V3.5.0，用它可以核对教程与例程是否与代码配套。
  * @date    11-March-2011  【译】标明发布日期为 2011 年 3 月 11 日，属于官方较早发布的稳定版本。
  * @brief   This file contains all the functions prototypes for the PWR firmware  【译】本句说明本文件包含 PWR 电源控制固件库全部函数的声明，供用户程序调用。
  *          library.  【译】承接上一行，说明这些函数声明都属于 PWR 电源控制固件库这一模块。
  ******************************************************************************
  * @attention  【译】下面是注意事项标题，其后内容提醒用户阅读法律声明与使用限制。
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 写这段说明是为了提醒，下面用宏来防止本头文件被重复包含两次。
#ifndef __STM32F10x_PWR_H	// 如果没有定义过这个宏，编译器就继续读下面的内容，否则跳过整段。
#define __STM32F10x_PWR_H	// 在这里定义这个宏作为已包含标记，第二次包含时条件判断就不成立了。

#ifdef __cplusplus	// 如果当前使用 C++ 编译器，就先做这个判断，再按 C++ 规则处理声明。
 extern "C" {	// 用 extern 加 C 的方式告诉 C++ 编译器按 C 规则链接函数，避免名字被改写。
#endif	// 结束上面针对 C++ 编译器的条件判断，用 C 语言编译时这里不起作用。

/* Includes ------------------------------------------------------------------*/	// 下面是包含其他头文件的区域，这些文件提供基本类型与寄存器定义。
#include "stm32f10x.h"	// 包含芯片总头文件，其中定义了寄存器地址、数据类型与参数合法性检查宏。

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把本文件归入标准外设驱动大组，便于生成文档时按模块分类浏览。
  * @{
  */

/** @addtogroup PWR  【译】把后面的内容归入 PWR 电源控制组，表示这些函数和宏都属于电源模块。
  * @{
  */ 

/** @defgroup PWR_Exported_Types  【译】下面这一组是 PWR 对外导出的类型定义，本文件实际没有定义任何类型。
  * @{
  */ 

/**
  * @}
  */ 

/** @defgroup PWR_Exported_Constants  【译】下面这一组是 PWR 对外导出的常量与宏定义，包括电平、状态和标志位。
  * @{
  */ 

/** @defgroup PVD_detection_level  【译】下面这一组是 PVD 电压监测的检测电平选项，共八档，从 2.2 伏到 2.9 伏。
  * @{
  */ 

#define PWR_PVDLevel_2V2          ((uint32_t)0x00000000)	// 定义 PVD 检测门限为 2.2 伏，数值 0 表示寄存器对应位段取 000。
#define PWR_PVDLevel_2V3          ((uint32_t)0x00000020)	// 定义 PVD 检测门限为 2.3 伏，数值 0x20 使寄存器位段变成 001。
#define PWR_PVDLevel_2V4          ((uint32_t)0x00000040)	// 定义 PVD 检测门限为 2.4 伏，每升高 0.1 伏编码就加一档。
#define PWR_PVDLevel_2V5          ((uint32_t)0x00000060)	// 定义 PVD 检测门限为 2.5 伏，编号 011 写入电源控制寄存器对应位段。
#define PWR_PVDLevel_2V6          ((uint32_t)0x00000080)	// 定义 PVD 检测门限为 2.6 伏，编译器会把它转换成无符号整型常量。
#define PWR_PVDLevel_2V7          ((uint32_t)0x000000A0)	// 定义 PVD 检测门限为 2.7 伏，对应寄存器位段编码 101。
#define PWR_PVDLevel_2V8          ((uint32_t)0x000000C0)	// 定义 PVD 检测门限为 2.8 伏，供电跌到该值以下时可触发中断或复位。
#define PWR_PVDLevel_2V9          ((uint32_t)0x000000E0)	// 定义 PVD 检测门限为 2.9 伏，是八档中最高的检测电压。
#define IS_PWR_PVD_LEVEL(LEVEL) (((LEVEL) == PWR_PVDLevel_2V2) || ((LEVEL) == PWR_PVDLevel_2V3)|| /* 这是参数检查宏，判断传入的 PVD 电平是否等于八档中的一个合法值。 */ \
                                 ((LEVEL) == PWR_PVDLevel_2V4) || ((LEVEL) == PWR_PVDLevel_2V5)|| /* 宏体继续，把 2.4 伏与 2.5 伏两档也纳入合法性判断范围。 */ \
                                 ((LEVEL) == PWR_PVDLevel_2V6) || ((LEVEL) == PWR_PVDLevel_2V7)|| /* 宏体继续，把 2.6 伏与 2.7 伏两档也纳入合法性判断范围。 */ \
                                 ((LEVEL) == PWR_PVDLevel_2V8) || ((LEVEL) == PWR_PVDLevel_2V9))	// 宏体结尾，加入 2.8 伏与 2.9 伏两档后整体判断结束，非法值将触发断言。
/**
  * @}
  */

/** @defgroup Regulator_state_is_STOP_mode  【译】下面这一组说明 STOP 模式下内部稳压器的状态，用来选择省电程度。
  * @{
  */

#define PWR_Regulator_ON          ((uint32_t)0x00000000)	// 定义稳压器正常工作状态，数值 0 表示进入 STOP 时保持稳压器供电。
#define PWR_Regulator_LowPower    ((uint32_t)0x00000001)	// 定义稳压器低功耗状态，功耗更低但退出 STOP 后唤醒时间更长。
#define IS_PWR_REGULATOR(REGULATOR) (((REGULATOR) == PWR_Regulator_ON) || /* 参数检查宏，判断传入的稳压器状态是否只有正常与低功耗这两种。 */ \
                                     ((REGULATOR) == PWR_Regulator_LowPower))	// 宏体继续，检查是否等于低功耗那一项，两项都满足才算合法参数。
/**
  * @}
  */

/** @defgroup STOP_mode_entry  【译】下面这一组定义进入 STOP 模式的方式，决定用哪种指令触发休眠。
  * @{
  */

#define PWR_STOPEntry_WFI         ((uint8_t)0x01)	// 用等待中断指令进入 STOP 模式，任何中断都能把芯片唤醒。
#define PWR_STOPEntry_WFE         ((uint8_t)0x02)	// 用等待事件指令进入 STOP 模式，事件唤醒更快但不进入中断服务程序。
#define IS_PWR_STOP_ENTRY(ENTRY) (((ENTRY) == PWR_STOPEntry_WFI) || ((ENTRY) == PWR_STOPEntry_WFE))	// 参数检查宏，判断进入 STOP 的方式是否为等待中断或等待事件。
 
/**
  * @}
  */

/** @defgroup PWR_Flag  【译】下面这一组是 PWR 的状态标志定义，供查询与清除函数使用。
  * @{
  */

#define PWR_FLAG_WU               ((uint32_t)0x00000001)	// 定义唤醒标志，芯片从待机模式被唤醒后该位会置一，可用来判断唤醒源。
#define PWR_FLAG_SB               ((uint32_t)0x00000002)	// 定义待机标志，表示芯片曾经进入过待机模式，常用于判断复位原因。
#define PWR_FLAG_PVDO             ((uint32_t)0x00000004)	// 定义 PVD 输出标志，该位为一说明当前供电电压低于设定的门限。
#define IS_PWR_GET_FLAG(FLAG) (((FLAG) == PWR_FLAG_WU) || ((FLAG) == PWR_FLAG_SB) || /* 参数检查宏，判断查询的标志是否为唤醒、待机或 PVD 三者之一。 */ \
                               ((FLAG) == PWR_FLAG_PVDO))	// 宏体继续，检查是否等于 PVD 输出标志，三项都匹配才算合法参数。

#define IS_PWR_CLEAR_FLAG(FLAG) (((FLAG) == PWR_FLAG_WU) || ((FLAG) == PWR_FLAG_SB))	// 参数检查宏，清除标志时只允许唤醒与待机两项，PVD 标志只读不能清。
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup PWR_Exported_Macros  【译】下面这一组是 PWR 对外导出的宏，本文件里没有定义任何宏。
  * @{
  */

/**
  * @}
  */

/** @defgroup PWR_Exported_Functions  【译】下面这一组是 PWR 对外导出的函数声明，用户程序可直接调用这些函数。
  * @{
  */

void PWR_DeInit(void);	// 函数声明，把 PWR 外设的全部寄存器恢复为复位后的默认值。
void PWR_BackupAccessCmd(FunctionalState NewState);	// 函数声明，使能或关闭备份区域写访问，改 RTC 与 BKP 前必须先打开。
void PWR_PVDCmd(FunctionalState NewState);	// 函数声明，使能或关闭可编程电压监测器 PVD，用于低压检测报警。
void PWR_PVDLevelConfig(uint32_t PWR_PVDLevel);	// 函数声明，设置 PVD 的检测门限电压，取值用上面八档电平宏。
void PWR_WakeUpPinCmd(FunctionalState NewState);	// 函数声明，使能或关闭唤醒引脚功能，让外部引脚电平变化唤醒芯片。
void PWR_EnterSTOPMode(uint32_t PWR_Regulator, uint8_t PWR_STOPEntry);	// 函数声明，进入 STOP 模式，参数分别是稳压器状态和进入方式。
void PWR_EnterSTANDBYMode(void);	// 函数声明，进入待机模式，功耗最低但唤醒后相当于一次复位。
FlagStatus PWR_GetFlagStatus(uint32_t PWR_FLAG);	// 函数声明，读取 PWR 指定标志位的当前状态，返回置位或复位。
void PWR_ClearFlag(uint32_t PWR_FLAG);	// 函数声明，清除 PWR 指定标志位，只能清除唤醒与待机这两个标志。

#ifdef __cplusplus	// 再次判断是否为 C++ 编译，用右大括号结束前面的链接声明块。
}	// 结束 extern C 声明块，使 C++ 编译器恢复正常的名字处理方式。
#endif	// 结束 C++ 条件编译判断，用 C 语言编译时这两行不会参与编译。

#endif /* __STM32F10x_PWR_H */	// 结束防止重复包含的条件判断，后面是文件结尾的版权与注释余留。
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件最后一行，标明版权归 ST 公司所有并表示文件到此结束。
