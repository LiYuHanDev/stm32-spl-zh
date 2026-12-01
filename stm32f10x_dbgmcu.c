/**  【译】文件注释块从这里开始，下面用 Doxygen 格式描述本文件的基本信息
  ******************************************************************************
  * @file    stm32f10x_dbgmcu.c  【译】本文件名称为 stm32f10x_dbgmcu.c，是调试单元 DBGMCU 的驱动源文件
  * @author  MCD Application Team  【译】@author 表示作者是 MCD 应用团队，即 ST 官方固件库的编写小组
  * @version V3.5.0  【译】@version 表示版本号 V3.5.0，对应 STM32F10x 标准外设库第三点五版
  * @date    11-March-2011  【译】@date 表示发布日期为 2011 年 3 月 11 日，用来区分不同版本
  * @brief   This file provides all the DBGMCU firmware functions.  【译】@brief 是内容摘要，说明本文件提供 DBGMCU 的全部固件函数
  ******************************************************************************
  * @attention  【译】@attention 是注意事项标签，其后紧跟的是法律免责声明与版权信息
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
  */	// 文件头部注释块到此结束，后面才是真正的 C 代码

/* Includes ------------------------------------------------------------------*/	// 包含头文件的分区标题，提示下面开始列出本文件所需的头文件
#include "stm32f10x_dbgmcu.h"	// 包含 DBGMCU 的头文件，取得寄存器定义与函数声明才能编译通过

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】注释分组开始，把本文件归入 STM32F10x 标准外设驱动这一大类
  * @{  【译】分组起始标记，表示后续代码都属于上面这个驱动大组
  */	// 大组注释块结束标记，分组标签写完后即闭合

/** @defgroup DBGMCU  【译】定义 DBGMCU 分组，说明本组是调试单元的驱动模块
  * @brief DBGMCU driver modules  【译】@brief 是分组摘要，指明本组内容就是 DBGMCU 调试驱动模块
  * @{  【译】分组起始标记，表示后面的内容属于 DBGMCU 驱动模块
  */	// 模块分组注释结束，分组内容就从这里往下展开

/** @defgroup DBGMCU_Private_TypesDefinitions  【译】定义私有类型分组，本文件没有自定义类型所以为空
  * @{  【译】分组起始标记，此处开始私有类型定义区
  */	// 私有类型分组注释结束，该区内确实没有内容

/**  【译】开始一个空注释块，用来闭合上面的私有类型分组
  * @}  【译】分组结束标记，表示私有类型分组到此关闭
  */	// 空注释块结束，私有类型分组正式关闭

/** @defgroup DBGMCU_Private_Defines  【译】定义私有宏分组，下面会给出只在文件内部使用的宏
  * @{  【译】分组起始标记，此处开始私有宏定义区
  */	// 私有宏分组注释结束，紧接着写真正的宏定义

#define IDCODE_DEVID_MASK    ((uint32_t)0x00000FFF)	// 定义设备编号掩码，取低十二位表示芯片型号，便于按位与取出
/**  【译】开始一个空注释块，用于闭合上面的私有宏分组
  * @}  【译】分组结束标记，表示私有宏分组到此关闭
  */	// 空注释块结束，私有宏定义区正式关闭

/** @defgroup DBGMCU_Private_Macros  【译】定义私有宏函数分组，本文件没有宏函数所以为空
  * @{  【译】分组起始标记，此处开始私有宏函数区
  */	// 私有宏函数分组注释结束，该区内没有内容

/**  【译】开始一个空注释块，用来闭合上面的私有宏函数分组
  * @}  【译】分组结束标记，表示私有宏函数分组到此关闭
  */	// 空注释块结束，私有宏函数区正式关闭

/** @defgroup DBGMCU_Private_Variables  【译】定义私有变量分组，本文件没有文件级变量所以为空
  * @{  【译】分组起始标记，此处开始私有变量区
  */	// 私有变量分组注释结束，该区内没有内容

/**  【译】开始一个空注释块，用来闭合上面的私有变量分组
  * @}  【译】分组结束标记，表示私有变量分组到此关闭
  */	// 空注释块结束，私有变量区正式关闭

/** @defgroup DBGMCU_Private_FunctionPrototypes  【译】定义私有函数声明分组，本文件没有静态函数声明所以为空
  * @{  【译】分组起始标记，此处开始私有函数声明区
  */	// 私有函数声明分组注释结束，该区内没有内容

/**  【译】开始一个空注释块，用来闭合上面的私有函数声明分组
  * @}  【译】分组结束标记，表示私有函数声明分组到此关闭
  */	// 空注释块结束，私有函数声明区正式关闭

/** @defgroup DBGMCU_Private_Functions  【译】定义私有函数分组，本文件真正实现的函数都在这个区里
  * @{  【译】分组起始标记，此处开始私有函数实现区
  */	// 私有函数分组注释结束，下面开始写函数代码

/**  【译】开始写函数注释块，下面逐行说明返回值含义
  * @brief  Returns the device revision identifier.  【译】@brief 是函数摘要：返回芯片的版本号，即修订版本标识
  * @param  None  【译】@param 说明参数为无，本函数不需要传入任何参数
  * @retval Device revision identifier  【译】@retval 说明返回值是设备版本标识，由寄存器高十六位得到
  */	// 函数注释块到此结束，紧接着就是函数定义
uint32_t DBGMCU_GetREVID(void)	// 定义获取版本号的函数，无参数，返回三十二位无符号整数
{
   return(DBGMCU->IDCODE >> 16);	// 把 IDCODE 寄存器右移十六位得到版本号，高位即修订标识
}

/**  【译】开始写函数注释块，下面说明第二个函数的返回值含义
  * @brief  Returns the device identifier.  【译】@brief 是函数摘要：返回芯片的设备标识，即型号代码
  * @param  None  【译】@param 说明参数为无，本函数同样不需要传入参数
  * @retval Device identifier  【译】@retval 说明返回值是设备标识，由寄存器低位掩码得到
  */	// 函数注释块到此结束，后面紧跟函数定义
uint32_t DBGMCU_GetDEVID(void)	// 定义获取设备标识的函数，无参数，返回三十二位无符号整数
{
   return(DBGMCU->IDCODE & IDCODE_DEVID_MASK);	// 用掩码取出 IDCODE 的低十二位，得到芯片型号对应的编号
}

/**  【译】开始写函数注释块，下面说明配置调试行为的这个函数
  * @brief  Configures the specified peripheral and low power mode behavior  【译】@brief 是摘要：配置指定外设和低功耗模式在调试时的行为
  *   when the MCU under Debug mode.  【译】补充摘要的适用范围，即内核处于调试模式时这些外设如何动作
  * @param  DBGMCU_Periph: specifies the peripheral and low power mode.  【译】@param 说明第一个参数用来指定外设与低功耗模式
  *   This parameter can be any combination of the following values:  【译】说明该参数可取下表任意多个值的组合，用按位或连接
  *     @arg DBGMCU_SLEEP: Keep debugger connection during SLEEP mode  【译】@arg DBGMCU_SLEEP：睡眠模式下保持调试器连接不断开
  *     @arg DBGMCU_STOP: Keep debugger connection during STOP mode  【译】@arg DBGMCU_STOP：停止模式下保持调试器连接不断开
  *     @arg DBGMCU_STANDBY: Keep debugger connection during STANDBY mode  【译】@arg DBGMCU_STANDBY：待机模式下保持调试器连接不断开
  *     @arg DBGMCU_IWDG_STOP: Debug IWDG stopped when Core is halted  【译】@arg DBGMCU_IWDG_STOP：内核暂停时独立看门狗计数也暂停
  *     @arg DBGMCU_WWDG_STOP: Debug WWDG stopped when Core is halted  【译】@arg DBGMCU_WWDG_STOP：内核暂停时窗口看门狗计数也暂停
  *     @arg DBGMCU_TIM1_STOP: TIM1 counter stopped when Core is halted  【译】@arg DBGMCU_TIM1_STOP：内核暂停时定时器一停止计数，便于查看状态
  *     @arg DBGMCU_TIM2_STOP: TIM2 counter stopped when Core is halted  【译】@arg DBGMCU_TIM2_STOP：内核暂停时定时器二停止计数，便于查看状态
  *     @arg DBGMCU_TIM3_STOP: TIM3 counter stopped when Core is halted  【译】@arg DBGMCU_TIM3_STOP：内核暂停时定时器三停止计数，便于查看状态
  *     @arg DBGMCU_TIM4_STOP: TIM4 counter stopped when Core is halted  【译】@arg DBGMCU_TIM4_STOP：内核暂停时定时器四停止计数，便于查看状态
  *     @arg DBGMCU_CAN1_STOP: Debug CAN2 stopped when Core is halted  【译】@arg DBGMCU_CAN1_STOP：内核暂停时控制器局域网一停止工作
  *     @arg DBGMCU_I2C1_SMBUS_TIMEOUT: I2C1 SMBUS timeout mode stopped when Core is halted  【译】@arg DBGMCU_I2C1_SMBUS_TIMEOUT：内核暂停时集成电路总线一超时停止
  *     @arg DBGMCU_I2C2_SMBUS_TIMEOUT: I2C2 SMBUS timeout mode stopped when Core is halted  【译】@arg DBGMCU_I2C2_SMBUS_TIMEOUT：内核暂停时集成电路总线二超时停止
  *     @arg DBGMCU_TIM5_STOP: TIM5 counter stopped when Core is halted  【译】@arg DBGMCU_TIM5_STOP：内核暂停时定时器五停止计数，便于查看状态
  *     @arg DBGMCU_TIM6_STOP: TIM6 counter stopped when Core is halted  【译】@arg DBGMCU_TIM6_STOP：内核暂停时定时器六停止计数，便于查看状态
  *     @arg DBGMCU_TIM7_STOP: TIM7 counter stopped when Core is halted  【译】@arg DBGMCU_TIM7_STOP：内核暂停时定时器七停止计数，便于查看状态
  *     @arg DBGMCU_TIM8_STOP: TIM8 counter stopped when Core is halted  【译】@arg DBGMCU_TIM8_STOP：内核暂停时定时器八停止计数，便于查看状态
  *     @arg DBGMCU_CAN2_STOP: Debug CAN2 stopped when Core is halted  【译】@arg DBGMCU_CAN2_STOP：内核暂停时控制器局域网二停止工作
  *     @arg DBGMCU_TIM15_STOP: TIM15 counter stopped when Core is halted  【译】@arg DBGMCU_TIM15_STOP：内核暂停时定时器十五停止计数，便于观察
  *     @arg DBGMCU_TIM16_STOP: TIM16 counter stopped when Core is halted  【译】@arg DBGMCU_TIM16_STOP：内核暂停时定时器十六停止计数，便于观察
  *     @arg DBGMCU_TIM17_STOP: TIM17 counter stopped when Core is halted  【译】@arg DBGMCU_TIM17_STOP：内核暂停时定时器十七停止计数，便于观察
  *     @arg DBGMCU_TIM9_STOP: TIM9 counter stopped when Core is halted  【译】@arg DBGMCU_TIM9_STOP：内核暂停时定时器九停止计数，便于查看状态
  *     @arg DBGMCU_TIM10_STOP: TIM10 counter stopped when Core is halted  【译】@arg DBGMCU_TIM10_STOP：内核暂停时定时器十停止计数，便于查看状态
  *     @arg DBGMCU_TIM11_STOP: TIM11 counter stopped when Core is halted  【译】@arg DBGMCU_TIM11_STOP：内核暂停时定时器十一停止计数，便于观察
  *     @arg DBGMCU_TIM12_STOP: TIM12 counter stopped when Core is halted  【译】@arg DBGMCU_TIM12_STOP：内核暂停时定时器十二停止计数，便于观察
  *     @arg DBGMCU_TIM13_STOP: TIM13 counter stopped when Core is halted  【译】@arg DBGMCU_TIM13_STOP：内核暂停时定时器十三停止计数，便于观察
  *     @arg DBGMCU_TIM14_STOP: TIM14 counter stopped when Core is halted  【译】@arg DBGMCU_TIM14_STOP：内核暂停时定时器十四停止计数，便于观察
  * @param  NewState: new state of the specified peripheral in Debug mode.  【译】@param 第二个参数是调试模式下指定外设要设置的新状态
  *   This parameter can be: ENABLE or DISABLE.  【译】说明该参数只能取使能或禁止两种值，不能取其他数字
  * @retval None  【译】@retval 说明本函数没有返回值，只改寄存器
  */	// 函数注释块结束，下面开始写函数的具体实现
void DBGMCU_Config(uint32_t DBGMCU_Periph, FunctionalState NewState)	// 定义配置函数，第一个参数为外设掩码，第二个为状态
{
  /* Check the parameters */	// 英文注释提醒下面两行用来检查传入参数是否合法
  assert_param(IS_DBGMCU_PERIPH(DBGMCU_Periph));	// 用 assert_param 参数合法性检查宏确认外设掩码是允许的位组合
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用 assert_param 参数合法性检查宏确认状态值只能是使能或禁止

  if (NewState != DISABLE)	// 判断新状态是否不等于禁止，即用户要求使能该调试功能
  {
    DBGMCU->CR |= DBGMCU_Periph;	// 把掩码对应位置一，使能该外设或低功耗模式的调试行为
  }
  else	// 否则说明用户要求禁止，走下面的清除分支
  {
    DBGMCU->CR &= ~DBGMCU_Periph;	// 把掩码取反再与寄存器相与，将对应位清零以关闭该功能
  }
}

/**  【译】开始一个空注释块，用来闭合私有函数分组
  * @}  【译】分组结束标记，表示私有函数分组到此关闭
  */	// 空注释块结束，私有函数区正式关闭

/**  【译】开始第二个空注释块，用来闭合 DBGMCU 模块分组
  * @}  【译】模块分组结束标记，DBGMCU 驱动模块到此关闭
  */	// 空注释块结束，DBGMCU 模块分组到此全部关闭

/**  【译】开始第三个空注释块，用来闭合标准外设驱动大组
  * @}  【译】大组结束标记，标准外设驱动大组到此关闭
  */	// 空注释块结束，本组所有分组层次全部闭合

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记与版权行，表示本文件内容到此结束
