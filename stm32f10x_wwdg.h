/**  【译】文件头说明注释块开始，整段用来介绍本文件的作用与版本信息
  ******************************************************************************  【译】装饰性分隔线，只用于美化注释排版，没有任何代码含义
  * @file    stm32f10x_wwdg.h  【译】@file 标明文件名，说明这是窗口看门狗 WWDG 的头文件
  * @author  MCD Application Team  【译】@author 标注编写者，本文件由 ST 公司 MCD 应用团队负责
  * @version V3.5.0  【译】@version 版本号 V3.5.0，表示属于标准外设库第三点五版
  * @date    11-March-2011  【译】@date 发布日期为 2011 年 3 月 11 日，可用于判断库的新旧
  * @brief   This file contains all the functions prototypes for the WWDG firmware  【译】@brief 简要说明，本文件集中存放 WWDG 库函数的原型声明
  *          library.  【译】接上一行说明，这些原型都放在窗口看门狗固件库文件里
  ******************************************************************************  【译】装饰性分隔线，把文件说明与下面的注意事项隔开，无实际含义
  * @attention  【译】@attention 注意事项标记，提示下面是一段法律免责声明
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】免责声明段落的分隔装饰线，随后结束整段文件头注释
  */

/* Define to prevent recursive inclusion -------------------------------------*/	// 防重复包含说明，用条件编译保证本头文件只被展开一次
#ifndef __STM32F10x_WWDG_H	// 如果没有定义过这个宏，才编译下面内容，防止重复包含
#define __STM32F10x_WWDG_H	// 定义该宏作为已包含标记，第二次包含时会整段跳过

#ifdef __cplusplus	// 如果当前是 C++ 编译器，就按 C 规则处理函数名，避免链接出错
 extern "C" {	// 以 C 语言链接方式声明下面的函数，供 C++ 工程正确调用
#endif	// 结束上面的 C++ 条件判断，纯 C 编译器直接跳过这一支

/* Includes ------------------------------------------------------------------*/	// 包含头文件的分段说明，下面引入本工程需要的总头文件
#include "stm32f10x.h"	// 引入芯片总头文件，其中定义了寄存器地址与基本数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记，把本文件归入标准外设驱动大组，仅用于生成帮助文档
  * @{  【译】大组开始标记，表示后面内容都属于标准外设驱动
  */

/** @addtogroup WWDG  【译】文档分组标记，把窗口看门狗 WWDG 单独列成一个分组
  * @{  【译】WWDG 分组开始，后面的常量与函数都属于看门狗模块
  */ 

/** @defgroup WWDG_Exported_Types  【译】类型分组标记，本意是存放对外公开的类型定义
  * @{  【译】类型分组开始标记，但本模块没有自定义类型
  */ 
  
/**
  * @}  【译】类型分组结束标记，上面这一段实际是空的
  */ 

/** @defgroup WWDG_Exported_Constants  【译】常量分组标记，下面列出窗口看门狗用到的全部常量
  * @{  【译】常量分组开始，后面是分频系数与参数检查宏
  */ 
  
/** @defgroup WWDG_Prescaler  【译】分频系数分组标记，说明下面几个宏是 WWDG 的预分频值
  * @{  【译】分频系数分组开始，四个宏分别对应不同的分频比
  */ 
  
#define WWDG_Prescaler_1    ((uint32_t)0x00000000)	// 预分频系数取 1，即不再分频，往配置寄存器写入 0x00
#define WWDG_Prescaler_2    ((uint32_t)0x00000080)	// 预分频系数取 2，计数时钟变慢一半，喂狗周期可延长一倍
#define WWDG_Prescaler_4    ((uint32_t)0x00000100)	// 预分频系数取 4，计数更慢，适合需要较长超时时间的场合
#define WWDG_Prescaler_8    ((uint32_t)0x00000180)	// 预分频系数取 8，超时时间最长，喂狗间隔可放宽到八倍
#define IS_WWDG_PRESCALER(PRESCALER) (((PRESCALER) == WWDG_Prescaler_1) || /* 参数合法性检查宏开始，判断分频值是否等于第一种取值 */ \
                                      ((PRESCALER) == WWDG_Prescaler_2) || /* 继续判断分频值是否等于 2，任一条成立即视为合法 */ \
                                      ((PRESCALER) == WWDG_Prescaler_4) || /* 继续判断分频值是否等于 4，用逻辑或把几种取值串起来 */ \
                                      ((PRESCALER) == WWDG_Prescaler_8))	// 判断分频值是否等于 8，四条都不满足就说明参数非法
#define IS_WWDG_WINDOW_VALUE(VALUE) ((VALUE) <= 0x7F)	// 参数合法性检查，窗口值必须不大于 0x7F，否则超出七位
#define IS_WWDG_COUNTER(COUNTER) (((COUNTER) >= 0x40) && ((COUNTER) <= 0x7F))	// 参数合法性检查，计数值必须在 0x40 到 0x7F 之间，否则立即复位

/**
  * @}  【译】分频常量分组结束标记，本段常量定义到此为止
  */ 

/**
  * @}  【译】常量总分组结束标记，所有对外常量都已列完
  */ 

/** @defgroup WWDG_Exported_Macros  【译】宏定义分组标记，本意存放对外公开的宏
  * @{  【译】宏分组开始标记，但下面并没有定义任何宏
  */ 
/**
  * @}  【译】宏分组结束标记，这一段实际是空的
  */ 

/** @defgroup WWDG_Exported_Functions  【译】函数分组标记，下面列出窗口看门狗对外提供的全部函数
  * @{  【译】函数分组开始，后面每一行都是一个库函数原型
  */ 
  
void WWDG_DeInit(void);	// 复位 WWDG 外设，把配置寄存器恢复默认值，相当于重新初始化一次
void WWDG_SetPrescaler(uint32_t WWDG_Prescaler);	// 设置预分频系数，参数填四个预分频宏之一，决定计数时钟快慢
void WWDG_SetWindowValue(uint8_t WindowValue);	// 设置窗口值，参数取 0 到 0x7F，计数值高于它时喂狗会引发复位
void WWDG_EnableIT(void);	// 使能提前唤醒中断，计数值减到 0x40 时产生中断，可在复位前补救
void WWDG_SetCounter(uint8_t Counter);	// 重装计数值，也就是喂狗一次，参数必须取 0x40 到 0x7F 之间
void WWDG_Enable(uint8_t Counter);	// 启动看门狗并装入初值，参数为 0x40 到 0x7F，一调用就开始计时
FlagStatus WWDG_GetFlagStatus(void);	// 读取提前唤醒标志，返回置位或复位状态，用于判断是否快复位
void WWDG_ClearFlag(void);	// 清除提前唤醒标志位，喂狗或处理完中断后要调用它

#ifdef __cplusplus	// 再次判断是否为 C++ 编译器，为收尾的链接声明做准备
}
#endif	// 结束 C++ 条件判断，普通 C 编译器不会编译这一支

#endif /* __STM32F10x_WWDG_H */	// 头文件防重复包含的条件判断到此结束，与开头的宏名对应

/**
  * @}  【译】WWDG 文档分组结束，本模块的全部内容到此为止
  */ 

/**
  * @}  【译】标准外设驱动大组结束标记，下面不再属于该组
  */ 

/**
  * @}  【译】文件头注释的最终分组结束标记，表示全文说明结束
  */ 

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权行，标明 2011 年 ST 公司版权所有，同时表示文件结束
