/**
  ******************************************************************************
  * @file    stm32f10x_rcc.h  【译】文件标识行，声明本文件名称为 stm32f10x_rcc.h，属于 RCC 复位与时钟控制模块
  * @author  MCD Application Team  【译】作者标识行，说明本文件由 ST 公司微控制器应用团队编写并维护
  * @version V3.5.0  【译】版本标识行，V3.5.0 表示这是标准外设库的第三大版本第五次修订
  * @date    11-March-2011  【译】日期标识行，说明该版本发布于 2011 年 3 月 11 日
  * @brief   This file contains all the functions prototypes for the RCC firmware  【译】摘要标识行，说明本文件收录 RCC 固件库的全部函数原型声明
  *          library.  【译】接上一行，补全摘要内容，本文件是复位与时钟控制库的函数原型集
  ******************************************************************************
  * @attention  【译】注意标识行，提示下方是 ST 公司的法律免责声明，使用前应了解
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释说明：下面用条件编译防止本头文件被重复包含而导致重定义
#ifndef __STM32F10x_RCC_H	// 条件编译判断保护宏是否未定义，首次包含时成立并进入下面内容
#define __STM32F10x_RCC_H	// 定义头文件保护宏，第二次包含时条件不成立，文件内容被整体跳过

#ifdef __cplusplus	// 判断当前是否由 C++ 编译器编译，因为 C++ 需要特殊的链接声明方式
 extern "C" {	// 按 C 语言规则声明外部链接，让 C++ 工程也能正确调用这些库函数
#endif	// 结束上面的 C++ 条件编译段落，C 语言编译时这一段被忽略

/* Includes ------------------------------------------------------------------*/	// 注释分隔行，说明下面开始包含本文件所需要的其他头文件
#include "stm32f10x.h"	// 包含芯片总头文件，取得寄存器定义、数据类型以及各外设的声明

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记，把本文件归入标准外设驱动库这一组，便于查阅手册
  * @{
  */

/** @addtogroup RCC  【译】文档分组标记，开始复位与时钟控制这一功能模块的说明
  * @{
  */

/** @defgroup RCC_Exported_Types  【译】文档分组标记，开始 RCC 对外导出数据类型的定义段落
  * @{
  */

typedef struct	// 定义结构体类型，用来一次保存系统各主要时钟的当前频率值
{
  uint32_t SYSCLK_Frequency;  /*!< returns SYSCLK clock frequency expressed in Hz */	// 结构体成员，保存系统时钟的频率值，单位是赫兹
  uint32_t HCLK_Frequency;    /*!< returns HCLK clock frequency expressed in Hz */	// 结构体成员，保存 AHB 总线时钟的频率值，单位是赫兹
  uint32_t PCLK1_Frequency;   /*!< returns PCLK1 clock frequency expressed in Hz */	// 结构体成员，保存低速外设总线时钟的频率值，单位是赫兹
  uint32_t PCLK2_Frequency;   /*!< returns PCLK2 clock frequency expressed in Hz */	// 结构体成员，保存高速外设总线时钟的频率值，单位是赫兹
  uint32_t ADCCLK_Frequency;  /*!< returns ADCCLK clock frequency expressed in Hz */	// 结构体成员，保存模数转换器时钟的频率值，单位是赫兹
}RCC_ClocksTypeDef;	// 结束结构体定义，并把该类型命名为 RCC 时钟频率结构体

/**
  * @}
  */

/** @defgroup RCC_Exported_Constants  【译】文档分组标记，开始 RCC 对外导出的常量与宏定义段落
  * @{
  */

/** @defgroup HSE_configuration  【译】文档分组标记，开始外部高速晶振的配置取值定义
  * @{
  */

#define RCC_HSE_OFF                      ((uint32_t)0x00000000)	// 关闭外部高速晶振，写该值表示不使用外部晶振作为时钟源
#define RCC_HSE_ON                       ((uint32_t)0x00010000)	// 开启外部高速晶振，晶振接在芯片专用引脚上由内部电路起振
#define RCC_HSE_Bypass                   ((uint32_t)0x00040000)	// 旁路模式，外部已有现成时钟信号直接送入引脚，不再使用晶振
#define IS_RCC_HSE(HSE) (((HSE) == RCC_HSE_OFF) || ((HSE) == RCC_HSE_ON) || /* 参数合法性检查宏，判断传入的外部晶振配置是否为上述三种之一 */ \
                         ((HSE) == RCC_HSE_Bypass))	// 接上一行，补上旁路模式这一合法取值，使检查覆盖全部情况

/**
  * @}
  */ 

/** @defgroup PLL_entry_clock_source  【译】文档分组标记，开始锁相环输入时钟源的可选值定义
  * @{
  */

#define RCC_PLLSource_HSI_Div2           ((uint32_t)0x00000000)	// 锁相环输入取内部高速时钟二分频，不用外部晶振也能运行

#if !defined (STM32F10X_LD_VL) && !defined (STM32F10X_MD_VL) && !defined (STM32F10X_HD_VL) && !defined (STM32F10X_CL)	// 条件编译：当芯片不是超值型或互联型时，编译下面这组定义
 #define RCC_PLLSource_HSE_Div1           ((uint32_t)0x00010000)	// 锁相环输入取外部高速晶振，不经过分频直接送入锁相环
 #define RCC_PLLSource_HSE_Div2           ((uint32_t)0x00030000)	// 锁相环输入取外部高速晶振二分频，晶振频率较高时选用
 #define IS_RCC_PLL_SOURCE(SOURCE) (((SOURCE) == RCC_PLLSource_HSI_Div2) || /* 参数合法性检查宏，判断锁相环时钟源是否为上述合法取值 */ \
                                   ((SOURCE) == RCC_PLLSource_HSE_Div1) || /* 接上一行，继续检查外部晶振不分频这一合法取值 */ \
                                   ((SOURCE) == RCC_PLLSource_HSE_Div2))	// 接上一行，继续检查外部晶振二分频这一合法取值
#else	// 条件编译的另一分支，适用于超值型与互联型等特殊型号
 #define RCC_PLLSource_PREDIV1            ((uint32_t)0x00010000)	// 互联型芯片的锁相环输入来自预分频器一的输出
 #define IS_RCC_PLL_SOURCE(SOURCE) (((SOURCE) == RCC_PLLSource_HSI_Div2) || /* 参数合法性检查宏，判断互联型芯片的锁相环时钟源取值 */ \
                                   ((SOURCE) == RCC_PLLSource_PREDIV1))	// 接上一行，继续检查预分频器输出这一合法取值
#endif /* STM32F10X_CL */	// 结束这段条件编译，注释说明判断依据是互联型芯片宏

/**
  * @}
  */ 

/** @defgroup PLL_multiplication_factor  【译】文档分组标记，开始锁相环倍频系数的可选值定义
  * @{
  */
#ifndef STM32F10X_CL	// 当芯片不是互联型时，编译下面这组普通型号的倍频系数
 #define RCC_PLLMul_2                    ((uint32_t)0x00000000)	// 倍频系数二，锁相环输出频率等于输入频率的两倍
 #define RCC_PLLMul_3                    ((uint32_t)0x00040000)	// 倍频系数三，锁相环输出频率等于输入频率的三倍
 #define RCC_PLLMul_4                    ((uint32_t)0x00080000)	// 倍频系数四，锁相环输出频率等于输入频率的四倍
 #define RCC_PLLMul_5                    ((uint32_t)0x000C0000)	// 倍频系数五，锁相环输出频率等于输入频率的五倍
 #define RCC_PLLMul_6                    ((uint32_t)0x00100000)	// 倍频系数六，锁相环输出频率等于输入频率的六倍
 #define RCC_PLLMul_7                    ((uint32_t)0x00140000)	// 倍频系数七，锁相环输出频率等于输入频率的七倍
 #define RCC_PLLMul_8                    ((uint32_t)0x00180000)	// 倍频系数八，锁相环输出频率等于输入频率的八倍
 #define RCC_PLLMul_9                    ((uint32_t)0x001C0000)	// 倍频系数九，锁相环输出频率等于输入频率的九倍
 #define RCC_PLLMul_10                   ((uint32_t)0x00200000)	// 倍频系数十，锁相环输出频率等于输入频率的十倍
 #define RCC_PLLMul_11                   ((uint32_t)0x00240000)	// 倍频系数十一，锁相环输出频率等于输入频率的十一倍
 #define RCC_PLLMul_12                   ((uint32_t)0x00280000)	// 倍频系数十二，锁相环输出频率等于输入频率的十二倍
 #define RCC_PLLMul_13                   ((uint32_t)0x002C0000)	// 倍频系数十三，锁相环输出频率等于输入频率的十三倍
 #define RCC_PLLMul_14                   ((uint32_t)0x00300000)	// 倍频系数十四，锁相环输出频率等于输入频率的十四倍
 #define RCC_PLLMul_15                   ((uint32_t)0x00340000)	// 倍频系数十五，锁相环输出频率等于输入频率的十五倍
 #define RCC_PLLMul_16                   ((uint32_t)0x00380000)	// 倍频系数十六，锁相环输出频率等于输入频率的十六倍
 #define IS_RCC_PLL_MUL(MUL) (((MUL) == RCC_PLLMul_2) || ((MUL) == RCC_PLLMul_3)   || /* 参数合法性检查宏，判断倍频系数是否为下面列出的合法值 */ \
                              ((MUL) == RCC_PLLMul_4) || ((MUL) == RCC_PLLMul_5)   || /* 接上一行，继续检查四倍与五倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_6) || ((MUL) == RCC_PLLMul_7)   || /* 接上一行，继续检查六倍与七倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_8) || ((MUL) == RCC_PLLMul_9)   || /* 接上一行，继续检查八倍与九倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_10) || ((MUL) == RCC_PLLMul_11) || /* 接上一行，继续检查十倍与十一倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_12) || ((MUL) == RCC_PLLMul_13) || /* 接上一行，继续检查十二倍与十三倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_14) || ((MUL) == RCC_PLLMul_15) || /* 接上一行，继续检查十四倍与十五倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_16))	// 接上一行，最后检查十六倍，凑齐全部合法倍频取值

#else	// 条件编译的另一分支，互联型芯片的倍频系数范围不同
 #define RCC_PLLMul_4                    ((uint32_t)0x00080000)	// 互联型芯片的倍频系数四，输出频率为输入频率的四倍
 #define RCC_PLLMul_5                    ((uint32_t)0x000C0000)	// 互联型芯片的倍频系数五，输出频率为输入频率的五倍
 #define RCC_PLLMul_6                    ((uint32_t)0x00100000)	// 互联型芯片的倍频系数六，输出频率为输入频率的六倍
 #define RCC_PLLMul_7                    ((uint32_t)0x00140000)	// 互联型芯片的倍频系数七，输出频率为输入频率的七倍
 #define RCC_PLLMul_8                    ((uint32_t)0x00180000)	// 互联型芯片的倍频系数八，输出频率为输入频率的八倍
 #define RCC_PLLMul_9                    ((uint32_t)0x001C0000)	// 互联型芯片的倍频系数九，输出频率为输入频率的九倍
 #define RCC_PLLMul_6_5                  ((uint32_t)0x00340000)	// 互联型特有的六点五倍档，用于得到带小数的输出频率

 #define IS_RCC_PLL_MUL(MUL) (((MUL) == RCC_PLLMul_4) || ((MUL) == RCC_PLLMul_5) || /* 互联型芯片的倍频系数检查宏，只允许四倍到六点五倍 */ \
                              ((MUL) == RCC_PLLMul_6) || ((MUL) == RCC_PLLMul_7) || /* 接上一行，继续检查六倍与七倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_8) || ((MUL) == RCC_PLLMul_9) || /* 接上一行，继续检查八倍与九倍这两个合法倍频系数 */ \
                              ((MUL) == RCC_PLLMul_6_5))	// 接上一行，最后检查六点五倍这一互联型特有的取值
#endif /* STM32F10X_CL */	// 结束互联型倍频系数的条件编译分支
/**
  * @}
  */

/** @defgroup PREDIV1_division_factor  【译】文档分组标记，开始预分频器一的分频系数定义
  * @{
  */
#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL) || defined (STM32F10X_CL)	// 当芯片为超值型或互联型时，才需要编译下面的预分频定义
 #define  RCC_PREDIV1_Div1               ((uint32_t)0x00000000)	// 预分频器一的分频系数一，输出等于输入即不分频
 #define  RCC_PREDIV1_Div2               ((uint32_t)0x00000001)	// 预分频器一的分频系数二，输出频率为输入频率的一半
 #define  RCC_PREDIV1_Div3               ((uint32_t)0x00000002)	// 预分频器一的分频系数三，输出频率为输入频率的三分之一
 #define  RCC_PREDIV1_Div4               ((uint32_t)0x00000003)	// 预分频器一的分频系数四，输出频率为输入频率的四分之一
 #define  RCC_PREDIV1_Div5               ((uint32_t)0x00000004)	// 预分频器一的分频系数五，输出频率为输入频率的五分之一
 #define  RCC_PREDIV1_Div6               ((uint32_t)0x00000005)	// 预分频器一的分频系数六，输出频率为输入频率的六分之一
 #define  RCC_PREDIV1_Div7               ((uint32_t)0x00000006)	// 预分频器一的分频系数七，输出频率为输入频率的七分之一
 #define  RCC_PREDIV1_Div8               ((uint32_t)0x00000007)	// 预分频器一的分频系数八，输出频率为输入频率的八分之一
 #define  RCC_PREDIV1_Div9               ((uint32_t)0x00000008)	// 预分频器一的分频系数九，输出频率为输入频率的九分之一
 #define  RCC_PREDIV1_Div10              ((uint32_t)0x00000009)	// 预分频器一的分频系数十，输出频率为输入频率的十分之一
 #define  RCC_PREDIV1_Div11              ((uint32_t)0x0000000A)	// 预分频器一的分频系数十一，输出为输入频率的十一分之一
 #define  RCC_PREDIV1_Div12              ((uint32_t)0x0000000B)	// 预分频器一的分频系数十二，输出为输入频率的十二分之一
 #define  RCC_PREDIV1_Div13              ((uint32_t)0x0000000C)	// 预分频器一的分频系数十三，输出为输入频率的十三分之一
 #define  RCC_PREDIV1_Div14              ((uint32_t)0x0000000D)	// 预分频器一的分频系数十四，输出为输入频率的十四分之一
 #define  RCC_PREDIV1_Div15              ((uint32_t)0x0000000E)	// 预分频器一的分频系数十五，输出为输入频率的十五分之一
 #define  RCC_PREDIV1_Div16              ((uint32_t)0x0000000F)	// 预分频器一的分频系数十六，输出为输入频率的十六分之一

 #define IS_RCC_PREDIV1(PREDIV1) (((PREDIV1) == RCC_PREDIV1_Div1) || ((PREDIV1) == RCC_PREDIV1_Div2) || /* 参数合法性检查宏，判断预分频器一的分频系数是否合法 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div3) || ((PREDIV1) == RCC_PREDIV1_Div4) || /* 接上一行，继续检查二分频、三分频与四分频这三个取值 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div5) || ((PREDIV1) == RCC_PREDIV1_Div6) || /* 接上一行，继续检查五分频、六分频与七分频这三个取值 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div7) || ((PREDIV1) == RCC_PREDIV1_Div8) || /* 接上一行，继续检查八分频、九分频与十分频这三个取值 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div9) || ((PREDIV1) == RCC_PREDIV1_Div10) || /* 接上一行，继续检查十一分频与十二分频这两个合法取值 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div11) || ((PREDIV1) == RCC_PREDIV1_Div12) || /* 接上一行，继续检查十三分频与十四分频这两个合法取值 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div13) || ((PREDIV1) == RCC_PREDIV1_Div14) || /* 接上一行，继续检查十五分频与十六分频这两个合法取值 */ \
                                  ((PREDIV1) == RCC_PREDIV1_Div15) || ((PREDIV1) == RCC_PREDIV1_Div16))	// 接上一行，收尾括号，结束预分频系数的合法性判断宏
#endif	// 结束超值型与互联型预分频定义的条件编译段落
/**
  * @}
  */


/** @defgroup PREDIV1_clock_source  【译】文档分组标记，开始预分频器一输入时钟源的定义
  * @{
  */
#ifdef STM32F10X_CL	// 当芯片为互联型时，编译下面互联型专用的时钟源定义
/* PREDIV1 clock source (for STM32 connectivity line devices) */	// 英文注释说明：下面的宏是互联型芯片预分频器一的时钟源
 #define  RCC_PREDIV1_Source_HSE         ((uint32_t)0x00000000)	// 预分频器一输入取外部高速晶振，这是最常用的时钟来源
 #define  RCC_PREDIV1_Source_PLL2        ((uint32_t)0x00010000)	// 预分频器一输入取第二锁相环输出，用于倍频后再分频的场合

 #define IS_RCC_PREDIV1_SOURCE(SOURCE) (((SOURCE) == RCC_PREDIV1_Source_HSE) || /* 参数合法性检查宏，判断互联型预分频器的输入源取值 */ \
                                        ((SOURCE) == RCC_PREDIV1_Source_PLL2))	// 接上一行，继续检查第二锁相环输出这一合法取值
#elif defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 条件编译分支，当芯片为超值型时使用下面的定义
/* PREDIV1 clock source (for STM32 Value line devices) */	// 英文注释说明：下面的宏是超值型芯片预分频器一的时钟源
 #define  RCC_PREDIV1_Source_HSE         ((uint32_t)0x00000000)	// 超值型芯片的预分频器一只能选外部高速晶振作为输入

 #define IS_RCC_PREDIV1_SOURCE(SOURCE) (((SOURCE) == RCC_PREDIV1_Source_HSE))	// 参数合法性检查宏，超值型芯片只允许外部晶振这一种取值
#endif	// 结束预分频器时钟源的条件编译，两种型号分别定义
/**
  * @}
  */

#ifdef STM32F10X_CL	// 当芯片为互联型时，下面才定义第二套预分频与锁相环
/** @defgroup PREDIV2_division_factor  【译】文档分组标记，开始预分频器二的分频系数定义
  * @{
  */
  
 #define  RCC_PREDIV2_Div1               ((uint32_t)0x00000000)	// 预分频器二的分频系数一，输出等于输入即不分频
 #define  RCC_PREDIV2_Div2               ((uint32_t)0x00000010)	// 预分频器二的分频系数二，输出频率为输入频率的一半
 #define  RCC_PREDIV2_Div3               ((uint32_t)0x00000020)	// 预分频器二的分频系数三，输出频率为输入频率的三分之一
 #define  RCC_PREDIV2_Div4               ((uint32_t)0x00000030)	// 预分频器二的分频系数四，输出频率为输入频率的四分之一
 #define  RCC_PREDIV2_Div5               ((uint32_t)0x00000040)	// 预分频器二的分频系数五，输出频率为输入频率的五分之一
 #define  RCC_PREDIV2_Div6               ((uint32_t)0x00000050)	// 预分频器二的分频系数六，输出频率为输入频率的六分之一
 #define  RCC_PREDIV2_Div7               ((uint32_t)0x00000060)	// 预分频器二的分频系数七，输出频率为输入频率的七分之一
 #define  RCC_PREDIV2_Div8               ((uint32_t)0x00000070)	// 预分频器二的分频系数八，输出频率为输入频率的八分之一
 #define  RCC_PREDIV2_Div9               ((uint32_t)0x00000080)	// 预分频器二的分频系数九，输出频率为输入频率的九分之一
 #define  RCC_PREDIV2_Div10              ((uint32_t)0x00000090)	// 预分频器二的分频系数十，输出频率为输入频率的十分之一
 #define  RCC_PREDIV2_Div11              ((uint32_t)0x000000A0)	// 预分频器二的分频系数十一，输出为输入频率的十一分之一
 #define  RCC_PREDIV2_Div12              ((uint32_t)0x000000B0)	// 预分频器二的分频系数十二，输出为输入频率的十二分之一
 #define  RCC_PREDIV2_Div13              ((uint32_t)0x000000C0)	// 预分频器二的分频系数十三，输出为输入频率的十三分之一
 #define  RCC_PREDIV2_Div14              ((uint32_t)0x000000D0)	// 预分频器二的分频系数十四，输出为输入频率的十四分之一
 #define  RCC_PREDIV2_Div15              ((uint32_t)0x000000E0)	// 预分频器二的分频系数十五，输出为输入频率的十五分之一
 #define  RCC_PREDIV2_Div16              ((uint32_t)0x000000F0)	// 预分频器二的分频系数十六，输出为输入频率的十六分之一

 #define IS_RCC_PREDIV2(PREDIV2) (((PREDIV2) == RCC_PREDIV2_Div1) || ((PREDIV2) == RCC_PREDIV2_Div2) || /* 参数合法性检查宏，判断预分频器二的分频系数是否合法 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div3) || ((PREDIV2) == RCC_PREDIV2_Div4) || /* 接上一行，继续检查二分频、三分频与四分频这三个取值 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div5) || ((PREDIV2) == RCC_PREDIV2_Div6) || /* 接上一行，继续检查五分频、六分频与七分频这三个取值 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div7) || ((PREDIV2) == RCC_PREDIV2_Div8) || /* 接上一行，继续检查八分频、九分频与十分频这三个取值 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div9) || ((PREDIV2) == RCC_PREDIV2_Div10) || /* 接上一行，继续检查十一分频与十二分频这两个合法取值 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div11) || ((PREDIV2) == RCC_PREDIV2_Div12) || /* 接上一行，继续检查十三分频与十四分频这两个合法取值 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div13) || ((PREDIV2) == RCC_PREDIV2_Div14) || /* 接上一行，继续检查十五分频与十六分频这两个合法取值 */ \
                                  ((PREDIV2) == RCC_PREDIV2_Div15) || ((PREDIV2) == RCC_PREDIV2_Div16))	// 接上一行，收尾括号，结束预分频器二的合法性判断宏
/**
  * @}
  */


/** @defgroup PLL2_multiplication_factor  【译】文档分组标记，开始第二锁相环的倍频系数定义
  * @{
  */
  
 #define  RCC_PLL2Mul_8                  ((uint32_t)0x00000600)	// 第二锁相环倍频系数八，输出频率为输入频率的八倍
 #define  RCC_PLL2Mul_9                  ((uint32_t)0x00000700)	// 第二锁相环倍频系数九，输出频率为输入频率的九倍
 #define  RCC_PLL2Mul_10                 ((uint32_t)0x00000800)	// 第二锁相环倍频系数十，输出频率为输入频率的十倍
 #define  RCC_PLL2Mul_11                 ((uint32_t)0x00000900)	// 第二锁相环倍频系数十一，输出频率为输入频率的十一倍
 #define  RCC_PLL2Mul_12                 ((uint32_t)0x00000A00)	// 第二锁相环倍频系数十二，输出频率为输入频率的十二倍
 #define  RCC_PLL2Mul_13                 ((uint32_t)0x00000B00)	// 第二锁相环倍频系数十三，输出频率为输入频率的十三倍
 #define  RCC_PLL2Mul_14                 ((uint32_t)0x00000C00)	// 第二锁相环倍频系数十四，输出频率为输入频率的十四倍
 #define  RCC_PLL2Mul_16                 ((uint32_t)0x00000E00)	// 第二锁相环倍频系数十六，输出频率为输入频率的十六倍
 #define  RCC_PLL2Mul_20                 ((uint32_t)0x00000F00)	// 第二锁相环倍频系数二十，输出频率为输入频率的二十倍

 #define IS_RCC_PLL2_MUL(MUL) (((MUL) == RCC_PLL2Mul_8) || ((MUL) == RCC_PLL2Mul_9)  || /* 参数合法性检查宏，判断第二锁相环的倍频系数是否合法 */ \
                               ((MUL) == RCC_PLL2Mul_10) || ((MUL) == RCC_PLL2Mul_11) || /* 接上一行，继续检查十倍与十一倍这两个合法倍频系数 */ \
                               ((MUL) == RCC_PLL2Mul_12) || ((MUL) == RCC_PLL2Mul_13) || /* 接上一行，继续检查十二倍与十三倍这两个合法倍频系数 */ \
                               ((MUL) == RCC_PLL2Mul_14) || ((MUL) == RCC_PLL2Mul_16) || /* 接上一行，继续检查十四倍与十六倍这两个合法倍频系数 */ \
                               ((MUL) == RCC_PLL2Mul_20))	// 接上一行，最后检查二十倍这一最高倍频取值
/**
  * @}
  */


/** @defgroup PLL3_multiplication_factor  【译】文档分组标记，开始第三锁相环的倍频系数定义
  * @{
  */

 #define  RCC_PLL3Mul_8                  ((uint32_t)0x00006000)	// 第三锁相环倍频系数八，输出频率为输入频率的八倍
 #define  RCC_PLL3Mul_9                  ((uint32_t)0x00007000)	// 第三锁相环倍频系数九，输出频率为输入频率的九倍
 #define  RCC_PLL3Mul_10                 ((uint32_t)0x00008000)	// 第三锁相环倍频系数十，输出频率为输入频率的十倍
 #define  RCC_PLL3Mul_11                 ((uint32_t)0x00009000)	// 第三锁相环倍频系数十一，输出频率为输入频率的十一倍
 #define  RCC_PLL3Mul_12                 ((uint32_t)0x0000A000)	// 第三锁相环倍频系数十二，输出频率为输入频率的十二倍
 #define  RCC_PLL3Mul_13                 ((uint32_t)0x0000B000)	// 第三锁相环倍频系数十三，输出频率为输入频率的十三倍
 #define  RCC_PLL3Mul_14                 ((uint32_t)0x0000C000)	// 第三锁相环倍频系数十四，输出频率为输入频率的十四倍
 #define  RCC_PLL3Mul_16                 ((uint32_t)0x0000E000)	// 第三锁相环倍频系数十六，输出频率为输入频率的十六倍
 #define  RCC_PLL3Mul_20                 ((uint32_t)0x0000F000)	// 第三锁相环倍频系数二十，输出频率为输入频率的二十倍

 #define IS_RCC_PLL3_MUL(MUL) (((MUL) == RCC_PLL3Mul_8) || ((MUL) == RCC_PLL3Mul_9)  || /* 参数合法性检查宏，判断第三锁相环的倍频系数是否合法 */ \
                               ((MUL) == RCC_PLL3Mul_10) || ((MUL) == RCC_PLL3Mul_11) || /* 接上一行，继续检查十倍与十一倍这两个合法倍频系数 */ \
                               ((MUL) == RCC_PLL3Mul_12) || ((MUL) == RCC_PLL3Mul_13) || /* 接上一行，继续检查十二倍与十三倍这两个合法倍频系数 */ \
                               ((MUL) == RCC_PLL3Mul_14) || ((MUL) == RCC_PLL3Mul_16) || /* 接上一行，继续检查十四倍与十六倍这两个合法倍频系数 */ \
                               ((MUL) == RCC_PLL3Mul_20))	// 接上一行，最后检查二十倍这一最高倍频取值
/**
  * @}
  */

#endif /* STM32F10X_CL */	// 结束互联型专用定义段，非互联型芯片不编译这些内容


/** @defgroup System_clock_source  【译】文档分组标记，开始系统时钟来源的选择定义
  * @{
  */

#define RCC_SYSCLKSource_HSI             ((uint32_t)0x00000000)	// 系统时钟选内部高速时钟，这是芯片上电复位后的默认来源
#define RCC_SYSCLKSource_HSE             ((uint32_t)0x00000001)	// 系统时钟选外部高速晶振，精度高，适合正式产品使用
#define RCC_SYSCLKSource_PLLCLK          ((uint32_t)0x00000002)	// 系统时钟选锁相环输出，可得到七十二兆等较高主频
#define IS_RCC_SYSCLK_SOURCE(SOURCE) (((SOURCE) == RCC_SYSCLKSource_HSI) || /* 参数合法性检查宏，判断系统时钟来源是否为上述三种 */ \
                                      ((SOURCE) == RCC_SYSCLKSource_HSE) || /* 接上一行，继续检查外部高速晶振这一合法来源 */ \
                                      ((SOURCE) == RCC_SYSCLKSource_PLLCLK))	// 接上一行，继续检查锁相环输出这一合法来源
/**
  * @}
  */

/** @defgroup AHB_clock_source  【译】文档分组标记，开始 AHB 总线时钟的分频系数定义
  * @{
  */

#define RCC_SYSCLK_Div1                  ((uint32_t)0x00000000)	// AHB 总线分频系数一，HCLK 等于系统时钟即不分频
#define RCC_SYSCLK_Div2                  ((uint32_t)0x00000080)	// AHB 总线分频系数二，HCLK 为系统时钟的一半
#define RCC_SYSCLK_Div4                  ((uint32_t)0x00000090)	// AHB 总线分频系数四，HCLK 为系统时钟的四分之一
#define RCC_SYSCLK_Div8                  ((uint32_t)0x000000A0)	// AHB 总线分频系数八，HCLK 为系统时钟的八分之一
#define RCC_SYSCLK_Div16                 ((uint32_t)0x000000B0)	// AHB 总线分频系数十六，HCLK 为系统时钟的十六分之一
#define RCC_SYSCLK_Div64                 ((uint32_t)0x000000C0)	// AHB 总线分频系数六十四，HCLK 为系统时钟的六十四分之一
#define RCC_SYSCLK_Div128                ((uint32_t)0x000000D0)	// AHB 总线分频系数一百二十八，HCLK 为系统时钟的一百二十八分之一
#define RCC_SYSCLK_Div256                ((uint32_t)0x000000E0)	// AHB 总线分频系数二百五十六，HCLK 为系统时钟的二百五十六分之一
#define RCC_SYSCLK_Div512                ((uint32_t)0x000000F0)	// AHB 总线分频系数五百一十二，HCLK 为系统时钟的五百一十二分之一
#define IS_RCC_HCLK(HCLK) (((HCLK) == RCC_SYSCLK_Div1) || ((HCLK) == RCC_SYSCLK_Div2) || /* 参数合法性检查宏，判断 AHB 总线分频系数是否为合法值 */ \
                           ((HCLK) == RCC_SYSCLK_Div4) || ((HCLK) == RCC_SYSCLK_Div8) || /* 接上一行，继续检查四分频与八分频这两个合法取值 */ \
                           ((HCLK) == RCC_SYSCLK_Div16) || ((HCLK) == RCC_SYSCLK_Div64) || /* 接上一行，继续检查十六分频与六十四分频这两个取值 */ \
                           ((HCLK) == RCC_SYSCLK_Div128) || ((HCLK) == RCC_SYSCLK_Div256) || /* 接上一行，继续检查一百二十八分频与二百五十六分频 */ \
                           ((HCLK) == RCC_SYSCLK_Div512))	// 接上一行，最后检查五百一十二分频这一最大分频值
/**
  * @}
  */ 

/** @defgroup APB1_APB2_clock_source  【译】文档分组标记，开始低速与高速外设总线时钟的分频系数
  * @{
  */

#define RCC_HCLK_Div1                    ((uint32_t)0x00000000)	// 外设总线分频系数一，外设时钟等于 HCLK 即不分频
#define RCC_HCLK_Div2                    ((uint32_t)0x00000400)	// 外设总线分频系数二，外设时钟为 HCLK 的一半
#define RCC_HCLK_Div4                    ((uint32_t)0x00000500)	// 外设总线分频系数四，外设时钟为 HCLK 的四分之一
#define RCC_HCLK_Div8                    ((uint32_t)0x00000600)	// 外设总线分频系数八，外设时钟为 HCLK 的八分之一
#define RCC_HCLK_Div16                   ((uint32_t)0x00000700)	// 外设总线分频系数十六，外设时钟为 HCLK 的十六分之一
#define IS_RCC_PCLK(PCLK) (((PCLK) == RCC_HCLK_Div1) || ((PCLK) == RCC_HCLK_Div2) || /* 参数合法性检查宏，判断外设总线时钟的分频系数是否合法 */ \
                           ((PCLK) == RCC_HCLK_Div4) || ((PCLK) == RCC_HCLK_Div8) || /* 接上一行，继续检查四分频与八分频这两个合法取值 */ \
                           ((PCLK) == RCC_HCLK_Div16))	// 接上一行，最后检查十六分频这一最大分频取值
/**
  * @}
  */

/** @defgroup RCC_Interrupt_source  【译】文档分组标记，开始 RCC 中断标志位的定义
  * @{
  */

#define RCC_IT_LSIRDY                    ((uint8_t)0x01)	// 内部低速时钟就绪中断标志，对应控制状态寄存器中的一位
#define RCC_IT_LSERDY                    ((uint8_t)0x02)	// 外部低速晶振就绪中断标志，常用于判断实时时钟的时钟源
#define RCC_IT_HSIRDY                    ((uint8_t)0x04)	// 内部高速时钟就绪中断标志，上电后该时钟最先起振
#define RCC_IT_HSERDY                    ((uint8_t)0x08)	// 外部高速晶振就绪中断标志，晶振稳定后该位被硬件置一
#define RCC_IT_PLLRDY                    ((uint8_t)0x10)	// 锁相环就绪中断标志，锁相环锁定后该位被硬件置一
#define RCC_IT_CSS                       ((uint8_t)0x80)	// 时钟安全系统中断标志，外部晶振失效时触发并自动切换时钟

#ifndef STM32F10X_CL	// 当芯片不是互联型时，中断标志只有前面定义的六种
 #define IS_RCC_IT(IT) ((((IT) & (uint8_t)0xE0) == 0x00) && ((IT) != 0x00))	// 参数合法性检查宏，屏蔽未使用的高三位并排除零值
 #define IS_RCC_GET_IT(IT) (((IT) == RCC_IT_LSIRDY) || ((IT) == RCC_IT_LSERDY) || /* 判断中断标志是否合法的宏，逐一比对六种可用标志 */ \
                            ((IT) == RCC_IT_HSIRDY) || ((IT) == RCC_IT_HSERDY) || /* 接上一行，继续比对内部高速与外部高速就绪标志 */ \
                            ((IT) == RCC_IT_PLLRDY) || ((IT) == RCC_IT_CSS))	// 接上一行，继续比对锁相环就绪与时钟安全系统标志
 #define IS_RCC_CLEAR_IT(IT) ((((IT) & (uint8_t)0x60) == 0x00) && ((IT) != 0x00))	// 判断待清除中断标志是否合法的宏，同样屏蔽高位并排除零值
#else	// 条件编译的另一分支，互联型芯片的中断标志数量更多
 #define RCC_IT_PLL2RDY                  ((uint8_t)0x20)	// 第二锁相环就绪中断标志，只有互联型芯片才有
 #define RCC_IT_PLL3RDY                  ((uint8_t)0x40)	// 第三锁相环就绪中断标志，只有互联型芯片才有
 #define IS_RCC_IT(IT) ((((IT) & (uint8_t)0x80) == 0x00) && ((IT) != 0x00))	// 互联型芯片的中断标志检查宏，屏蔽最高位并排除零值
 #define IS_RCC_GET_IT(IT) (((IT) == RCC_IT_LSIRDY) || ((IT) == RCC_IT_LSERDY) || /* 互联型芯片判断中断标志是否合法的宏，需要比对八种标志 */ \
                            ((IT) == RCC_IT_HSIRDY) || ((IT) == RCC_IT_HSERDY) || /* 接上一行，继续比对内部高速与外部高速就绪标志 */ \
                            ((IT) == RCC_IT_PLLRDY) || ((IT) == RCC_IT_CSS) || /* 接上一行，继续比对锁相环就绪与时钟安全系统标志 */ \
                            ((IT) == RCC_IT_PLL2RDY) || ((IT) == RCC_IT_PLL3RDY))	// 接上一行，继续比对第二与第三锁相环就绪标志
 #define IS_RCC_CLEAR_IT(IT) ((IT) != 0x00)	// 互联型芯片清除中断标志的检查宏，只要求传入值不为零
#endif /* STM32F10X_CL */	// 结束互联型中断标志定义的条件编译段落


/**
  * @}
  */

#ifndef STM32F10X_CL	// 当芯片不是互联型时，使用下面这组通用串行总线时钟定义
/** @defgroup USB_Device_clock_source  【译】文档分组标记，开始通用串行总线设备时钟源的选择项
  * @{
  */

 #define RCC_USBCLKSource_PLLCLK_1Div5   ((uint8_t)0x00)	// 总线时钟取锁相环输出的一点五分频，正好得到四十八兆
 #define RCC_USBCLKSource_PLLCLK_Div1    ((uint8_t)0x01)	// 总线时钟取锁相环输出直接一分频，适用于特定主频配置

 #define IS_RCC_USBCLK_SOURCE(SOURCE) (((SOURCE) == RCC_USBCLKSource_PLLCLK_1Div5) || /* 参数合法性检查宏，判断总线时钟来源是否为上述两种 */ \
                                      ((SOURCE) == RCC_USBCLKSource_PLLCLK_Div1))	// 接上一行，继续检查直接一分频这一合法取值
/**
  * @}
  */
#else	// 条件编译的另一分支，互联型芯片使用另一组总线时钟定义
/** @defgroup USB_OTG_FS_clock_source  【译】文档分组标记，开始互联型芯片片上总线时钟源的定义
  * @{
  */
 #define RCC_OTGFSCLKSource_PLLVCO_Div3    ((uint8_t)0x00)	// 互联型芯片总线时钟取压控振荡器输出的三分频
 #define RCC_OTGFSCLKSource_PLLVCO_Div2    ((uint8_t)0x01)	// 互联型芯片总线时钟取压控振荡器输出的二分频

 #define IS_RCC_OTGFSCLK_SOURCE(SOURCE) (((SOURCE) == RCC_OTGFSCLKSource_PLLVCO_Div3) || /* 参数合法性检查宏，判断互联型总线时钟源是否合法 */ \
                                         ((SOURCE) == RCC_OTGFSCLKSource_PLLVCO_Div2))	// 接上一行，继续检查二分频这一合法取值
/**
  * @}
  */
#endif /* STM32F10X_CL */	// 结束互联型总线时钟定义的条件编译段落


#ifdef STM32F10X_CL	// 当芯片为互联型时，下面才定义音频接口的时钟源
/** @defgroup I2S2_clock_source  【译】文档分组标记，开始第二路音频接口的时钟源定义
  * @{
  */	// 注释块结束，下面的代码开始定义复位与时钟控制的具体宏
 #define RCC_I2S2CLKSource_SYSCLK        ((uint8_t)0x00)	// 把 I2S2 的时钟源设为系统时钟，取零表示直接使用系统时钟通路
 #define RCC_I2S2CLKSource_PLL3_VCO      ((uint8_t)0x01)	// 把 I2S2 的时钟源设为内部三号锁相环压控输出，取一时选用高速通路

 #define IS_RCC_I2S2CLK_SOURCE(SOURCE) (((SOURCE) == RCC_I2S2CLKSource_SYSCLK) || /* 参数合法性检查，时钟源只能是系统时钟或三号锁相环压控输出之一 */ \
                                        ((SOURCE) == RCC_I2S2CLKSource_PLL3_VCO))	// 上一行表达式的续行，继续判断是否等于三号锁相环压控输出
/**  【译】下面开始 I2S3 时钟源的注释分组，说明第三路 I2S 的取源方式
  * @}  【译】本注释分组结束标记，把 I2S2 时钟源相关定义归入同一组
  */	// 分组注释块结束，编译器完全忽略这些说明文字

/** @defgroup I2S3_clock_source  【译】定义 I2S3 时钟源分组标题，讲清第三路 I2S 可选哪些时钟
  * @{  【译】标记该文档分组开始，下面几条宏都属于 I2S3 时钟源
  */	// 分组开头注释结束，准备写 I2S3 时钟源的具体数值
 #define RCC_I2S3CLKSource_SYSCLK        ((uint8_t)0x00)	// 把 I2S3 的时钟源设为系统时钟，取零表示直接使用系统时钟通路
 #define RCC_I2S3CLKSource_PLL3_VCO      ((uint8_t)0x01)	// 把 I2S3 的时钟源设为三号锁相环压控输出，取一时选用高速通路

 #define IS_RCC_I2S3CLK_SOURCE(SOURCE) (((SOURCE) == RCC_I2S3CLKSource_SYSCLK) || /* 参数合法性检查，I2S3 时钟源只能是系统时钟或三号锁相环压控输出 */ \
                                        ((SOURCE) == RCC_I2S3CLKSource_PLL3_VCO))	// 上一行表达式的续行，继续判断是否等于三号锁相环压控输出
/**  【译】注释开始，说明下面这条分组结束标记属于 I2S3 时钟源
  * @}  【译】I2S3 时钟源分组到此结束，把相关宏归入同一文档组
  */	// 分组注释块结束标记，这行只是说明文字不参与编译
#endif /* STM32F10X_CL */	// 条件编译结束，只有互联型芯片才保留上面的 I2S 时钟定义
  

/** @defgroup ADC_clock_source  【译】模数转换器时钟源分组标题，说明它的时钟由哪条总线分频而来
  * @{  【译】该分组开始标记，下面几条分频宏都属于模数转换器时钟
  */	// 分组开头注释结束，后面开始写分频系数的具体数值

#define RCC_PCLK2_Div2                   ((uint32_t)0x00000000)	// 模数转换器时钟取第二路外设总线二分频，零是寄存器默认编码
#define RCC_PCLK2_Div4                   ((uint32_t)0x00004000)	// 模数转换器时钟取第二路外设总线四分频，数值对应一号编码
#define RCC_PCLK2_Div6                   ((uint32_t)0x00008000)	// 模数转换器时钟取第二路外设总线六分频，数值对应二号编码
#define RCC_PCLK2_Div8                   ((uint32_t)0x0000C000)	// 模数转换器时钟取第二路外设总线八分频，数值对应三号编码
#define IS_RCC_ADCCLK(ADCCLK) (((ADCCLK) == RCC_PCLK2_Div2) || ((ADCCLK) == RCC_PCLK2_Div4) || /* 参数合法性检查，分频系数只能是二四六八这四种取值之一 */ \
                               ((ADCCLK) == RCC_PCLK2_Div6) || ((ADCCLK) == RCC_PCLK2_Div8))	// 上一行条件表达式的续行，继续逐个比较剩余的分频取值
/**  【译】注释块开始，标记模数转换器时钟源分组在此结束
  * @}  【译】该文档分组结束标记，方便生成手册时按组归类
  */	// 分组注释块结束，下面的说明文字不参与编译

/** @defgroup LSE_configuration  【译】外部低速晶振配置分组标题，它是实时时钟的精准计时来源
  * @{  【译】该分组开始标记，下面三条宏都是外部低速晶振的选项
  */	// 分组开头注释结束，接着写外部低速晶振的具体配置值

#define RCC_LSE_OFF                      ((uint8_t)0x00)	// 关闭外部低速晶振，取零表示不启用这条低速时钟通路
#define RCC_LSE_ON                       ((uint8_t)0x01)	// 开启外部低速晶振，取一时为实时时钟提供精准低频时钟
#define RCC_LSE_Bypass                   ((uint8_t)0x04)	// 外部低速晶振旁路模式，取四时由外部时钟信号直接驱动引脚
#define IS_RCC_LSE(LSE) (((LSE) == RCC_LSE_OFF) || ((LSE) == RCC_LSE_ON) || /* 参数合法性检查，外部低速晶振只能是关闭、开启或旁路三种状态 */ \
                         ((LSE) == RCC_LSE_Bypass))	// 上一行条件表达式的续行，继续判断是否为旁路工作模式
/**  【译】注释块开始，标记外部低速晶振分组在此结束
  * @}  【译】该分组结束标记，把上面三条宏归入同一文档组
  */	// 分组注释块结束，下面是实时时钟取源的定义

/** @defgroup RTC_clock_source  【译】实时时钟源分组标题，说明实时时钟可以接哪几种时钟
  * @{  【译】该分组开始标记，下面几条宏都属于实时时钟取源
  */	// 分组开头注释结束，准备写实时时钟取源的具体数值

#define RCC_RTCCLKSource_LSE             ((uint32_t)0x00000100)	// 实时时钟取外部低速晶振，数值对应控制寄存器里的选择编码
#define RCC_RTCCLKSource_LSI             ((uint32_t)0x00000200)	// 实时时钟取内部低速晶振，不需要外部元件但走时精度较差
#define RCC_RTCCLKSource_HSE_Div128      ((uint32_t)0x00000300)	// 实时时钟取外部高速晶振一百二十八分频，省元件但精度一般
#define IS_RCC_RTCCLK_SOURCE(SOURCE) (((SOURCE) == RCC_RTCCLKSource_LSE) || /* 参数合法性检查，实时时钟源只能是低速外部、低速内部或高速分频 */ \
                                      ((SOURCE) == RCC_RTCCLKSource_LSI) || /* 上一行条件表达式的续行，继续判断是否为内部低速晶振 */ \
                                      ((SOURCE) == RCC_RTCCLKSource_HSE_Div128))	// 上一行条件表达式的续行，最后判断是否为高速晶振分频
/**  【译】注释块开始，标记实时时钟源分组在此结束
  * @}  【译】该分组结束标记，把上面三条取源宏归入同一文档组
  */	// 分组注释块结束，下面是高级高性能总线外设的定义

/** @defgroup AHB_peripheral  【译】高级高性能总线外设分组标题，说明挂在这条总线上的外设
  * @{  【译】该分组开始标记，下面几条宏用于开启总线外设时钟
  */	// 分组开头注释结束，接着写各外设对应的使能位数值

#define RCC_AHBPeriph_DMA1               ((uint32_t)0x00000001)	// 使能第一路直接存储器访问控制器时钟，对应使能寄存器最低位
#define RCC_AHBPeriph_DMA2               ((uint32_t)0x00000002)	// 使能第二路直接存储器访问控制器时钟，大容量芯片才具备
#define RCC_AHBPeriph_SRAM               ((uint32_t)0x00000004)	// 使能静态存储器时钟，调试时常靠它观察总线访问是否正常
#define RCC_AHBPeriph_FLITF              ((uint32_t)0x00000010)	// 使能闪存接口时钟，擦写闪存和取指加速都依赖这个时钟
#define RCC_AHBPeriph_CRC                ((uint32_t)0x00000040)	// 使能循环冗余校验单元时钟，用于数据完整性校验计算

#ifndef STM32F10X_CL	// 非互联型芯片走这一分支，下面定义它支持的总线外设
 #define RCC_AHBPeriph_FSMC              ((uint32_t)0x00000100)	// 使能灵活静态存储器控制器时钟，用于驱动外部静态存储器
 #define RCC_AHBPeriph_SDIO              ((uint32_t)0x00000400)	// 使能 SD 卡接口时钟，用于读写外部存储卡
 #define IS_RCC_AHB_PERIPH(PERIPH) ((((PERIPH) & 0xFFFFFAA8) == 0x00) && ((PERIPH) != 0x00))	// 参数合法性检查，外设位必须在本芯片允许范围内且不能为零
#else	// 否则走互联型芯片分支，下面定义它独有的高速外设
 #define RCC_AHBPeriph_OTG_FS            ((uint32_t)0x00001000)	// 使能全速通用串行总线时钟，只有互联型芯片才具备该外设
 #define RCC_AHBPeriph_ETH_MAC           ((uint32_t)0x00004000)	// 使能以太网介质访问控制器时钟，互联型芯片的网络功能
 #define RCC_AHBPeriph_ETH_MAC_Tx        ((uint32_t)0x00008000)	// 使能以太网发送时钟，发送数据期间这个时钟必须打开
 #define RCC_AHBPeriph_ETH_MAC_Rx        ((uint32_t)0x00010000)	// 使能以太网接收时钟，接收数据期间这个时钟必须打开

 #define IS_RCC_AHB_PERIPH(PERIPH) ((((PERIPH) & 0xFFFE2FA8) == 0x00) && ((PERIPH) != 0x00))	// 参数合法性检查，外设位必须落在互联型芯片允许范围内且非零
 #define IS_RCC_AHB_PERIPH_RESET(PERIPH) ((((PERIPH) & 0xFFFFAFFF) == 0x00) && ((PERIPH) != 0x00))	// 复位时的参数检查，允许复位的掩码与开启时钟时并不相同
#endif /* STM32F10X_CL */	// 条件编译结束，两种芯片分支在此合流，后面代码通用
/**  【译】注释块开始，标记总线外设分组在此结束
  * @}  【译】该分组结束标记，把总线外设使能宏归入同一文档组
  */	// 分组注释块结束，下面是第二路外设总线时钟的定义

/** @defgroup APB2_peripheral  【译】第二路外设总线外设分组标题，这条总线速度高，多接高速外设
  * @{  【译】该分组开始标记，下面几条宏都是这条总线上的外设
  */	// 分组开头注释结束，接着写各外设使能位的具体数值

#define RCC_APB2Periph_AFIO              ((uint32_t)0x00000001)	// 使能复用功能输入输出重映射时钟，改引脚功能前必须先开它
#define RCC_APB2Periph_GPIOA             ((uint32_t)0x00000004)	// 使能通用输入输出口 A 的时钟，不开时钟引脚无法输出电平
#define RCC_APB2Periph_GPIOB             ((uint32_t)0x00000008)	// 使能通用输入输出口 B 的时钟，用法与端口 A 完全相同
#define RCC_APB2Periph_GPIOC             ((uint32_t)0x00000010)	// 使能通用输入输出口 C 的时钟，大容量芯片的端口更齐全
#define RCC_APB2Periph_GPIOD             ((uint32_t)0x00000020)	// 使能通用输入输出口 D 的时钟，常用于连接外部存储器
#define RCC_APB2Periph_GPIOE             ((uint32_t)0x00000040)	// 使能通用输入输出口 E 的时钟，一百脚以上封装才会引出
#define RCC_APB2Periph_GPIOF             ((uint32_t)0x00000080)	// 使能通用输入输出口 F 的时钟，只有大容量芯片才提供
#define RCC_APB2Periph_GPIOG             ((uint32_t)0x00000100)	// 使能通用输入输出口 G 的时钟，只有大容量芯片才提供
#define RCC_APB2Periph_ADC1              ((uint32_t)0x00000200)	// 使能第一路模数转换器时钟，采样之前必须先打开这个时钟
#define RCC_APB2Periph_ADC2              ((uint32_t)0x00000400)	// 使能第二路模数转换器时钟，双路可同时采样不同通道
#define RCC_APB2Periph_TIM1              ((uint32_t)0x00000800)	// 使能定时器一的时钟，它属于高级定时器，能输出互补波形
#define RCC_APB2Periph_SPI1              ((uint32_t)0x00001000)	// 使能第一路串行外设接口时钟，用于高速同步串行通信
#define RCC_APB2Periph_TIM8              ((uint32_t)0x00002000)	// 使能定时器八的时钟，同为高级定时器，适合电机控制
#define RCC_APB2Periph_USART1            ((uint32_t)0x00004000)	// 使能第一路通用同步异步收发器时钟，调试打印常用它
#define RCC_APB2Periph_ADC3              ((uint32_t)0x00008000)	// 使能第三路模数转换器时钟，大容量芯片才有这一路
#define RCC_APB2Periph_TIM15             ((uint32_t)0x00010000)	// 使能定时器十五的时钟，属于通用定时器，位数较少
#define RCC_APB2Periph_TIM16             ((uint32_t)0x00020000)	// 使能定时器十六的时钟，常用于产生单路脉宽调制波形
#define RCC_APB2Periph_TIM17             ((uint32_t)0x00040000)	// 使能定时器十七的时钟，功能与定时器十六基本相同
#define RCC_APB2Periph_TIM9              ((uint32_t)0x00080000)	// 使能定时器九的时钟，互联型芯片上的通用定时器
#define RCC_APB2Periph_TIM10             ((uint32_t)0x00100000)	// 使能定时器十的时钟，与定时器九同属一组
#define RCC_APB2Periph_TIM11             ((uint32_t)0x00200000)	// 使能定时器十一的时钟，常用来输出单路脉宽调制波

#define IS_RCC_APB2_PERIPH(PERIPH) ((((PERIPH) & 0xFFC00002) == 0x00) && ((PERIPH) != 0x00))	// 参数合法性检查，外设位必须落在本总线允许范围内且不能为零
/**  【译】注释块开始，标记第二路外设总线分组在此结束
  * @}  【译】该文档分组结束标记，方便按总线把外设归类
  */	// 分组注释块结束，下面是第一路外设总线时钟的定义

/** @defgroup APB1_peripheral  【译】第一路外设总线外设分组标题，这条总线速度较低，外设最多
  * @{  【译】该分组开始标记，下面列出挂在这条慢速总线上的外设
  */	// 分组开头注释结束，接着写各外设使能位的具体数值

#define RCC_APB1Periph_TIM2              ((uint32_t)0x00000001)	// 使能定时器二的时钟，属于通用定时器，最常用来定时
#define RCC_APB1Periph_TIM3              ((uint32_t)0x00000002)	// 使能定时器三的时钟，功能与定时器二相同但通道不同
#define RCC_APB1Periph_TIM4              ((uint32_t)0x00000004)	// 使能定时器四的时钟，可输出多路脉宽调制波形
#define RCC_APB1Periph_TIM5              ((uint32_t)0x00000008)	// 使能定时器五的时钟，大容量芯片才具备这个定时器
#define RCC_APB1Periph_TIM6              ((uint32_t)0x00000010)	// 使能定时器六的时钟，它只能定时不能输出引脚波形
#define RCC_APB1Periph_TIM7              ((uint32_t)0x00000020)	// 使能定时器七的时钟，与定时器六一样是基本定时器
#define RCC_APB1Periph_TIM12             ((uint32_t)0x00000040)	// 使能定时器十二的时钟，大容量芯片的通用定时器
#define RCC_APB1Periph_TIM13             ((uint32_t)0x00000080)	// 使能定时器十三的时钟，功能与定时器十二相同
#define RCC_APB1Periph_TIM14             ((uint32_t)0x00000100)	// 使能定时器十四的时钟，常用来做单通道捕获
#define RCC_APB1Periph_WWDG              ((uint32_t)0x00000800)	// 使能窗口看门狗时钟，喂狗的时间窗口由它计时
#define RCC_APB1Periph_SPI2              ((uint32_t)0x00004000)	// 使能第二路串行外设接口时钟，常用于连接传感器
#define RCC_APB1Periph_SPI3              ((uint32_t)0x00008000)	// 使能第三路串行外设接口时钟，大容量芯片才有
#define RCC_APB1Periph_USART2            ((uint32_t)0x00020000)	// 使能第二路通用同步异步收发器时钟，用于多串口通信
#define RCC_APB1Periph_USART3            ((uint32_t)0x00040000)	// 使能第三路通用同步异步收发器时钟，可接更多设备
#define RCC_APB1Periph_UART4             ((uint32_t)0x00080000)	// 使能第四路通用异步收发器时钟，只有收发功能没有同步时钟
#define RCC_APB1Periph_UART5             ((uint32_t)0x00100000)	// 使能第五路通用异步收发器时钟，与第四路功能相同
#define RCC_APB1Periph_I2C1              ((uint32_t)0x00200000)	// 使能第一路集成电路总线时钟，用于连接低速从设备
#define RCC_APB1Periph_I2C2              ((uint32_t)0x00400000)	// 使能第二路集成电路总线时钟，可挂载另一组器件
#define RCC_APB1Periph_USB               ((uint32_t)0x00800000)	// 使能通用串行总线时钟，做从机设备时先开这个时钟
#define RCC_APB1Periph_CAN1              ((uint32_t)0x02000000)	// 使能第一路控制器局域网时钟，用于车载与工业现场总线
#define RCC_APB1Periph_CAN2              ((uint32_t)0x04000000)	// 使能第二路控制器局域网时钟，互联型芯片才提供
#define RCC_APB1Periph_BKP               ((uint32_t)0x08000000)	// 使能备份寄存器时钟，读写备份域数据前必须先打开
#define RCC_APB1Periph_PWR               ((uint32_t)0x10000000)	// 使能电源控制时钟，进入低功耗模式前必须打开这个时钟
#define RCC_APB1Periph_DAC               ((uint32_t)0x20000000)	// 使能数模转换器时钟，输出模拟电压前先打开
#define RCC_APB1Periph_CEC               ((uint32_t)0x40000000)	// 使能消费电子控制时钟，用于家电遥控协议解码
 
#define IS_RCC_APB1_PERIPH(PERIPH) ((((PERIPH) & 0x81013600) == 0x00) && ((PERIPH) != 0x00))	// 参数合法性检查，外设位必须在本总线允许范围内且不能为零

/**  【译】注释块开始，标记第一路外设总线分组在此结束
  * @}  【译】该文档分组结束标记，慢速总线上的外设到此归类完毕
  */	// 分组注释块结束，下面是时钟输出引脚取源的定义

/** @defgroup Clock_source_to_output_on_MCO_pin  【译】时钟输出引脚取源分组标题，讲解如何把内部时钟引到引脚
  * @{  【译】该分组开始标记，下面几条宏是输出引脚可选的时钟源
  */	// 分组开头注释结束，接着写各取源对应的寄存器编码

#define RCC_MCO_NoClock                  ((uint8_t)0x00)	// 输出引脚不输出时钟，取零表示关闭时钟输出功能
#define RCC_MCO_SYSCLK                   ((uint8_t)0x04)	// 输出引脚输出系统时钟，取四对应寄存器里的编码
#define RCC_MCO_HSI                      ((uint8_t)0x05)	// 输出引脚输出内部高速晶振时钟，取五对应相应编码
#define RCC_MCO_HSE                      ((uint8_t)0x06)	// 输出引脚输出外部高速晶振时钟，取六对应相应编码
#define RCC_MCO_PLLCLK_Div2              ((uint8_t)0x07)	// 输出引脚输出锁相环时钟二分频，取七是最常见的选择

#ifndef STM32F10X_CL	// 非互联型芯片走这一分支，下面只允许五种输出取源
 #define IS_RCC_MCO(MCO) (((MCO) == RCC_MCO_NoClock) || ((MCO) == RCC_MCO_HSI) || /* 参数合法性检查，输出引脚取源必须是这五种之一 */ \
                          ((MCO) == RCC_MCO_SYSCLK)  || ((MCO) == RCC_MCO_HSE) || /* 上一行条件表达式的续行，继续判断是否为外部高速晶振 */ \
                          ((MCO) == RCC_MCO_PLLCLK_Div2))	// 上一行条件表达式的续行，最后判断锁相环二分频
#else	// 否则走互联型芯片分支，它多了几种输出取源可选
 #define RCC_MCO_PLL2CLK                 ((uint8_t)0x08)	// 输出引脚输出第二锁相环时钟，互联型芯片独有
 #define RCC_MCO_PLL3CLK_Div2            ((uint8_t)0x09)	// 输出引脚输出第三锁相环时钟二分频，供外部器件使用
 #define RCC_MCO_XT1                     ((uint8_t)0x0A)	// 输出引脚输出外部晶振时钟，互联型芯片的另一种取源
 #define RCC_MCO_PLL3CLK                 ((uint8_t)0x0B)	// 输出引脚输出第三锁相环时钟，频率较高需谨慎使用

 #define IS_RCC_MCO(MCO) (((MCO) == RCC_MCO_NoClock) || ((MCO) == RCC_MCO_HSI) || /* 参数合法性检查，互联型芯片下输出取源范围更宽 */ \
                          ((MCO) == RCC_MCO_SYSCLK)  || ((MCO) == RCC_MCO_HSE) || /* 上一行条件表达式的续行，继续判断是否为外部高速晶振 */ \
                          ((MCO) == RCC_MCO_PLLCLK_Div2) || ((MCO) == RCC_MCO_PLL2CLK) || /* 上一行条件表达式的续行，继续判断是否为第二锁相环时钟 */ \
                          ((MCO) == RCC_MCO_PLL3CLK_Div2) || ((MCO) == RCC_MCO_XT1) || /* 上一行条件表达式的续行，继续判断第三锁相环二分频 */ \
                          ((MCO) == RCC_MCO_PLL3CLK))	// 上一行条件表达式的续行，最后判断第三锁相环时钟
#endif /* STM32F10X_CL */	// 条件编译结束，两种芯片的输出引脚取源分支在此合流

/**  【译】注释块开始，标记时钟输出引脚取源分组在此结束
  * @}  【译】该分组结束标记，把输出引脚取源宏归入同一文档组
  */	// 分组注释块结束，下面是复位与时钟控制标志位的定义

/** @defgroup RCC_Flag  【译】标志位分组标题，说明可以查询哪些时钟与复位状态
  * @{  【译】该分组开始标记，下面几条宏用于读取标志位寄存器
  */	// 分组开头注释结束，接着写各标志位对应的编码

#define RCC_FLAG_HSIRDY                  ((uint8_t)0x21)	// 内部高速晶振就绪标志，用它可以等待时钟稳定
#define RCC_FLAG_HSERDY                  ((uint8_t)0x31)	// 外部高速晶振就绪标志，启动外部晶振后要等它置位
#define RCC_FLAG_PLLRDY                  ((uint8_t)0x39)	// 锁相环就绪标志，切换系统时钟前必须确认它已就绪
#define RCC_FLAG_LSERDY                  ((uint8_t)0x41)	// 外部低速晶振就绪标志，实时时钟起振后查询它
#define RCC_FLAG_LSIRDY                  ((uint8_t)0x61)	// 内部低速晶振就绪标志，看门狗和实时时钟都会用到
#define RCC_FLAG_PINRST                  ((uint8_t)0x7A)	// 引脚复位标志，用于判断上次复位是否由复位引脚引起
#define RCC_FLAG_PORRST                  ((uint8_t)0x7B)	// 上电复位标志，刚通电时该标志会置位
#define RCC_FLAG_SFTRST                  ((uint8_t)0x7C)	// 软件复位标志，程序里主动复位后可以查这个标志
#define RCC_FLAG_IWDGRST                 ((uint8_t)0x7D)	// 独立看门狗复位标志，用于判断是否因看门狗超时复位
#define RCC_FLAG_WWDGRST                 ((uint8_t)0x7E)	// 窗口看门狗复位标志，用于判断是否因窗口超时复位
#define RCC_FLAG_LPWRRST                 ((uint8_t)0x7F)	// 低功耗管理复位标志，从待机等低功耗模式复位时置位

#ifndef STM32F10X_CL	// 非互联型芯片走这一分支，下面只允许查询这些标志
 #define IS_RCC_FLAG(FLAG) (((FLAG) == RCC_FLAG_HSIRDY) || ((FLAG) == RCC_FLAG_HSERDY) || /* 参数合法性检查，标志位必须是下面列出的取值之一 */ \
                            ((FLAG) == RCC_FLAG_PLLRDY) || ((FLAG) == RCC_FLAG_LSERDY) || /* 上一行条件表达式的续行，继续判断外部低速晶振就绪标志 */ \
                            ((FLAG) == RCC_FLAG_LSIRDY) || ((FLAG) == RCC_FLAG_PINRST) || /* 上一行条件表达式的续行，继续判断引脚复位标志 */ \
                            ((FLAG) == RCC_FLAG_PORRST) || ((FLAG) == RCC_FLAG_SFTRST) || /* 上一行条件表达式的续行，继续判断软件与上电复位标志 */ \
                            ((FLAG) == RCC_FLAG_IWDGRST)|| ((FLAG) == RCC_FLAG_WWDGRST)|| /* 上一行条件表达式的续行，继续判断两种看门狗复位标志 */ \
                            ((FLAG) == RCC_FLAG_LPWRRST))	// 上一行条件表达式的续行，最后判断低功耗管理复位标志
#else	// 否则走互联型芯片分支，它多了两个锁相环就绪标志
 #define RCC_FLAG_PLL2RDY                ((uint8_t)0x3B)	// 第二锁相环就绪标志，互联型芯片配置外部时钟时才用
 #define RCC_FLAG_PLL3RDY                ((uint8_t)0x3D)	// 第三锁相环就绪标志，互联型芯片的音频时钟通路会用
 #define IS_RCC_FLAG(FLAG) (((FLAG) == RCC_FLAG_HSIRDY) || ((FLAG) == RCC_FLAG_HSERDY) || /* 参数合法性检查，互联型芯片下可查询的标志更多 */ \
                            ((FLAG) == RCC_FLAG_PLLRDY) || ((FLAG) == RCC_FLAG_LSERDY) || /* 上一行条件表达式的续行，继续判断外部低速晶振就绪标志 */ \
                            ((FLAG) == RCC_FLAG_PLL2RDY) || ((FLAG) == RCC_FLAG_PLL3RDY) || /* 上一行条件表达式的续行，继续判断两个新增锁相环标志 */ \
                            ((FLAG) == RCC_FLAG_LSIRDY) || ((FLAG) == RCC_FLAG_PINRST) || /* 上一行条件表达式的续行，继续判断引脚复位标志 */ \
                            ((FLAG) == RCC_FLAG_PORRST) || ((FLAG) == RCC_FLAG_SFTRST) || /* 上一行条件表达式的续行，继续判断软件与上电复位标志 */ \
                            ((FLAG) == RCC_FLAG_IWDGRST)|| ((FLAG) == RCC_FLAG_WWDGRST)|| /* 上一行条件表达式的续行，继续判断两种看门狗复位标志 */ \
                            ((FLAG) == RCC_FLAG_LPWRRST))	// 上一行条件表达式的续行，最后判断低功耗管理复位标志
#endif /* STM32F10X_CL */	// 条件编译结束，两种芯片的标志位检查分支在此合流

#define IS_RCC_CALIBRATION_VALUE(VALUE) ((VALUE) <= 0x1F)	// 参数合法性检查，内部高速晶振校准值不能超过三十一
/**  【译】注释块开始，说明标志位定义分组在此收尾结束
  * @}  【译】该分组结束标记，把全部标志位宏归入同一文档组
  */	// 分组注释块结束，编译器忽略这些说明文字

/**  【译】注释块开始，说明整个内部定义分组到此收尾
  * @}  【译】内部定义总分组的结束标记，下面进入对外接口部分
  */	// 总分组注释块结束，后面的内容才是给用户调用的

/** @defgroup RCC_Exported_Macros  【译】对外宏分组标题，本文件几乎没有对外宏，故留作空占位
  * @{  【译】该分组开始标记，下面本应写对外提供的宏
  */	// 分组开头注释结束，这里实际没有任何宏定义

/**  【译】注释块开始，标记对外宏分组在此结束
  * @}  【译】该分组结束标记，说明对外宏部分确实为空
  */	// 分组注释块结束，下面开始列函数声明

/** @defgroup RCC_Exported_Functions  【译】对外函数分组标题，下面列出用户可以调用的全部函数
  * @{  【译】该分组开始标记，函数声明都写在这个分组里
  */	// 分组开头注释结束，紧接着就是各函数的原型声明

void RCC_DeInit(void);	// 复位全部外设寄存器，把芯片恢复到刚上电时的默认状态
void RCC_HSEConfig(uint32_t RCC_HSE);	// 配置外部高速晶振的开启方式，参数取关闭、开启或旁路
ErrorStatus RCC_WaitForHSEStartUp(void);	// 等待外部高速晶振起振，返回成功或失败供程序判断
void RCC_AdjustHSICalibrationValue(uint8_t HSICalibrationValue);	// 调整内部高速晶振校准值，参数范围是零到三十一
void RCC_HSICmd(FunctionalState NewState);	// 使能或关闭内部高速晶振，参数取使能或关闭两种
void RCC_PLLConfig(uint32_t RCC_PLLSource, uint32_t RCC_PLLMul);	// 配置锁相环的输入源与倍频系数，决定系统最高频率
void RCC_PLLCmd(FunctionalState NewState);	// 使能或关闭锁相环，配置完成后要用它启动锁相环

#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL) || defined (STM32F10X_CL)	// 有条件地声明下面的函数，仅在互联型等特定芯片上提供
 void RCC_PREDIV1Config(uint32_t RCC_PREDIV1_Source, uint32_t RCC_PREDIV1_Div);	// 配置锁相环的预分频输入源与分频系数，先分频再倍频
#endif	// 条件编译结束，其他芯片型号不会看到这个声明

#ifdef  STM32F10X_CL	// 仅互联型芯片编译下面的声明，其他型号直接跳过
 void RCC_PREDIV2Config(uint32_t RCC_PREDIV2_Div);	// 配置第二锁相环的预分频系数，为音频等外设供时钟
 void RCC_PLL2Config(uint32_t RCC_PLL2Mul);	// 配置第二锁相环的倍频系数，决定它的输出频率
 void RCC_PLL2Cmd(FunctionalState NewState);	// 使能或关闭第二锁相环，用法与主锁相环相同
 void RCC_PLL3Config(uint32_t RCC_PLL3Mul);	// 配置第三锁相环的倍频系数，为音频接口提供时钟
 void RCC_PLL3Cmd(FunctionalState NewState);	// 使能或关闭第三锁相环，互联型芯片才需要调用
#endif /* STM32F10X_CL */	// 条件编译结束，互联型芯片独有的函数声明到此为止

void RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource);	// 选择系统时钟的来源，可取内部高速、外部高速或锁相环
uint8_t RCC_GetSYSCLKSource(void);	// 读回当前系统时钟的来源，返回值为寄存器里的编码
void RCC_HCLKConfig(uint32_t RCC_SYSCLK);	// 配置高级高性能总线时钟分频，它决定内核与内存速度
void RCC_PCLK1Config(uint32_t RCC_HCLK);	// 配置第一路外设总线时钟分频，最高只能到三十六兆赫兹
void RCC_PCLK2Config(uint32_t RCC_HCLK);	// 配置第二路外设总线时钟分频，最高可到七十二兆赫兹
void RCC_ITConfig(uint8_t RCC_IT, FunctionalState NewState);	// 使能或关闭复位与时钟控制的中断，参数取中断源与开关

#ifndef STM32F10X_CL	// 非互联型芯片用下面这个函数配置通用串行总线时钟
 void RCC_USBCLKConfig(uint32_t RCC_USBCLKSource);	// 配置通用串行总线时钟的分频，保证它固定为四十八兆赫兹
#else	// 否则使用互联型芯片的对应函数来配置该时钟
 void RCC_OTGFSCLKConfig(uint32_t RCC_OTGFSCLKSource);	// 配置全速通用串行总线时钟的分频，仅互联型芯片可用
#endif /* STM32F10X_CL */	// 条件编译结束，两种芯片的串行总线时钟配置在此合并

void RCC_ADCCLKConfig(uint32_t RCC_PCLK2);	// 配置模数转换器时钟的分频，它的频率不能超过十四兆赫兹

#ifdef STM32F10X_CL	// 仅互联型芯片编译下面的声明，其他型号跳过这两行
 void RCC_I2S2CLKConfig(uint32_t RCC_I2S2CLKSource);	// 配置第二路 I2S 的时钟源，互联型芯片才有该接口
 void RCC_I2S3CLKConfig(uint32_t RCC_I2S3CLKSource);	// 配置第三路 I2S 的时钟源，取值与第二路完全相同
#endif /* STM32F10X_CL */	// 条件编译结束，两路 I2S 的配置声明到此为止

void RCC_LSEConfig(uint8_t RCC_LSE);	// 配置外部低速晶振的开启、关闭或旁路模式
void RCC_LSICmd(FunctionalState NewState);	// 使能或关闭内部低速晶振，为看门狗等提供低频时钟
void RCC_RTCCLKConfig(uint32_t RCC_RTCCLKSource);	// 选择实时时钟的时钟来源，可取外部低速、内部低速或高速分频
void RCC_RTCCLKCmd(FunctionalState NewState);	// 使能或关闭实时时钟，开启前必须先选好时钟源
void RCC_GetClocksFreq(RCC_ClocksTypeDef* RCC_Clocks);	// 读出系统各条总线的实际频率，结果写入传入的结构体
void RCC_AHBPeriphClockCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState);	// 使能或关闭某条高级高性能总线上的外设时钟
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);	// 使能或关闭第二路外设总线上的外设时钟
void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);	// 使能或关闭第一路外设总线上的外设时钟

#ifdef STM32F10X_CL	// 仅互联型芯片编译下面的复位函数声明
void RCC_AHBPeriphResetCmd(uint32_t RCC_AHBPeriph, FunctionalState NewState);	// 复位某条高级高性能总线上的外设，仅互联型芯片提供
#endif /* STM32F10X_CL */	// 条件编译结束，互联型独有的复位声明到此为止

void RCC_APB2PeriphResetCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);	// 复位第二路外设总线上的外设，配置前先让它回到默认状态
void RCC_APB1PeriphResetCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);	// 复位第一路外设总线上的外设，用法与上一行相同
void RCC_BackupResetCmd(FunctionalState NewState);	// 复位整个备份域，写备份寄存器前常用它先清空
void RCC_ClockSecuritySystemCmd(FunctionalState NewState);	// 使能或关闭时钟安全系统，外部晶振失效时自动切换内部时钟
void RCC_MCOConfig(uint8_t RCC_MCO);	// 选择时钟输出引脚输出哪一路时钟，参数不能超过允许范围
FlagStatus RCC_GetFlagStatus(uint8_t RCC_FLAG);	// 读取指定标志位的状态，返回置位或复位两种结果
void RCC_ClearFlag(void);	// 清除全部标志位，复位后重新判断复位原因时会用到
ITStatus RCC_GetITStatus(uint8_t RCC_IT);	// 读取指定中断标志的状态，返回是否产生该中断
void RCC_ClearITPendingBit(uint8_t RCC_IT);	// 清除指定的中断挂起位，处理完中断后必须调用它

#ifdef __cplusplus	// 兼容 C 加加编译器的条件编译开始，让头文件可被加加程序引用
}
#endif	// 条件编译结束，上面的右大括号只在加加编译器下才生效

#endif /* __STM32F10x_RCC_H */	// 头文件保护结束，防止本文件被重复包含的宏在此收尾
/**  【译】注释块开始，说明整个对外接口分组到此结束
  * @}  【译】对外函数分组的结束标记，函数声明部分到此收尾
  */	// 分组注释块结束，剩余几行只是文件末尾的收尾注释

/**  【译】注释块开始，说明最外层定义分组也到此结束
  * @}  【译】最外层分组结束标记，整个头文件的内容定义完毕
  */	// 注释块结束，编译器对这些说明文字完全忽略

/**  【译】注释块开始，文件末尾最后一层分组的收尾说明
  * @}  【译】最后一层分组结束标记，文档结构到此闭合
  */	// 收尾注释块结束，下面只剩最后的版权行

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权声明与文件结束标记，本头文件的内容到此全部结束
