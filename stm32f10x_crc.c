/**
  ******************************************************************************
  * @file    stm32f10x_crc.c  【译】文件名标注，说明本文件是循环冗余校验 CRC 模块的库函数源文件
  * @author  MCD Application Team  【译】作者标注，指 ST 官方固件库的应用团队，也就是库的编写者
  * @version V3.5.0  【译】版本标注，本文件属于标准外设库第三点五零版本
  * @date    11-March-2011  【译】日期标注，本文件发布时间为二零一一年三月十一日
  * @brief   This file provides all the CRC firmware functions.  【译】简介标注，说明本文件提供循环冗余校验的全部固件函数
  ******************************************************************************
  * @attention  【译】注意事项标注，下面内容是 ST 公司的法律免责声明条款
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

/* Includes ------------------------------------------------------------------*/	// 包含文件说明段，下面要引入本模块所需的头文件
#include "stm32f10x_crc.h"	// 引入循环冗余校验模块头文件，取得寄存器结构体与位定义

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组声明，说明本文件归属标准外设驱动库这一大组
  * @{  【译】左花括号标记，表示下面的内容都属于上面那个分组
  */

/** @defgroup CRC  【译】定义分组，本组是循环冗余校验外设的驱动模块
  * @brief CRC driver modules  【译】本组功能的简要说明，即循环冗余校验驱动模块的作用
  * @{  【译】左花括号标记，下面开始循环冗余校验驱动模块的内容
  */

/** @defgroup CRC_Private_TypesDefinitions  【译】分组：私有类型定义，本模块没有自定义类型所以是空的
  * @{  【译】左花括号标记，表示私有类型定义组的开始
  */

/**
  * @}  【译】右花括号标记，表示私有类型定义组到此结束
  */

/** @defgroup CRC_Private_Defines  【译】分组：私有宏定义，本模块没有额外宏所以内容为空
  * @{  【译】左花括号标记，表示私有宏定义组的开始
  */

/**
  * @}  【译】右花括号标记，表示私有宏定义组到此结束
  */

/** @defgroup CRC_Private_Macros  【译】分组：私有宏，本模块未使用宏，因此本组为空
  * @{  【译】左花括号标记，表示私有宏定义组的开始位置
  */

/**
  * @}  【译】右花括号标记，表示私有宏定义组的结束位置
  */

/** @defgroup CRC_Private_Variables  【译】分组：私有变量，本模块不使用全局变量所以为空
  * @{  【译】左花括号标记，表示私有变量组的开始位置
  */

/**
  * @}  【译】右花括号标记，表示私有变量组的结束位置
  */

/** @defgroup CRC_Private_FunctionPrototypes  【译】分组：私有函数声明，本模块没有内部函数所以为空
  * @{  【译】左花括号标记，表示私有函数声明组的开始位置
  */

/**
  * @}  【译】右花括号标记，表示私有函数声明组的结束位置
  */

/** @defgroup CRC_Private_Functions  【译】分组：私有函数实现，本文件各函数的代码都放在这里
  * @{  【译】左花括号标记，表示私有函数实现组的开始位置
  */

/**
  * @brief  Resets the CRC Data register (DR).  【译】@brief 功能说明，复位 CRC 数据寄存器，把校验值清零
  * @param  None  【译】@param 参数说明，本函数没有参数，调用时不需传值
  * @retval None  【译】@retval 返回值说明，本函数无返回值，调用后无需接收
  */
void CRC_ResetDR(void)	// 函数定义：复位 CRC 计算器，括号内为 void 表示没有参数
{
  /* Reset CRC generator */	// 单行注释说明，下面这条语句用来把 CRC 计算器复位
  CRC->CR = CRC_CR_RESET;	// 向控制寄存器写入复位位，硬件会把数据寄存器清零
}

/**
  * @brief  Computes the 32-bit CRC of a given data word(32-bit).  【译】@brief 功能说明，计算单个 32 位数据字的循环冗余校验值
  * @param  Data: data word(32-bit) to compute its CRC  【译】@param 参数说明，Data 为待计算校验的 32 位数据字，由调用者给出
  * @retval 32-bit CRC  【译】@retval 返回值说明，返回该数据字的 32 位循环冗余校验结果
  */
uint32_t CRC_CalcCRC(uint32_t Data)	// 函数定义：输入一个 32 位数据，返回它的 CRC 校验结果
{
  CRC->DR = Data;	// 把数据写入数据寄存器，硬件自动完成一次 CRC 累加计算
  
  return (CRC->DR);	// 读出数据寄存器中的当前值，作为本次计算结果返回调用者
}

/**
  * @brief  Computes the 32-bit CRC of a given buffer of data word(32-bit).  【译】@brief 功能说明，计算一整块 32 位数据缓冲区数据的 CRC
  * @param  pBuffer: pointer to the buffer containing the data to be computed  【译】@param 参数说明，pBuffer 是指向待计算数据缓冲区的首地址指针
  * @param  BufferLength: length of the buffer to be computed  【译】@param 参数说明，BufferLength 为缓冲区中数据的个数，即循环次数
  * @retval 32-bit CRC  【译】@retval 返回值说明，返回整块数据累加后的 32 位校验结果
  */
uint32_t CRC_CalcBlockCRC(uint32_t pBuffer[], uint32_t BufferLength)	// 函数定义：第一个参数是数组首地址，第二个参数是元素个数
{
  uint32_t index = 0;	// 定义循环变量并初始化为零，用来记录当前处理到第几个
  
  for(index = 0; index < BufferLength; index++)	// 循环开始，从零逐个处理，直到处理完长度指定的个数
  {
    CRC->DR = pBuffer[index];	// 把数组中第 index 个数据写入数据寄存器，硬件连续累加
  }
  return (CRC->DR);	// 循环结束后读出数据寄存器，得到整段数据的最终校验值
}

/**
  * @brief  Returns the current CRC value.  【译】@brief 功能说明，读取当前 CRC 寄存器中保存的校验结果
  * @param  None  【译】@param 参数说明，本函数没有参数，直接读取外设寄存器
  * @retval 32-bit CRC  【译】@retval 返回值说明，返回当前 32 位循环冗余校验值
  */
uint32_t CRC_GetCRC(void)	// 函数定义：没有参数，返回一个 32 位数据，用于查询结果
{
  return (CRC->DR);	// 直接返回数据寄存器中的内容，这个值就是当前校验结果
}

/**
  * @brief  Stores a 8-bit data in the Independent Data(ID) register.  【译】@brief 功能说明，把一个 8 位标识数据存入独立数据寄存器
  * @param  IDValue: 8-bit value to be stored in the ID register  【译】@param 参数说明，IDValue 是要写入的 8 位数值，范围零到二五五
  * @retval None  【译】@retval 返回值说明，本函数没有返回值，只做写入动作
  */
void CRC_SetIDRegister(uint8_t IDValue)	// 函数定义：参数为 8 位无符号数，返回类型 void 表示无返回
{
  CRC->IDR = IDValue;	// 把标识值写入独立数据寄存器，可用于标记软件版本等信息
}

/**
  * @brief  Returns the 8-bit data stored in the Independent Data(ID) register  【译】@brief 功能说明，读取独立数据寄存器中保存的 8 位标识值
  * @param  None  【译】@param 参数说明，本函数无参数，直接读取独立数据寄存器
  * @retval 8-bit value of the ID register  【译】@retval 返回值说明，返回独立数据寄存器中的 8 位数据
  */
uint8_t CRC_GetIDRegister(void)	// 函数定义：无参数，返回 8 位无符号数，用于读出标识值
{
  return (CRC->IDR);	// 直接返回独立数据寄存器中的内容，不做任何数值换算
}

/**
  * @}  【译】@} 右花括号标记，表示上面这个分组到此结束
  */

/**
  * @}  【译】@} 右花括号标记，表示上面这个分组到此结束
  */

/**
  * @}  【译】@} 右花括号标记，表示上面这个分组到此结束
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，末尾的版权说明属于 ST 公司，与代码无关
