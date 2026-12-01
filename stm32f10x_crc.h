/**  【译】文件头注释块的开始标记，声明下面整段是给程序员看的说明文字
  ******************************************************************************
  * @file    stm32f10x_crc.h  【译】指明本文件名为 stm32f10x_crc.h，是 CRC 循环冗余校验模块的头文件
  * @author  MCD Application Team  【译】作者是 MCD 应用团队，即 ST 公司负责编写标准库的工程师小组
  * @version V3.5.0  【译】库版本号为 V3.5.0，学习时请确认其他文件版本也一致以免冲突
  * @date    11-March-2011  【译】发布日期为 2011 年 3 月 11 日，属于较早期的标准库版本
  * @brief   This file contains all the functions prototypes for the CRC firmware  【译】简述：本文件收录 CRC 固件库全部函数的声明，即对外提供的接口清单
  *          library.  【译】承接上一行简述，说明这里只是函数声明，具体实现放在对应的源文件里
  ******************************************************************************
  * @attention  【译】注意事项标记：下面一段为法律声明与使用提醒，可快速略过
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权信息：2011 年版权归 ST 微电子公司所有，此处仅作声明展示
  ******************************************************************************
  */	// 文件头注释块的结束标记，其后正式开始书写的 C 语言代码

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释说明：下面用宏定义防止本头文件被重复包含，避免重复定义错误
#ifndef __STM32F10x_CRC_H	// 条件编译：若宏 __STM32F10x_CRC_H 尚未定义，才继续往下处理
#define __STM32F10x_CRC_H	// 定义该宏作为包含标记，第二次再包含本文件时条件不成立而跳过

#ifdef __cplusplus	// 条件编译：判断当前是否用 C++ 编译器编译，以决定链接方式
 extern "C" {	// C++ 环境下加上外部 C 链接声明，保证函数按 C 规则链接不出错
#endif	// 结束上面的 C++ 判断分支，C 编译器会直接忽略这一段

/* Includes ------------------------------------------------------------------*/	// 注释说明：下面开始列出本文件需要包含的头文件
#include "stm32f10x.h"	// 包含芯片总头文件，其中定义了寄存器地址和 uint32_t 等基本类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始：把本文件归入 STM32F10x 标准外设驱动大组
  * @{  【译】开始符号：表示上面声明的文档分组从这行起正式生效
  */	// 分组开始注释块的结束标记，Doxygen 会据此生成说明文档

/** @addtogroup CRC  【译】文档分组开始：表示以下内容都属于 CRC 循环冗余校验模块
  * @{  【译】开始符号：让 CRC 分组从这行起生效，直到后面遇到配对符号
  */	// 结束 CRC 分组开始的注释块，往下是分组内的具体内容

/** @defgroup CRC_Exported_Types  【译】子分组标记：下面将列出本模块对外提供的类型定义，本例没有
  * @{  【译】开始符号：表示导出类型子分组从这行起生效
  */	// 结束子分组开始的注释块，紧接着就是类型定义的正文

/**  【译】子分组结束注释块的开始，用来给读者交代类型部分到此为止
  * @}  【译】结束符号：把上面打开的导出类型子分组关闭
  */	// 结束分组注释块，说明本模块确实没有需要导出的类型

/** @defgroup CRC_Exported_Constants  【译】子分组标记：下面将列出对外提供的常量与宏定义，本模块也没有
  * @{  【译】开始符号：表示导出常量子分组从这行起生效
  */	// 结束子分组开始的注释块，下面是常量定义正文

/**  【译】子分组结束注释块的开始，用于说明常量部分到此结束
  * @}  【译】结束符号：把上面打开的导出常量子分组关闭
  */	// 结束分组注释块，说明本模块不需要额外常量定义

/** @defgroup CRC_Exported_Macros  【译】子分组标记：下面将列出对外提供的宏，本模块没有定义宏
  * @{  【译】开始符号：表示导出宏子分组从这行起生效
  */	// 结束子分组开始的注释块，下面是宏定义正文

/**  【译】子分组结束注释块的开始，用于说明宏部分到此结束
  * @}  【译】结束符号：把上面打开的导出宏子分组关闭
  */	// 结束分组注释块，说明本模块未提供额外的宏

/** @defgroup CRC_Exported_Functions  【译】子分组标记：下面列出对外提供的函数，即本模块真正的功能接口
  * @{  【译】开始符号：表示导出函数子分组从这行起生效
  */	// 结束子分组开始的注释块，紧跟其后就是函数声明列表

void CRC_ResetDR(void);	// 函数声明：把 CRC 数据寄存器复位为全 1，即 0x0000FFFF 初始值
uint32_t CRC_CalcCRC(uint32_t Data);	// 输入一个 32 位的数据字，返回按 CRC 算法算出的校验值，每次算一个字
uint32_t CRC_CalcBlockCRC(uint32_t pBuffer[], uint32_t BufferLength);	// 函数声明：传入数据数组首地址和字数，一次算出整块数据的 CRC 校验值
uint32_t CRC_GetCRC(void);	// 函数声明：读取当前 CRC 数据寄存器的值，即最近一次计算得到的校验结果
void CRC_SetIDRegister(uint8_t IDValue);	// 函数声明：把 8 位标识值写入独立标识寄存器，用于标识软件版本等信息
uint8_t CRC_GetIDRegister(void);	// 函数声明：读回独立标识寄存器里的 8 位标识值，该寄存器不受复位影响

#ifdef __cplusplus	// 条件编译：再次判断是否为 C++ 编译，以便闭合前面的外部 C 声明
}
#endif	// 结束 C++ 判断分支，与前面的条件配对，C 编译时整段被忽略

#endif /* __STM32F10x_CRC_H */	// 结束最外层的包含防重复判断，与文件开头的条件编译配对
/**  【译】文件尾部注释块的开始，下面是几个只用于文档排版的分组结束标记
  * @}  【译】结束符号：关闭 CRC 模块分组，使文档结构保持完整
  */	// 结束注释块，标记 CRC 分组的所有内容到此全部结束

/**  【译】又一段分组结束注释块的开始，用于关闭上一层更大的驱动分组
  * @}  【译】结束符号：把这个大组关闭，即在文档里结束 STM32F10x 标准外设驱动分组
  */	// 结束注释块，标记驱动大组的文档内容到此结束

/**  【译】最后一个分组结束注释块的开始，用于收尾整个文档结构
  * @}  【译】结束符号：把最早打开的那个分组关闭，做到有始有终
  */	// 结束注释块，文档分组到这里全部闭合完成

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾的版权与结束标记，提示本头文件内容到此为止
