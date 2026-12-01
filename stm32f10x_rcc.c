/**  【译】文件头部说明注释的开始，用来标注文件名、作者和版本等信息
  ******************************************************************************  【译】星号分隔线，只是为了排版好看，不影响程序运行
  * @file    stm32f10x_rcc.c  【译】@file 注明本文件名称为 stm32f10x_rcc.c，即复位与时钟控制驱动
  * @author  MCD Application Team  【译】@author 注明本文件作者是 ST 公司的 MCD 应用团队成员
  * @version V3.5.0  【译】@version 版本号 V3.5.0，这是标准外设库的最后一个正式版本
  * @date    11-March-2011  【译】@date 发布日期为 2011 年 3 月 11 日，说明库的编写时间
  * @brief   This file provides all the RCC firmware functions.  【译】@brief 摘要，说明本文件提供复位与时钟控制的全部固件函数
  ******************************************************************************  【译】星号分隔线，把文件摘要与下面的注意事项隔开
  * @attention  【译】@attention 注意事项标记，提醒读者下面这段话是法律声明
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

/* Includes ------------------------------------------------------------------*/	// 包含文件小节的分隔注释，说明下面开始写头文件引用
#include "stm32f10x_rcc.h"	// 引入复位与时钟控制的头文件，拿到寄存器地址与函数声明

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把下面的代码归入标准外设驱动这个大文档分组，方便查阅
  * @{  【译】文档分组的开始标记，只有注释生成工具会识别它
  */	// 上一行文档分组标记的注释在此结束，不影响编译

/** @defgroup RCC  【译】定义一个名为复位与时钟控制的文档分组，本文件函数都归它
  * @brief RCC driver modules  【译】@brief 该分组的摘要，说明这个分组是复位与时钟控制驱动模块
  * @{  【译】本分组的内容开始标记，表明下面的函数属于这个分组
  */	// 分组说明注释结束，编译器继续看后面的宏定义

/** @defgroup RCC_Private_TypesDefinitions  【译】定义私有类型定义分组，本文件没有自定义类型所以是空的
  * @{  【译】私有类型分组的开始标记，供文档工具识别
  */	// 开始标记的注释结束，后面会写该分组的结束标记

/**  【译】私有类型分组的结束注释开始，下面紧跟一个结束标记
  * @}  【译】分组的结束标记，表示私有类型定义这一节到此为止
  */	// 结束注释的收尾符号，这节文档注释全部结束

/** @defgroup RCC_Private_Defines  【译】定义私有宏定义分组，下面全是只在文件内部使用的宏
  * @{  【译】私有宏定义分组的开始标记，供文档工具识别
  */	// 开始标记注释结束，接下来进入真正的宏定义

/* ------------ RCC registers bit address in the alias region ----------- */	// 小节标题，说明下面是 RCC 寄存器位在别名区中的地址换算
#define RCC_OFFSET                (RCC_BASE - PERIPH_BASE)	// 算出复位与时钟控制外设相对外设基址的偏移，后面地址都加它

/* --- CR Register ---*/	// 小节注释，说明下面几个宏都与控制寄存器有关

/* Alias word address of HSION bit */	// 说明紧接着的宏是内部高速时钟使能位的位带别名地址
#define CR_OFFSET                 (RCC_OFFSET + 0x00)	// 控制寄存器在 RCC 内部的偏移为零，所以偏移量就是零
#define HSION_BitNumber           0x00	// 内部高速时钟使能位在控制寄存器中排第 0 位
#define CR_HSION_BB               (PERIPH_BB_BASE + (CR_OFFSET * 32) + (HSION_BitNumber * 4))	// 用外设位带基址加偏移与位号，算出该位的别名地址

/* Alias word address of PLLON bit */	// 说明紧接着的宏是锁相环使能位的位带别名地址
#define PLLON_BitNumber           0x18	// 锁相环使能位在控制寄存器中排第 24 位，也就是 0x18
#define CR_PLLON_BB               (PERIPH_BB_BASE + (CR_OFFSET * 32) + (PLLON_BitNumber * 4))	// 同样用位带公式算出锁相环使能位的别名地址

#ifdef STM32F10X_CL	// 条件编译开始，只有互联型芯片才编译下面这段内容
 /* Alias word address of PLL2ON bit */	// 第二锁相环是互联型才有的，这里说明它的别名地址
 #define PLL2ON_BitNumber          0x1A	// 第二锁相环使能位在控制寄存器中排第 26 位
 #define CR_PLL2ON_BB              (PERIPH_BB_BASE + (CR_OFFSET * 32) + (PLL2ON_BitNumber * 4))	// 算出第二锁相环使能位的位带别名地址

 /* Alias word address of PLL3ON bit */	// 说明紧接着的宏是第三锁相环使能位的别名地址
 #define PLL3ON_BitNumber          0x1C	// 第三锁相环使能位在控制寄存器中排第 28 位
 #define CR_PLL3ON_BB              (PERIPH_BB_BASE + (CR_OFFSET * 32) + (PLL3ON_BitNumber * 4))	// 算出第三锁相环使能位的位带别名地址
#endif /* STM32F10X_CL */	// 互联型专属的条件编译到此结束，其他芯片跳过这段

/* Alias word address of CSSON bit */	// 说明紧接着的宏是时钟安全系统使能位的别名地址
#define CSSON_BitNumber           0x13	// 时钟安全系统使能位在控制寄存器中排第 19 位
#define CR_CSSON_BB               (PERIPH_BB_BASE + (CR_OFFSET * 32) + (CSSON_BitNumber * 4))	// 算出时钟安全系统使能位的位带别名地址

/* --- CFGR Register ---*/	// 小节注释，说明下面几个宏与时钟配置寄存器有关

/* Alias word address of USBPRE bit */	// 说明紧接着的宏是 USB 预分频位的别名地址
#define CFGR_OFFSET               (RCC_OFFSET + 0x04)	// 时钟配置寄存器偏移为 4 个字节，紧挨在控制寄存器后面

#ifndef STM32F10X_CL	// 不是互联型芯片时，编译下面与 USB 预分频有关的宏
 #define USBPRE_BitNumber          0x16	// USB 预分频位在时钟配置寄存器中排第 22 位
 #define CFGR_USBPRE_BB            (PERIPH_BB_BASE + (CFGR_OFFSET * 32) + (USBPRE_BitNumber * 4))	// 定义私有功能宏分组，本文件没有任何这类宏，所以内容为空
#else	// 否则说明当前是互联型芯片，改用另一种预分频宏
 #define OTGFSPRE_BitNumber        0x16	// 互联型用 USB 主控预分频位，同样排在第 22 位
 #define CFGR_OTGFSPRE_BB          (PERIPH_BB_BASE + (CFGR_OFFSET * 32) + (OTGFSPRE_BitNumber * 4))	// 算出 USB 主控预分频位的位带别名地址
#endif /* STM32F10X_CL */	// 根据芯片类型选择宏的条件编译到此结束

/* --- BDCR Register ---*/	// 小节注释，说明下面的宏与备份域控制寄存器有关

/* Alias word address of RTCEN bit */	// 说明紧接着的宏是实时时钟使能位的别名地址
#define BDCR_OFFSET               (RCC_OFFSET + 0x20)	// 备份域控制寄存器在 RCC 内部偏移 32 个字节
#define RTCEN_BitNumber           0x0F	// 实时时钟使能位在该寄存器中排第 15 位
#define BDCR_RTCEN_BB             (PERIPH_BB_BASE + (BDCR_OFFSET * 32) + (RTCEN_BitNumber * 4))	// 算出实时时钟使能位的位带别名地址

/* Alias word address of BDRST bit */	// 说明紧接着的宏是备份域软件复位位的别名地址
#define BDRST_BitNumber           0x10	// 备份域复位位在该寄存器中排第 16 位
#define BDCR_BDRST_BB             (PERIPH_BB_BASE + (BDCR_OFFSET * 32) + (BDRST_BitNumber * 4))	// 算出备份域复位位的位带别名地址

/* --- CSR Register ---*/	// 小节注释，说明下面的宏与控制状态寄存器有关

/* Alias word address of LSION bit */	// 说明紧接着的宏是内部低速时钟使能位的别名地址
#define CSR_OFFSET                (RCC_OFFSET + 0x24)	// 控制状态寄存器在 RCC 内部偏移 36 个字节
#define LSION_BitNumber           0x00	// 内部低速时钟使能位在该寄存器中排第 0 位
#define CSR_LSION_BB              (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (LSION_BitNumber * 4))	// 算出内部低速时钟使能位的位带别名地址

#ifdef STM32F10X_CL	// 条件编译开始，互联型芯片才编译下面的扩展配置宏
/* --- CFGR2 Register ---*/	// 小节注释，下面是互联型扩展配置寄存器相关的宏

 /* Alias word address of I2S2SRC bit */	// 说明紧接着的宏是第二路 I2S 时钟源选择位的别名地址
 #define CFGR2_OFFSET              (RCC_OFFSET + 0x2C)	// 扩展配置寄存器在 RCC 内部偏移 44 个字节
 #define I2S2SRC_BitNumber         0x11	// 第二路 I2S 时钟源选择位在该寄存器中排第 17 位
 #define CFGR2_I2S2SRC_BB          (PERIPH_BB_BASE + (CFGR2_OFFSET * 32) + (I2S2SRC_BitNumber * 4))	// 算出第二路 I2S 时钟源选择位的位带别名地址

 /* Alias word address of I2S3SRC bit */	// 说明紧接着的宏是第三路 I2S 时钟源选择位的别名地址
 #define I2S3SRC_BitNumber         0x12	// 第三路 I2S 时钟源选择位在该寄存器中排第 18 位
 #define CFGR2_I2S3SRC_BB          (PERIPH_BB_BASE + (CFGR2_OFFSET * 32) + (I2S3SRC_BitNumber * 4))	// 算出第三路 I2S 时钟源选择位的位带别名地址
#endif /* STM32F10X_CL */	// 互联型专用的宏定义到此结束，其他芯片不编译

/* ---------------------- RCC registers bit mask ------------------------ */	// 小节标题，下面开始定义寄存器位掩码，用于清位或置位

/* CR register bit mask */	// 说明下面几个掩码都是给控制寄存器用的
#define CR_HSEBYP_Reset           ((uint32_t)0xFFFBFFFF)	// 该掩码只有第 19 位为零，用来清除外部时钟旁路位
#define CR_HSEBYP_Set             ((uint32_t)0x00040000)	// 该掩码只有第 19 位为一，用来置位外部时钟旁路位
#define CR_HSEON_Reset            ((uint32_t)0xFFFEFFFF)	// 该掩码只有第 16 位为零，用来清除外部时钟使能位
#define CR_HSEON_Set              ((uint32_t)0x00010000)	// 该掩码只有第 16 位为一，用来置位外部时钟使能位
#define CR_HSITRIM_Mask           ((uint32_t)0xFFFFFF07)	// 该掩码把内部时钟校准位清零，其余各位保持原样

/* CFGR register bit mask */	// 说明下面这些掩码都是给时钟配置寄存器用的
#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL) || defined (STM32F10X_CL)	// 判断当前芯片是否互联型或超值型，两种掩码不同
 #define CFGR_PLL_Mask            ((uint32_t)0xFFC2FFFF)	// 互联型的锁相环掩码保留预分频一的两位设置
#else	// 否则说明是普通型芯片，用下面这个更严格的掩码
 #define CFGR_PLL_Mask            ((uint32_t)0xFFC0FFFF)	// 普通型锁相环掩码把源选择与倍频位全部清零
#endif /* STM32F10X_CL */	// 按芯片类型选择锁相环掩码的条件编译结束

#define CFGR_PLLMull_Mask         ((uint32_t)0x003C0000)	// 锁相环倍频系数占第 18 到 21 位，此掩码用来取出它
#define CFGR_PLLSRC_Mask          ((uint32_t)0x00010000)	// 第 16 位用来选择锁相环的输入时钟来源，是重要配置位
#define CFGR_PLLXTPRE_Mask        ((uint32_t)0x00020000)	// 第 17 位决定外部时钟进入锁相环前是否二分频
#define CFGR_SWS_Mask             ((uint32_t)0x0000000C)	// 第 3 到 2 位表示当前系统时钟究竟来自哪个时钟
#define CFGR_SW_Mask              ((uint32_t)0xFFFFFFFC)	// 把最低两位清零，用来设置系统时钟来源
#define CFGR_HPRE_Reset_Mask      ((uint32_t)0xFFFFFF0F)	// 清除第 4 到 7 位，也就是清掉 AHB 总线的预分频设置
#define CFGR_HPRE_Set_Mask        ((uint32_t)0x000000F0)	// 第 4 到 7 位用于设置 AHB 总线的预分频系数
#define CFGR_PPRE1_Reset_Mask     ((uint32_t)0xFFFFF8FF)	// 清除第 8 到 10 位，也就是清掉低速 APB 预分频设置
#define CFGR_PPRE1_Set_Mask       ((uint32_t)0x00000700)	// 第 8 到 10 位用于设置低速 APB 总线的预分频系数
#define CFGR_PPRE2_Reset_Mask     ((uint32_t)0xFFFFC7FF)	// 清除第 11 到 13 位，也就是清掉高速 APB 预分频设置
#define CFGR_PPRE2_Set_Mask       ((uint32_t)0x00003800)	// 第 11 到 13 位用于设置高速 APB 总线的预分频系数
#define CFGR_ADCPRE_Reset_Mask    ((uint32_t)0xFFFF3FFF)	// 清除第 14 到 15 位，也就是清掉模数转换器预分频
#define CFGR_ADCPRE_Set_Mask      ((uint32_t)0x0000C000)	// 第 14 到 15 位用于设置模数转换器的预分频系数

/* CSR register bit mask */	// 说明下面是控制状态寄存器用的位掩码
#define CSR_RMVF_Set              ((uint32_t)0x01000000)	// 第 24 位为一，写它就清除全部复位标志

#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL) || defined (STM32F10X_CL)	// 判断是否互联型或超值型芯片，以决定是否定义扩展掩码
/* CFGR2 register bit mask */	// 说明下面两个掩码都来自扩展配置寄存器
 #define CFGR2_PREDIV1SRC         ((uint32_t)0x00010000)	// 第 16 位选择预分频一的输入时钟来源
 #define CFGR2_PREDIV1            ((uint32_t)0x0000000F)	// 低 4 位用于设置预分频一的分频系数，取值决定分频比
#endif	// 扩展配置掩码的条件编译到此结束
#ifdef STM32F10X_CL	// 互联型才有的第二第三锁相环配置，单独编译
 #define CFGR2_PREDIV2            ((uint32_t)0x000000F0)	// 第 4 到 7 位用于设置预分频二的分频系数，决定输入频率
 #define CFGR2_PLL2MUL            ((uint32_t)0x00000F00)	// 第 8 到 11 位设置第二锁相环的倍频系数
 #define CFGR2_PLL3MUL            ((uint32_t)0x0000F000)	// 第 12 到 15 位设置第三锁相环的倍频系数
#endif /* STM32F10X_CL */	// 互联型专属掩码定义结束，其他芯片跳过

/* RCC Flag Mask */	// 标志位掩码说明，低 5 位用来区分不同的标志
#define FLAG_Mask                 ((uint8_t)0x1F)	// 只保留低 5 位，因为标志宏低五位存的是标志编号

/* CIR register byte 2 (Bits[15:8]) base address */	// 中断寄存器第二字节的字节地址，方便按字节读写
#define CIR_BYTE2_ADDRESS         ((uint32_t)0x40021009)	// 用寄存器基址加偏移算出第二字节的准确地址

/* CIR register byte 3 (Bits[23:16]) base address */	// 中断寄存器第三字节的字节地址，用于读高八位
#define CIR_BYTE3_ADDRESS         ((uint32_t)0x4002100A)	// 第三字节地址比第二字节再高一个字节

/* CFGR register byte 4 (Bits[31:24]) base address */	// 时钟配置寄存器最高字节的字节地址
#define CFGR_BYTE4_ADDRESS        ((uint32_t)0x40021007)	// 该字节保存时钟输出与部分预分频的高位设置

/* BDCR register base address */	// 说明这一行给出备份域控制寄存器的基地址，供后面计算
#define BDCR_ADDRESS              (PERIPH_BASE + BDCR_OFFSET)	// 用外设基址加偏移算出备份域控制寄存器的地址

/**  【译】私有宏定义分组结束的注释开始，下面紧跟结束标记
  * @}  【译】分组结束标记，表示私有宏定义这一节结束
  */	// 结束注释收尾，这段文档注释到此为止

/** @defgroup RCC_Private_Macros  【译】定义私有功能宏分组，本文件没有这类宏所以是空的
  * @{  【译】私有功能宏分组的开始标记，供文档工具识别
  */	// 开始标记注释结束，后面写该分组的结束标记

/**  【译】私有功能宏分组结束的注释开始，下面紧跟结束标记
  * @}  【译】分组结束标记，表示这一节没有任何内容
  */	// 结束注释收尾，私有功能宏这一节的文档注释结束

/** @defgroup RCC_Private_Variables  【译】定义私有变量分组，下面两个数组只在文件内部使用
  * @{  【译】私有变量分组的开始标记，供文档工具识别
  */	// 开始标记注释结束，下面进入变量定义

static __I uint8_t APBAHBPrescTable[16] = {0, 0, 0, 0, 1, 2, 3, 4, 1, 2, 3, 4, 6, 7, 8, 9};	// 预分频查表数组，把寄存器里的编码换算成实际分频系数
static __I uint8_t ADCPrescTable[4] = {2, 4, 6, 8};	// 模数转换器分频查表，编码零到三对应二分频到八分频

/**  【译】私有变量分组结束的注释开始，下面紧跟结束标记
  * @}  【译】分组结束标记，表示私有变量这一节结束
  */	// 结束注释收尾，变量部分的文档注释结束

/** @defgroup RCC_Private_FunctionPrototypes  【译】定义私有函数原型分组，本文件没有所以是空的
  * @{  【译】私有函数原型分组的开始标记，只在文档说明中出现
  */	// 开始标记注释结束，后面写该分组的结束标记

/**  【译】私有函数原型分组的结束注释开始
  * @}  【译】分组结束标记，表示这一节没有函数原型
  */	// 结束注释收尾，原型部分文档注释结束

/** @defgroup RCC_Private_Functions  【译】定义私有函数分组，下面就是各个函数的实现代码
  * @{  【译】私有函数分组的开始标记，下面就是函数实现代码
  */	// 开始标记注释结束，下面开始函数实现

/**  【译】第一个函数的说明注释开始，下面逐行介绍用途
  * @brief  Resets the RCC clock configuration to the default reset state.  【译】@brief 摘要，把复位与时钟控制配置恢复成默认复位状态
  * @param  None  【译】@param 参数说明，本函数不需要传入任何参数
  * @retval None  【译】@retval 返回值说明，本函数不返回任何数值
  */	// 函数说明注释结束，下面开始写函数定义
void RCC_DeInit(void)	// 函数定义，无参数无返回值，负责把时钟配置复位
{
  /* Set HSION bit */	// 注释说明这一步先打开内部高速时钟，保证后面有时钟可用
  RCC->CR |= (uint32_t)0x00000001;	// 把控制寄存器第 0 位置一，芯片改用内部高速时钟运行

  /* Reset SW, HPRE, PPRE1, PPRE2, ADCPRE and MCO bits */	// 注释说明准备清除系统时钟来源与各总线预分频设置
#ifndef STM32F10X_CL	// 不是互联型芯片时，使用下面这个掩码清除配置位
  RCC->CFGR &= (uint32_t)0xF8FF0000;	// 清除时钟源选择、各预分频与时钟输出等位，恢复默认
#else	// 否则当前是互联型芯片，改用下面这个掩码
  RCC->CFGR &= (uint32_t)0xF0FF0000;	// 互联型要多清一位，覆盖它额外的时钟输出设置
#endif /* STM32F10X_CL */	// 按芯片类型选择掩码的条件编译结束
  
  /* Reset HSEON, CSSON and PLLON bits */	// 注释说明下面要关闭外部高速时钟与锁相环等使能位
  RCC->CR &= (uint32_t)0xFEF6FFFF;	// 一次清掉三个使能位，避免旧配置残留影响启动

  /* Reset HSEBYP bit */	// 注释说明先清外部高速时钟的旁路模式位
  RCC->CR &= (uint32_t)0xFFFBFFFF;	// 该掩码只有第 19 位为零，正好清掉旁路位

  /* Reset PLLSRC, PLLXTPRE, PLLMUL and USBPRE/OTGFSPRE bits */	// 注释说明清除锁相环的输入源、分频与倍频设置
  RCC->CFGR &= (uint32_t)0xFF80FFFF;	// 把锁相环相关位清零，回到默认的时钟输入方式

#ifdef STM32F10X_CL	// 互联型芯片还要额外复位的几个部分
  /* Reset PLL2ON and PLL3ON bits */	// 注释说明关闭互联型才有的第二与第三锁相环
  RCC->CR &= (uint32_t)0xEBFFFFFF;	// 掩码把第 26 与 28 位清零，即两个锁相环使能位

  /* Disable all interrupts and clear pending bits  */	// 注释说明关闭全部中断并清除挂起标志，防止误进中断
  RCC->CIR = 0x00FF0000;	// 直接写这个值，一步完成关中断与清挂起

  /* Reset CFGR2 register */	// 注释说明把互联型扩展配置寄存器整体清零
  RCC->CFGR2 = 0x00000000;	// 直接赋零，恢复扩展时钟配置的默认值
#elif defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 否则如果当前是超值型芯片，走下面这组处理
  /* Disable all interrupts and clear pending bits  */	// 超值型芯片同样要关闭中断并清除挂起标志
  RCC->CIR = 0x009F0000;	// 该值只针对超值型可用的时钟中断位，写入即复位

  /* Reset CFGR2 register */	// 注释说明超值型芯片也要把扩展配置寄存器清零
  RCC->CFGR2 = 0x00000000;	// 赋零恢复默认，避免预分频设置残留
#else	// 其余普通型芯片走这组最简单的处理
  /* Disable all interrupts and clear pending bits  */	// 普通型芯片关闭全部时钟中断并清挂起标志
  RCC->CIR = 0x009F0000;	// 写入该值完成中断关闭与挂起清除
#endif /* STM32F10X_CL */	// 按芯片类型分支处理的条件编译结束

}

/**  【译】外部时钟配置函数的说明注释开始
  * @brief  Configures the External High Speed oscillator (HSE).  【译】@brief 摘要，配置外部高速时钟的开启、关闭或旁路
  * @note   HSE can not be stopped if it is used directly or through the PLL as system clock.  【译】@note 提醒，外部时钟若正作系统时钟或供锁相环则不能停
  * @param  RCC_HSE: specifies the new state of the HSE.  【译】@param 参数指定外部高速时钟要设置成什么状态
  *   This parameter can be one of the following values:  【译】该参数只能取下面列出的三个值之一，不能随便写
  *     @arg RCC_HSE_OFF: HSE oscillator OFF  【译】@arg 取值一，把外部高速晶振完全关闭，让它停止起振
  *     @arg RCC_HSE_ON: HSE oscillator ON  【译】@arg 取值二，把外部高速晶振开启，让它开始起振
  *     @arg RCC_HSE_Bypass: HSE oscillator bypassed with external clock  【译】@arg 取值三，旁路晶振，直接由外部引脚输入时钟
  * @retval None  【译】@retval 返回值说明，本函数执行完不返回任何数值
  */	// 函数说明注释结束，下面写函数定义
void RCC_HSEConfig(uint32_t RCC_HSE)	// 函数定义，参数决定外部时钟开、关还是旁路
{
  /* Check the parameters */	// 注释说明先检查参数是否合法，非法值会停在检查处
  assert_param(IS_RCC_HSE(RCC_HSE));	// 用宏判断参数是否属于允许的三个取值
  /* Reset HSEON and HSEBYP bits before configuring the HSE ------------------*/	// 注释说明配置前先把两个控制位清零，避免互相冲突
  /* Reset HSEON bit */	// 注释说明先清掉外部高速时钟使能位
  RCC->CR &= CR_HSEON_Reset;	// 用掩码把第 16 位清零，等于先关掉外部时钟
  /* Reset HSEBYP bit */	// 注释说明再清掉外部时钟的旁路模式位
  RCC->CR &= CR_HSEBYP_Reset;	// 用掩码把第 19 位清零，恢复使用晶振输入方式
  /* Configure HSE (RCC_HSE_OFF is already covered by the code section above) */	// 注释说明关闭状态已由上面清零完成，不必再处理
  switch(RCC_HSE)	// 根据参数选择要执行哪一个配置分支
  {
    case RCC_HSE_ON:	// 参数为开启时进入这个分支，执行置位操作
      /* Set HSEON bit */	// 注释说明置位使能位以启动外部晶振
      RCC->CR |= CR_HSEON_Set;	// 把第 16 位置一，外部晶振开始起振并等待稳定
      break;	// 跳出分支，免得继续执行后面的代码
      
    case RCC_HSE_Bypass:	// 参数为旁路时进入这个分支，用外部时钟直接驱动
      /* Set HSEBYP and HSEON bits */	// 注释说明要同时置旁路位与使能位，旁路才生效
      RCC->CR |= CR_HSEBYP_Set | CR_HSEON_Set;	// 两个掩码按位或之后写入，一次把两位置一
      break;	// 跳出分支，这次旁路配置到此全部结束
      
    default:	// 其余情况比如关闭状态，走这个默认分支
      break;	// 默认分支包括关闭状态，什么都不做直接跳出
  }
}

/**  【译】等待外部时钟起振函数的说明注释开始
  * @brief  Waits for HSE start-up.  【译】@brief 摘要，等待外部高速晶振起振并稳定下来
  * @param  None  【译】@param 参数说明，本函数不需要传入任何参数
  * @retval An ErrorStatus enumuration value:  【译】@retval 返回错误状态类型的枚举值，表示成功或失败
  * - SUCCESS: HSE oscillator is stable and ready to use  【译】返回成功，表示晶振已经稳定可以正常使用
  * - ERROR: HSE oscillator not yet ready  【译】返回错误，表示超时后晶振仍未就绪
  */	// 函数说明注释结束，下面写函数定义
ErrorStatus RCC_WaitForHSEStartUp(void)	// 函数定义，返回状态值且不需要传入参数
{
  __IO uint32_t StartUpCounter = 0;	// 定义启动计数变量，清零后用于统计等待的轮数
  ErrorStatus status = ERROR;	// 状态变量先设为错误，等确认成功后再改
  FlagStatus HSEStatus = RESET;	// 标志变量先设为复位值，表示晶振尚未就绪
  
  /* Wait till HSE is ready and if Time out is reached exit */	// 注释说明循环等待就绪，超过超时次数就退出
  do	// 先执行一次循环体再判断，保证至少查一次状态
  {
    HSEStatus = RCC_GetFlagStatus(RCC_FLAG_HSERDY);	// 读取晶振就绪标志，判断是否起振完成
    StartUpCounter++;	// 每轮自加一，用累加值实现超时计数
  } while((StartUpCounter != HSE_STARTUP_TIMEOUT) && (HSEStatus == RESET));	// 未达到超时次数且仍未就绪时，继续下一轮等待
  
  if (RCC_GetFlagStatus(RCC_FLAG_HSERDY) != RESET)	// 循环结束后再查一次标志，确认是否真的就绪
  {
    status = SUCCESS;	// 标志已置位，说明晶振稳定，状态设为成功
  }
  else	// 否则说明等待已经超时，晶振仍未就绪
  {
    status = ERROR;	// 状态设为错误，提示晶振或外围电路有问题
  }	// 条件语句结束，两种情况都已处理完
  return (status);	// 把最终得到的状态返回给调用者判断
}

/**  【译】内部时钟校准函数的说明注释开始
  * @brief  Adjusts the Internal High Speed oscillator (HSI) calibration value.  【译】@brief 摘要，调整内部高速时钟的校准微调值
  * @param  HSICalibrationValue: specifies the calibration trimming value.  【译】@param 参数指定校准微调值，用来修正频率偏差
  *   This parameter must be a number between 0 and 0x1F.  【译】该参数必须在 0 到 31 之间，超出范围无效
  * @retval None  【译】@retval 返回值说明，本函数不返回任何数值
  */	// 函数说明注释结束，下面写函数定义
void RCC_AdjustHSICalibrationValue(uint8_t HSICalibrationValue)	// 函数定义，参数是 8 位校准值，无返回值
{
  uint32_t tmpreg = 0;	// 定义临时变量保存寄存器值，先把它清零
  /* Check the parameters */	// 注释说明先检查校准值是否在允许范围内
  assert_param(IS_RCC_CALIBRATION_VALUE(HSICalibrationValue));	// 用宏检查校准值不超过 31，防止写坏时钟
  tmpreg = RCC->CR;	// 把控制寄存器当前值读进临时变量，准备修改
  /* Clear HSITRIM[4:0] bits */	// 注释说明先清掉原来的低五位校准值
  tmpreg &= CR_HSITRIM_Mask;	// 用掩码清零校准位，其余配置保持不动
  /* Set the HSITRIM[4:0] bits according to HSICalibrationValue value */	// 注释说明把新的校准值写到对应的位上
  tmpreg |= (uint32_t)HSICalibrationValue << 3;	// 左移三位对齐到校准位，再按位或进临时值
  /* Store the new value */	// 注释说明把拼好的值写回寄存器让它生效
  RCC->CR = tmpreg;	// 一次写入完成修改，减少中间被打断的机会
}

/**  【译】内部时钟开关函数的说明注释开始
  * @brief  Enables or disables the Internal High Speed oscillator (HSI).  【译】@brief 摘要，开启或者关闭内部高速时钟这个振荡器
  * @note   HSI can not be stopped if it is used directly or through the PLL as system clock.  【译】@note 提醒，内部时钟若正作系统时钟或供锁相环则不能停
  * @param  NewState: new state of the HSI. This parameter can be: ENABLE or DISABLE.  【译】@param 参数只能是使能或禁止两种状态之一
  * @retval None  【译】@retval 返回值说明，本函数不返回任何数值
  */	// 函数说明注释结束，下面写函数定义
void RCC_HSICmd(FunctionalState NewState)	// 函数定义，参数是功能状态类型，无返回值
{
  /* Check the parameters */	// 注释说明先检查参数是否为使能或禁止
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用宏确认参数只取两种合法状态之一
  *(__IO uint32_t *) CR_HSION_BB = (uint32_t)NewState;	// 向该位的别名地址写入状态值，等于直接改写这一位
}

/**  【译】锁相环配置函数的说明注释开始，下面逐项翻译
  * @brief  Configures the PLL clock source and multiplication factor.  【译】@brief 摘要，配置锁相环的输入时钟源与倍频系数
  * @note   This function must be used only when the PLL is disabled.  【译】@note 提醒，必须在锁相环关闭的情况下才能调用本函数
  * @param  RCC_PLLSource: specifies the PLL entry clock source.  【译】@param 参数指定锁相环的输入时钟来自哪里
  *   For @b STM32_Connectivity_line_devices or @b STM32_Value_line_devices,  【译】互联型与超值型芯片的参数取值说明开始
  *   this parameter can be one of the following values:  【译】这些芯片的参数只能取下面列出的两种值
  *     @arg RCC_PLLSource_HSI_Div2: HSI oscillator clock divided by 2 selected as PLL clock entry  【译】@arg 取值一，取内部时钟二分频作为锁相环输入
  *     @arg RCC_PLLSource_PREDIV1: PREDIV1 clock selected as PLL clock entry  【译】@arg 取值二，取预分频一的输出作为锁相环输入
  *   For @b other_STM32_devices, this parameter can be one of the following values:  【译】其他型号芯片的参数取值说明，和上面不同
  *     @arg RCC_PLLSource_HSI_Div2: HSI oscillator clock divided by 2 selected as PLL clock entry  【译】@arg 取值一，同样是内部时钟二分频作输入
  *     @arg RCC_PLLSource_HSE_Div1: HSE oscillator clock selected as PLL clock entry  【译】@arg 取值二，外部时钟不分频直接作锁相环输入
  *     @arg RCC_PLLSource_HSE_Div2: HSE oscillator clock divided by 2 selected as PLL clock entry  【译】@arg 取值三，外部时钟二分频后作锁相环输入
  * @param  RCC_PLLMul: specifies the PLL multiplication factor.  【译】@param 参数指定锁相环的倍频系数，决定输出频率
  *   For @b STM32_Connectivity_line_devices, this parameter can be RCC_PLLMul_x where x:{[4,9], 6_5}  【译】互联型可取四到九倍以及六点五倍，共六种
  *   For @b other_STM32_devices, this parameter can be RCC_PLLMul_x where x:[2,16]  【译】其他型号可取二到十六倍，共十五种
  * @retval None  【译】@retval 返回值说明，本函数不返回任何数值
  */	// 函数说明注释结束，下面写函数定义
void RCC_PLLConfig(uint32_t RCC_PLLSource, uint32_t RCC_PLLMul)	// 函数定义，两个参数分别是输入源与倍频系数
{
  uint32_t tmpreg = 0;	// 定义临时变量保存配置寄存器值，先把它清零

  /* Check the parameters */	// 注释说明检查两个参数是否都在允许范围内
  assert_param(IS_RCC_PLL_SOURCE(RCC_PLLSource));	// 用宏检查锁相环输入源是否属于允许的取值
  assert_param(IS_RCC_PLL_MUL(RCC_PLLMul));	// 用宏检查锁相环倍频系数是否合法

  tmpreg = RCC->CFGR;	// 读出时钟配置寄存器的当前值到临时变量
  /* Clear PLLSRC, PLLXTPRE and PLLMUL[3:0] bits */	// 注释说明先清掉原来的输入源、分频与倍频设置
  tmpreg &= CFGR_PLL_Mask;	// 用掩码清掉锁相环相关位，其他时钟配置不动
  /* Set the PLL configuration bits */	// 注释说明把新的输入源与倍频系数写入寄存器
  tmpreg |= RCC_PLLSource | RCC_PLLMul;	// 两个参数已对齐到对应位，按位或就能合并写入
  /* Store the new value */	// 注释说明把结果写回寄存器让配置生效
  RCC->CFGR = tmpreg;	// 一次写入完成配置，避免中间状态被误用
}

/**  【译】锁相环开关函数的说明注释开始，下面逐行翻译
  * @brief  Enables or disables the PLL.  【译】@brief 摘要，开启或者关闭锁相环这个倍频电路
  * @note   The PLL can not be disabled if it is used as system clock.  【译】@note 提醒，锁相环正作系统时钟时不能关闭
  * @param  NewState: new state of the PLL. This parameter can be: ENABLE or DISABLE.  【译】@param 参数只能是使能或禁止两种状态之一
  * @retval None  【译】@retval 返回值说明，本函数不返回任何数值
  */	// 函数说明注释结束，下面开始写函数定义
void RCC_PLLCmd(FunctionalState NewState)	// 使能或关闭主 PLL 时钟的函数，形参取 ENABLE 或 DISABLE，调用后立即生效
{
  /* Check the parameters */	// 先做参数合法性检查，确认传入的新状态属于允许的取值
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用参数合法性检查宏验证，只允许 ENABLE 或 DISABLE 两种状态

  *(__IO uint32_t *) CR_PLLON_BB = (uint32_t)NewState;	// 通过位带别名地址直接写 PLLON 位，一步完成置位或清零，不必读改写
}

#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL) || defined (STM32F10X_CL)	// 条件编译：仅小容量、中容量、大容量超值型或互联型芯片才编译下面代码
/**  【译】函数说明注释块开始，下面逐行翻译该函数的用途、参数与返回值
  * @brief  Configures the PREDIV1 division factor.  【译】@brief 配置 PREDIV1 预分频器的分频系数，决定进入 PLL 之前的时钟
  * @note  【译】@note 使用注意事项，下面两条分别说明调用时机和适用的芯片类型
  *   - This function must be used only when the PLL is disabled.  【译】只能在主 PLL 关闭时调用本函数，否则分频参数不会真正生效
  *   - This function applies only to STM32 Connectivity line and Value line  【译】本函数仅适用于互联型和超值型芯片，其他型号没有这些配置位
  *     devices.  【译】接上一行，指互联型与超值型这两类具体的芯片型号
  * @param  RCC_PREDIV1_Source: specifies the PREDIV1 clock source.  【译】@param RCC_PREDIV1_Source 指定 PREDIV1 的时钟来源，可选值见下面两行
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的两个值之一，填其他内容不会被接受
  *     @arg RCC_PREDIV1_Source_HSE: HSE selected as PREDIV1 clock  【译】@arg 选择外部高速晶振 HSE 作为 PREDIV1 的输入时钟，最常用
  *     @arg RCC_PREDIV1_Source_PLL2: PLL2 selected as PREDIV1 clock  【译】@arg 选择 PLL2 的倍频输出作为 PREDIV1 的输入时钟，用于互联型
  * @note  【译】@note 补充说明，针对超值型芯片给出取值上的限制
  *   For @b STM32_Value_line_devices this parameter is always RCC_PREDIV1_Source_HSE  【译】超值型芯片上该形参固定为外部晶振，写 PLL2 也不会生效
  * @param  RCC_PREDIV1_Div: specifies the PREDIV1 clock division factor.  【译】@param RCC_PREDIV1_Div 指定的分频系数，也就是把输入时钟除以几
  *   This parameter can be RCC_PREDIV1_Divx where x:[1,16]  【译】该形参只能取 Div1 到 Div16，分频范围为一到十六，超出范围断言报错
  * @retval None  【译】@retval 无返回值，配置结果直接写入寄存器，调用后即为新值
  */	// 函数说明注释块到此结束，下面是函数定义的实体代码
void RCC_PREDIV1Config(uint32_t RCC_PREDIV1_Source, uint32_t RCC_PREDIV1_Div)	// 配置 PREDIV1 分频系数的函数，两个形参分别是时钟来源和分频值
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用来暂存寄存器值，先改内存再整体写回
  
  /* Check the parameters */	// 先做参数合法性检查，确认两个形参都落在允许的取值范围内
  assert_param(IS_RCC_PREDIV1_SOURCE(RCC_PREDIV1_Source));	// 检查时钟来源形参，只允许 HSE 或 PLL2 这两种来源
  assert_param(IS_RCC_PREDIV1(RCC_PREDIV1_Div));	// 检查分频系数形参，只允许一到十六这些预定义宏

  tmpreg = RCC->CFGR2;	// 读出 CFGR2 寄存器当前值到临时变量，避免破坏其他位的设置
  /* Clear PREDIV1[3:0] and PREDIV1SRC bits */	// 用按位与运算清零分频位和来源选择位，为写入新值腾出位置
  tmpreg &= ~(CFGR2_PREDIV1 | CFGR2_PREDIV1SRC);	// 取反后做按位与，把 PREDIV1 的四个分频位和来源位全部清成零
  /* Set the PREDIV1 clock source and division factor */	// 把新的时钟来源和分频系数按位或进去，一次写入两项配置
  tmpreg |= RCC_PREDIV1_Source | RCC_PREDIV1_Div ;	// 按位或合并两个形参，两段位域互不重叠所以可以直接拼接
  /* Store the new value */	// 把改好的临时值写回寄存器，让配置在硬件上真正生效
  RCC->CFGR2 = tmpreg;	// 写回 CFGR2，硬件立即按新的预分频系数工作
}
#endif	// 结束条件编译，非互联型和非超值型芯片不编译这段代码

#ifdef STM32F10X_CL	// 条件编译：只有互联型芯片才编译下面 PREDIV2 相关函数
/**  【译】PLL2 预分频函数的说明注释块开始，下面逐行翻译各条说明
  * @brief  Configures the PREDIV2 division factor.  【译】@brief 配置 PREDIV2 预分频器的分频系数，为 PLL2 和 PLL3 提供输入
  * @note  【译】@note 使用注意事项，说明调用时机和适用的芯片类型
  *   - This function must be used only when both PLL2 and PLL3 are disabled.  【译】必须同时关闭 PLL2 和 PLL3 之后才能调用，否则分频值不生效
  *   - This function applies only to STM32 Connectivity line devices.  【译】本函数仅适用于互联型芯片，其他型号没有 PREDIV2 寄存器
  * @param  RCC_PREDIV2_Div: specifies the PREDIV2 clock division factor.  【译】@param RCC_PREDIV2_Div 指定 PREDIV2 的分频系数，也就是输入时钟除以几
  *   This parameter can be RCC_PREDIV2_Divx where x:[1,16]  【译】该形参只能取 Div1 到 Div16，分频范围为一到十六，超出即报错
  * @retval None  【译】@retval 无返回值，结果直接写入时钟配置寄存器，调用后生效
  */	// 说明注释块到此结束，紧接着就是函数定义的实体代码
void RCC_PREDIV2Config(uint32_t RCC_PREDIV2_Div)	// 配置 PREDIV2 分频系数的函数，唯一形参就是分频值
{
  uint32_t tmpreg = 0;	// 定义临时变量并初始化为零，用于暂存时钟寄存器的当前值

  /* Check the parameters */	// 先检查形参合法性，非法的分频值会被断言直接拦下
  assert_param(IS_RCC_PREDIV2(RCC_PREDIV2_Div));	// 确认分频系数是一到十六对应的预定义宏，防止写坏寄存器

  tmpreg = RCC->CFGR2;	// 读出现有的 CFGR2 值，保留其中其他位域的原有设置
  /* Clear PREDIV2[3:0] bits */	// 把 PREDIV2 的四个分频位清零，准备写入新的分频系数
  tmpreg &= ~CFGR2_PREDIV2;	// 取反后做按位与，只清这四位，不影响同一寄存器里的其他配置
  /* Set the PREDIV2 division factor */	// 把新的分频系数按位或进临时值，完成本字段的赋值
  tmpreg |= RCC_PREDIV2_Div;	// 按位或写入分频值，宏里已经把它放在了正确的位位置上
  /* Store the new value */	// 把最终的临时值写回寄存器，使新的分频立刻生效
  RCC->CFGR2 = tmpreg;	// 写回 CFGR2，PREDIV2 就开始按新的系数分频，为 PLL2 和 PLL3 提供时钟
}

/**  【译】PLL2 倍频配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the PLL2 multiplication factor.  【译】@brief 配置 PLL2 的倍频系数，决定输出频率是输入频率的多少倍
  * @note  【译】@note 注意事项，说明调用条件和适用的芯片类型
  *   - This function must be used only when the PLL2 is disabled.  【译】只能在 PLL2 关闭时调用，运行中改倍频会导致输出失锁
  *   - This function applies only to STM32 Connectivity line devices.  【译】本函数仅适用于互联型芯片，其他型号没有 PLL2 这个倍频器
  * @param  RCC_PLL2Mul: specifies the PLL2 multiplication factor.  【译】@param RCC_PLL2Mul 指定 PLL2 的倍频系数，即输出等于输入乘以几
  *   This parameter can be RCC_PLL2Mul_x where x:{[8,14], 16, 20}  【译】该形参只能取八到十四、十六或二十这些预定义倍频值
  * @retval None  【译】@retval 无返回值，倍频设置直接写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是 PLL2 倍频函数的定义
void RCC_PLL2Config(uint32_t RCC_PLL2Mul)	// 配置 PLL2 倍频系数的函数，唯一形参就是倍频值
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用来保存寄存器的中间计算结果

  /* Check the parameters */	// 先做参数合法性检查，倍频值不合法会触发断言并停下
  assert_param(IS_RCC_PLL2_MUL(RCC_PLL2Mul));	// 确认倍频系数在允许清单内，避免写入硬件保留编码

  tmpreg = RCC->CFGR2;	// 读出 CFGR2 当前值，保护其他位域不被这次操作误改
  /* Clear PLL2Mul[3:0] bits */	// 清零 PLL2 的四个倍频位，让新的倍频编码可以干净写入
  tmpreg &= ~CFGR2_PLL2MUL;	// 按位与上取反的掩码，只清这四位，其余位保持原样
  /* Set the PLL2 configuration bits */	// 把新的倍频编码按位或进去，完成 PLL2 的倍频设置
  tmpreg |= RCC_PLL2Mul;	// 按位或写入倍频宏，该宏的位位置与掩码完全对应
  /* Store the new value */	// 把改好的值写回寄存器，让新的倍频配置真正生效
  RCC->CFGR2 = tmpreg;	// 写回 CFGR2，PLL2 下次启动时就按新的倍频工作
}


/**  【译】PLL2 开关函数的说明注释块开始，下面逐行翻译各条说明
  * @brief  Enables or disables the PLL2.  【译】@brief 使能或关闭 PLL2 时钟，决定这个倍频器是否开始工作
  * @note  【译】@note 注意事项，说明关闭限制和适用的芯片类型
  *   - The PLL2 can not be disabled if it is used indirectly as system clock  【译】若 PLL2 被间接用作系统时钟的输入，则不允许关闭它
  *     (i.e. it is used as PLL clock entry that is used as System clock).  【译】也就是 PLL2 作为主 PLL 输入、而主 PLL 又作为系统时钟的情形
  *   - This function applies only to STM32 Connectivity line devices.  【译】本函数仅适用于互联型芯片，其他型号没有 PLL2 开关位
  * @param  NewState: new state of the PLL2. This parameter can be: ENABLE or DISABLE.  【译】@param NewState 指定 PLL2 的新状态，也就是打开还是关闭，只能填 ENABLE 或 DISABLE
  * @retval None  【译】@retval 无返回值，开关状态直接写入时钟配置寄存器位
  */	// 说明注释块到此结束，接下来就是 PLL2 开关函数的定义
void RCC_PLL2Cmd(FunctionalState NewState)	// PLL2 开关函数定义，形参是新状态，取使能或关闭
{
  /* Check the parameters */	// 先做参数合法性检查，确认新状态的取值是否合法
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用宏确认形参只能是 ENABLE 或 DISABLE，防止误传数字

  *(__IO uint32_t *) CR_PLL2ON_BB = (uint32_t)NewState;	// 通过位带别名地址直接写 PLL2ON 位，赋值即生效
}


/**  【译】PLL3 倍频配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the PLL3 multiplication factor.  【译】@brief 配置 PLL3 的倍频系数，决定输出的频率是输入的多少倍
  * @note  【译】@note 注意事项，说明调用条件和适用的芯片范围
  *   - This function must be used only when the PLL3 is disabled.  【译】只能在 PLL3 关闭时调用，否则新的倍频值不会真正生效
  *   - This function applies only to STM32 Connectivity line devices.  【译】本函数仅适用于互联型芯片，其他型号没有 PLL3 这个倍频器
  * @param  RCC_PLL3Mul: specifies the PLL3 multiplication factor.  【译】@param RCC_PLL3Mul 指定 PLL3 的倍频系数，即输出等于输入乘以几
  *   This parameter can be RCC_PLL3Mul_x where x:{[8,14], 16, 20}  【译】该形参只能取八到十四、十六或二十这些预定义倍频值
  * @retval None  【译】@retval 无返回值，配置结果写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是 PLL3 倍频函数的定义
void RCC_PLL3Config(uint32_t RCC_PLL3Mul)	// 配置 PLL3 倍频系数的函数，唯一形参就是倍频值
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用于暂存寄存器里的当前值

  /* Check the parameters */	// 先做参数合法性检查，倍频值不合法会触发断言
  assert_param(IS_RCC_PLL3_MUL(RCC_PLL3Mul));	// 确认倍频系数在允许清单内，避免写入硬件保留编码

  tmpreg = RCC->CFGR2;	// 读出 CFGR2 的当前值，保留其他位域的原有设置
  /* Clear PLL3Mul[3:0] bits */	// 清零 PLL3 的四个倍频位，为写入新的倍频编码做准备
  tmpreg &= ~CFGR2_PLL3MUL;	// 取反掩码后做按位与，只清这四位，不影响相邻的位
  /* Set the PLL3 configuration bits */	// 把新的倍频编码按位或进去，完成 PLL3 的倍频设置
  tmpreg |= RCC_PLL3Mul;	// 按位或写入倍频宏，宏中已经含有正确的位偏移量
  /* Store the new value */	// 把最终的值写回寄存器，让新的配置立即生效
  RCC->CFGR2 = tmpreg;	// 写回 CFGR2，PLL3 启动后就按新倍频运行，供音频外设使用
}


/**  【译】PLL3 开关函数的说明注释块开始，下面逐行翻译注释
  * @brief  Enables or disables the PLL3.  【译】@brief 使能或关闭 PLL3 时钟，控制这个倍频器是否开始工作
  * @note   This function applies only to STM32 Connectivity line devices.  【译】@note 本函数仅适用于互联型芯片，其他型号没有 PLL3 开关位
  * @param  NewState: new state of the PLL3. This parameter can be: ENABLE or DISABLE.  【译】@param NewState 指定 PLL3 的新状态，也就是打开还是关闭，只能填 ENABLE 或 DISABLE
  * @retval None  【译】@retval 无返回值，开关操作直接作用在寄存器位上
  */	// 说明注释块到此结束，下面开始 PLL3 开关函数的定义
void RCC_PLL3Cmd(FunctionalState NewState)	// PLL3 开关函数定义，形参是新状态，取使能或关闭
{
  /* Check the parameters */	// 先做参数合法性检查，确认新状态的取值是否合法

  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用宏检查形参只能是 ENABLE 或 DISABLE，避免传入非法数值
  *(__IO uint32_t *) CR_PLL3ON_BB = (uint32_t)NewState;	// 通过位带别名地址直接写 PLL3ON 位，一行就完成开关动作
}
#endif /* STM32F10X_CL */	// 结束互联型专用代码段，非互联型芯片不编译这些函数

/**  【译】系统时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the system clock (SYSCLK).  【译】@brief 配置系统时钟源，也就是选择 CPU 和总线时钟的源头
  * @param  RCC_SYSCLKSource: specifies the clock source used as system clock.  【译】@param RCC_SYSCLKSource 指定用作系统时钟的时钟源，取值见下面三行
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的三个值之一，填其他内容无效
  *     @arg RCC_SYSCLKSource_HSI: HSI selected as system clock  【译】@arg 选择内部高速振荡器 HSI 作为系统时钟，精度低但无需外部晶振
  *     @arg RCC_SYSCLKSource_HSE: HSE selected as system clock  【译】@arg 选择外部高速晶振 HSE 作为系统时钟，精度高且稳定
  *     @arg RCC_SYSCLKSource_PLLCLK: PLL selected as system clock  【译】@arg 选择主 PLL 输出作为系统时钟，这是最常用的高速方案
  * @retval None  【译】@retval 无返回值，切换结果写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是系统时钟配置函数的定义
void RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource)	// 系统时钟源配置函数，形参是要切换过去的那个时钟源
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用来暂存寄存器值再做位操作
  /* Check the parameters */	// 先做参数合法性检查，时钟源不合法会被断言拦下
  assert_param(IS_RCC_SYSCLK_SOURCE(RCC_SYSCLKSource));	// 确认时钟源取值只能是内部高速、外部高速或 PLL 三者之一
  tmpreg = RCC->CFGR;	// 读出 CFGR 寄存器的当前值，保证其他位域不被改动
  /* Clear SW[1:0] bits */	// 清零 SW 这两位选择位，准备写入新的系统时钟源
  tmpreg &= CFGR_SW_Mask;	// 与上复位掩码，把 SW 位段清成零而保留其他位
  /* Set SW[1:0] bits according to RCC_SYSCLKSource value */	// 把形参给出的时钟源编码按位或进去，完成时钟源选择
  tmpreg |= RCC_SYSCLKSource;	// 按位或写入时钟源宏，该宏的低两位正好对应 SW 位段
  /* Store the new value */	// 把改好的值写回寄存器，硬件随即开始切换时钟源
  RCC->CFGR = tmpreg;	// 写回 CFGR，切换后可用状态查询函数确认是否已经生效
}

/**  【译】查询系统时钟源函数的说明注释块开始，下面逐行翻译
  * @brief  Returns the clock source used as system clock.  【译】@brief 返回当前实际作为系统时钟的时钟源，返回的是状态位编码
  * @param  None  【译】@param 无参数，该函数不需要任何外部输入
  * @retval The clock source used as system clock. The returned value can  【译】@retval 返回当前系统时钟源，可能的取值见下面三行
  *   be one of the following:  【译】接上一行，说明返回值可能出现的几个具体取值
  *     - 0x00: HSI used as system clock  【译】返回值为零表示正在使用内部高速振荡器 HSI 作系统时钟
  *     - 0x04: HSE used as system clock  【译】返回值为四表示正在使用外部高速晶振 HSE 作系统时钟
  *     - 0x08: PLL used as system clock  【译】返回值为八表示正在使用主 PLL 输出作系统时钟
  */	// 说明注释块到此结束，下面是查询函数的定义本体
uint8_t RCC_GetSYSCLKSource(void)	// 查询系统时钟源函数，无参数，返回一个字节的状态编码
{
  return ((uint8_t)(RCC->CFGR & CFGR_SWS_Mask));	// 读取 CFGR 中的 SWS 状态位并转成字节返回，表示当前实际时钟源
}

/**  【译】AHB 时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the AHB clock (HCLK).  【译】@brief 配置 AHB 总线时钟 HCLK，也就是常说的内核与总线频率
  * @param  RCC_SYSCLK: defines the AHB clock divider. This clock is derived from  【译】@param RCC_SYSCLK 指定 AHB 时钟的分频系数，该时钟由系统时钟分频得到
  *   the system clock (SYSCLK).  【译】接上一行，说明 AHB 时钟的来源就是系统时钟
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的分频值之一，不能随意填写
  *     @arg RCC_SYSCLK_Div1: AHB clock = SYSCLK  【译】@arg 不分频，AHB 时钟就等于系统时钟，是最快的一档
  *     @arg RCC_SYSCLK_Div2: AHB clock = SYSCLK/2  【译】@arg 二分频，AHB 时钟为系统时钟的一半，可降低功耗
  *     @arg RCC_SYSCLK_Div4: AHB clock = SYSCLK/4  【译】@arg 四分频，AHB 时钟降为系统时钟的四分之一
  *     @arg RCC_SYSCLK_Div8: AHB clock = SYSCLK/8  【译】@arg 八分频，AHB 时钟降为系统时钟的八分之一
  *     @arg RCC_SYSCLK_Div16: AHB clock = SYSCLK/16  【译】@arg 十六分频，用于超低功耗或需要降频运行的场景
  *     @arg RCC_SYSCLK_Div64: AHB clock = SYSCLK/64  【译】@arg 六十四分频，进一步降低 AHB 总线的频率，常用于降功耗
  *     @arg RCC_SYSCLK_Div128: AHB clock = SYSCLK/128  【译】@arg 一百二十八分频，只在对速度要求极低时才使用
  *     @arg RCC_SYSCLK_Div256: AHB clock = SYSCLK/256  【译】@arg 二百五十六分频，常见于低功耗低速运行的场合
  *     @arg RCC_SYSCLK_Div512: AHB clock = SYSCLK/512  【译】@arg 五百一十二分频，这是最慢的一档 AHB 频率
  * @retval None  【译】@retval 无返回值，结果写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是 AHB 时钟配置函数定义
void RCC_HCLKConfig(uint32_t RCC_SYSCLK)	// AHB 时钟配置函数，形参是相对系统时钟的分频系数
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用于位操作时暂存寄存器的值
  /* Check the parameters */	// 先做参数合法性检查，分频值不合法会被断言拦下
  assert_param(IS_RCC_HCLK(RCC_SYSCLK));	// 确认分频系数是九档合法值之一，避免写入保留编码
  tmpreg = RCC->CFGR;	// 读出 CFGR 的当前值，保留其他时钟位域的原配置
  /* Clear HPRE[3:0] bits */	// 清零 HPRE 这四位分频位，为写入新值腾出位置
  tmpreg &= CFGR_HPRE_Reset_Mask;	// 与上复位掩码，把 AHB 分频位段整体清零
  /* Set HPRE[3:0] bits according to RCC_SYSCLK value */	// 把形参的分频编码按位或进去，确定新的 AHB 频率
  tmpreg |= RCC_SYSCLK;	// 按位或写入分频宏，该宏已经对齐到 HPRE 位段
  /* Store the new value */	// 把最终值写回寄存器，AHB 时钟立刻按新的分频工作
  RCC->CFGR = tmpreg;	// 写回 CFGR，到这里 AHB 总线时钟的配置就完成了
}

/**  【译】低速 APB 时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the Low Speed APB clock (PCLK1).  【译】@brief 配置低速 APB 总线时钟 PCLK1，供大多数外设使用
  * @param  RCC_HCLK: defines the APB1 clock divider. This clock is derived from  【译】@param RCC_HCLK 指定 APB1 时钟的分频系数，该时钟由 AHB 时钟分频得到
  *   the AHB clock (HCLK).  【译】接上一行，说明 PCLK1 由 AHB 时钟分频得到，是它的下一级
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的五档分频值之一
  *     @arg RCC_HCLK_Div1: APB1 clock = HCLK  【译】@arg 不分频，APB1 时钟就直接等于 AHB 时钟，是速度最高的一档
  *     @arg RCC_HCLK_Div2: APB1 clock = HCLK/2  【译】@arg 二分频，APB1 时钟为 AHB 时钟的一半，功耗更低
  *     @arg RCC_HCLK_Div4: APB1 clock = HCLK/4  【译】@arg 四分频，APB1 时钟降为 AHB 时钟的四分之一，多数外设用这档
  *     @arg RCC_HCLK_Div8: APB1 clock = HCLK/8  【译】@arg 八分频，常用于降低外设功耗和电磁干扰
  *     @arg RCC_HCLK_Div16: APB1 clock = HCLK/16  【译】@arg 十六分频，这是 APB1 允许的最低频率档
  * @retval None  【译】@retval 无返回值，配置直接写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是低速 APB 时钟配置函数
void RCC_PCLK1Config(uint32_t RCC_HCLK)	// 低速 APB 时钟配置函数，形参是相对 AHB 的分频系数
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，暂存寄存器的中间计算结果
  /* Check the parameters */	// 先做参数合法性检查，分频值非法会触发断言
  assert_param(IS_RCC_PCLK(RCC_HCLK));	// 确认分频系数属于五档合法值，防止写坏时钟树
  tmpreg = RCC->CFGR;	// 读出 CFGR 的当前值，避免改动其他位域的设置
  /* Clear PPRE1[2:0] bits */	// 清零 PPRE1 这三位分频位，为写入新值腾出位置
  tmpreg &= CFGR_PPRE1_Reset_Mask;	// 用复位掩码做按位与，只清 APB1 分频位段
  /* Set PPRE1[2:0] bits according to RCC_HCLK value */	// 把形参的分频编码按位或进去，设定 APB1 的时钟频率
  tmpreg |= RCC_HCLK;	// 按位或写入分频宏，宏值已经对齐到 PPRE1 位段
  /* Store the new value */	// 把最终值写回寄存器，APB1 立刻按新的分频运行
  RCC->CFGR = tmpreg;	// 写回 CFGR，到这里低速 APB 时钟配置完成
}

/**  【译】高速 APB 时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the High Speed APB clock (PCLK2).  【译】@brief 配置高速 APB 总线时钟 PCLK2，主要供 GPIO 和 ADC 等使用
  * @param  RCC_HCLK: defines the APB2 clock divider. This clock is derived from  【译】@param RCC_HCLK 指定 APB2 时钟的分频系数，该时钟由 AHB 时钟分频得到
  *   the AHB clock (HCLK).  【译】接上一行，说明 PCLK2 同样由 AHB 时钟分频得到
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的五档分频值之一
  *     @arg RCC_HCLK_Div1: APB2 clock = HCLK  【译】@arg 不分频，APB2 时钟等于 AHB 时钟，外设跑得最快
  *     @arg RCC_HCLK_Div2: APB2 clock = HCLK/2  【译】@arg 二分频，APB2 时钟为 AHB 时钟的一半，比较常用
  *     @arg RCC_HCLK_Div4: APB2 clock = HCLK/4  【译】@arg 四分频，APB2 时钟降为 AHB 时钟的四分之一
  *     @arg RCC_HCLK_Div8: APB2 clock = HCLK/8  【译】@arg 八分频，适合对速度要求不高的外设使用
  *     @arg RCC_HCLK_Div16: APB2 clock = HCLK/16  【译】@arg 十六分频，这是 APB2 允许的最低频率档
  * @retval None  【译】@retval 无返回值，结果写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是高速 APB 时钟配置函数
void RCC_PCLK2Config(uint32_t RCC_HCLK)	// 高速 APB 时钟配置函数，形参是相对 AHB 的分频系数
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用于暂存寄存器里的原值
  /* Check the parameters */	// 先做参数合法性检查，分频值不合法会触发断言
  assert_param(IS_RCC_PCLK(RCC_HCLK));	// 确认分频系数属于五档合法值，保证时钟树安全
  tmpreg = RCC->CFGR;	// 读出 CFGR 的当前值，保护其他位域不被误改
  /* Clear PPRE2[2:0] bits */	// 清零 PPRE2 这三位分频位，准备写入新的分频值
  tmpreg &= CFGR_PPRE2_Reset_Mask;	// 按位与上复位掩码，只清 APB2 的分频位段
  /* Set PPRE2[2:0] bits according to RCC_HCLK value */	// 把形参的分频编码左移后或进去，对齐到 PPRE2 位段
  tmpreg |= RCC_HCLK << 3;	// 左移三位是因为 APB2 分频位在寄存器中的起始位置比 APB1 高三
  /* Store the new value */	// 把最终值写回寄存器，APB2 立刻按新的分频工作
  RCC->CFGR = tmpreg;	// 写回 CFGR，到这里高速 APB 时钟配置完成
}

/**  【译】RCC 中断使能函数的说明注释块开始，下面逐行翻译
  * @brief  Enables or disables the specified RCC interrupts.  【译】@brief 使能或关闭指定的 RCC 中断，例如各种时钟就绪中断
  * @param  RCC_IT: specifies the RCC interrupt sources to be enabled or disabled.  【译】@param RCC_IT 指定要开启或关闭的 RCC 中断源，可以多位组合
  *  【译】下面按芯片类型分别列出可用的中断源清单
  *   For @b STM32_Connectivity_line_devices, this parameter can be any combination  【译】互联型芯片上该形参可以是下面七个中断源中任意几个的组合
  *   of the following values  【译】接上一行，说明这些值可以用按位或的方式组合起来使用
  *     @arg RCC_IT_LSIRDY: LSI ready interrupt  【译】@arg 内部低速振荡器 LSI 就绪中断，常给独立看门狗使用
  *     @arg RCC_IT_LSERDY: LSE ready interrupt  【译】@arg 外部低速晶振 LSE 就绪中断，常用于实时时钟
  *     @arg RCC_IT_HSIRDY: HSI ready interrupt  【译】@arg 内部高速振荡器 HSI 就绪中断，系统上电默认用它
  *     @arg RCC_IT_HSERDY: HSE ready interrupt  【译】@arg 外部高速晶振 HSE 就绪中断，常用来判断起振是否成功
  *     @arg RCC_IT_PLLRDY: PLL ready interrupt  【译】@arg 主 PLL 锁定就绪中断，切换时钟前常等待这个标志
  *     @arg RCC_IT_PLL2RDY: PLL2 ready interrupt  【译】@arg PLL2 锁定就绪中断，只有互联型芯片才有这一位
  *     @arg RCC_IT_PLL3RDY: PLL3 ready interrupt  【译】@arg PLL3 锁定就绪中断，只有互联型芯片才有这一位
  *  【译】以上是互联型芯片可用的中断源列表，其他型号没有后两个
  *   For @b other_STM32_devices, this parameter can be any combination of the  【译】其他型号芯片上该形参可以是下面五个中断源中任意几个的组合
  *   following values  【译】接上一行，说明这些值同样可以用按位或组合使用
  *     @arg RCC_IT_LSIRDY: LSI ready interrupt  【译】@arg 内部低速振荡器 LSI 就绪中断，供独立看门狗计数
  *     @arg RCC_IT_LSERDY: LSE ready interrupt  【译】@arg 外部低速晶振 LSE 就绪中断，常给实时时钟提供时钟
  *     @arg RCC_IT_HSIRDY: HSI ready interrupt  【译】@arg 内部高速振荡器 HSI 就绪中断，上电后最先就绪
  *     @arg RCC_IT_HSERDY: HSE ready interrupt  【译】@arg 外部高速晶振 HSE 就绪中断，可判断晶振是否起振
  *     @arg RCC_IT_PLLRDY: PLL ready interrupt  【译】@arg 主 PLL 锁定就绪中断，锁定后才可切换系统时钟
  *  【译】以上是其他型号芯片可用的中断源列表
  * @param  NewState: new state of the specified RCC interrupts.  【译】@param NewState 指定这些中断的新状态，即开启或关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】该形参只能填 ENABLE 或 DISABLE，不能传其他值
  * @retval None  【译】@retval 无返回值，中断开关直接写入寄存器
  */	// 说明注释块到此结束，下面是 RCC 中断配置函数的定义
void RCC_ITConfig(uint8_t RCC_IT, FunctionalState NewState)	// RCC 中断配置函数，两个形参分别是中断源和新状态
{
  /* Check the parameters */	// 先做参数合法性检查，两个形参都要逐一检查
  assert_param(IS_RCC_IT(RCC_IT));	// 确认中断源编码合法，只允许预定义的中断位组合
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 确认新状态只能是 ENABLE 或 DISABLE 这两个值
  if (NewState != DISABLE)	// 若要求使能，就走进这个分支做置位操作
  {
    /* Perform Byte access to RCC_CIR bits to enable the selected interrupts */	// 用字节访问方式写时钟中断寄存器，把选中的位置一来开启中断
    *(__IO uint8_t *) CIR_BYTE2_ADDRESS |= RCC_IT;	// 按字节读改写对应字节，只动中断使能位，不影响其他位
  }
  else	// 否则走进关闭分支，做清零操作把选中的中断关掉
  {
    /* Perform Byte access to RCC_CIR bits to disable the selected interrupts */	// 同样用字节访问写时钟中断寄存器，把选中位清零以关闭中断
    *(__IO uint8_t *) CIR_BYTE2_ADDRESS &= (uint8_t)~RCC_IT;	// 取反后做按位与，只清掉需要关闭的那些中断使能位
  }
}

#ifndef STM32F10X_CL	// 条件编译：非互联型芯片才编译下面的 USB 时钟函数
/**  【译】USB 时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the USB clock (USBCLK).  【译】@brief 配置 USB 时钟，USB 通信要求严格的四十八兆赫兹频率
  * @param  RCC_USBCLKSource: specifies the USB clock source. This clock is  【译】@param RCC_USBCLKSource 指定 USB 时钟的来源，该时钟由 PLL 输出分频得到
  *   derived from the PLL output.  【译】接上一行，说明 USB 时钟只能来自主 PLL 的输出
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的两个值之一
  *     @arg RCC_USBCLKSource_PLLCLK_1Div5: PLL clock divided by 1,5 selected as USB  【译】@arg 选择 PLL 时钟除以一点五作为 USB 时钟，适合低主频方案
  *                                     clock source  【译】接上一行，说明这是 USB 时钟源的选项之一
  *     @arg RCC_USBCLKSource_PLLCLK_Div1: PLL clock selected as USB clock source  【译】@arg 选择 PLL 时钟直接作为 USB 时钟，不再分频
  * @retval None  【译】@retval 无返回值，选择结果写入时钟配置寄存器位
  */	// 说明注释块到此结束，下面是 USB 时钟配置函数的定义
void RCC_USBCLKConfig(uint32_t RCC_USBCLKSource)	// USB 时钟配置函数，形参为 USB 时钟的来源选择
{
  /* Check the parameters */	// 先做参数合法性检查，确认来源的取值是否合法
  assert_param(IS_RCC_USBCLK_SOURCE(RCC_USBCLKSource));	// 确认形参是预定义的两个 USB 时钟源之一

  *(__IO uint32_t *) CFGR_USBPRE_BB = RCC_USBCLKSource;	// 通过位带别名地址直接写 USB 预分频位，一行完成配置
}
#else	// 否则是互联型芯片，编译下面的 OTG 全速时钟函数
/**  【译】USB OTG 全速时钟配置函数的说明注释块开始
  * @brief  Configures the USB OTG FS clock (OTGFSCLK).  【译】@brief 配置 USB OTG 全速控制器的时钟，互联型芯片用它
  *   This function applies only to STM32 Connectivity line devices.  【译】本函数仅适用于互联型芯片，其他型号没有这个分频位
  * @param  RCC_OTGFSCLKSource: specifies the USB OTG FS clock source.  【译】@param RCC_OTGFSCLKSource 指定 USB OTG 全速时钟的来源
  *   This clock is derived from the PLL output.  【译】该时钟同样由主 PLL 输出分频得到，需要保证四十八兆
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的两个值之一
  *     @arg  RCC_OTGFSCLKSource_PLLVCO_Div3: PLL VCO clock divided by 2 selected as USB OTG FS clock source  【译】@arg 选择 PLL 压控振荡时钟三分频作为 OTG 时钟，宏名以三为准
  *     @arg  RCC_OTGFSCLKSource_PLLVCO_Div2: PLL VCO clock divided by 2 selected as USB OTG FS clock source  【译】@arg 选择 PLL 压控振荡时钟二分频作为 OTG 时钟，用于互联型芯片
  * @retval None  【译】@retval 无返回值，配置直接写入时钟配置寄存器位
  */	// 说明注释块到此结束，下面是 OTG 时钟配置函数定义
void RCC_OTGFSCLKConfig(uint32_t RCC_OTGFSCLKSource)	// USB OTG 全速时钟配置函数，形参为时钟来源选择
{
  /* Check the parameters */	// 先做参数合法性检查，确认来源的取值是否合法
  assert_param(IS_RCC_OTGFSCLK_SOURCE(RCC_OTGFSCLKSource));	// 确认形参是预定义的两个 OTG 时钟源之一

  *(__IO uint32_t *) CFGR_OTGFSPRE_BB = RCC_OTGFSCLKSource;	// 通过位带别名地址直接写 OTG 预分频位，完成配置
}
#endif /* STM32F10X_CL */	// 结束条件编译，两种芯片各自编译自己的 USB 时钟函数

/**  【译】ADC 时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the ADC clock (ADCCLK).  【译】@brief 配置 ADC 模数转换器的时钟，该频率有严格的上限
  * @param  RCC_PCLK2: defines the ADC clock divider. This clock is derived from  【译】@param RCC_PCLK2 指定 ADC 时钟的分频系数，由 APB2 时钟分频得到
  *   the APB2 clock (PCLK2).  【译】接上一行，说明 ADC 时钟的来源是 APB2 时钟
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的四档分频值之一
  *     @arg RCC_PCLK2_Div2: ADC clock = PCLK2/2  【译】@arg 二分频，ADC 时钟为 APB2 时钟的一半
  *     @arg RCC_PCLK2_Div4: ADC clock = PCLK2/4  【译】@arg 四分频，ADC 时钟降为 APB2 时钟的四分之一
  *     @arg RCC_PCLK2_Div6: ADC clock = PCLK2/6  【译】@arg 六分频，ADC 时钟为 APB2 时钟的六分之一
  *     @arg RCC_PCLK2_Div8: ADC clock = PCLK2/8  【译】@arg 八分频，速度最慢但最省电，适合低功耗场合
  * @retval None  【译】@retval 无返回值，结果写入时钟配置寄存器
  */	// 说明注释块到此结束，下面是 ADC 时钟配置函数的定义
void RCC_ADCCLKConfig(uint32_t RCC_PCLK2)	// ADC 时钟配置函数，形参为相对 APB2 的分频系数
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，暂存寄存器值用于位操作
  /* Check the parameters */	// 先做参数合法性检查，分频值不合法会触发断言
  assert_param(IS_RCC_ADCCLK(RCC_PCLK2));	// 确认分频系数是四档合法值之一，避免让 ADC 超频
  tmpreg = RCC->CFGR;	// 读出 CFGR 的当前值，保留其他时钟配置不变
  /* Clear ADCPRE[1:0] bits */	// 清零 ADCPRE 这两位分频位，准备写入新的分频值
  tmpreg &= CFGR_ADCPRE_Reset_Mask;	// 按位与上复位掩码，只清 ADC 的预分频位段
  /* Set ADCPRE[1:0] bits according to RCC_PCLK2 value */	// 把形参的分频编码按位或进去，设定 ADC 的时钟频率
  tmpreg |= RCC_PCLK2;	// 按位或写入分频宏，宏值已经对齐到 ADCPRE 位段
  /* Store the new value */	// 把最终值写回寄存器，ADC 立刻按新的分频工作
  RCC->CFGR = tmpreg;	// 写回 CFGR，到这里 ADC 模数转换器的时钟配置完成
}

#ifdef STM32F10X_CL	// 条件编译：只有互联型芯片才编译下面的 I2S2 时钟函数
/**  【译】I2S2 时钟配置函数的说明注释块开始，下面逐行翻译
  * @brief  Configures the I2S2 clock source(I2S2CLK).  【译】@brief 配置 I2S2 音频接口的时钟源，决定采样率的基准
  * @note  【译】@note 注意事项，说明调用时机与适用的芯片类型
  *   - This function must be called before enabling I2S2 APB clock.  【译】必须在使能 I2S2 的 APB 时钟之前调用，否则配置无效
  *   - This function applies only to STM32 Connectivity line devices.  【译】本函数仅适用于互联型芯片，其他型号没有这个时钟选择位
  * @param  RCC_I2S2CLKSource: specifies the I2S2 clock source.  【译】@param RCC_I2S2CLKSource 指定 I2S2 的时钟来源
  *   This parameter can be one of the following values:  【译】该形参只能取下面列出的两个值之一
  *     @arg RCC_I2S2CLKSource_SYSCLK: system clock selected as I2S2 clock entry  【译】@arg 选择系统时钟作为 I2S2 的输入时钟，最常用
  *     @arg RCC_I2S2CLKSource_PLL3_VCO: PLL3 VCO clock selected as I2S2 clock entry  【译】@arg 选择 PLL3 压控振荡时钟作为 I2S2 的输入时钟
  * @retval None  【译】@retval 无返回值，选择结果写入时钟配置寄存器位
  */	// 说明注释块到此结束，下面是 I2S2 时钟配置函数定义
void RCC_I2S2CLKConfig(uint32_t RCC_I2S2CLKSource)	// I2S2 时钟源配置函数，形参为 I2S2 的时钟来源选择
{
  /* Check the parameters */	// 先做参数合法性检查，确认来源的取值是否合法
  assert_param(IS_RCC_I2S2CLK_SOURCE(RCC_I2S2CLKSource));	// 确认形参是预定义的两个 I2S2 时钟源之一

  *(__IO uint32_t *) CFGR2_I2S2SRC_BB = RCC_I2S2CLKSource;	// 通过位带别名地址直接写 I2S2 时钟源位，完成配置
}

/**  【译】下一个函数的说明注释块开始，其内容在下一段行范围里翻译
  * @brief  Configures the I2S3 clock source(I2S2CLK).  【译】@brief 函数说明：配置 I2S3 接口的时钟来源，也就是决定 I2S2CLK 由谁提供。
  * @note  【译】@note 注意事项：调用本函数之前，要先了解下面列出的两条使用限制。
  *   - This function must be called before enabling I2S3 APB clock.  【译】必须先在使能 I2S3 的 APB 总线时钟之前调用本函数，否则配置会被忽略。
  *   - This function applies only to STM32 Connectivity line devices.  【译】本函数只适用于 STM32 互联型器件，其他型号根本没有这个时钟选择位。
  * @param  RCC_I2S3CLKSource: specifies the I2S3 clock source.  【译】@param RCC_I2S3CLKSource 参数：指定 I2S3 使用哪一个时钟源作为输入。
  *   This parameter can be one of the following values:  【译】该参数只能从下面列出的两个取值中挑选一个，不能填其他数值。
  *     @arg RCC_I2S3CLKSource_SYSCLK: system clock selected as I2S3 clock entry  【译】@arg 取值 SYSCLK：把系统时钟选作 I2S3 的输入，此时不再额外分频。
  *     @arg RCC_I2S3CLKSource_PLL3_VCO: PLL3 VCO clock selected as I2S3 clock entry  【译】@arg 取值 PLL3_VCO：把 PLL3 压控振荡器的输出选作 I2S3 的时钟输入。
  * @retval None  【译】@retval 返回值：无，本函数只改寄存器，不向调用者返回任何数据。
  */
void RCC_I2S3CLKConfig(uint32_t RCC_I2S3CLKSource)	// 函数 RCC_I2S3CLKConfig 定义：形参是要写进寄存器的 I2S3 时钟源选择值。
{
  /* Check the parameters */	// 先做参数合法性检查，把错误的取值在调试阶段就拦下来，避免写坏寄存器。
  assert_param(IS_RCC_I2S3CLK_SOURCE(RCC_I2S3CLKSource));	// assert_param 参数合法性检查：确认传入值属于允许的 I2S3 时钟源编码。

  *(__IO uint32_t *) CFGR2_I2S3SRC_BB = RCC_I2S3CLKSource;	// 通过位带别名地址写入 CFGR2 的选源位，一次只改这一位，不影响其他配置。
}
#endif /* STM32F10X_CL */	// 条件编译结束：互联型器件专属的代码到此为止，其他型号不参与编译。

/**  【译】以下开始本函数的文档注释块，用来说明功能、参数和返回值。
  * @brief  Configures the External Low Speed oscillator (LSE).  【译】@brief 函数说明：配置外部低速晶振 LSE，它通常专门给实时时钟提供时钟。
  * @param  RCC_LSE: specifies the new state of the LSE.  【译】@param RCC_LSE 参数：指定外部低速振荡器要进入的新工作状态。
  *   This parameter can be one of the following values:  【译】该参数只能从下面列出的三个取值中挑一个，多填或乱填都会被断言拦下。
  *     @arg RCC_LSE_OFF: LSE oscillator OFF  【译】@arg 取值 OFF：关闭 LSE 振荡器，此时不再产生低速时钟信号。
  *     @arg RCC_LSE_ON: LSE oscillator ON  【译】@arg 取值 ON：启动 LSE 振荡器，让外接的 32.768 千赫晶振开始起振。
  *     @arg RCC_LSE_Bypass: LSE oscillator bypassed with external clock  【译】@arg 取值 Bypass：旁路模式，不用晶振而直接由外部有源时钟信号驱动。
  * @retval None  【译】@retval 返回值：无，配置结果直接反映在备份域控制寄存器里。
  */
void RCC_LSEConfig(uint8_t RCC_LSE)	// 函数 RCC_LSEConfig 定义：形参用八位无符号数表示想要的 LSE 工作状态。
{
  /* Check the parameters */	// 先检查参数是否合法，避免把未定义的组合写进寄存器导致晶振配置错乱。
  assert_param(IS_RCC_LSE(RCC_LSE));	// assert_param 参数合法性检查：确认取值是关闭、开启或旁路三者之一。
  /* Reset LSEON and LSEBYP bits before configuring the LSE ------------------*/	// 配置之前先清零 LSEON 与 LSEBYP 两个控制位，保证从干净状态开始设置。
  /* Reset LSEON bit */	// 第一步清零 LSEON 位，也就是先把低速振荡器彻底关掉。
  *(__IO uint8_t *) BDCR_ADDRESS = RCC_LSE_OFF;	// 向备份域控制寄存器写入关闭值，把 LSEON 位清成零，让振荡器停止。
  /* Reset LSEBYP bit */	// 第二步清零 LSEBYP 位，取消之前可能设置过的旁路输入方式。
  *(__IO uint8_t *) BDCR_ADDRESS = RCC_LSE_OFF;	// 再次写入关闭值，把 LSEBYP 位也清成零，此时两种工作模式都不启用。
  /* Configure LSE (RCC_LSE_OFF is already covered by the code section above) */	// 下面按用户选择分情况配置，取值 OFF 的情况上面两句已经完成，无需重复。
  switch(RCC_LSE)	// 按传入的取值分支处理，分别对应启动晶振和改用旁路输入两种做法。
  {
    case RCC_LSE_ON:	// 分支一：用户要让外部低速晶振正常起振并输出时钟。
      /* Set LSEON bit */	// 把 LSEON 位置一，使能低速振荡器电路开始工作。
      *(__IO uint8_t *) BDCR_ADDRESS = RCC_LSE_ON;	// 写入使能值，LSE 开始振荡，但起振需要等待一段时间才能稳定。
      break;	// 跳出分支，避免继续执行后面的旁路配置代码。
      
    case RCC_LSE_Bypass:	// 分支二：用户不使用晶振，改由外部有源时钟直接输入信号。
      /* Set LSEBYP and LSEON bits */	// 同时把 LSEBYP 与 LSEON 两个位置一，旁路模式下振荡器电路也必须使能。
      *(__IO uint8_t *) BDCR_ADDRESS = RCC_LSE_Bypass | RCC_LSE_ON;	// 把旁路位和使能位按位或后一次写入，两步配置合并成一条语句。
      break;	// 跳出分支，旁路模式的配置到此完成，不再执行其他语句。
      
    default:	// 其余取值走默认分支，什么都不做，保持刚才的关闭状态。
      break;	// 默认分支的跳出语句，防止流程落空继续往下执行。
  }
}

/**  【译】以下开始本函数的文档注释块，说明 LSI 的开关功能与使用限制。
  * @brief  Enables or disables the Internal Low Speed oscillator (LSI).  【译】@brief 函数说明：使能或关闭内部低速振荡器 LSI，它常给独立看门狗供时钟。
  * @note   LSI can not be disabled if the IWDG is running.  【译】注意：独立看门狗正在运行时不能关闭 LSI，否则看门狗会失去时钟来源。
  * @param  NewState: new state of the LSI. This parameter can be: ENABLE or DISABLE.  【译】@param NewState 参数：内部低速振荡器的新状态，只能填 ENABLE 或 DISABLE。
  * @retval None  【译】@retval 返回值：无，函数只改动寄存器，不返回任何结果。
  */
void RCC_LSICmd(FunctionalState NewState)	// 函数 RCC_LSICmd 定义：形参是功能状态枚举，取值只能是使能或禁止。
{
  /* Check the parameters */	// 先检查状态参数是否合法，防止传入既不是使能也不是禁止的数值。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认状态只能是 ENABLE 或 DISABLE。
  *(__IO uint32_t *) CSR_LSION_BB = (uint32_t)NewState;	// 通过位带地址把状态值写进控制状态寄存器的 LSION 位，开启或关闭 LSI。
}

/**  【译】以下开始本函数的文档注释块，说明实时时钟源的选择方法。
  * @brief  Configures the RTC clock (RTCCLK).  【译】@brief 函数说明：配置实时时钟 RTC 的时钟来源，也就是 RTCCLK 取自哪里。
  * @note   Once the RTC clock is selected it can't be changed unless the Backup domain is reset.  【译】注意：时钟源一旦选定就不能直接更改，除非先复位整个备份域再重新配置。
  * @param  RCC_RTCCLKSource: specifies the RTC clock source.  【译】@param RCC_RTCCLKSource 参数：指定实时时钟要使用哪一个时钟来源。
  *   This parameter can be one of the following values:  【译】该参数只能取下面三种之一，分别对应三种不同的时钟来源方案。
  *     @arg RCC_RTCCLKSource_LSE: LSE selected as RTC clock  【译】@arg 取值 LSE：用外部低速晶振当时钟源，精度最高也最省电，最常用。
  *     @arg RCC_RTCCLKSource_LSI: LSI selected as RTC clock  【译】@arg 取值 LSI：用内部低速振荡器当时钟源，省引脚但频率精度较差。
  *     @arg RCC_RTCCLKSource_HSE_Div128: HSE clock divided by 128 selected as RTC clock  【译】@arg 取值 HSE 分频一百二十八：把高速外部时钟分频后给实时时钟使用。
  * @retval None  【译】@retval 返回值：无，选择结果直接体现在备份域控制寄存器里。
  */
void RCC_RTCCLKConfig(uint32_t RCC_RTCCLKSource)	// 函数 RCC_RTCCLKConfig 定义：形参是要选择的实时时钟源编码。
{
  /* Check the parameters */	// 先做参数检查，保证传入的是三个合法时钟源之一，避免写坏寄存器。
  assert_param(IS_RCC_RTCCLK_SOURCE(RCC_RTCCLKSource));	// assert_param 参数合法性检查：确认时钟源编码落在允许范围内。
  /* Select the RTC clock source */	// 用按位或的方式写入选择位，只影响选源字段，不改动其他配置位。
  RCC->BDCR |= RCC_RTCCLKSource;	// 把选择编码或进备份域控制寄存器，完成实时时钟源的选择动作。
}

/**  【译】以下开始本函数的文档注释块，说明实时时钟使能的前提条件。
  * @brief  Enables or disables the RTC clock.  【译】@brief 函数说明：使能或关闭实时时钟 RTC 的计数时钟，让它开始走时。
  * @note   This function must be used only after the RTC clock was selected using the RCC_RTCCLKConfig function.  【译】注意：必须先调用 RCC_RTCCLKConfig 选好时钟源，再调用本函数使能。
  * @param  NewState: new state of the RTC clock. This parameter can be: ENABLE or DISABLE.  【译】@param NewState 参数：实时时钟的新状态，只能填 ENABLE 或 DISABLE 其中之一。
  * @retval None  【译】@retval 返回值：无，函数执行后不回传任何数据给调用者。
  */
void RCC_RTCCLKCmd(FunctionalState NewState)	// 函数 RCC_RTCCLKCmd 定义：形参是使能或禁止的功能状态枚举值。
{
  /* Check the parameters */	// 先检查状态参数，避免写入非法值导致寄存器状态不确定。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认传入的状态值为 ENABLE 或 DISABLE 二者之一。
  *(__IO uint32_t *) BDCR_RTCEN_BB = (uint32_t)NewState;	// 通过位带别名写 RTCEN 位，直接打开或关闭实时时钟的计数功能。
}

/**  【译】以下开始本函数的文档注释块，说明各路时钟频率的测量功能。
  * @brief  Returns the frequencies of different on chip clocks.  【译】@brief 函数说明：测量并返回芯片内部各路时钟的实际频率数值。
  * @param  RCC_Clocks: pointer to a RCC_ClocksTypeDef structure which will hold  【译】@param RCC_Clocks 参数：指向时钟频率结构体的指针，用来装计算结果。
  *         the clocks frequencies.  【译】该结构体的各个成员会被依次填入算出来的频率值，单位都是赫兹。
  * @note   The result of this function could be not correct when using  【译】注意：如果外部晶振频率不是整数，下面算出的结果可能不完全准确。
  *         fractional value for HSE crystal.  【译】也就是说外部高速晶振带小数时，得到的频率会有细微偏差，属正常现象。
  * @retval None  【译】@retval 返回值：无，结果通过指针参数带回给调用者使用。
  */
void RCC_GetClocksFreq(RCC_ClocksTypeDef* RCC_Clocks)	// 函数 RCC_GetClocksFreq 定义：形参是结构体指针，用于返回各路频率。
{
  uint32_t tmp = 0, pllmull = 0, pllsource = 0, presc = 0;	// 定义临时变量：分别暂存寄存器片段、倍频系数、锁相环来源和分频系数。

#ifdef  STM32F10X_CL	// 条件编译开始：互联型器件多出几个变量，记录两级预分频与 PLL2 倍频。
  uint32_t prediv1source = 0, prediv1factor = 0, prediv2factor = 0, pll2mull = 0;	// 互联型专用变量：预分频一的来源、两个预分频系数和 PLL2 的倍频系数。
#endif /* STM32F10X_CL */	// 条件编译结束，不是互联型器件时上面这行变量定义不会被编译。

#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 条件编译开始：超值型器件多一个变量，用来记录预分频一的系数。
  uint32_t prediv1factor = 0;	// 超值型专用变量，记录预分频一实际的分频数值。
#endif	// 条件编译结束，其他型号没有这个变量，不影响后续代码。
    
  /* Get SYSCLK source -------------------------------------------------------*/	// 第一步：读取时钟配置寄存器，判断系统时钟当前由哪个时钟源提供。
  tmp = RCC->CFGR & CFGR_SWS_Mask;	// 取状态位并屏蔽掉无关位，只留下表示时钟来源的那几位。
  
  switch (tmp)	// 按读到的状态值分支判断，三个合法值分别对应三种系统时钟来源。
  {
    case 0x00:  /* HSI used as system clock */	// 状态为零表示内部高速时钟 HSI 正在充当系统时钟。
      RCC_Clocks->SYSCLK_Frequency = HSI_VALUE;	// 内部高速时钟的频率是固定值，直接把它赋给系统时钟频率成员。
      break;	// 处理完内部高速时钟分支后跳出选择结构，不再判断其他情况。
    case 0x04:  /* HSE used as system clock */	// 状态为四表示外部高速晶振 HSE 直接作为系统时钟使用。
      RCC_Clocks->SYSCLK_Frequency = HSE_VALUE;	// 外部晶振频率由工程里的宏定义给出，按该宏的值填写结果。
      break;	// 外部晶振分支处理完毕，跳出选择结构继续往下走。
    case 0x08:  /* PLL used as system clock */	// 状态为八表示系统时钟来自锁相环倍频输出，需要按公式反推。

      /* Get PLL clock source and multiplication factor ----------------------*/	// 先读出锁相环的输入来源和倍频系数，后面才能算出真实频率。
      pllmull = RCC->CFGR & CFGR_PLLMull_Mask;	// 取倍频系数所在的位段，此时拿到的还是寄存器里的原始编码。
      pllsource = RCC->CFGR & CFGR_PLLSRC_Mask;	// 取锁相环输入源位段，用来判断输入来自内部时钟还是外部晶振。
      
#ifndef STM32F10X_CL	// 条件编译开始：除互联型之外的其他型号都按下面这套公式计算。
      pllmull = ( pllmull >> 18) + 2;	// 把位段右移到最低位，再按手册规定加上二，得到真实倍频系数。
      
      if (pllsource == 0x00)	// 判断输入源是否为零，为零说明锁相环吃的是内部高速时钟。
      {/* HSI oscillator clock divided by 2 selected as PLL clock entry */	// 此时内部高速时钟要先二分频，才是锁相环真正的输入频率。
        RCC_Clocks->SYSCLK_Frequency = (HSI_VALUE >> 1) * pllmull;	// 输入频率右移一位相当于除以二，再乘倍频系数就得到系统频率。
      }
      else	// 否则说明锁相环的输入来自外部晶振，下面再细分成两种情况。
      {
 #if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 超值型器件的预分频一级系数从另一个寄存器读取，规则略有不同。
       prediv1factor = (RCC->CFGR2 & CFGR2_PREDIV1) + 1;	// 取预分频字段再加一，因为寄存器里存的是真实分频数减一后的值。
       /* HSE oscillator clock selected as PREDIV1 clock entry */	// 这里外部晶振先经过一级预分频，然后再送进锁相环做倍频。
       RCC_Clocks->SYSCLK_Frequency = (HSE_VALUE / prediv1factor) * pllmull;	// 晶振频率除以预分频数得到输入频率，再乘倍频系数即为系统频率。
 #else	// 非超值型器件走另一套判断，要看晶振进入锁相环前是否二分频。
        /* HSE selected as PLL clock entry */	// 外部晶振作为锁相环输入，需要区分有没有经过二分频处理。
        if ((RCC->CFGR & CFGR_PLLXTPRE_Mask) != (uint32_t)RESET)	// 检查预分频控制位，非零说明晶振已经先做过二分频。
        {/* HSE oscillator clock divided by 2 */	// 此时晶振频率先除以二，才作为锁相环的输入时钟。
          RCC_Clocks->SYSCLK_Frequency = (HSE_VALUE >> 1) * pllmull;	// 右移一位等于除以二，乘上倍频系数后写入系统频率成员。
        }
        else	// 否则晶振没有分频，直接送入锁相环参与倍频。
        {
          RCC_Clocks->SYSCLK_Frequency = HSE_VALUE * pllmull;	// 晶振频率直接乘倍频系数，就是系统时钟的实际频率。
        }
 #endif	// 内层条件编译结束，两种器件的分支在这里重新汇合。
      }
#else	// 这一支是互联型器件的算法，因为它的锁相环结构更复杂。
      pllmull = pllmull >> 18;	// 先把倍频字段右移到最低位，得到寄存器里的原始编码值。
      
      if (pllmull != 0x0D)	// 编码不是十三时按加二规则换算，十三代表半倍频的特殊情况。
      {
         pllmull += 2;	// 编码值加二就是实际的倍频系数，这是手册规定的换算关系。
      }
      else	// 编码等于十三属于特殊情况，此时倍频系数是六点五倍。
      { /* PLL multiplication factor = PLL input clock * 6.5 */	// 此分支表示倍频系数为六点五，即输入频率要乘六点五。
        pllmull = 13 / 2;	// 用整数十三除二近似表示六点五倍，整数除法会舍掉小数部分。
      }	// 关闭特殊情况分支，继续往下判断预分频的输入来源。
            
      if (pllsource == 0x00)	// 判断锁相环的输入是否来自内部高速时钟，为零就是。
      {/* HSI oscillator clock divided by 2 selected as PLL clock entry */	// 内部高速时钟先二分频再送进锁相环，作为它的输入时钟。
        RCC_Clocks->SYSCLK_Frequency = (HSI_VALUE >> 1) * pllmull;	// 二分频用右移一位实现，乘倍频系数后得到系统时钟频率。
      }
      else	// 否则输入来自一级预分频的输出，需要继续往上追溯来源。
      {/* PREDIV1 selected as PLL clock entry */	// 此时锁相环吃的是预分频一之后的时钟，计算要多一层。
        
        /* Get PREDIV1 clock source and division factor */	// 接着读出预分频一的输入来源和它自己的分频数值。
        prediv1source = RCC->CFGR2 & CFGR2_PREDIV1SRC;	// 取来源选择位，判断预分频一由外部晶振还是由 PLL2 驱动。
        prediv1factor = (RCC->CFGR2 & CFGR2_PREDIV1) + 1;	// 取分频字段加一，得到预分频一真实的分频系数。
        
        if (prediv1source == 0)	// 来源为零表示外部高速晶振直接给预分频一提供时钟。
        { /* HSE oscillator clock selected as PREDIV1 clock entry */	// 此时先对晶振频率做一级分频，再送到锁相环参与倍频。
          RCC_Clocks->SYSCLK_Frequency = (HSE_VALUE / prediv1factor) * pllmull;	// 晶振频率除预分频数再乘倍频系数，得到系统时钟频率。
        }
        else	// 否则预分频一的输入来自 PLL2，需要再多算一层。
        {/* PLL2 clock selected as PREDIV1 clock entry */	// 这条路径最复杂：晶振先经预分频二，再经 PLL2 倍频。
          
          /* Get PREDIV2 division factor and PLL2 multiplication factor */	// 读出预分频二的分频数和 PLL2 的倍频数，为下一行计算做准备。
          prediv2factor = ((RCC->CFGR2 & CFGR2_PREDIV2) >> 4) + 1;	// 先右移四位取出字段，再加一得到预分频二的实际分频系数。
          pll2mull = ((RCC->CFGR2 & CFGR2_PLL2MUL) >> 8 ) + 2;	// 右移八位取出 PLL2 倍频字段，按规则加二得到真实倍频数。
          RCC_Clocks->SYSCLK_Frequency = (((HSE_VALUE / prediv2factor) * pll2mull) / prediv1factor) * pllmull;	// 晶振先除预分频二，乘 PLL2 倍频，再除预分频一，最后乘主倍频。
        }
      }
#endif /* STM32F10X_CL */	// 条件编译结束，两种器件的锁相环计算路径在这里汇合。
      break;	// 锁相环分支处理完毕，跳出系统时钟选择结构。

    default:	// 读到其他状态值属于异常情况，按内部高速时钟处理做保底。
      RCC_Clocks->SYSCLK_Frequency = HSI_VALUE;	// 默认填内部高速时钟频率，保证返回结果不会是零。
      break;	// 保底分支结束，跳出选择结构继续计算总线频率。
  }

  /* Compute HCLK, PCLK1, PCLK2 and ADCCLK clocks frequencies ----------------*/	// 系统时钟算完后，用各级分频系数换算出其余几路总线和外设时钟。
  /* Get HCLK prescaler */	// 先取 AHB 总线的分频系数，它决定内核与存储器的时钟频率。
  tmp = RCC->CFGR & CFGR_HPRE_Set_Mask;	// 从配置寄存器里取出 AHB 分频字段，其他无关位被屏蔽掉。
  tmp = tmp >> 4;	// 把该字段右移四位对齐到最低位，才能当作查表的下标使用。
  presc = APBAHBPrescTable[tmp];	// 用编码查分频表，得到的是分频指数而不是分频值本身。
  /* HCLK clock frequency */	// 把系统时钟按 AHB 分频指数右移，得到总线时钟频率。
  RCC_Clocks->HCLK_Frequency = RCC_Clocks->SYSCLK_Frequency >> presc;	// 右移指数位相当于除以二的幂次，算完写入结果结构体。
  /* Get PCLK1 prescaler */	// 接着取出低速外设总线 APB1 的分频系数，准备换算频率。
  tmp = RCC->CFGR & CFGR_PPRE1_Set_Mask;	// 取出 APB1 分频字段，其他位在掩码作用下变成零。
  tmp = tmp >> 8;	// 字段右移八位对齐，得到可以查表的索引值。
  presc = APBAHBPrescTable[tmp];	// 查表换算成二的幂次，也就是 APB1 的分频指数。
  /* PCLK1 clock frequency */	// 总线时钟再按这个指数分频，就得到 APB1 上的外设时钟。
  RCC_Clocks->PCLK1_Frequency = RCC_Clocks->HCLK_Frequency >> presc;	// 对总线时钟做右移运算，把 APB1 频率填进结果结构体。
  /* Get PCLK2 prescaler */	// 再取高速外设总线 APB2 的分频系数，计算方法完全相同。
  tmp = RCC->CFGR & CFGR_PPRE2_Set_Mask;	// 取出 APB2 分频字段，准备换算它的分频指数。
  tmp = tmp >> 11;	// 该字段从第十一位开始，右移十一位才能对齐最低位。
  presc = APBAHBPrescTable[tmp];	// 查同一张分频表，把编码换算成 APB2 的分频指数。
  /* PCLK2 clock frequency */	// 总线时钟按这个指数分频后，就是 APB2 外设的时钟频率。
  RCC_Clocks->PCLK2_Frequency = RCC_Clocks->HCLK_Frequency >> presc;	// 把算好的 APB2 频率写入结构体对应的成员变量。
  /* Get ADCCLK prescaler */	// 模数转换器的时钟由 APB2 再分频得到，所以要单独计算一次。
  tmp = RCC->CFGR & CFGR_ADCPRE_Set_Mask;	// 取出模数转换器预分频字段，为下一步查表准备好编码。
  tmp = tmp >> 14;	// 字段从第十四位开始，右移十四位对齐到最低位。
  presc = ADCPrescTable[tmp];	// 查专用分频表得到实际分频值，这里是二四六八这类整数。
  /* ADCCLK clock frequency */	// 用 APB2 频率除以分频值，就得到模数转换器的时钟频率。
  RCC_Clocks->ADCCLK_Frequency = RCC_Clocks->PCLK2_Frequency / presc;	// 做一次整数除法，把结果写入模数转换器时钟成员。
}

/**  【译】以下开始本函数的文档注释块，说明 AHB 外设时钟的开关功能。
  * @brief  Enables or disables the AHB peripheral clock.  【译】@brief 函数说明：使能或关闭挂在 AHB 总线上的外设时钟。
  * @param  RCC_AHBPeriph: specifies the AHB peripheral to gates its clock.  【译】@param RCC_AHBPeriph 参数：指定要给哪一个 AHB 外设打开时钟门。
  *   
  *   For @b STM32_Connectivity_line_devices, this parameter can be any combination  【译】对于互联型器件，该参数可以取下面这些值的任意组合。
  *   of the following values:  【译】也就是说能一次给多个外设开时钟，各个值按位或后传进来。
  *     @arg RCC_AHBPeriph_DMA1  【译】@arg 取值 DMA1：直接存储器访问控制器一的时钟使能位。
  *     @arg RCC_AHBPeriph_DMA2  【译】@arg 取值 DMA2：直接存储器访问控制器二的时钟使能位。
  *     @arg RCC_AHBPeriph_SRAM  【译】@arg 取值 SRAM：内部静态存储器的时钟，只在睡眠模式下才可关闭。
  *     @arg RCC_AHBPeriph_FLITF  【译】@arg 取值 FLITF：闪存接口的时钟，负责程序读取与擦写加速。
  *     @arg RCC_AHBPeriph_CRC  【译】@arg 取值 CRC：循环冗余校验单元工作所需的时钟。
  *     @arg RCC_AHBPeriph_OTG_FS  【译】@arg 取值 OTG_FS：全速通用串行总线模块的时钟，只有互联型才有。
  *     @arg RCC_AHBPeriph_ETH_MAC  【译】@arg 取值 ETH_MAC：以太网媒体访问控制器的时钟。
  *     @arg RCC_AHBPeriph_ETH_MAC_Tx  【译】@arg 取值 ETH_MAC_Tx：以太网发送通道部分所需的时钟。
  *     @arg RCC_AHBPeriph_ETH_MAC_Rx  【译】@arg 取值 ETH_MAC_Rx：以太网接收通道部分所需的时钟。
  * 
  *   For @b other_STM32_devices, this parameter can be any combination of the  【译】对于其他型号，参数同样可以按位或组合，只是可选的值略有不同。
  *   following values:  【译】下面列出的就是其他型号能够使用的 AHB 外设时钟位。
  *     @arg RCC_AHBPeriph_DMA1  【译】@arg 取值 DMA1：直接存储器访问控制器一，与互联型的含义相同。
  *     @arg RCC_AHBPeriph_DMA2  【译】@arg 取值 DMA2：直接存储器访问控制器二，搬数据时不占用内核。
  *     @arg RCC_AHBPeriph_SRAM  【译】@arg 取值 SRAM：内部静态存储器，睡眠时关掉可以进一步省电。
  *     @arg RCC_AHBPeriph_FLITF  【译】@arg 取值 FLITF：闪存接口，关闭之后无法读取闪存里的程序。
  *     @arg RCC_AHBPeriph_CRC  【译】@arg 取值 CRC：循环冗余校验单元，做数据校验时再打开即可。
  *     @arg RCC_AHBPeriph_FSMC  【译】@arg 取值 FSMC：灵活静态存储器控制器的时钟，接外部存储时必开。
  *     @arg RCC_AHBPeriph_SDIO  【译】@arg 取值 SDIO：SD 卡接口的时钟，只有大容量型号才提供。
  *   
  * @note SRAM and FLITF clock can be disabled only during sleep mode.  【译】注意：内部存储器和闪存接口的时钟只能在睡眠模式下关闭。
  * @param  NewState: new state of the specified peripheral clock.  【译】@param NewState 参数：指定外设时钟要设置成的新状态。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填 ENABLE 或 DISABLE，分别代表打开与关闭。
  * @retval None  【译】@retval 返回值：无，函数只操作寄存器，不返回任何数据。
  */
void RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState)	// 函数 RCC_AHBPeriphClockCmd 定义：两个形参分别是外设位和开关状态。
{
  /* Check the parameters */	// 先检查两个参数是否合法，防止掩码写错把别的外设也一起打开。
  assert_param(IS_RCC_AHB_PERIPH(RCC_AHBPeriph));	// assert_param 参数合法性检查：确认外设位属于 AHB 允许的掩码范围。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认状态值只能是使能或禁止。

  if (NewState != DISABLE)	// 状态不是禁止就按打开处理，这样写比直接比较使能更稳妥。
  {
    RCC->AHBENR |= RCC_AHBPeriph;	// 用按位或把对应位置一，只影响目标外设的时钟使能位。
  }
  else	// 否则说明用户要关闭时钟，转入清除分支处理。
  {
    RCC->AHBENR &= ~RCC_AHBPeriph;	// 把目标位取反后做与运算，只清零对应位，其他外设不受影响。
  }
}

/**  【译】以下开始本函数的文档注释块，说明 APB2 外设时钟的开关功能。
  * @brief  Enables or disables the High Speed APB (APB2) peripheral clock.  【译】@brief 函数说明：使能或关闭高速外设总线 APB2 上各外设的时钟。
  * @param  RCC_APB2Periph: specifies the APB2 peripheral to gates its clock.  【译】@param RCC_APB2Periph 参数：指定要给哪一个 APB2 外设打开时钟门。
  *   This parameter can be any combination of the following values:  【译】该参数可取下面这些值的任意组合，多个外设用按位或一次传入。
  *     @arg RCC_APB2Periph_AFIO, RCC_APB2Periph_GPIOA, RCC_APB2Periph_GPIOB,  【译】@arg 可选外设：复用功能重映射、通用输入输出口 A 与通用输入输出口 B。
  *          RCC_APB2Periph_GPIOC, RCC_APB2Periph_GPIOD, RCC_APB2Periph_GPIOE,  【译】@arg 接着是通用输入输出口 C、D、E 三个端口的时钟使能位。
  *          RCC_APB2Periph_GPIOF, RCC_APB2Periph_GPIOG, RCC_APB2Periph_ADC1,  【译】@arg 还有通用输入输出口 F、G，以及模数转换器一。
  *          RCC_APB2Periph_ADC2, RCC_APB2Periph_TIM1, RCC_APB2Periph_SPI1,  【译】@arg 以及模数转换器二、定时器一、串行外设接口一。
  *          RCC_APB2Periph_TIM8, RCC_APB2Periph_USART1, RCC_APB2Periph_ADC3,  【译】@arg 以及定时器八、通用同步异步收发器一、模数转换器三。
  *          RCC_APB2Periph_TIM15, RCC_APB2Periph_TIM16, RCC_APB2Periph_TIM17,  【译】@arg 以及定时器十五、十六、十七，互联型与超值型器件才具备。
  *          RCC_APB2Periph_TIM9, RCC_APB2Periph_TIM10, RCC_APB2Periph_TIM11  【译】@arg 最后是定时器九、十、十一，大容量型号才会提供。
  * @param  NewState: new state of the specified peripheral clock.  【译】@param NewState 参数：目标外设时钟要设置成的新状态值。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填 ENABLE 或 DISABLE，不能用其他数值代替。
  * @retval None  【译】@retval 返回值：无，函数执行完不回传任何数据。
  */
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState)	// 函数 RCC_APB2PeriphClockCmd 定义：形参为外设位掩码与开关状态。
{
  /* Check the parameters */	// 先做两项参数检查，确保掩码与状态都落在允许的范围内。
  assert_param(IS_RCC_APB2_PERIPH(RCC_APB2Periph));	// assert_param 参数合法性检查：确认掩码只包含 APB2 的合法外设位。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认状态只能是 ENABLE 或 DISABLE 二者之一。
  if (NewState != DISABLE)	// 只要不是禁止就执行打开动作，语义上覆盖所有非零状态。
  {
    RCC->APB2ENR |= RCC_APB2Periph;	// 在 APB2 使能寄存器里置位，为选中的外设接通工作时钟。
  }
  else	// 否则进入关闭分支，把对应外设的时钟断掉。
  {
    RCC->APB2ENR &= ~RCC_APB2Periph;	// 按位取反后再相与，只清除目标位，未选中的外设保持原状。
  }
}

/**  【译】以下开始本函数的文档注释块，说明 APB1 外设时钟的开关功能。
  * @brief  Enables or disables the Low Speed APB (APB1) peripheral clock.  【译】@brief 函数说明：使能或关闭低速外设总线 APB1 上各外设的时钟。
  * @param  RCC_APB1Periph: specifies the APB1 peripheral to gates its clock.  【译】@param RCC_APB1Periph 参数：指定要给哪一个 APB1 外设打开时钟门。
  *   This parameter can be any combination of the following values:  【译】该参数同样支持任意组合，多个位可以按位或之后一起传进来。
  *     @arg RCC_APB1Periph_TIM2, RCC_APB1Periph_TIM3, RCC_APB1Periph_TIM4,  【译】@arg 可选定时器二、三、四，它们都挂在低速总线上。
  *          RCC_APB1Periph_TIM5, RCC_APB1Periph_TIM6, RCC_APB1Periph_TIM7,  【译】@arg 还有定时器五、六、七，其中六和七是基本定时器。
  *          RCC_APB1Periph_WWDG, RCC_APB1Periph_SPI2, RCC_APB1Periph_SPI3,  【译】@arg 以及窗口看门狗、串行外设接口二和串行外设接口三。
  *          RCC_APB1Periph_USART2, RCC_APB1Periph_USART3, RCC_APB1Periph_USART4,  【译】@arg 以及通用同步异步收发器二、三、四这三个串口。
  *          RCC_APB1Periph_USART5, RCC_APB1Periph_I2C1, RCC_APB1Periph_I2C2,  【译】@arg 以及串口五、集成电路总线一和集成电路总线二。
  *          RCC_APB1Periph_USB, RCC_APB1Periph_CAN1, RCC_APB1Periph_BKP,  【译】@arg 以及通用串行总线、控制器局域网一、备份寄存器。
  *          RCC_APB1Periph_PWR, RCC_APB1Periph_DAC, RCC_APB1Periph_CEC,  【译】@arg 以及电源控制、数模转换器、消费电子控制接口。
  *          RCC_APB1Periph_TIM12, RCC_APB1Periph_TIM13, RCC_APB1Periph_TIM14  【译】@arg 最后是定时器十二、十三、十四，大容量型号才有。
  * @param  NewState: new state of the specified peripheral clock.  【译】@param NewState 参数：目标外设时钟要设置成的新状态。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只允许填 ENABLE 与 DISABLE 这两种取值，不可以混用。
  * @retval None  【译】@retval 返回值：无，函数执行后不返回任何结果。
  */
void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState)	// 函数 RCC_APB1PeriphClockCmd 定义：形参是 APB1 外设掩码与开关状态。
{
  /* Check the parameters */	// 先检查参数，避免掩码写错把关键外设的时钟也一并打开。
  assert_param(IS_RCC_APB1_PERIPH(RCC_APB1Periph));	// assert_param 参数合法性检查：确认掩码仅含 APB1 的合法外设位。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认状态参数取值合法。
  if (NewState != DISABLE)	// 状态不是禁止时执行使能分支，为外设提供时钟。
  {
    RCC->APB1ENR |= RCC_APB1Periph;	// 置位 APB1 使能寄存器的对应位，为选中的外设提供时钟。
  }
  else	// 否则执行关闭动作，把该外设的时钟停掉。
  {
    RCC->APB1ENR &= ~RCC_APB1Periph;	// 取反后相与，清零目标位而保留其他外设的时钟设置。
  }
}

#ifdef STM32F10X_CL	// 条件编译开始：下面这类复位函数只对互联型器件提供。
/**  【译】以下开始本函数的文档注释块，说明 AHB 外设的复位功能。
  * @brief  Forces or releases AHB peripheral reset.  【译】@brief 函数说明：强制拉低或释放 AHB 外设的复位信号。
  * @note   This function applies only to STM32 Connectivity line devices.  【译】注意：本函数只适用于互联型器件，因为只有它带这个复位寄存器。
  * @param  RCC_AHBPeriph: specifies the AHB peripheral to reset.  【译】@param RCC_AHBPeriph 参数：指定要对哪一个 AHB 外设施加复位。
  *   This parameter can be any combination of the following values:  【译】该参数可取下面两个值的组合，实际使用中多用于单个外设。
  *     @arg RCC_AHBPeriph_OTG_FS  【译】@arg 取值 OTG_FS：全速通用串行总线模块，可以单独复位。
  *     @arg RCC_AHBPeriph_ETH_MAC  【译】@arg 取值 ETH_MAC：以太网媒体访问控制器模块，可以单独复位。
  * @param  NewState: new state of the specified peripheral reset.  【译】@param NewState 参数：复位信号的新状态，使能表示保持复位。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填 ENABLE 或 DISABLE，分别表示复位与释放。
  * @retval None  【译】@retval 返回值：无，函数执行后不返回任何数据。
  */
void RCC_AHBPeriphResetCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState)	// 函数 RCC_AHBPeriphResetCmd 定义：形参是外设掩码和复位状态。
{
  /* Check the parameters */	// 先校验参数，确保只对合法的 AHB 外设施加复位。
  assert_param(IS_RCC_AHB_PERIPH_RESET(RCC_AHBPeriph));	// assert_param 参数合法性检查：确认掩码属于可复位的 AHB 外设。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认复位状态参数合法。

  if (NewState != DISABLE)	// 状态非禁止时把外设按在复位中，使其停止工作并回到初值。
  {
    RCC->AHBRSTR |= RCC_AHBPeriph;	// 置位复位寄存器对应位，外设被强制复位，寄存器恢复默认值。
  }
  else	// 否则释放复位，让外设退出复位状态开始正常工作。
  {
    RCC->AHBRSTR &= ~RCC_AHBPeriph;	// 清零对应位即撤销复位信号，外设从复位状态中释放出来。
  }
}
#endif /* STM32F10X_CL */	// 互联型专属的 AHB 复位函数到此结束，其他型号不参与编译。

/**  【译】以下开始本函数的文档注释块，说明 APB2 外设的复位功能。
  * @brief  Forces or releases High Speed APB (APB2) peripheral reset.  【译】@brief 函数说明：强制复位或释放 APB2 总线上的各个外设。
  * @param  RCC_APB2Periph: specifies the APB2 peripheral to reset.  【译】@param RCC_APB2Periph 参数：指定要对哪一个 APB2 外设施加复位。
  *   This parameter can be any combination of the following values:  【译】该参数可取下面这些值的任意组合，多个外设可以一起复位。
  *     @arg RCC_APB2Periph_AFIO, RCC_APB2Periph_GPIOA, RCC_APB2Periph_GPIOB,  【译】@arg 可选复位对象：复用功能重映射、通用输入输出口 A 与通用输入输出口 B。
  *          RCC_APB2Periph_GPIOC, RCC_APB2Periph_GPIOD, RCC_APB2Periph_GPIOE,  【译】@arg 以及通用输入输出口 C、D、E 三个端口的复位位。
  *          RCC_APB2Periph_GPIOF, RCC_APB2Periph_GPIOG, RCC_APB2Periph_ADC1,  【译】@arg 以及通用输入输出口 F、G，还有模数转换器一。
  *          RCC_APB2Periph_ADC2, RCC_APB2Periph_TIM1, RCC_APB2Periph_SPI1,  【译】@arg 以及模数转换器二、定时器一、串行外设接口一。
  *          RCC_APB2Periph_TIM8, RCC_APB2Periph_USART1, RCC_APB2Periph_ADC3,  【译】@arg 以及定时器八、通用同步异步收发器一、模数转换器三。
  *          RCC_APB2Periph_TIM15, RCC_APB2Periph_TIM16, RCC_APB2Periph_TIM17,  【译】@arg 以及定时器十五、十六、十七三个高级定时器。
  *          RCC_APB2Periph_TIM9, RCC_APB2Periph_TIM10, RCC_APB2Periph_TIM11  【译】@arg 最后是定时器九、十、十一，这三个也挂在这条总线上。
  * @param  NewState: new state of the specified peripheral reset.  【译】@param NewState 参数：复位信号的新状态，使能表示保持复位。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只允许 ENABLE 或 DISABLE，分别对应复位与释放。
  * @retval None  【译】@retval 返回值：无，复位操作直接作用于寄存器。
  */
void RCC_APB2PeriphResetCmd(uint32_t RCC_APB2Periph, FunctionalState NewState)	// 函数 RCC_APB2PeriphResetCmd 定义：形参是外设掩码与复位状态。
{
  /* Check the parameters */	// 先检查掩码和状态，避免误复位正在通信的外设造成数据丢失。
  assert_param(IS_RCC_APB2_PERIPH(RCC_APB2Periph));	// assert_param 参数合法性检查：确认掩码属于合法的 APB2 外设位。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// assert_param 参数合法性检查：确认复位状态取值合法。
  if (NewState != DISABLE)	// 状态非禁止就把外设按住复位，使其停止工作。
  {
    RCC->APB2RSTR |= RCC_APB2Periph;	// 置位 APB2 复位寄存器对应位，外设被强制复位。
  }
  else	// 否则撤销复位，让外设恢复到正常工作状态。
  {
    RCC->APB2RSTR &= ~RCC_APB2Periph;	// 清零目标位即释放复位信号，外设寄存器保持复位初值。
  }
}

/**  【译】下一函数的文档注释开始，说明 APB1 外设的复位功能。
  * @brief  Forces or releases Low Speed APB (APB1) peripheral reset.  【译】功能说明：对低速总线 APB1 上的外设执行强制复位或释放复位。
  * @param  RCC_APB1Periph: specifies the APB1 peripheral to reset.  【译】参数说明：指定要复位的是 APB1 总线上的哪一个外设。
  *   This parameter can be any combination of the following values:  【译】该参数可以取下列各个取值的任意组合，多个外设可同时复位。
  *     @arg RCC_APB1Periph_TIM2, RCC_APB1Periph_TIM3, RCC_APB1Periph_TIM4,  【译】可选取值之一：让定时器 TIM2、TIM3 或 TIM4 进入复位状态。
  *          RCC_APB1Periph_TIM5, RCC_APB1Periph_TIM6, RCC_APB1Periph_TIM7,  【译】可选取值之一：定时器 TIM5、TIM6 或 TIM7 各自的复位控制位。
  *          RCC_APB1Periph_WWDG, RCC_APB1Periph_SPI2, RCC_APB1Periph_SPI3,  【译】可选取值之一：窗口看门狗 WWDG、串行外设接口 SPI2 与 SPI3。
  *          RCC_APB1Periph_USART2, RCC_APB1Periph_USART3, RCC_APB1Periph_USART4,  【译】可选取值之一：通用同步异步收发器 USART2、USART3 与 USART4。
  *          RCC_APB1Periph_USART5, RCC_APB1Periph_I2C1, RCC_APB1Periph_I2C2,  【译】可选取值之一：通用同步异步收发器 USART5 与集成电路总线 I2C1、I2C2。
  *          RCC_APB1Periph_USB, RCC_APB1Periph_CAN1, RCC_APB1Periph_BKP,  【译】可选取值之一：USB 接口、控制器局域网 CAN1 与备份寄存器 BKP。
  *          RCC_APB1Periph_PWR, RCC_APB1Periph_DAC, RCC_APB1Periph_CEC,  【译】可选取值之一：电源控制 PWR、数模转换器 DAC 与消费电子控制接口 CEC。
  *          RCC_APB1Periph_TIM12, RCC_APB1Periph_TIM13, RCC_APB1Periph_TIM14  【译】可选取值之一：定时器 TIM12、TIM13 与 TIM14 各自的复位控制位。
  * @param  NewState: new state of the specified peripheral clock.  【译】参数说明：指定外设的复位控制位要写入的新状态。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 表示复位，或 DISABLE 表示释放复位。
  * @retval None  【译】返回值说明：本函数没有返回值，调用后无需接收结果。
  */	// 函数说明注释块到此结束，下一行开始是真正的函数定义。
void RCC_APB1PeriphResetCmd(uint32_t RCC_APB1Periph, FunctionalState NewState)	// 函数定义：按位控制 APB1 外设复位寄存器，第一个参数选外设，第二个参数选择复位或释放。
{
  /* Check the parameters */	// 先检查传入参数是否合法，调试时可拦截错误取值以免写坏寄存器。
  assert_param(IS_RCC_APB1_PERIPH(RCC_APB1Periph));	// 用参数合法性检查确认外设编号只落在 APB1 允许的取值范围内。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 再确认状态参数只能是 ENABLE 或 DISABLE 这两个合法取值。
  if (NewState != DISABLE)	// 判断调用者要复位还是释放复位，非 DISABLE 就按复位处理。
  {
    RCC->APB1RSTR |= RCC_APB1Periph;	// 用按位或把对应位置一，强制该外设一直保持复位状态。
  }
  else	// 否则说明调用者传入的是 DISABLE，需要释放复位。
  {
    RCC->APB1RSTR &= ~RCC_APB1Periph;	// 用按位与配合取反清零对应位，让该外设退出复位开始正常工作。
  }
}

/**  【译】新一段函数说明注释块开始，用于介绍备份域复位的函数。
  * @brief  Forces or releases the Backup domain reset.  【译】功能说明：对备份寄存器 BKP 所在的备份域执行复位或释放复位。
  * @param  NewState: new state of the Backup domain reset.  【译】参数说明：备份域复位控制位要写入的新状态，即复位或释放。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，分别表示复位与释放复位。
  * @retval None  【译】返回值说明：无返回值，执行结果直接体现在备份域状态上。
  */	// 本函数的注释块结束，紧接着写下方的函数定义。
void RCC_BackupResetCmd(FunctionalState NewState)	// 函数定义：只用一个状态参数控制备份域复位，参数为 ENABLE 时复位。
{
  /* Check the parameters */	// 检查状态参数是否合法，避免向硬件写入未定义的取值。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用参数合法性检查确认该参数只能是 ENABLE 或 DISABLE。
  *(__IO uint32_t *) BDCR_BDRST_BB = (uint32_t)NewState;	// 把参数直接写入备份域控制寄存器复位位的位带地址，一位即可控制。
}

/**  【译】新一段函数说明注释块开始，介绍时钟安全系统的开关函数。
  * @brief  Enables or disables the Clock Security System.  【译】功能说明：打开或关闭时钟安全系统，用于监视外部高速晶振是否失效。
  * @param  NewState: new state of the Clock Security System..  【译】参数说明：时钟安全系统使能位要写入的新状态，即打开或关闭。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数取 ENABLE 表示打开监视，取 DISABLE 表示关闭监视。
  * @retval None  【译】返回值说明：没有返回值，开关结果由寄存器状态体现。
  */	// 注释块结束，下一行是时钟安全系统开关的函数定义。
void RCC_ClockSecuritySystemCmd(FunctionalState NewState)	// 函数定义：一个状态参数控制时钟安全系统，打开后晶振失效会触发中断。
{
  /* Check the parameters */	// 检查传入的状态参数是否在允许范围内，防止误写。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用参数合法性检查确认状态参数为 ENABLE 或 DISABLE。
  *(__IO uint32_t *) CR_CSSON_BB = (uint32_t)NewState;	// 把状态写入时钟控制寄存器中时钟安全系统使能位的位带别名地址。
}

/**  【译】新一段函数说明注释块开始，介绍时钟输出引脚的选择函数。
  * @brief  Selects the clock source to output on MCO pin.  【译】功能说明：选择从时钟输出引脚送出的时钟源，便于外部测量。
  * @param  RCC_MCO: specifies the clock source to output.  【译】参数说明：指定要输出到该引脚的时钟源编号。
  *  【译】说明文字之间的空行，用来把不同芯片型号的取值分开。
  *   For @b STM32_Connectivity_line_devices, this parameter can be one of the  【译】对于互联型芯片，该参数只能取下列取值中的某一个，不能组合。
  *   following values:  【译】接上一行说明，下面是互联型芯片可以选择的全部时钟源。
  *     @arg RCC_MCO_NoClock: No clock selected  【译】可选值之一：不输出时钟，该引脚保持无时钟输出的静默状态。
  *     @arg RCC_MCO_SYSCLK: System clock selected  【译】可选值之一：输出系统时钟，即内核当前运行所用的主时钟。
  *     @arg RCC_MCO_HSI: HSI oscillator clock selected  【译】可选值之一：输出内部高速振荡器 HSI 的时钟，约为八兆赫兹。
  *     @arg RCC_MCO_HSE: HSE oscillator clock selected  【译】可选值之一：输出外部高速晶振 HSE 的时钟，通常为八兆赫兹。
  *     @arg RCC_MCO_PLLCLK_Div2: PLL clock divided by 2 selected  【译】可选值之一：输出锁相环时钟二分频后的结果，频率更低便于观察。
  *     @arg RCC_MCO_PLL2CLK: PLL2 clock selected  【译】可选值之一：输出第二路锁相环时钟，仅互联型芯片具备该锁相环。
  *     @arg RCC_MCO_PLL3CLK_Div2: PLL3 clock divided by 2 selected  【译】可选值之一：输出第三路锁相环时钟的二分频，同样只用于互联型。
  *     @arg RCC_MCO_XT1: External 3-25 MHz oscillator clock selected  【译】可选值之一：输出外部三到二十五兆赫兹振荡器的时钟，供外部器件参考。
  *     @arg RCC_MCO_PLL3CLK: PLL3 clock selected  【译】可选值之一：直接输出第三路锁相环时钟，不做分频处理。
  *  【译】说明分组用的一行空白，下面开始介绍其他型号芯片的取值。
  *   For  @b other_STM32_devices, this parameter can be one of the following values:  【译】对于其他型号芯片，该参数同样只能取下列取值中的一个。
  *     @arg RCC_MCO_NoClock: No clock selected  【译】可选值之一：不输出时钟，把该引脚置为无时钟的默认状态。
  *     @arg RCC_MCO_SYSCLK: System clock selected  【译】可选值之一：把系统时钟引到该引脚，可用于校验主时钟频率。
  *     @arg RCC_MCO_HSI: HSI oscillator clock selected  【译】可选值之一：输出内部高速振荡器时钟，不需要外部晶振即可测量。
  *     @arg RCC_MCO_HSE: HSE oscillator clock selected  【译】可选值之一：输出外部高速晶振时钟，用于判断晶振是否起振。
  *     @arg RCC_MCO_PLLCLK_Div2: PLL clock divided by 2 selected  【译】可选值之一：输出锁相环时钟的二分频，是其他型号唯一可选的锁相环输出。
  *  【译】取值列表到此结束，下面是返回值与本函数的说明收尾。
  * @retval None  【译】返回值说明：本函数不返回数据，时钟源选择由硬件寄存器体现。
  */	// 注释块结束，下面一行是设置时钟输出引脚的函数定义。
void RCC_MCOConfig(uint8_t RCC_MCO)	// 函数定义：用一个字节参数选择时钟输出源的编号并写入配置寄存器。
{
  /* Check the parameters */	// 检查时钟源参数是否在允许的取值范围内，防止写入非法编号。
  assert_param(IS_RCC_MCO(RCC_MCO));	// 用参数合法性检查确认该编号属于芯片支持的时钟源之一。

  /* Perform Byte access to MCO bits to select the MCO source */	// 以字节方式访问时钟配置寄存器中负责时钟输出的那几位，一次写完。
  *(__IO uint8_t *) CFGR_BYTE4_ADDRESS = RCC_MCO;	// 把参数写到配置寄存器第四个字节的地址上，低两位即时钟源选择位。
}

/**  【译】新一段函数说明注释块开始，介绍读取复位与就绪标志的函数。
  * @brief  Checks whether the specified RCC flag is set or not.  【译】功能说明：查询指定的复位与时钟控制标志位当前是置一还是清零。
  * @param  RCC_FLAG: specifies the flag to check.  【译】参数说明：指定要查询的是哪一个标志位，取值为下面列出的编号。
  *  【译】说明文字之间的空行，下面按芯片型号分别列出可选标志。
  *   For @b STM32_Connectivity_line_devices, this parameter can be one of the  【译】对于互联型芯片，该参数可以取下面列出的任意一个标志编号。
  *   following values:  【译】接上一行，下面是互联型芯片可查询的标志清单。
  *     @arg RCC_FLAG_HSIRDY: HSI oscillator clock ready  【译】标志之一：内部高速振荡器 HSI 已稳定就绪，可作系统时钟。
  *     @arg RCC_FLAG_HSERDY: HSE oscillator clock ready  【译】标志之一：外部高速晶振 HSE 起振完成并稳定，可以切换使用。
  *     @arg RCC_FLAG_PLLRDY: PLL clock ready  【译】标志之一：主锁相环 PLL 锁定完成，输出时钟已稳定可用。
  *     @arg RCC_FLAG_PLL2RDY: PLL2 clock ready  【译】标志之一：第二路锁相环锁定完成，仅互联型芯片具备该标志。
  *     @arg RCC_FLAG_PLL3RDY: PLL3 clock ready  【译】标志之一：第三路锁相环锁定完成，同样只存在于互联型芯片。
  *     @arg RCC_FLAG_LSERDY: LSE oscillator clock ready  【译】标志之一：外部低速晶振 LSE 就绪，通常供实时时钟 RTC 使用。
  *     @arg RCC_FLAG_LSIRDY: LSI oscillator clock ready  【译】标志之一：内部低速振荡器 LSI 就绪，可作独立看门狗时钟源。
  *     @arg RCC_FLAG_PINRST: Pin reset  【译】标志之一：芯片曾因复位引脚被拉低而复位，可用来判断复位来源。
  *     @arg RCC_FLAG_PORRST: POR/PDR reset  【译】标志之一：芯片曾因上电或掉电复位而重启，属于电源类复位。
  *     @arg RCC_FLAG_SFTRST: Software reset  【译】标志之一：芯片曾因软件写寄存器触发的复位而重启。
  *     @arg RCC_FLAG_IWDGRST: Independent Watchdog reset  【译】标志之一：独立看门狗 IWDG 计数溢出导致的复位。
  *     @arg RCC_FLAG_WWDGRST: Window Watchdog reset  【译】标志之一：窗口看门狗 WWDG 计数超出窗口导致的复位。
  *     @arg RCC_FLAG_LPWRRST: Low Power reset  【译】标志之一：芯片从低功耗待机或停机模式唤醒时产生的复位。
  *  【译】分组空行，下面换成其他型号芯片可查询的标志清单。
  *   For @b other_STM32_devices, this parameter can be one of the following values:  【译】对于其他型号芯片，该参数取下列标志中的一个，数量比互联型少。
  *     @arg RCC_FLAG_HSIRDY: HSI oscillator clock ready  【译】标志之一：内部高速振荡器就绪，其他型号同样具备该标志。
  *     @arg RCC_FLAG_HSERDY: HSE oscillator clock ready  【译】标志之一：外部高速晶振就绪，是切换系统时钟前必查的条件。
  *     @arg RCC_FLAG_PLLRDY: PLL clock ready  【译】标志之一：主锁相环锁定就绪，说明倍频后的时钟已经稳定。
  *     @arg RCC_FLAG_LSERDY: LSE oscillator clock ready  【译】标志之一：外部低速晶振就绪，实时时钟走时依赖该时钟。
  *     @arg RCC_FLAG_LSIRDY: LSI oscillator clock ready  【译】标志之一：内部低速振荡器就绪，可作为看门狗的低速时钟源。
  *     @arg RCC_FLAG_PINRST: Pin reset  【译】标志之一：复位引脚导致的复位，可用该标志区分复位原因。
  *     @arg RCC_FLAG_PORRST: POR/PDR reset  【译】标志之一：上电或掉电复位，通常出现在刚接通电源的时候。
  *     @arg RCC_FLAG_SFTRST: Software reset  【译】标志之一：软件复位，由程序写复位控制位主动让芯片重启。
  *     @arg RCC_FLAG_IWDGRST: Independent Watchdog reset  【译】标志之一：独立看门狗溢出复位，多因程序跑飞未及时喂狗。
  *     @arg RCC_FLAG_WWDGRST: Window Watchdog reset  【译】标志之一：窗口看门狗复位，喂狗过早或过晚都会触发该复位。
  *     @arg RCC_FLAG_LPWRRST: Low Power reset  【译】标志之一：低功耗复位，从待机模式唤醒后该标志会被置一。
  *  【译】标志清单结束，下面一行说明本函数返回值的取值形式。
  * @retval The new state of RCC_FLAG (SET or RESET).  【译】返回值说明：返回置一或清零两种状态之一，表示标志当前是否有效。
  */	// 注释块结束，下面是查询标志位状态的具体实现代码。
FlagStatus RCC_GetFlagStatus(uint8_t RCC_FLAG)	// 函数定义：传入一个标志编号，返回该标志是置一还是清零。
{
  uint32_t tmp = 0;	// 定义一个临时变量并存零，后面用来保存寄存器编号与位序号。
  uint32_t statusreg = 0;	// 定义变量保存读出的寄存器值，未读出前先清零以免误用。
  FlagStatus bitstatus = RESET;	// 定义返回值变量并先置为清零状态，作为没有找到标志时的默认值。
  /* Check the parameters */	// 检查标志编号参数是否合法，非法编号会读到错误的寄存器。
  assert_param(IS_RCC_FLAG(RCC_FLAG));	// 用参数合法性检查确认该编号在芯片支持的标志清单之内。

  /* Get the RCC register index */	// 先取标志编号的高位部分，用它判断标志位于哪一个寄存器。
  tmp = RCC_FLAG >> 5;	// 把编号右移五位得到寄存器索引，这是库文件约定的编码方式。
  if (tmp == 1)               /* The flag to check is in CR register */	// 索引等于一时查时钟控制寄存器，多数就绪标志都放在这里。
  {
    statusreg = RCC->CR;	// 把时钟控制寄存器的当前值读入变量，供后面逐位判断。
  }
  else if (tmp == 2)          /* The flag to check is in BDCR register */	// 索引等于二时查备份域控制寄存器，低速时钟标志放在这里。
  {
    statusreg = RCC->BDCR;	// 读出备份域控制寄存器，其中包含外部低速晶振就绪等标志。
  }
  else                       /* The flag to check is in CSR register */	// 其余索引一律查控制状态寄存器，复位来源标志都放在这里。
  {
    statusreg = RCC->CSR;	// 读出控制状态寄存器，用来判断各类复位标志是否置一。
  }

  /* Get the flag position */	// 再取标志编号的低位部分，得到该标志在寄存器里的位序号。
  tmp = RCC_FLAG & FLAG_Mask;	// 与掩码相与只保留低五位，这五位就是标志所在的位序号。
  if ((statusreg & ((uint32_t)1 << tmp)) != (uint32_t)RESET)	// 把一左移该位序号与寄存器相与，结果非零说明标志已置一。
  {
    bitstatus = SET;	// 位测试结果非零，于是把返回值变量记为置一状态。
  }
  else	// 否则说明该位为零，标志没有发生或已经清除。
  {
    bitstatus = RESET;	// 把返回值变量明确记为清零状态，与置一情况区分开。
  }

  /* Return the flag status */	// 把前面得到的标志状态返回给调用者，供其判断后续动作。
  return bitstatus;	// 返回标志状态变量，取值只有置一与清零两者之一。
}

/**  【译】新一段函数说明注释块开始，介绍清除复位标志的函数。
  * @brief  Clears the RCC reset flags.  【译】功能说明：把复位与时钟控制寄存器里记录的复位标志全部清掉。
  * @note   The reset flags are: RCC_FLAG_PINRST, RCC_FLAG_PORRST, RCC_FLAG_SFTRST,  【译】注意说明：调用本函数会清除下列全部复位来源标志，无法单独保留。
  *   RCC_FLAG_IWDGRST, RCC_FLAG_WWDGRST, RCC_FLAG_LPWRRST  【译】这些标志分别对应引脚复位、电源复位、软件复位与两种看门狗复位。
  * @param  None  【译】参数说明：本函数不需要任何参数，调用即清零全部复位标志。
  * @retval None  【译】返回值说明：没有返回值，效果只能通过再次读取标志来确认。
  */	// 注释块到此结束，下一行是清除复位标志的函数定义。
void RCC_ClearFlag(void)	// 函数定义：无参数无返回值，作用是一次性清除所有复位来源标志。
{
  /* Set RMVF bit to clear the reset flags */	// 向控制状态寄存器的清标志位写一，硬件自会清除全部复位标志。
  RCC->CSR |= CSR_RMVF_Set;	// 用按位或置位该位，写一之后由硬件自动清除各个复位标志。
}

/**  【译】新一段函数说明注释块开始，介绍查询中断状态的函数。
  * @brief  Checks whether the specified RCC interrupt has occurred or not.  【译】功能说明：查询指定的复位与时钟控制中断是否已经发生并挂起。
  * @param  RCC_IT: specifies the RCC interrupt source to check.  【译】参数说明：指定要查询的中断源编号，取值见下面的清单。
  *  【译】说明空行，下面按芯片型号分组列出可以查询的中断源。
  *   For @b STM32_Connectivity_line_devices, this parameter can be one of the  【译】对于互联型芯片，该参数取下列中断源中的一个，不能组合使用。
  *   following values:  【译】接上一行，下面是互联型芯片支持查询的中断源。
  *     @arg RCC_IT_LSIRDY: LSI ready interrupt  【译】中断源之一：内部低速振荡器就绪中断，可用于确认时钟已稳定。
  *     @arg RCC_IT_LSERDY: LSE ready interrupt  【译】中断源之一：外部低速晶振就绪中断，实时时钟起振后触发。
  *     @arg RCC_IT_HSIRDY: HSI ready interrupt  【译】中断源之一：内部高速振荡器就绪中断，上电后通常很快产生。
  *     @arg RCC_IT_HSERDY: HSE ready interrupt  【译】中断源之一：外部高速晶振就绪中断，晶振起振稳定后触发。
  *     @arg RCC_IT_PLLRDY: PLL ready interrupt  【译】中断源之一：锁相环就绪中断，倍频时钟稳定后才允许切换。
  *     @arg RCC_IT_PLL2RDY: PLL2 ready interrupt  【译】中断源之一：第二路锁相环就绪中断，仅互联型芯片具备。
  *     @arg RCC_IT_PLL3RDY: PLL3 ready interrupt  【译】中断源之一：第三路锁相环就绪中断，同样只用于互联型芯片。
  *     @arg RCC_IT_CSS: Clock Security System interrupt  【译】中断源之一：时钟安全系统中断，外部晶振失效时立即触发。
  *  【译】分组空行，下面换列其他型号芯片的中断源清单。
  *   For @b other_STM32_devices, this parameter can be one of the following values:  【译】对于其他型号芯片，该参数取下列中断源之一，种类相对更少。
  *     @arg RCC_IT_LSIRDY: LSI ready interrupt  【译】中断源之一：内部低速振荡器就绪中断，可唤醒低功耗模式。
  *     @arg RCC_IT_LSERDY: LSE ready interrupt  【译】中断源之一：外部低速晶振就绪中断，用于确认实时时钟时钟源。
  *     @arg RCC_IT_HSIRDY: HSI ready interrupt  【译】中断源之一：内部高速振荡器就绪中断，可作为启动完成信号。
  *     @arg RCC_IT_HSERDY: HSE ready interrupt  【译】中断源之一：外部高速晶振就绪中断，常用于切换主时钟前判断。
  *     @arg RCC_IT_PLLRDY: PLL ready interrupt  【译】中断源之一：锁相环就绪中断，表示倍频输出已可以供系统使用。
  *     @arg RCC_IT_CSS: Clock Security System interrupt  【译】中断源之一：时钟安全系统中断，晶振失效时系统会自动切换时钟。
  *  【译】中断源清单结束，下面说明函数返回值的含义与取值。
  * @retval The new state of RCC_IT (SET or RESET).  【译】返回值说明：返回置一或清零，表示该中断是否处于挂起状态。
  */	// 注释块结束，下面是查询中断状态的函数定义。
ITStatus RCC_GetITStatus(uint8_t RCC_IT)	// 函数定义：传入中断源编号，返回该中断是否挂起，需要软件清除。
{
  ITStatus bitstatus = RESET;	// 定义返回值变量并先置为清零，表示默认没有中断挂起。
  /* Check the parameters */	// 检查中断源编号是否合法，非法编号会误判到别的中断位。
  assert_param(IS_RCC_GET_IT(RCC_IT));	// 用参数合法性检查确认该编号属于可查询的中断源清单。

  /* Check the status of the specified RCC interrupt */	// 把中断标志寄存器与参数相与，判断对应中断位是否置一。
  if ((RCC->CIR & RCC_IT) != (uint32_t)RESET)	// 相与结果非零说明该中断已挂起，接下来把返回值记为置一。
  {
    bitstatus = SET;	// 把返回值变量记成置一，表示确实发生了该中断。
  }
  else	// 否则表示该中断位为零，说明中断尚未发生或已被清除。
  {
    bitstatus = RESET;	// 把返回值变量记为清零，与中断已经发生的情况区分开来。
  }

  /* Return the RCC_IT status */	// 把中断状态返回给调用者，供其决定是否进入处理流程。
  return  bitstatus;	// 返回中断状态变量，取值只有置一与清零两种。
}

/**  【译】新一段函数说明注释块开始，介绍清除中断挂起位的函数。
  * @brief  Clears the RCC's interrupt pending bits.  【译】功能说明：清除复位与时钟控制模块里选中的中断挂起位。
  * @param  RCC_IT: specifies the interrupt pending bit to clear.  【译】参数说明：指定要清除哪几个中断挂起位，可以用按位或组合多个。
  *  【译】说明空行，下面按芯片型号分组列出可清除的中断位。
  *   For @b STM32_Connectivity_line_devices, this parameter can be any combination  【译】对于互联型芯片，该参数可以由下列取值按位或组合，一次清多个。
  *   of the following values:  【译】接上一行，下面是互联型芯片可清除的全部中断挂起位。
  *     @arg RCC_IT_LSIRDY: LSI ready interrupt  【译】可清除位之一：内部低速振荡器就绪中断的挂起标志。
  *     @arg RCC_IT_LSERDY: LSE ready interrupt  【译】可清除位之一：外部低速晶振就绪中断的挂起标志。
  *     @arg RCC_IT_HSIRDY: HSI ready interrupt  【译】可清除位之一：内部高速振荡器就绪中断的挂起标志。
  *     @arg RCC_IT_HSERDY: HSE ready interrupt  【译】可清除位之一：外部高速晶振就绪中断的挂起标志。
  *     @arg RCC_IT_PLLRDY: PLL ready interrupt  【译】可清除位之一：锁相环就绪中断的挂起标志。
  *     @arg RCC_IT_PLL2RDY: PLL2 ready interrupt  【译】可清除位之一：第二路锁相环就绪中断的挂起标志。
  *     @arg RCC_IT_PLL3RDY: PLL3 ready interrupt  【译】可清除位之一：第三路锁相环就绪中断的挂起标志。
  *     @arg RCC_IT_CSS: Clock Security System interrupt  【译】可清除位之一：时钟安全系统中断的挂起标志，处理后必须清。
  *  【译】分组空行，下面换成其他型号芯片可清除的中断位清单。
  *   For @b other_STM32_devices, this parameter can be any combination of the  【译】对于其他型号芯片，该参数同样可用按位或组合，一次清多个位。
  *   following values:  【译】接上一行，下面是其他型号芯片支持清除的中断挂起位。
  *     @arg RCC_IT_LSIRDY: LSI ready interrupt  【译】可清除位之一：内部低速振荡器就绪中断，常用作唤醒源。
  *     @arg RCC_IT_LSERDY: LSE ready interrupt  【译】可清除位之一：外部低速晶振就绪中断，实时时钟起振时产生。
  *     @arg RCC_IT_HSIRDY: HSI ready interrupt  【译】可清除位之一：内部高速振荡器就绪中断，多用于启动阶段。
  *     @arg RCC_IT_HSERDY: HSE ready interrupt  【译】可清除位之一：外部高速晶振就绪中断，切换主时钟前常查此位。
  *     @arg RCC_IT_PLLRDY: PLL ready interrupt  【译】可清除位之一：锁相环就绪中断，表示倍频时钟已经稳定可用。
  *  【译】最后一条取值前多出的一行空行，属于原文件的排版格式。
  *     @arg RCC_IT_CSS: Clock Security System interrupt  【译】可清除位之一：时钟安全系统中断，其他型号只有这一个也可清。
  * @retval None  【译】返回值说明：本函数没有返回值，清除效果直接作用于寄存器。
  */	// 注释块结束，下面是清除中断挂起位的函数定义。
void RCC_ClearITPendingBit(uint8_t RCC_IT)	// 函数定义：传入要清除的中断位编号，写入寄存器后硬件清挂起位。
{
  /* Check the parameters */	// 检查中断位参数是否合法，只允许清单里的中断位组合。
  assert_param(IS_RCC_CLEAR_IT(RCC_IT));	// 用参数合法性检查确认传入的中断位组合均在允许范围内。

  /* Perform Byte access to RCC_CIR[23:16] bits to clear the selected interrupt  【译】以字节方式访问中断标志寄存器的高位字节，专用它清除挂起位。
     pending bits */	// 接上一行注释，说明该字节访问的目的是清除选中的中断挂起位。
  *(__IO uint8_t *) CIR_BYTE3_ADDRESS = RCC_IT;	// 把参数写入该字节地址，对应位写一即清除该中断的挂起状态。
}

/**  【译】新一段函数注释块开始，这里是本组函数说明的收尾分组标记。
  * @}  【译】分组结束标记，表示上方的函数说明属于同一个逻辑分组。
  */	// 该段注释块结束，文件里接下来还有另外两个分组标记。

/**  【译】又一段只含分组标记的注释块开始，用于层层收束函数分组。
  * @}  【译】第二层分组结束标记，收束的是复位与时钟控制函数这一大类。
  */	// 注释块结束，下面还有最后一个更大的分组结束标记。

/**  【译】最后一段分组标记注释开始，代表整个文件的最外层分组。
  * @}  【译】最外层分组结束标记，表示整个驱动文件的功能分组到此收束。
  */	// 文件里所有分组标记到此全部结束，后面只剩版权声明行。

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件末尾的版权与结束声明，标明版权年份与文件到此结束。
