/**
  ******************************************************************************
  * @file    stm32f10x_cec.h  【译】指明本文件名为 stm32f10x_cec.h，是 CEC 外设的标准库头文件
  * @author  MCD Application Team  【译】作者是 MCD 应用团队，也就是 ST 官方固件库的编写者
  * @version V3.5.0  【译】版本号 V3.5.0，本工程用的标准库版本，不同版本接口略有差异
  * @date    11-March-2011  【译】发布日期为 2011 年 3 月 11 日，说明这是较老的库版本
  * @brief   This file contains all the functions prototypes for the CEC firmware  【译】简述：本文件给出 CEC 固件库全部函数的声明原型
  *          library.  【译】承上一行，句末的库字说明这些原型都属于 CEC 库
  ******************************************************************************
  * @attention  【译】注意事项：下面开始 ST 公司的法律免责声明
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 防止头文件被重复包含的宏定义，避免重复声明引发报错
#ifndef __STM32F10x_CEC_H	// 若未定义该宏则继续编译，这是防重复包含的第一道判断
#define __STM32F10x_CEC_H	// 定义同名宏，首次包含后即置位，再次包含时整段被跳过

#ifdef __cplusplus	// 若在 C++ 环境中编译则进入下面分支，用于兼容 C++
 extern "C" {	// 按 C 语言方式链接，防止 C++ 名字改编导致链接失败
#endif	// 结束上面的 C++ 兼容判断，回到普通 C 编译流程

/* Includes ------------------------------------------------------------------*/	// 包含头文件段落开始，下面引入芯片寄存器总头文件
#include "stm32f10x.h"	// 引入总头文件，其中定义了寄存器结构体与基本数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记：把本文件归入 STM32F10x 标准外设驱动组
  * @{  【译】标记该文档分组开始，其下内容都属于上面的驱动组
  */

/** @addtogroup CEC  【译】文档分组标记：把本文件归入 CEC 消费电子控制模块组
  * @{  【译】标记 CEC 分组开始，其下都是 CEC 相关的声明
  */
  

/** @defgroup CEC_Exported_Types  【译】定义导出类型分组，下面给出供用户使用的结构体类型
  * @{  【译】标记该导出类型分组开始，其下为结构体定义
  */
   
/** 
  * @brief  CEC Init structure definition  【译】简述：CEC 初始化结构体的定义，用于配置位时序与位周期
  */ 
typedef struct	// 用 typedef 定义结构体类型，便于后面直接使用类型别名
{
  uint16_t CEC_BitTimingMode; /*!< Configures the CEC Bit Timing Error Mode.  【译】配置 CEC 位时序错误模式，取值见下面的位时序模式宏
                               This parameter can be a value of @ref CEC_BitTiming_Mode */	// 说明该成员只能取位时序模式宏中的一个值
  uint16_t CEC_BitPeriodMode; /*!< Configures the CEC Bit Period Error Mode.  【译】配置 CEC 位周期错误模式，决定位周期容差的大小
                               This parameter can be a value of @ref CEC_BitPeriod_Mode */	// 说明该成员只能取位周期模式宏中的一个值
}CEC_InitTypeDef;	// 结构体类型别名为 CEC_InitTypeDef，初始化时用它声明变量

/**
  * @}
  */

/** @defgroup CEC_Exported_Constants  【译】定义导出常量分组，下面给出各宏常量的具体取值
  * @{  【译】标记常量分组开始，以下均为宏定义常量
  */ 
  
/** @defgroup CEC_BitTiming_Mode  【译】位时序错误模式子分组，列出可选的两档模式
  * @{  【译】标记位时序模式子分组开始，下面两个宏只能选其一
  */ 
#define CEC_BitTimingStdMode                    ((uint16_t)0x00) /*!< Bit timing error Standard Mode */	// 位时序标准模式，取 0 表示按标准容差判断位时序错误
#define CEC_BitTimingErrFreeMode                CEC_CFGR_BTEM   /*!< Bit timing error Free Mode */	// 位时序免错模式，置位配置寄存器 BTEM 位以放宽时序要求

#define IS_CEC_BIT_TIMING_ERROR_MODE(MODE) (((MODE) == CEC_BitTimingStdMode) || /* 参数合法性检查宏，判断传入的模式值是否属于上面两种 */ \
                                            ((MODE) == CEC_BitTimingErrFreeMode))	// 与上一行合起来完成判断，不相等时参数合法性检查报错
/**
  * @}
  */

/** @defgroup CEC_BitPeriod_Mode  【译】位周期错误模式子分组，列出可选的两档模式
  * @{  【译】标记位周期模式子分组开始，下面两个宏只能选其一
  */ 
#define CEC_BitPeriodStdMode                    ((uint16_t)0x00) /*!< Bit period error Standard Mode */	// 位周期标准模式，取 0 表示按标准容差判断位周期错误
#define CEC_BitPeriodFlexibleMode                CEC_CFGR_BPEM   /*!< Bit period error Flexible Mode */	// 位周期灵活模式，置位配置寄存器 BPEM 位以放宽周期要求

#define IS_CEC_BIT_PERIOD_ERROR_MODE(MODE) (((MODE) == CEC_BitPeriodStdMode) || /* 参数合法性检查宏，判断位周期模式的取值是否合法 */ \
                                            ((MODE) == CEC_BitPeriodFlexibleMode))	// 与上一行合起来判断，两值之一才放行，否则检查报错
/**
  * @}
  */ 


/** @defgroup CEC_interrupts_definition  【译】中断定义分组，列出 CEC 可用的四种中断源
  * @{  【译】标记中断定义分组开始，下面为各中断源宏
  */ 
#define CEC_IT_TERR                              CEC_CSR_TERR	// 发送错误中断，发送器出错时置位并可按需产生中断
#define CEC_IT_TBTRF                             CEC_CSR_TBTRF	// 发送缓冲传输完成中断，发送寄存器已空时触发
#define CEC_IT_RERR                              CEC_CSR_RERR	// 接收错误中断，接收器检测到错误时触发
#define CEC_IT_RBTF                              CEC_CSR_RBTF	// 接收缓冲传输完成中断，收到一个字节后触发
#define IS_CEC_GET_IT(IT) (((IT) == CEC_IT_TERR) || ((IT) == CEC_IT_TBTRF) || /* 参数合法性检查宏，判断查询的中断源是否为四种之一 */ \
                           ((IT) == CEC_IT_RERR) || ((IT) == CEC_IT_RBTF))	// 接上一行完成四项比较，任一项成立即通过检查
/**
  * @}
  */ 


/** @defgroup CEC_Own_Address  【译】自身地址分组，定义本机 CEC 从机地址的检查规则
  * @{  【译】标记自身地址分组开始，下面给出地址范围检查
  */ 
#define IS_CEC_ADDRESS(ADDRESS) ((ADDRESS) < 0x10)	// 参数合法性检查，CEC 地址只有四位，必须小于 16
/**
  * @}
  */ 

/** @defgroup CEC_Prescaler  【译】预分频分组，定义分频系数的合理取值范围
  * @{  【译】标记预分频分组开始，下面为范围检查宏
  */ 
#define IS_CEC_PRESCALER(PRESCALER) ((PRESCALER) <= 0x3FFF)	// 参数合法性检查，分频系数最多 14 位，不得超出上限

/**
  * @}
  */

/** @defgroup CEC_flags_definition  【译】标志位定义分组，列出状态寄存器中的各个标志
  * @{  【译】标记标志位分组开始，下面按寄存器分类列出
  */
   
/** 
  * @brief  ESR register flags  【译】简述：错误状态寄存器 ESR 中的标志位集合
  */ 
#define CEC_FLAG_BTE                            ((uint32_t)0x10010000)	// 位时序错误标志，高位指明 ESR 寄存器，低位指明具体位
#define CEC_FLAG_BPE                            ((uint32_t)0x10020000)	// 位周期错误标志，高位指向 ESR 寄存器中对应的位
#define CEC_FLAG_RBTFE                          ((uint32_t)0x10040000)	// 接收缓冲传输完成标志，表示已收到一个完整字节
#define CEC_FLAG_SBE                            ((uint32_t)0x10080000)	// 起始位错误标志，检测到起始位异常时置位
#define CEC_FLAG_ACKE                           ((uint32_t)0x10100000)	// 应答错误标志，未收到预期的应答时置位
#define CEC_FLAG_LINE                           ((uint32_t)0x10200000)	// 总线电平异常标志，线路长时间处于错误电平
#define CEC_FLAG_TBTFE                          ((uint32_t)0x10400000)	// 发送缓冲传输完成标志，表示发送寄存器已空

/** 
  * @brief  CSR register flags  【译】简述：控制和状态寄存器 CSR 中的各个标志位
  */ 
#define CEC_FLAG_TEOM                           ((uint32_t)0x00000002)	// 发送结束标志，本机发出的报文已全部发送完毕
#define CEC_FLAG_TERR                           ((uint32_t)0x00000004)	// 发送错误标志，发送过程出错时置位，需软件清零
#define CEC_FLAG_TBTRF                          ((uint32_t)0x00000008)	// 发送缓冲传输完成标志，可写入下一个待发字节
#define CEC_FLAG_RSOM                           ((uint32_t)0x00000010)	// 接收开始标志，检测到报文起始位时置位
#define CEC_FLAG_REOM                           ((uint32_t)0x00000020)	// 接收结束标志，一帧报文接收完毕时置位
#define CEC_FLAG_RERR                           ((uint32_t)0x00000040)	// 接收错误标志，接收过程出错时置位
#define CEC_FLAG_RBTF                           ((uint32_t)0x00000080)	// 接收缓冲满标志，表示已收到数据等待软件读出

#define IS_CEC_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0xFFFFFF03) == 0x00) && ((FLAG) != 0x00))	// 参数合法性检查，待清除的标志须落在 CSR 有效位内且非零
                               
#define IS_CEC_GET_FLAG(FLAG) (((FLAG) == CEC_FLAG_BTE) || ((FLAG) == CEC_FLAG_BPE) || /* 参数合法性检查，判断读取的标志是否属于已定义标志 */ \
                               ((FLAG) == CEC_FLAG_RBTFE) || ((FLAG)== CEC_FLAG_SBE) || /* 继续与接收缓冲完成标志比较，相等即通过检查 */ \
                               ((FLAG) == CEC_FLAG_ACKE) || ((FLAG) == CEC_FLAG_LINE) || /* 继续比较应答错误与总线电平异常两个标志 */ \
                               ((FLAG) == CEC_FLAG_TBTFE) || ((FLAG) == CEC_FLAG_TEOM) || /* 继续比较发送缓冲完成标志与发送结束标志 */ \
                               ((FLAG) == CEC_FLAG_TERR) || ((FLAG) == CEC_FLAG_TBTRF) || /* 继续比较发送错误与发送缓冲传输完成标志 */ \
                               ((FLAG) == CEC_FLAG_RSOM) || ((FLAG) == CEC_FLAG_REOM) || /* 继续比较接收开始与接收结束两个标志 */ \
                               ((FLAG) == CEC_FLAG_RERR) || ((FLAG) == CEC_FLAG_RBTF))	// 最后比较接收错误与接收缓冲满标志，都不等则报错

/**
  * @}
  */ 

/**
  * @}
  */ 

/** @defgroup CEC_Exported_Macros  【译】导出宏分组，但本文件中并没有定义可用的宏
  * @{  【译】标记导出宏分组开始，此组内容为空
  */
 
/**
  * @}
  */

/** @defgroup CEC_Exported_Functions  【译】导出函数分组，下面列出可供用户调用的函数
  * @{  【译】标记导出函数分组开始，下面为函数声明
  */ 
void CEC_DeInit(void);	// 将 CEC 外设所有寄存器恢复默认值，便于重新初始化
void CEC_Init(CEC_InitTypeDef* CEC_InitStruct);	// 按传入结构体的参数初始化 CEC，调用前须先填好结构体
void CEC_Cmd(FunctionalState NewState);	// 使能或失能 CEC 外设，参数由 ENABLE 或 DISABLE 决定开启与关闭
void CEC_ITConfig(FunctionalState NewState);	// 打开或关闭 CEC 中断总开关，参数由 ENABLE 或 DISABLE 决定
void CEC_OwnAddressConfig(uint8_t CEC_OwnAddress);	// 设置本机 CEC 从机地址，该地址只有四位，取值必须小于 16
void CEC_SetPrescaler(uint16_t CEC_Prescaler);	// 设置时钟预分频系数，用来得到 CEC 规定的位速率
void CEC_SendDataByte(uint8_t Data);	// 向发送缓冲写入一个字节并启动发送，参数为待发数据
uint8_t CEC_ReceiveDataByte(void);	// 从接收缓冲读出一个字节，返回值就是收到的数据
void CEC_StartOfMessage(void);	// 手动产生报文起始信号，用于发起一次传输
void CEC_EndOfMessageCmd(FunctionalState NewState);	// 使能或失能报文结束信号，标记一帧数据发送完毕
FlagStatus CEC_GetFlagStatus(uint32_t CEC_FLAG);	// 查询指定标志位是否已经置起，返回值只有 SET 与 RESET 两种
void CEC_ClearFlag(uint32_t CEC_FLAG);	// 清除指定标志位，写之前应确认该位确实已经置起
ITStatus CEC_GetITStatus(uint8_t CEC_IT);	// 查询指定中断是否发生，返回值只有 SET 或 RESET 两种
void CEC_ClearITPendingBit(uint16_t CEC_IT);	// 清除中断挂起标志，避免退出中断后又重复进入

#ifdef __cplusplus	// 再次判断是否为 C++ 编译，准备结束兼容分支
}
#endif	// 结束上面的 C++ 链接声明，之后保持 C 编译方式

#endif /* __STM32F10x_CEC_H */	// 结束防重复包含判断，本头文件的内容到此为止

/**
  * @}
  */ 

/**
  * @}
  */ 

/**
  * @}
  */ 

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，同时声明 2011 年 ST 公司的版权
