/**  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  ******************************************************************************  【译】注释框的分隔星号线，只起美化作用，不影响编译结果
  * @file    stm32f10x_dbgmcu.h  【译】@file 文件名声明，指出本文件是 DBGMCU 调试库的头文件
  * @author  MCD Application Team  【译】@author 作者声明，MCD 应用团队即 ST 官方固件库的编写小组
  * @version V3.5.0  【译】@version 版本号声明，V3.5.0 是这个标准外设库的发布版本
  * @date    11-March-2011  【译】@date 日期声明，表示该版本固件库发布于 2011 年 3 月 11 日
  * @brief   This file contains all the functions prototypes for the DBGMCU  【译】@brief 内容简介，说明本文件包含调试模块固件库的全部函数原型
  *          firmware library.  【译】接上一行的简介，本文件就是 DBGMCU 调试库的函数声明集合
  ******************************************************************************  【译】注释框分隔线，下面开始注意事项段落
  * @attention  【译】@attention 注意事项标记，提醒使用者注意下面的免责条款
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】注释框分隔线，表示文件头部说明到此结束
  */	// 文件头部注释块的结束标记，后面开始真正的代码

/* Define to prevent recursive inclusion -------------------------------------*/	// 防止头文件被重复包含的说明，下面用宏开关来实现
#ifndef __STM32F10x_DBGMCU_H	// 如果该保护宏还没有被定义，就继续向下编译
#define __STM32F10x_DBGMCU_H	// 定义头文件保护宏，第二次包含时条件不成立会跳过内容

#ifdef __cplusplus	// 判断当前是否由 C++ 编译器编译，以便决定链接方式
 extern "C" {	// 在 C++ 环境下按 C 语言规则链接，防止函数名被改名
#endif	// 结束上面 C++ 链接方式的条件编译，恢复普通声明

/* Includes ------------------------------------------------------------------*/	// 包含其他头文件的分组说明，为下面引入主头文件做准备
#include "stm32f10x.h"	// 引入芯片主头文件，其中定义了寄存器地址和基本数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】开始一个文档分组，标明内容属于标准外设驱动库
  * @{  【译】展开上面这个文档分组，属于 Doxygen 文档标记语法
  */

/** @addtogroup DBGMCU  【译】开始一个文档分组，本组专门介绍 DBGMCU 调试模块
  * @{  【译】展开 DBGMCU 文档分组，后面内容都归入这一组
  */

/** @defgroup DBGMCU_Exported_Types  【译】开始导出数据类型分组，但本文件没有定义任何结构体
  * @{  【译】展开这个数据类型分组，只用于文档组织
  */

/**  【译】类型分组的注释块开始，可见本文件没有结构体类型
  * @}  【译】关闭导出数据类型分组，属于 Doxygen 文档标记
  */	// 这段 Doxygen 注释块到此结束，后面是常量定义

/** @defgroup DBGMCU_Exported_Constants  【译】开始导出常量分组，下面都是调试配置用的位掩码宏
  * @{  【译】展开常量分组，之后的宏定义都属于这一组
  */

#define DBGMCU_SLEEP                 ((uint32_t)0x00000001)	// 睡眠模式调试位，置 1 后内核睡眠时调试器仍能访问
#define DBGMCU_STOP                  ((uint32_t)0x00000002)	// 停止模式调试位，置 1 后芯片停振仍保留调试时钟
#define DBGMCU_STANDBY               ((uint32_t)0x00000004)	// 待机模式调试位，置 1 后待机时也能调试，代价是功耗高
#define DBGMCU_IWDG_STOP             ((uint32_t)0x00000100)	// 独立看门狗停止位，置 1 后调试暂停时看门狗计数暂停
#define DBGMCU_WWDG_STOP             ((uint32_t)0x00000200)	// 窗口看门狗停止位，置 1 后调试暂停时看门狗计数暂停
#define DBGMCU_TIM1_STOP             ((uint32_t)0x00000400)	// 定时器 1 停止位，置 1 后调试暂停时定时器 1 停止计数
#define DBGMCU_TIM2_STOP             ((uint32_t)0x00000800)	// 定时器 2 停止位，置 1 后调试暂停时定时器 2 停止计数
#define DBGMCU_TIM3_STOP             ((uint32_t)0x00001000)	// 定时器 3 停止位，置 1 后调试暂停时定时器 3 停止计数
#define DBGMCU_TIM4_STOP             ((uint32_t)0x00002000)	// 定时器 4 停止位，置 1 后调试暂停时定时器 4 停止计数
#define DBGMCU_CAN1_STOP             ((uint32_t)0x00004000)	// 控制器局域网 1 停止位，置 1 后调试暂停时停止发送报文
#define DBGMCU_I2C1_SMBUS_TIMEOUT    ((uint32_t)0x00008000)	// 集成电路总线 1 的 SMBUS 超时位，置 1 后调试暂停时冻结超时
#define DBGMCU_I2C2_SMBUS_TIMEOUT    ((uint32_t)0x00010000)	// 集成电路总线 2 的 SMBUS 超时位，置 1 后调试暂停时冻结超时
#define DBGMCU_TIM8_STOP             ((uint32_t)0x00020000)	// 定时器 8 停止位，置 1 后调试暂停时定时器 8 停止计数
#define DBGMCU_TIM5_STOP             ((uint32_t)0x00040000)	// 定时器 5 停止位，置 1 后调试暂停时定时器 5 停止计数
#define DBGMCU_TIM6_STOP             ((uint32_t)0x00080000)	// 定时器 6 停止位，置 1 后调试暂停时定时器 6 停止计数
#define DBGMCU_TIM7_STOP             ((uint32_t)0x00100000)	// 定时器 7 停止位，置 1 后调试暂停时定时器 7 停止计数
#define DBGMCU_CAN2_STOP             ((uint32_t)0x00200000)	// 控制器局域网 2 停止位，置 1 后调试暂停时停止发送报文
#define DBGMCU_TIM15_STOP            ((uint32_t)0x00400000)	// 定时器 15 停止位，置 1 后调试暂停时定时器 15 停止计数
#define DBGMCU_TIM16_STOP            ((uint32_t)0x00800000)	// 定时器 16 停止位，置 1 后调试暂停时定时器 16 停止计数
#define DBGMCU_TIM17_STOP            ((uint32_t)0x01000000)	// 定时器 17 停止位，置 1 后调试暂停时定时器 17 停止计数
#define DBGMCU_TIM12_STOP            ((uint32_t)0x02000000)	// 定时器 12 停止位，置 1 后调试暂停时定时器 12 停止计数
#define DBGMCU_TIM13_STOP            ((uint32_t)0x04000000)	// 定时器 13 停止位，置 1 后调试暂停时定时器 13 停止计数
#define DBGMCU_TIM14_STOP            ((uint32_t)0x08000000)	// 定时器 14 停止位，置 1 后调试暂停时定时器 14 停止计数
#define DBGMCU_TIM9_STOP             ((uint32_t)0x10000000)	// 定时器 9 停止位，置 1 后调试暂停时定时器 9 停止计数
#define DBGMCU_TIM10_STOP            ((uint32_t)0x20000000)	// 定时器 10 停止位，置 1 后调试暂停时定时器 10 停止计数
#define DBGMCU_TIM11_STOP            ((uint32_t)0x40000000)	// 定时器 11 停止位，置 1 后调试暂停时定时器 11 停止计数
                                              
#define IS_DBGMCU_PERIPH(PERIPH) ((((PERIPH) & 0x800000F8) == 0x00) && ((PERIPH) != 0x00))	// 参数合法性检查宏，先屏蔽保留位再看其余位，并排除传入 0
/**  【译】常量分组的注释块开始，准备关闭上面的宏定义分组
  * @}  【译】关闭导出常量分组，说明宏定义部分结束
  */	// 这段注释块到此结束，常量定义部分完毕

/** @defgroup DBGMCU_Exported_Macros  【译】开始导出宏分组，本文件没有定义额外的宏
  * @{  【译】展开这个导出宏分组，只用于文档分类组织
  */

/**  【译】宏分组的注释块开始，本组内容暂时为空
  * @}  【译】关闭导出宏分组，说明宏部分没有内容
  */	// 这段注释块到此结束，后面是函数声明

/** @defgroup DBGMCU_Exported_Functions  【译】开始导出函数分组，下面是三个函数的声明
  * @{  【译】展开函数分组，之后声明的函数都属于这一组
  */

uint32_t DBGMCU_GetREVID(void);	// 读取芯片修订号，返回 32 位版本标识用于区分不同批次
uint32_t DBGMCU_GetDEVID(void);	// 读取器件编号，返回 32 位设备标识用于识别具体型号
void DBGMCU_Config(uint32_t DBGMCU_Periph, FunctionalState NewState);	// 配置调试时外设是否停止，参数取上面某个宏和开启或关闭状态

#ifdef __cplusplus	// 判断是否 C++ 编译环境，准备结束前面的链接声明
}	// C++ 环境下在这里闭合前面打开的链接大括号
#endif	// 结束 C++ 链接方式的条件编译，此处文件声明部分完毕

#endif /* __STM32F10x_DBGMCU_H */	// 头文件保护宏到此结束，保证本文件只被包含一次
/**  【译】注释块开始，用来关闭下面几个文档分组
  * @}  【译】关闭导出函数分组，说明函数声明部分结束
  */	// 这段注释块到此结束，函数分组已全部关闭

/**  【译】注释块开始，准备关闭下面的 DBGMCU 文档分组
  * @}  【译】关闭 DBGMCU 文档分组，本模块的说明到此结束
  */	// 这段注释块到此结束，DBGMCU 分组关闭完毕

/**  【译】注释块开始，准备关闭最外层的驱动库分组
  * @}  【译】关闭标准外设驱动库分组，整个头文件内容结束
  */	// 这段注释块到此结束，所有文档分组均已关闭

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权声明与文件结束标记，表示本文件内容到此完毕
