/**  【译】文件说明注释块开始，下面依次写文件名、作者、版本、日期与用途
  ******************************************************************************  【译】装饰用的星号分隔线，只起美化注释框的作用，没有代码含义
  * @file    stm32f10x_dac.h  【译】@file 指明文件名，本文件是 DAC 数模转换器库的头文件
  * @author  MCD Application Team  【译】@author 作者是 MCD 应用团队，即 ST 公司的固件开发团队
  * @version V3.5.0  【译】@version 版本号为 V3.5.0，表示标准外设库第三点五版
  * @date    11-March-2011  【译】@date 发布日期为 2011 年 3 月 11 日，是官方发布这套库的日期
  * @brief   This file contains all the functions prototypes for the DAC firmware  【译】@brief 摘要：本文件包含 DAC 固件库全部函数的原型声明
  *          library.  【译】承接上一行，说明这里集中存放的是 DAC 库的函数原型
  ******************************************************************************  【译】装饰用星号分隔线，把摘要与下面的注意事项隔开
  * @attention  【译】@attention 注意事项段落开始，提醒使用者留意后面的法律声明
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 说明下面是防止本头文件被重复包含的宏保护
#ifndef __STM32F10x_DAC_H	// 如果还没定义过这个宏，就进入下面的内容继续编译
#define __STM32F10x_DAC_H	// 定义头文件包含标志宏，第二次包含时条件不成立直接跳过

#ifdef __cplusplus	// 若使用 C++ 编译器，就进入下面按 C++ 规则声明的区域
 extern "C" {	// 告诉 C++ 编译器按 C 语言方式链接，避免函数名被改名
#endif	// 结束上面 C++ 的条件编译判断，后面恢复到常规代码区域

/* Includes ------------------------------------------------------------------*/	// 包含文件段落开始，下面引入本文件需要的公共头文件
#include "stm32f10x.h"	// 引入芯片公共头文件，其中定义了寄存器地址和基本数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】标准外设库驱动分组开始，方便文档工具把内容归类显示
  * @{  【译】左花括号表示该文档分组正式生效，覆盖下面全部内容
  */

/** @addtogroup DAC  【译】DAC 模块文档分组开始，本文件所有内容都归入这一组
  * @{  【译】左花括号表示这个 DAC 分组从此处正式生效
  */

/** @defgroup DAC_Exported_Types  【译】导出类型分组开始，集中定义给用户使用的结构体类型
  * @{  【译】左花括号表示导出类型分组从这里正式生效
  */

/**  【译】下面用一段注释说明 DAC 初始化结构体的用途
  * @brief  DAC Init structure definition  【译】@brief 摘要：这里给出 DAC 初始化结构体的定义
  */

typedef struct	// 用 typedef 定义一个结构体，后面再给这个类型起别名
{
  uint32_t DAC_Trigger;                      /*!< Specifies the external trigger for the selected DAC channel.  【译】成员一：DAC_Trigger 指定所选通道的转换触发来源
                                                  This parameter can be a value of @ref DAC_trigger_selection */	// 该参数取触发源选择组的宏，例如定时器触发或软件触发

  uint32_t DAC_WaveGeneration;               /*!< Specifies whether DAC channel noise waves or triangle waves  【译】成员二：DAC_WaveGeneration 指定是否产生噪声波或三角波
                                                  are generated, or whether no wave is generated.  【译】取值可为不产生波形、产生噪声波、产生三角波三种
                                                  This parameter can be a value of @ref DAC_wave_generation */	// 该参数取波形产生组的宏定义值，不能随意填写数字

  uint32_t DAC_LFSRUnmask_TriangleAmplitude; /*!< Specifies the LFSR mask for noise wave generation or  【译】成员三：噪声波屏蔽位数与三角波最大幅度共用这一成员
                                                  the maximum amplitude triangle generation for the DAC channel.  【译】同一个成员有两种含义，由上面选择的波形种类决定
                                                  This parameter can be a value of @ref DAC_lfsrunmask_triangleamplitude */	// 该参数取 LFSR 掩码与三角波幅度组的宏定义值

  uint32_t DAC_OutputBuffer;                 /*!< Specifies whether the DAC channel output buffer is enabled or disabled.  【译】成员四：DAC_OutputBuffer 指定通道输出缓冲器是否使能
                                                  This parameter can be a value of @ref DAC_output_buffer */	// 该参数取输出缓冲器组的宏，使能后能增强输出驱动能力
}DAC_InitTypeDef;	// 结构体别名定为 DAC_InitTypeDef，用它声明初始化变量

/**  【译】下面开始注释，给文档工具标记导出类型分组的边界
  * @}  【译】右花括号表示导出类型分组到此结束
  */

/** @defgroup DAC_Exported_Constants  【译】导出常量分组开始，下面全部是宏定义的常量
  * @{  【译】左花括号表示这个常量分组正式生效
  */

/** @defgroup DAC_trigger_selection  【译】DAC 触发源选择分组开始，列出所有可选的触发方式
  * @{  【译】左花括号表示触发源分组从这里正式生效
  */

#define DAC_Trigger_None                   ((uint32_t)0x00000000) /*!< Conversion is automatic once the DAC1_DHRxxxx register  【译】宏：不使用外部触发，写入数据寄存器后转换自动开始
                                                                       has been loaded, and not by external trigger */	// 注释说明：转换由数据寄存器装载自动触发，不靠外部信号
#define DAC_Trigger_T6_TRGO                ((uint32_t)0x00000004) /*!< TIM6 TRGO selected as external conversion trigger for DAC channel */	// 宏：选 TIM 定时器 6 的 TRGO 信号作为通道转换触发源
#define DAC_Trigger_T8_TRGO                ((uint32_t)0x0000000C) /*!< TIM8 TRGO selected as external conversion trigger for DAC channel  【译】宏：选 TIM 定时器 8 的 TRGO，仅高密度器件带此定时器
                                                                       only in High-density devices*/	// 注释补充：这个取值只在高密度芯片上表示 TIM 定时器 8
#define DAC_Trigger_T3_TRGO                ((uint32_t)0x0000000C) /*!< TIM8 TRGO selected as external conversion trigger for DAC channel  【译】宏名写成 T3 但注释写 TIM 定时器 8，这里是 ST 的笔误
                                                                       only in Connectivity line, Medium-density and Low-density Value Line devices */	// 注释补充：同一数值在不同芯片系列中对应的定时器不同
#define DAC_Trigger_T7_TRGO                ((uint32_t)0x00000014) /*!< TIM7 TRGO selected as external conversion trigger for DAC channel */	// 宏：选 TIM 定时器 7 的 TRGO 信号作为通道转换触发源
#define DAC_Trigger_T5_TRGO                ((uint32_t)0x0000001C) /*!< TIM5 TRGO selected as external conversion trigger for DAC channel */	// 宏：选 TIM 定时器 5 的 TRGO 信号作为通道转换触发源
#define DAC_Trigger_T15_TRGO               ((uint32_t)0x0000001C) /*!< TIM15 TRGO selected as external conversion trigger for DAC channel  【译】宏：选 TIM 定时器 15 的 TRGO，用于中低密度超值型器件
                                                                       only in Medium-density and Low-density Value Line devices*/	// 注释补充：TIM 定时器 15 只存在于中密度和低密度超值型芯片
#define DAC_Trigger_T2_TRGO                ((uint32_t)0x00000024) /*!< TIM2 TRGO selected as external conversion trigger for DAC channel */	// 宏：选 TIM 定时器 2 的 TRGO 信号作为通道转换触发源
#define DAC_Trigger_T4_TRGO                ((uint32_t)0x0000002C) /*!< TIM4 TRGO selected as external conversion trigger for DAC channel */	// 宏：选 TIM 定时器 4 的 TRGO 信号作为通道转换触发源
#define DAC_Trigger_Ext_IT9                ((uint32_t)0x00000034) /*!< EXTI Line9 event selected as external conversion trigger for DAC channel */	// 宏：选外部中断线 9 的事件作为转换触发来源
#define DAC_Trigger_Software               ((uint32_t)0x0000003C) /*!< Conversion started by software trigger for DAC channel */	// 宏：选软件触发，由程序写寄存器启动一次转换

#define IS_DAC_TRIGGER(TRIGGER) (((TRIGGER) == DAC_Trigger_None) || /* 参数合法性检查宏：判断传入值是否等于上面某个触发宏 */ \
                                 ((TRIGGER) == DAC_Trigger_T6_TRGO) || /* 逐个比较：传入值等于无触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_T8_TRGO) || /* 逐个比较：等于 TIM 定时器 6 触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_T7_TRGO) || /* 逐个比较：等于 TIM 定时器 8 触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_T5_TRGO) || /* 逐个比较：等于 TIM 定时器 7 触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_T2_TRGO) || /* 逐个比较：等于 TIM 定时器 5 触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_T4_TRGO) || /* 逐个比较：等于 TIM 定时器 2 触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_Ext_IT9) || /* 逐个比较：等于 TIM 定时器 4 触发宏时检查通过 */ \
                                 ((TRIGGER) == DAC_Trigger_Software))	// 逐个比较：等于外部中断线 9 或软件触发宏时检查通过

/**  【译】下面开始注释，标记触发源选择分组的结束边界
  * @}  【译】右花括号表示触发源选择分组到此结束
  */

/** @defgroup DAC_wave_generation  【译】波形产生方式分组开始，这里共列出三种选择
  * @{  【译】左花括号表示波形产生分组正式生效
  */

#define DAC_WaveGeneration_None            ((uint32_t)0x00000000)	// 宏：不产生任何波形，按写入的数据正常输出
#define DAC_WaveGeneration_Noise           ((uint32_t)0x00000040)	// 宏：产生噪声波，可用于测试或模拟随机信号
#define DAC_WaveGeneration_Triangle        ((uint32_t)0x00000080)	// 宏：产生三角波，可当扫描信号或锯齿波来用
#define IS_DAC_GENERATE_WAVE(WAVE) (((WAVE) == DAC_WaveGeneration_None) || /* 参数检查：判断波形参数是否为上述三种取值之一 */ \
                                    ((WAVE) == DAC_WaveGeneration_Noise) || /* 传入值等于噪声波宏时检查通过，不相等就继续比较下一个 */ \
                                    ((WAVE) == DAC_WaveGeneration_Triangle))	// 等于三角波宏时通过检查，否则认为参数不合法
/**  【译】下面开始注释，标记波形产生分组的结束边界
  * @}  【译】右花括号表示波形产生分组到此结束
  */

/** @defgroup DAC_lfsrunmask_triangleamplitude  【译】LFSR 掩码与三角波幅度分组开始，两者共用寄存器中的位
  * @{  【译】左花括号表示这个掩码与幅度分组正式生效
  */

#define DAC_LFSRUnmask_Bit0                ((uint32_t)0x00000000) /*!< Unmask DAC channel LFSR bit0 for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 第 0 位，此时噪声幅度最小
#define DAC_LFSRUnmask_Bits1_0             ((uint32_t)0x00000100) /*!< Unmask DAC channel LFSR bit[1:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 2 位，噪声幅度增大一档
#define DAC_LFSRUnmask_Bits2_0             ((uint32_t)0x00000200) /*!< Unmask DAC channel LFSR bit[2:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 3 位，噪声幅度再大一档
#define DAC_LFSRUnmask_Bits3_0             ((uint32_t)0x00000300) /*!< Unmask DAC channel LFSR bit[3:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 4 位，可选更大的噪声幅度
#define DAC_LFSRUnmask_Bits4_0             ((uint32_t)0x00000400) /*!< Unmask DAC channel LFSR bit[4:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 5 位，噪声幅度档位继续加大
#define DAC_LFSRUnmask_Bits5_0             ((uint32_t)0x00000500) /*!< Unmask DAC channel LFSR bit[5:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 6 位，噪声幅度进一步提高
#define DAC_LFSRUnmask_Bits6_0             ((uint32_t)0x00000600) /*!< Unmask DAC channel LFSR bit[6:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 7 位，噪声幅度随之变大
#define DAC_LFSRUnmask_Bits7_0             ((uint32_t)0x00000700) /*!< Unmask DAC channel LFSR bit[7:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 8 位，噪声幅度明显变大
#define DAC_LFSRUnmask_Bits8_0             ((uint32_t)0x00000800) /*!< Unmask DAC channel LFSR bit[8:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 9 位，噪声幅度接近满量程
#define DAC_LFSRUnmask_Bits9_0             ((uint32_t)0x00000900) /*!< Unmask DAC channel LFSR bit[9:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 10 位，噪声幅度已经很大
#define DAC_LFSRUnmask_Bits10_0            ((uint32_t)0x00000A00) /*!< Unmask DAC channel LFSR bit[10:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 11 位，噪声幅度非常大
#define DAC_LFSRUnmask_Bits11_0            ((uint32_t)0x00000B00) /*!< Unmask DAC channel LFSR bit[11:0] for noise wave generation */	// 宏：噪声波不屏蔽 LFSR 低 12 位，噪声幅度达到最大
#define DAC_TriangleAmplitude_1            ((uint32_t)0x00000000) /*!< Select max triangle amplitude of 1 */	// 宏：三角波最大幅度取 1，只有 1 步变化，幅度最小
#define DAC_TriangleAmplitude_3            ((uint32_t)0x00000100) /*!< Select max triangle amplitude of 3 */	// 宏：三角波最大幅度取 3，共 3 步递增形成波形
#define DAC_TriangleAmplitude_7            ((uint32_t)0x00000200) /*!< Select max triangle amplitude of 7 */	// 宏：三角波最大幅度取 7，共 7 步递增形成波形
#define DAC_TriangleAmplitude_15           ((uint32_t)0x00000300) /*!< Select max triangle amplitude of 15 */	// 宏：三角波最大幅度取 15，共 15 步递增形成波形
#define DAC_TriangleAmplitude_31           ((uint32_t)0x00000400) /*!< Select max triangle amplitude of 31 */	// 宏：三角波最大幅度取 31，共 31 步递增形成波形
#define DAC_TriangleAmplitude_63           ((uint32_t)0x00000500) /*!< Select max triangle amplitude of 63 */	// 宏：三角波最大幅度取 63，共 63 步递增形成波形
#define DAC_TriangleAmplitude_127          ((uint32_t)0x00000600) /*!< Select max triangle amplitude of 127 */	// 宏：三角波最大幅度取 127，共 127 步递增形成波形
#define DAC_TriangleAmplitude_255          ((uint32_t)0x00000700) /*!< Select max triangle amplitude of 255 */	// 宏：三角波最大幅度取 255，共 255 步递增形成波形
#define DAC_TriangleAmplitude_511          ((uint32_t)0x00000800) /*!< Select max triangle amplitude of 511 */	// 宏：三角波最大幅度取 511，共 511 步递增形成波形
#define DAC_TriangleAmplitude_1023         ((uint32_t)0x00000900) /*!< Select max triangle amplitude of 1023 */	// 宏：三角波最大幅度取 1023，共 1023 步递增形成波形
#define DAC_TriangleAmplitude_2047         ((uint32_t)0x00000A00) /*!< Select max triangle amplitude of 2047 */	// 宏：三角波最大幅度取 2047，共 2047 步递增形成波形
#define DAC_TriangleAmplitude_4095         ((uint32_t)0x00000B00) /*!< Select max triangle amplitude of 4095 */	// 宏：三角波最大幅度取 4095，已接近 12 位满量程

#define IS_DAC_LFSR_UNMASK_TRIANGLE_AMPLITUDE(VALUE) (((VALUE) == DAC_LFSRUnmask_Bit0) || /* 参数检查：判断掩码或幅度参数是否属于上面列出的宏 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits1_0) || /* 与不屏蔽 1 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits2_0) || /* 与不屏蔽 2 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits3_0) || /* 与不屏蔽 3 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits4_0) || /* 与不屏蔽 4 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits5_0) || /* 与不屏蔽 5 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits6_0) || /* 与不屏蔽 6 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits7_0) || /* 与不屏蔽 7 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits8_0) || /* 与不屏蔽 8 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits9_0) || /* 与不屏蔽 9 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits10_0) || /* 与不屏蔽 10 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits11_0) || /* 与不屏蔽 11 到 0 位的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_1) || /* 与三角波幅度为 1 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_3) || /* 与三角波幅度为 3 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_7) || /* 与三角波幅度为 7 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_15) || /* 与三角波幅度为 15 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_31) || /* 与三角波幅度为 31 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_63) || /* 与三角波幅度为 63 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_127) || /* 与三角波幅度为 127 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_255) || /* 与三角波幅度为 255 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_511) || /* 与三角波幅度为 511 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_1023) || /* 与三角波幅度为 1023 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_2047) || /* 与三角波幅度为 2047 的宏比较，相等则通过检查 */ \
                                                      ((VALUE) == DAC_TriangleAmplitude_4095))	// 与三角波幅度为 4095 的宏比较，相等则检查通过
/**  【译】下面开始注释，标记掩码与幅度分组的结束边界
  * @}  【译】右花括号表示掩码与幅度分组到此结束
  */

/** @defgroup DAC_output_buffer  【译】输出缓冲器分组开始，这里共有两个可选状态
  * @{  【译】左花括号表示输出缓冲器分组正式生效
  */

#define DAC_OutputBuffer_Enable            ((uint32_t)0x00000000)	// 宏：输出缓冲器使能，可以提高输出的电流驱动能力
#define DAC_OutputBuffer_Disable           ((uint32_t)0x00000002)	// 宏：输出缓冲器关闭，输出阻抗较高但更加省电
#define IS_DAC_OUTPUT_BUFFER_STATE(STATE) (((STATE) == DAC_OutputBuffer_Enable) || /* 参数检查：判断缓冲器状态是否为这两个宏之一 */ \
                                           ((STATE) == DAC_OutputBuffer_Disable))	// 传入值等于关闭状态宏时也通过检查，否则视为非法参数
/**  【译】下面开始注释，标记输出缓冲器分组的结束
  * @}  【译】右花括号表示输出缓冲器分组到此结束
  */

/** @defgroup DAC_Channel_selection  【译】通道选择分组开始，DAC 一共有两个独立的通道
  * @{  【译】左花括号表示通道选择分组正式生效
  */

#define DAC_Channel_1                      ((uint32_t)0x00000000)	// 宏：选择通道一，对应 PA4 引脚的模拟输出
#define DAC_Channel_2                      ((uint32_t)0x00000010)	// 宏：选择通道二，对应 PA5 引脚的模拟输出
#define IS_DAC_CHANNEL(CHANNEL) (((CHANNEL) == DAC_Channel_1) || /* 参数检查：判断通道参数是否为通道一或通道二 */ \
                                 ((CHANNEL) == DAC_Channel_2))	// 等于通道二宏时通过检查，否则认为参数非法
/**  【译】下面开始注释，标记通道选择分组的结束边界
  * @}  【译】右花括号表示通道选择分组到此结束
  */

/** @defgroup DAC_data_alignment  【译】数据对齐方式分组开始，决定 12 位数据如何摆放
  * @{  【译】左花括号表示数据对齐分组正式生效
  */

#define DAC_Align_12b_R                    ((uint32_t)0x00000000)	// 宏：12 位数据右对齐，低 12 位有效，是最常用的一种方式
#define DAC_Align_12b_L                    ((uint32_t)0x00000004)	// 宏：12 位数据左对齐，高 12 位有效，写入更快
#define DAC_Align_8b_R                     ((uint32_t)0x00000008)	// 宏：8 位数据右对齐，只写低 8 位，用于简单场合
#define IS_DAC_ALIGN(ALIGN) (((ALIGN) == DAC_Align_12b_R) || /* 参数检查：判断对齐方式是否为上述三种之一 */ \
                             ((ALIGN) == DAC_Align_12b_L) || /* 传入值等于 12 位左对齐宏时也通过检查，否则继续往下判断 */ \
                             ((ALIGN) == DAC_Align_8b_R))	// 等于 8 位右对齐宏时通过，否则认为参数非法
/**  【译】下面开始注释，标记数据对齐分组的结束
  * @}  【译】右花括号表示数据对齐分组到此结束
  */

/** @defgroup DAC_wave_generation  【译】波形产生宏分组开始，供波形使能函数当参数使用
  * @{  【译】左花括号表示这个波形宏分组正式生效
  */

#define DAC_Wave_Noise                     ((uint32_t)0x00000040)	// 宏：噪声波标志，作为波形产生函数的传入参数
#define DAC_Wave_Triangle                  ((uint32_t)0x00000080)	// 宏：三角波标志，作为波形产生函数的传入参数
#define IS_DAC_WAVE(WAVE) (((WAVE) == DAC_Wave_Noise) || /* 参数检查：判断波形参数是否为噪声波或三角波 */ \
                           ((WAVE) == DAC_Wave_Triangle))	// 传入值等于三角波宏时通过检查，否则视为非法参数
/**  【译】下面开始注释，标记波形宏分组的结束边界
  * @}  【译】右花括号表示波形宏分组到此结束
  */

/** @defgroup DAC_data  【译】数据范围分组开始，限定可写入的数据大小
  * @{  【译】左花括号表示数据范围分组正式生效
  */

#define IS_DAC_DATA(DATA) ((DATA) <= 0xFFF0)	// 参数检查：数据不得超过 0xFFF0，即 12 位的上限
/**  【译】下面开始注释，标记数据范围分组的结束
  * @}  【译】右花括号表示数据范围分组到此结束
  */
#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL)  || defined (STM32F10X_HD_VL)	// 只有超值型芯片带 DMA 下溢中断，用条件编译区分型号
/** @defgroup DAC_interrupts_definition  【译】中断定义分组开始，只在超值型器件中才有效
  * @{  【译】左花括号表示中断定义分组正式生效
  */ 
  
#define DAC_IT_DMAUDR                      ((uint32_t)0x00002000)	// 宏：DMA 下溢中断标志位，数据未及时送达时置位
#define IS_DAC_IT(IT) (((IT) == DAC_IT_DMAUDR))	// 参数检查：判断中断参数是否为该下溢中断

/**  【译】下面开始注释，标记中断定义分组的结束
  * @}  【译】右花括号表示中断定义分组到此结束
  */ 

/** @defgroup DAC_flags_definition  【译】状态标志分组开始，供查询标志位的函数使用
  * @{  【译】左花括号表示状态标志分组正式生效
  */ 
  
#define DAC_FLAG_DMAUDR                    ((uint32_t)0x00002000)	// 宏：DMA 下溢标志，查询它可知是否发生了下溢
#define IS_DAC_FLAG(FLAG) (((FLAG) == DAC_FLAG_DMAUDR))	// 参数检查：判断标志参数是否为该下溢标志

/**  【译】下面开始注释，标记状态标志分组的结束
  * @}  【译】右花括号表示状态标志分组到此结束
  */
#endif	// 结束芯片型号的条件编译，非超值型芯片不编译这些内容

/**  【译】下面开始注释，标记导出常量分组的结束边界
  * @}  【译】右花括号表示导出常量分组到此结束
  */

/** @defgroup DAC_Exported_Macros  【译】导出宏分组开始，本文件中这一组是空的
  * @{  【译】左花括号表示这个空的宏分组正式生效
  */

/**  【译】该分组没有实际内容，只有开始与结束两个标记
  * @}  【译】右花括号表示这个空宏分组到此结束
  */

/** @defgroup DAC_Exported_Functions  【译】导出函数分组开始，下面是本文件全部函数的声明
  * @{  【译】左花括号表示导出函数分组正式生效
  */

void DAC_DeInit(void);	// 函数声明：把 DAC 相关寄存器恢复为复位默认值
void DAC_Init(uint32_t DAC_Channel, DAC_InitTypeDef* DAC_InitStruct);	// 函数声明：按结构体参数初始化指定的 DAC 通道
void DAC_StructInit(DAC_InitTypeDef* DAC_InitStruct);	// 函数声明：给结构体的各个成员填入默认值
void DAC_Cmd(uint32_t DAC_Channel, FunctionalState NewState);	// 函数声明：使能或关闭指定的 DAC 通道，属于开关型函数
#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 仅超值型芯片提供中断配置函数，用条件编译区分型号
void DAC_ITConfig(uint32_t DAC_Channel, uint32_t DAC_IT, FunctionalState NewState);	// 函数声明：使能或关闭 DAC 的 DMA 下溢中断，超值型专用
#endif	// 结束中断配置函数的芯片型号条件编译
void DAC_DMACmd(uint32_t DAC_Channel, FunctionalState NewState);	// 函数声明：使能或关闭该通道的 DMA 请求
void DAC_SoftwareTriggerCmd(uint32_t DAC_Channel, FunctionalState NewState);	// 函数声明：产生一次软件触发，启动一次转换
void DAC_DualSoftwareTriggerCmd(FunctionalState NewState);	// 函数声明：同时给两个通道发出软件触发
void DAC_WaveGenerationCmd(uint32_t DAC_Channel, uint32_t DAC_Wave, FunctionalState NewState);	// 函数声明：使能或关闭通道的噪声波或三角波
void DAC_SetChannel1Data(uint32_t DAC_Align, uint16_t Data);	// 函数声明：设置通道一的数据与对齐方式
void DAC_SetChannel2Data(uint32_t DAC_Align, uint16_t Data);	// 函数声明：设置通道二的数据与对齐方式
void DAC_SetDualChannelData(uint32_t DAC_Align, uint16_t Data2, uint16_t Data1);	// 函数声明：一次写入两个通道的数据
uint16_t DAC_GetDataOutputValue(uint32_t DAC_Channel);	// 函数声明：读回通道数据输出寄存器的当前数值
#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 超值型才有的标志与中断函数，用条件编译区分型号
FlagStatus DAC_GetFlagStatus(uint32_t DAC_Channel, uint32_t DAC_FLAG);	// 函数声明：查询指定通道的下溢标志状态
void DAC_ClearFlag(uint32_t DAC_Channel, uint32_t DAC_FLAG);	// 函数声明：清除指定通道的下溢标志
ITStatus DAC_GetITStatus(uint32_t DAC_Channel, uint32_t DAC_IT);	// 函数声明：查询下溢中断是否已经触发
void DAC_ClearITPendingBit(uint32_t DAC_Channel, uint32_t DAC_IT);	// 函数声明：清除下溢中断的挂起位，清除后不会再触发
#endif	// 结束标志与中断查询函数的芯片型号条件编译

#ifdef __cplusplus	// 若使用 C++ 编译器，这里结束 C 语言的链接声明
}	// 右花括号与前面的 C 语言链接声明配对
#endif	// 结束 C++ 的条件编译判断，之后不再声明链接方式

#endif /*__STM32F10x_DAC_H */	// 结束最外层头文件重复包含的保护判断
/**  【译】下面开始注释，标记第一层文档分组的结束
  * @}  【译】右花括号表示第一层文档分组到此结束
  */

/**  【译】下面开始注释，标记第二层文档分组的结束
  * @}  【译】右花括号表示第二层文档分组到此结束
  */

/**  【译】下面开始注释，标记最外层文档分组的结束
  * @}  【译】右花括号表示最外层文档分组到此结束
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾的版权声明与结束标记，没有代码作用
