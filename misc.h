/**  【译】文件头注释开始：下面依次是本文件的名称、作者、版本、日期和功能说明
  ******************************************************************************
  * @file    misc.h  【译】文件名 misc.h：misc 是杂项的意思，本文件放的是 NVIC 和 SysTick 这类零散功能
  * @author  MCD Application Team  【译】作者：MCD 应用团队，也就是 ST 公司里负责编写标准外设库的软件团队
  * @version V3.5.0  【译】版本 V3.5.0：标准外设库第 3.5.0 版，是目前用得最广的最终版本
  * @date    11-March-2011  【译】日期：2011 年 3 月 11 日，即这一版库文件的发布时间
  * @brief   This file contains all the functions prototypes for the miscellaneous  【译】功能：本文件包含杂项固件库函数的全部声明，等于告诉编译器这些函数的名字和参数
  *          firmware library functions (add-on to CMSIS functions).  【译】接上句：这些函数是对 CMSIS 内核函数的补充，专门封装中断分组、向量表和 SysTick
  ******************************************************************************
  * @attention  【译】注意：下面是 ST 公司的法律免责声明和版权信息，与代码逻辑无关
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权声明：版权所有 2011 意法半导体公司，也就是写这套库的 ST 公司
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/	// 本行说明下面这段是防止头文件被重复包含，重复包含会引起重复定义的编译错误
#ifndef __MISC_H	// 如果还没有定义过这个宏，说明是第一次包含本文件，就继续往下编译
#define __MISC_H	// 第一次进来马上定义这个宏做标记，之后再包含本文件就会被条件编译挡掉

#ifdef __cplusplus	// 如果当前用的是 C++ 编译器，就进入下面这个分支，因为两种语言的函数名规则不同
 extern "C" {	// 让 C++ 编译器按 C 语言的规则处理后面的函数名，否则链接时会找不到对应函数
#endif

/* Includes ------------------------------------------------------------------*/	// 下面是本文件要用到的其他头文件，标准库的类型都靠它提供
#include "stm32f10x.h"	// 引入标准外设库的总头文件：所有寄存器、数据类型和中断通道编号都定义在里面

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组：把下面的内容归到 STM32F10x 标准外设驱动组，只影响生成帮助文档
  * @{  【译】分组开始标记，和后面成对出现的分组结束标记配对，只用于文档组织
  */

/** @addtogroup MISC  【译】文档分组：把 NVIC 和 SysTick 这些零散功能单独归为杂项 MISC 一组
  * @{  【译】MISC 分组的开始标记，表示这一组的内容从这里往下开始
  */

/** @defgroup MISC_Exported_Types  【译】文档分组：下面开始定义对外公开的数据类型，也就是结构体和枚举
  * @{  【译】类型分组的开始标记，只有生成文档时才用到，不影响编译结果
  */

/** 
  * @brief  NVIC Init Structure definition  【译】功能：说明这个结构体的用途，用来配哪个中断、优先级多少、开不开
  */

typedef struct	// 开始定义结构体：把配置一个中断需要的几项参数打包成一个整体，方便一次传参
{
  uint8_t NVIC_IRQChannel;                    /*!< Specifies the IRQ channel to be enabled or disabled.  【译】中断通道号：选择要开或关哪个中断，取值来自 IRQn_Type 枚举，例如串口 1 的编号
                                                   This parameter can be a value of @ref IRQn_Type  【译】这个参数的取值必须是 IRQn_Type 枚举里的成员，不能随手填一个数字
                                                   (For the complete STM32 Devices IRQ Channels list, please  【译】STM32 全部中断通道的编号清单，请到总头文件 stm32f10x.h 的 IRQn_Type 枚举里查
                                                    refer to stm32f10x.h file) */

  uint8_t NVIC_IRQChannelPreemptionPriority;  /*!< Specifies the pre-emption priority for the IRQ channel  【译】抢占优先级：数值越小越紧急，高抢占优先级的中断能打断正在执行的低抢占优先级中断
                                                   specified in NVIC_IRQChannel. This parameter can be a value  【译】这一项只对上面 NVIC_IRQChannel 选中的那个通道起作用，具体能填多少看下行
                                                   between 0 and 15 as described in the table @ref NVIC_Priority_Table */	// 取值 0 到 15，实际可用几个数由中断优先级分组决定，详见 NVIC_Priority_Table

  uint8_t NVIC_IRQChannelSubPriority;         /*!< Specifies the subpriority level for the IRQ channel specified  【译】子优先级又叫响应优先级：抢占优先级相同时用它排队，数值小的先响应，但它不能打断别人
                                                   in NVIC_IRQChannel. This parameter can be a value  【译】同样只对 NVIC_IRQChannel 选中的通道有效，和抢占优先级一起决定响应先后顺序
                                                   between 0 and 15 as described in the table @ref NVIC_Priority_Table */	// 取值 0 到 15，可用位数同样由分组决定，分组 4 时这一项实际只能填 0

  FunctionalState NVIC_IRQChannelCmd;         /*!< Specifies whether the IRQ channel defined in NVIC_IRQChannel  【译】通道使能状态：填 ENABLE 表示打开这个中断，填 DISABLE 表示关闭它
                                                   will be enabled or disabled.  【译】说明前面选中的那个中断通道最终是要打开还是要关闭
                                                   This parameter can be set either to ENABLE or DISABLE */	// 这个参数只有 ENABLE 和 DISABLE 两种填法，不能填数字，否则参数检查不通过
} NVIC_InitTypeDef;	// 结构体类型定名为 NVIC_InitTypeDef：以后用它可以定义变量，装中断通道和优先级
 
/**
  * @}
  */

/** @defgroup NVIC_Priority_Table  【译】文档分组：下面这张表列出中断优先级分组与可用优先级范围之间的对应关系
  * @{  【译】表格分组的开始标记，只用于组织文档结构，对代码没有任何影响
  */

/**
@code  【译】下面是一段示例表格，文档工具会按等宽字体原样显示，方便对齐查看
 The table below gives the allowed values of the pre-emption priority and subpriority according  【译】下表列出抢占优先级和子优先级的允许取值，前提是先用 NVIC_PriorityGroupConfig 设好分组
 to the Priority Grouping configuration performed by NVIC_PriorityGroupConfig function  【译】表里的范围随分组变化：分组决定抢占优先级占几位、子优先级占几位
  ============================================================================================================================
    NVIC_PriorityGroup   | NVIC_IRQChannelPreemptionPriority | NVIC_IRQChannelSubPriority  | Description  【译】表头：第一列是优先级分组，第二列是抢占优先级范围，第三列是子优先级范围，第四列是说明
  ============================================================================================================================
   NVIC_PriorityGroup_0  |                0                  |            0-15             |   0 bits for pre-emption priority  【译】分组 0：抢占优先级只能填 0，子优先级可填 0 到 15，4 位全部给子优先级
                         |                                   |                             |   4 bits for subpriority  【译】接着上一行：分组 0 时优先级寄存器 4 位全用作子优先级，抢占优先级没有位数
  ----------------------------------------------------------------------------------------------------------------------------
   NVIC_PriorityGroup_1  |                0-1                |            0-7              |   1 bits for pre-emption priority  【译】分组 1：抢占优先级可填 0 到 1，子优先级可填 0 到 7，1 位给抢占
                         |                                   |                             |   3 bits for subpriority  【译】分组 1 时子优先级占 3 位，所以最大只能到 7，再大就写不进寄存器
  ----------------------------------------------------------------------------------------------------------------------------    
   NVIC_PriorityGroup_2  |                0-3                |            0-3              |   2 bits for pre-emption priority  【译】分组 2：抢占优先级和子优先级都可填 0 到 3，两者各占 2 位，是最常用的折中方案
                         |                                   |                             |   2 bits for subpriority  【译】分组 2 时子优先级占 2 位，所以取值上限是 3，超过这个数写不进寄存器
  ----------------------------------------------------------------------------------------------------------------------------    
   NVIC_PriorityGroup_3  |                0-7                |            0-1              |   3 bits for pre-emption priority  【译】分组 3：抢占优先级可填 0 到 7，子优先级只能填 0 或 1，3 位给抢占
                         |                                   |                             |   1 bits for subpriority  【译】分组 3 时子优先级只占 1 位，所以只有 0 和 1 两种选择
  ----------------------------------------------------------------------------------------------------------------------------    
   NVIC_PriorityGroup_4  |                0-15               |            0                |   4 bits for pre-emption priority  【译】分组 4：抢占优先级可填 0 到 15，子优先级只能是 0，4 位全部给抢占优先级
                         |                                   |                             |   0 bits for subpriority  【译】分组 4 时子优先级不占位数，所有中断只靠抢占优先级区分先后
  ============================================================================================================================
@endcode  【译】示例表格到此结束，这只是一个注释标记，不产生任何机器码
*/

/**
  * @}
  */

/** @defgroup MISC_Exported_Constants  【译】文档分组：下面开始定义对外公开的常量，也就是一个一个的宏
  * @{  【译】常量分组的开始标记，方便在帮助文档里折叠显示
  */

/** @defgroup Vector_Table_Base  【译】文档分组：下面是中断向量表基址的宏，向量表既可以放闪存，也可以搬到 RAM
  * @{  【译】分组的开始标记，只影响帮助文档的层次结构，和代码无关
  */

#define NVIC_VectTab_RAM             ((uint32_t)0x20000000)	// 向量表放 RAM 的基址 0x20000000：RAM 可写，所以程序运行中也能改中断入口地址
#define NVIC_VectTab_FLASH           ((uint32_t)0x08000000)	// 向量表放闪存的基址 0x08000000：程序正常从闪存启动时，向量表就在这个地址
#define IS_NVIC_VECTTAB(VECTTAB) (((VECTTAB) == NVIC_VectTab_RAM) || /* 参数合法性检查：判断传入的向量表基址是不是 RAM 或闪存这两个合法值之一 */ \
                                  ((VECTTAB) == NVIC_VectTab_FLASH))	// 上一条宏的后半段：再确认它等于闪存基址，两个条件满足其一就算合法
/**
  * @}
  */

/** @defgroup System_Low_Power 
  * @{
  */

#define NVIC_LP_SEVONPEND            ((uint8_t)0x10)	// 低功耗选项 SEVONPEND：只要有事件挂起就唤醒内核，对应内核寄存器的第 4 位
#define NVIC_LP_SLEEPDEEP            ((uint8_t)0x04)	// 低功耗选项 SLEEPDEEP：置 1 后进入深度睡眠，会走停止或待机模式，对应第 2 位
#define NVIC_LP_SLEEPONEXIT          ((uint8_t)0x02)	// 低功耗选项 SLEEPONEXIT：退出中断后立刻重新睡眠，适合主循环里没事干的程序
#define IS_NVIC_LP(LP) (((LP) == NVIC_LP_SEVONPEND) || /* 参数合法性检查：低功耗模式只能填上面三个选项中的一个，别的值一律报错 */ \
                        ((LP) == NVIC_LP_SLEEPDEEP) || /* 检查的第二项：判断传进来的值是不是那个深度睡眠选项 */ \
                        ((LP) == NVIC_LP_SLEEPONEXIT))	// 检查的第三项：判断是不是退出中断后就进入睡眠的那个选项
/**
  * @}
  */

/** @defgroup Preemption_Priority_Group 
  * @{
  */

#define NVIC_PriorityGroup_0         ((uint32_t)0x700) /*!< 0 bits for pre-emption priority  【译】中断优先级分组 0：写进内核寄存器的值是 0x700，表示 0 位抢占、4 位子优先级
                                                            4 bits for subpriority */	// 分组 0 时 4 位全给子优先级，所以子优先级可以排 0 到 15
#define NVIC_PriorityGroup_1         ((uint32_t)0x600) /*!< 1 bits for pre-emption priority  【译】分组 1：写入值是 0x600，表示 1 位抢占优先级、3 位子优先级
                                                            3 bits for subpriority */	// 分组 1 时子优先级占 3 位，所以取值只能到 7
#define NVIC_PriorityGroup_2         ((uint32_t)0x500) /*!< 2 bits for pre-emption priority  【译】分组 2：写入值是 0x500，抢占和子优先级各占 2 位，两者都只能取 0 到 3
                                                            2 bits for subpriority */	// 分组 2 时子优先级占 2 位，和抢占优先级的位数一样多
#define NVIC_PriorityGroup_3         ((uint32_t)0x400) /*!< 3 bits for pre-emption priority  【译】分组 3：写入值是 0x400，表示 3 位抢占优先级、1 位子优先级
                                                            1 bits for subpriority */	// 分组 3 时子优先级只占 1 位，所以只能取 0 或 1 这两种值
#define NVIC_PriorityGroup_4         ((uint32_t)0x300) /*!< 4 bits for pre-emption priority  【译】分组 4：写入值是 0x300，4 位全给抢占优先级，子优先级固定为 0
                                                            0 bits for subpriority */	// 分组 4 时子优先级没有位数，所有中断只看抢占优先级

#define IS_NVIC_PRIORITY_GROUP(GROUP) (((GROUP) == NVIC_PriorityGroup_0) || /* 参数合法性检查：优先级分组只能是 0 到 4 这五种取值之一 */ \
                                       ((GROUP) == NVIC_PriorityGroup_1) || /* 检查的第二项：判断传入值是否等于分组 1 对应的 0x600 */ \
                                       ((GROUP) == NVIC_PriorityGroup_2) || /* 检查的第三项：判断传入值是否等于分组 2 对应的 0x500 */ \
                                       ((GROUP) == NVIC_PriorityGroup_3) || /* 检查的第四项：判断传入值是否等于分组 3 对应的 0x400 */ \
                                       ((GROUP) == NVIC_PriorityGroup_4))	// 检查的第五项：判断是否等于分组 4 对应的 0x300，五项有一项成立就算合法

#define IS_NVIC_PREEMPTION_PRIORITY(PRIORITY)  ((PRIORITY) < 0x10)	// 检查抢占优先级必须小于 0x10 也就是小于 16，因为最多只有 4 位可以写

#define IS_NVIC_SUB_PRIORITY(PRIORITY)  ((PRIORITY) < 0x10)	// 检查子优先级也必须小于 16，同样受 4 位限制，超过就写不进优先级寄存器

#define IS_NVIC_OFFSET(OFFSET)  ((OFFSET) < 0x000FFFFF)	// 检查向量表偏移量小于 0x000FFFFF，即不超过 1MB 的寻址范围

/**
  * @}
  */

/** @defgroup SysTick_clock_source  【译】文档分组：下面是 SysTick 系统滴答定时器的时钟源选项
  * @{  【译】分组的开始标记，只用于文档组织，不参与编译
  */

#define SysTick_CLKSource_HCLK_Div8    ((uint32_t)0xFFFFFFFB)	// SysTick 时钟源选 HCLK 的 8 分频：这个值把第 2 位清零，计数慢 8 倍，适合长延时
#define SysTick_CLKSource_HCLK         ((uint32_t)0x00000004)	// SysTick 时钟源选 HCLK 本身：把第 2 位置 1，计数最快，做微秒级延时常选它
#define IS_SYSTICK_CLK_SOURCE(SOURCE) (((SOURCE) == SysTick_CLKSource_HCLK) || /* 参数合法性检查：SysTick 时钟源只能填 HCLK 或 HCLK 的 8 分频这两种 */ \
                                       ((SOURCE) == SysTick_CLKSource_HCLK_Div8))	// 上一条宏的后半段：再确认是否等于 8 分频那个值，满足其一就合法
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup MISC_Exported_Macros  【译】文档分组：这里准备放本文件对外公开的宏，实际是空的，没有额外宏定义
  * @{
  */

/**
  * @}
  */

/** @defgroup MISC_Exported_Functions  【译】文档分组：下面列出本文件对外提供的函数，工程里直接调用这些函数即可
  * @{
  */

void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup);	// 设置中断优先级分组：参数填 NVIC_PriorityGroup_0 到 4，决定几位给抢占优先级，整个工程只应调用一次
void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);	// 初始化 NVIC 中断通道：参数传结构体地址，里面装好通道号、抢占优先级、子优先级和使能状态
void NVIC_SetVectorTable(uint32_t NVIC_VectTab, uint32_t Offset);	// 设置中断向量表位置：第一个参数填闪存或 RAM 基址，第二个填偏移量，做 IAP 升级时才用
void NVIC_SystemLPConfig(uint8_t LowPowerMode, FunctionalState NewState);	// 配置内核低功耗行为：第一个参数选 SEVONPEND 等选项，第二个填 ENABLE 或 DISABLE 决定启用与否
void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource);	// 选择 SysTick 时钟源：参数填 HCLK 或 HCLK 的 8 分频，做延时前必须先定好，否则时间不准

#ifdef __cplusplus	// 如果前面判定是 C++ 编译，这里再判断一次，用来配对大括号结束 C++ 的函数名修饰
}
#endif	// C++ 条件编译结束：不是 C++ 编译器时，中间那对大括号会被整个跳过

#endif /* __MISC_H */	// 防重复包含的条件编译到此结束，和文件开头的 #ifndef __MISC_H 配对

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记：版权归 ST 公司 2011 年所有，看到这一行说明本文件读完了
