/**  【译】此行为文档注释的起始标记，说明下面开始一段自动生成的说明文字
  ******************************************************************************  【译】这一行只是装饰用的星号分隔线，没有任何代码含义可以直接忽略
  * @file    stm32f10x_adc.h  【译】文件声明：本文件是标准库中模数转换器的头文件
  * @author  MCD Application Team  【译】作者声明：本文件由官方应用团队负责编写与维护
  * @version V3.5.0  【译】版本声明：本文件属于固件库 3.5.0 版本，是目前最常用的版本
  * @date    11-March-2011  【译】日期声明：本文件的发布时间是 2011 年 3 月 11 日，属于官方版本
  * @brief   This file contains all the functions prototypes for the ADC firmware  【译】简介声明：本文件包含模数转换器固件库全部函数的原型
  *          library.  【译】简介续行：说明这里放的是供用户直接调用的函数原型清单
  ******************************************************************************  【译】星号分隔线仅作装饰，表示文件头的简介段落到此结束
  * @attention  【译】注意事项声明：提醒使用者留意本文件下面的特别提示内容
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释说明：下面用条件编译防止本头文件被重复包含，避免重复定义
#ifndef __STM32F10x_ADC_H	// 判断该宏是否尚未定义，没定义说明是第一次包含本头文件
#define __STM32F10x_ADC_H	// 定义这个宏作为标记，重复包含时会因宏已存在而跳过全部内容

#ifdef __cplusplus	// 如果当前是 C++ 编译器在编译，就进入下面的兼容处理分支
 extern "C" {	// 用 C 语言的链接方式声明，避免 C++ 名称修饰导致链接找不到函数
#endif	// 结束前面 C++ 兼容判断的条件编译，回到普通的 C 语言代码

/* Includes ------------------------------------------------------------------*/	// 注释说明：下面开始引入本文件所依赖的外部头文件
#include "stm32f10x.h"	// 包含芯片总头文件，这样才能使用寄存器定义和基本数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记：把以下内容归入标准外设驱动这个大分组
  * @{  【译】文档分组起始符号，表示该大分组的内容从这一行开始
  */

/** @addtogroup ADC  【译】文档分组标记：把以下内容归入模数转换器这个功能分组
  * @{  【译】模数转换器分组的起始符号，标记该组内容从这里开始
  */

/** @defgroup ADC_Exported_Types  【译】定义导出类型分组，本组存放供用户使用的初始化结构体定义
  * @{  【译】导出类型分组的起始符号，本组内容从这一行开始计算
  */

/**  【译】开始一段文档注释，用来描述下面这个结构体的用途
  * @brief  ADC Init structure definition  【译】简介：这是模数转换器初始化结构体的定义，用来配置转换参数
  */

typedef struct	// 用类型定义开始声明一个结构体，稍后会给它起一个别名
{
  uint32_t ADC_Mode;                      /*!< Configures the ADC to operate in independent or  【译】成员一：工作模式，可选独立模式，也可选两个转换器协同模式
                                               dual mode.  【译】续行：说明该成员的可选值来自工作模式那一组宏定义
                                               This parameter can be a value of @ref ADC_mode */	// 续行：这一条成员说明到此结束，参数用宏名字填写即可

  FunctionalState ADC_ScanConvMode;       /*!< Specifies whether the conversion is performed in  【译】成员二：扫描转换模式，使能后按序列转换多个通道，失能只转一个
                                               Scan (multichannels) or Single (one channel) mode.  【译】续行：说明扫描用于多通道轮流转换，单次模式只转一个通道
                                               This parameter can be set to ENABLE or DISABLE */	// 续行：该成员只能取使能或失能两个值，也就是开启或关闭

  FunctionalState ADC_ContinuousConvMode; /*!< Specifies whether the conversion is performed in  【译】成员三：连续转换模式，使能后一次转换结束立即自动开始下一次
                                               Continuous or Single mode.  【译】续行：连续模式一次启动就一直转换，单次模式则只转一轮就停
                                               This parameter can be set to ENABLE or DISABLE. */	// 续行：该成员取使能为连续转换，取失能为触发一次就停止

  uint32_t ADC_ExternalTrigConv;          /*!< Defines the external trigger used to start the analog  【译】成员四：规则通道的外部触发源，决定用哪个定时器事件启动转换
                                               to digital conversion of regular channels. This parameter  【译】续行：说明这里填的是启动规则通道转换的外部触发信号来源
                                               can be a value of @ref ADC_external_trigger_sources_for_regular_channels_conversion */	// 续行：可选取值见规则通道外部触发源那一组宏定义，按名字填写

  uint32_t ADC_DataAlign;                 /*!< Specifies whether the ADC data alignment is left or right.  【译】成员五：数据对齐方式，决定十二位结果放在寄存器的高位还是低位
                                               This parameter can be a value of @ref ADC_data_align */	// 续行：该参数只有左对齐和右对齐两种取值，见数据对齐分组

  uint8_t ADC_NbrOfChannel;               /*!< Specifies the number of ADC channels that will be converted  【译】成员六：规则组要转换的通道个数，转换顺序由序列器按排位安排
                                               using the sequencer for regular channel group.  【译】续行：通道个数决定序列长度，转换时按排好的顺序逐个进行
                                               This parameter must range from 1 to 16. */	// 续行：该参数取值范围是一到十六，超过十六个通道就无法配置
}ADC_InitTypeDef;	// 结构体声明结束，同时起别名，以后可以直接用这个名字定义变量
/**  【译】开始一段文档注释，用来标记导出类型分组到此结束
  * @}  【译】导出类型分组的结束符号，表示该组内容到这里为止
  */

/** @defgroup ADC_Exported_Constants  【译】定义导出常量分组，本组存放用户传参时要用的全部宏常量
  * @{  【译】导出常量分组的起始符号，本组内容从这一行开始
  */

#define IS_ADC_ALL_PERIPH(PERIPH) (((PERIPH) == ADC1) || /* 宏：判断传入的外设是不是一号、二号或三号模数转换器 */ \
                                   ((PERIPH) == ADC2) || /* 续行：继续用逻辑或列出二号模数转换器也是合法外设 */ \
                                   ((PERIPH) == ADC3))	// 续行：三号模数转换器是最后一个合法外设，判断在此收尾

#define IS_ADC_DMA_PERIPH(PERIPH) (((PERIPH) == ADC1) || /* 宏：判断该外设能否发出直接存储器访问请求，只有一号和三号可以 */ \
                                   ((PERIPH) == ADC3))	// 续行：三号模数转换器同样支持直接存储器访问，判断到此结束

/** @defgroup ADC_mode  【译】定义工作模式分组，用来配置独立工作还是两个转换器协同工作
  * @{  【译】工作模式分组的起始符号，本组取值从这一行开始
  */

#define ADC_Mode_Independent                       ((uint32_t)0x00000000)	// 独立模式：两个转换器各自独立工作互不干扰，是最常用的模式
#define ADC_Mode_RegInjecSimult                    ((uint32_t)0x00010000)	// 规则与注入同时模式：两个转换器的规则组和注入组同时启动转换
#define ADC_Mode_RegSimult_AlterTrig               ((uint32_t)0x00020000)	// 规则同时加交替触发模式：规则组同步转换，注入组由交替触发启动
#define ADC_Mode_InjecSimult_FastInterl            ((uint32_t)0x00030000)	// 注入同时加快速交替模式：注入组同步，规则组快速交替采样
#define ADC_Mode_InjecSimult_SlowInterl            ((uint32_t)0x00040000)	// 注入同时加慢速交替模式：注入组同步，规则组以较慢节奏交替采样
#define ADC_Mode_InjecSimult                       ((uint32_t)0x00050000)	// 注入同时模式：只让两个转换器的注入组同时启动，规则组相互独立
#define ADC_Mode_RegSimult                         ((uint32_t)0x00060000)	// 规则同时模式：两个转换器的规则组同时启动，注入组各自独立
#define ADC_Mode_FastInterl                        ((uint32_t)0x00070000)	// 快速交替模式：两个转换器轮流采样同一通道，等效速度成倍提高
#define ADC_Mode_SlowInterl                        ((uint32_t)0x00080000)	// 慢速交替模式：两个转换器交替采样，间隔更宽以降低相互干扰
#define ADC_Mode_AlterTrig                         ((uint32_t)0x00090000)	// 交替触发模式：一个转换器作主触发源，另一个被交替触发启动转换

#define IS_ADC_MODE(MODE) (((MODE) == ADC_Mode_Independent) || /* 宏：检查工作模式参数是否属于上面列出的十种合法取值之一 */ \
                           ((MODE) == ADC_Mode_RegInjecSimult) || /* 续行：规则与注入同时模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_RegSimult_AlterTrig) || /* 续行：规则同时加交替触发模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_InjecSimult_FastInterl) || /* 续行：注入同时加快速交替模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_InjecSimult_SlowInterl) || /* 续行：注入同时加慢速交替模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_InjecSimult) || /* 续行：注入同时模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_RegSimult) || /* 续行：规则同时模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_FastInterl) || /* 续行：快速交替模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_SlowInterl) || /* 续行：慢速交替模式也是合法的模式取值 */ \
                           ((MODE) == ADC_Mode_AlterTrig))	// 续行：交替触发模式是最后一个合法值，判断在此收尾
/**  【译】开始一段文档注释，用来标记工作模式分组到此结束
  * @}  【译】工作模式分组的结束符号，本组取值到此为止
  */

/** @defgroup ADC_external_trigger_sources_for_regular_channels_conversion  【译】定义规则通道外部触发源分组，决定用什么事件启动规则组转换
  * @{  【译】规则通道触发源分组的起始符号，本组取值从这一行开始
  */

#define ADC_ExternalTrigConv_T1_CC1                ((uint32_t)0x00000000) /*!< For ADC1 and ADC2 */	// 定时器一的捕获比较一事件触发规则转换，只有一号和二号可用
#define ADC_ExternalTrigConv_T1_CC2                ((uint32_t)0x00020000) /*!< For ADC1 and ADC2 */	// 定时器一的捕获比较二事件触发规则转换，用于一号和二号转换器
#define ADC_ExternalTrigConv_T2_CC2                ((uint32_t)0x00060000) /*!< For ADC1 and ADC2 */	// 定时器二的捕获比较二事件触发规则转换，用于一号和二号转换器
#define ADC_ExternalTrigConv_T3_TRGO               ((uint32_t)0x00080000) /*!< For ADC1 and ADC2 */	// 定时器三的触发输出事件触发规则转换，用于一号和二号转换器
#define ADC_ExternalTrigConv_T4_CC4                ((uint32_t)0x000A0000) /*!< For ADC1 and ADC2 */	// 定时器四的捕获比较四事件触发规则转换，用于一号和二号转换器
#define ADC_ExternalTrigConv_Ext_IT11_TIM8_TRGO    ((uint32_t)0x000C0000) /*!< For ADC1 and ADC2 */	// 外部中断线十一或定时器八触发输出作触发源，用于一号和二号

#define ADC_ExternalTrigConv_T1_CC3                ((uint32_t)0x00040000) /*!< For ADC1, ADC2 and ADC3 */	// 定时器一的捕获比较三事件作触发源，三个转换器都可以使用
#define ADC_ExternalTrigConv_None                  ((uint32_t)0x000E0000) /*!< For ADC1, ADC2 and ADC3 */	// 不使用外部触发，只能靠软件置位启动转换，三个转换器都适用

#define ADC_ExternalTrigConv_T3_CC1                ((uint32_t)0x00000000) /*!< For ADC3 only */	// 定时器三的捕获比较一事件作触发源，这一项只有三号转换器可用
#define ADC_ExternalTrigConv_T2_CC3                ((uint32_t)0x00020000) /*!< For ADC3 only */	// 定时器二的捕获比较三事件作触发源，这一项只有三号转换器可用
#define ADC_ExternalTrigConv_T8_CC1                ((uint32_t)0x00060000) /*!< For ADC3 only */	// 定时器八的捕获比较一事件作触发源，这一项只有三号转换器可用
#define ADC_ExternalTrigConv_T8_TRGO               ((uint32_t)0x00080000) /*!< For ADC3 only */	// 定时器八的触发输出事件作触发源，这一项只有三号转换器可用
#define ADC_ExternalTrigConv_T5_CC1                ((uint32_t)0x000A0000) /*!< For ADC3 only */	// 定时器五的捕获比较一事件作触发源，这一项只有三号转换器可用
#define ADC_ExternalTrigConv_T5_CC3                ((uint32_t)0x000C0000) /*!< For ADC3 only */	// 定时器五的捕获比较三事件作触发源，这一项只有三号转换器可用

#define IS_ADC_EXT_TRIG(REGTRIG) (((REGTRIG) == ADC_ExternalTrigConv_T1_CC1) || /* 宏：检查规则组触发源参数是否为下面列出的合法取值 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T1_CC2) || /* 续行：定时器一的捕获比较二也算合法触发源 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T1_CC3) || /* 续行：定时器一的捕获比较三也算合法触发源 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T2_CC2) || /* 续行：定时器二的捕获比较二也算合法触发源 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T3_TRGO) || /* 续行：定时器三的触发输出也算合法触发源 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T4_CC4) || /* 续行：定时器四的捕获比较四也算合法触发源 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_Ext_IT11_TIM8_TRGO) || /* 续行：外部中断线十一或定时器八触发输出也算合法触发源 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_None) || /* 续行：不使用外部触发这个取值同样属于合法范围 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T3_CC1) || /* 续行：定时器三的捕获比较一也是合法值，但只供三号用 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T2_CC3) || /* 续行：定时器二的捕获比较三也是合法值，但只供三号用 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T8_CC1) || /* 续行：定时器八的捕获比较一也是合法值，但只供三号用 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T8_TRGO) || /* 续行：定时器八的触发输出也是合法值，但只供三号用 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T5_CC1) || /* 续行：定时器五的捕获比较一也是合法值，但只供三号用 */ \
                                  ((REGTRIG) == ADC_ExternalTrigConv_T5_CC3))	// 续行：定时器五的捕获比较三是最后一项，判断在此收尾
/**  【译】开始一段文档注释，用来标记规则触发源分组到此结束
  * @}  【译】规则通道外部触发源分组的结束符号，本组取值到此为止
  */

/** @defgroup ADC_data_align  【译】定义数据对齐分组，决定十二位转换结果在寄存器中的排列位置
  * @{  【译】数据对齐分组的起始符号，本组取值从这一行开始
  */

#define ADC_DataAlign_Right                        ((uint32_t)0x00000000)	// 右对齐：十二位结果放在寄存器低位，读出的数值就是原始转换值
#define ADC_DataAlign_Left                         ((uint32_t)0x00000800)	// 左对齐：结果放在寄存器高十二位，低四位补零便于按十六位处理
#define IS_ADC_DATA_ALIGN(ALIGN) (((ALIGN) == ADC_DataAlign_Right) || /* 宏：检查对齐参数只能取右对齐或左对齐这两种取值 */ \
                                  ((ALIGN) == ADC_DataAlign_Left))	// 续行：左对齐是另一个合法取值，判断到此结束
/**  【译】开始一段文档注释，用来标记数据对齐分组到此结束
  * @}  【译】数据对齐分组的结束符号，本组只有两种取值
  */

/** @defgroup ADC_channels  【译】定义通道分组，列出全部可以接模拟信号的输入通道编号
  * @{  【译】通道分组的起始符号，本组取值从这一行开始
  */

#define ADC_Channel_0                               ((uint8_t)0x00)	// 通道 0 对应引脚 PA0，是使用最多的模拟输入通道之一
#define ADC_Channel_1                               ((uint8_t)0x01)	// 通道 1 对应引脚 PA1，可以接入外部模拟信号进行采样
#define ADC_Channel_2                               ((uint8_t)0x02)	// 通道 2 对应引脚 PA2，采样前要把该引脚配置成模拟输入模式
#define ADC_Channel_3                               ((uint8_t)0x03)	// 通道 3 对应引脚 PA3，注意别和其他外设的复用功能冲突
#define ADC_Channel_4                               ((uint8_t)0x04)	// 通道 4 对应引脚 PA4，常用来采集电位器分压后的电压
#define ADC_Channel_5                               ((uint8_t)0x05)	// 通道 5 对应引脚 PA5，输入电压不能超过芯片的供电电压
#define ADC_Channel_6                               ((uint8_t)0x06)	// 通道 6 对应引脚 PA6，可以用来做电池电量的检测输入
#define ADC_Channel_7                               ((uint8_t)0x07)	// 通道 7 对应引脚 PA7，采样前要关闭该引脚的数字输入功能
#define ADC_Channel_8                               ((uint8_t)0x08)	// 通道 8 对应引脚 PB0，是端口 B 上的第一个模拟通道
#define ADC_Channel_9                               ((uint8_t)0x09)	// 通道 9 对应引脚 PB1，使用方法和通道 8 完全一样
#define ADC_Channel_10                              ((uint8_t)0x0A)	// 通道 10 对应引脚 PC0，端口 C 的通道多用于辅助采集
#define ADC_Channel_11                              ((uint8_t)0x0B)	// 通道 11 对应引脚 PC1，可接热敏电阻这类缓慢变化的信号
#define ADC_Channel_12                              ((uint8_t)0x0C)	// 通道 12 对应引脚 PC2，配置步骤与前面各通道完全相同
#define ADC_Channel_13                              ((uint8_t)0x0D)	// 通道 13 对应引脚 PC3，要求速度快时可以选较短的采样时间
#define ADC_Channel_14                              ((uint8_t)0x0E)	// 通道 14 对应引脚 PC4，多用于采集辅助电源的电压值
#define ADC_Channel_15                              ((uint8_t)0x0F)	// 通道 15 对应引脚 PC5，是外部引脚里编号最大的通道
#define ADC_Channel_16                              ((uint8_t)0x10)	// 通道 16 接内部温度传感器，只能测芯片温度且不占用外部引脚
#define ADC_Channel_17                              ((uint8_t)0x11)	// 通道 17 接内部参考电压，可以反算实际供电电压用于校准

#define ADC_Channel_TempSensor                      ((uint8_t)ADC_Channel_16)	// 别名：通道十六就是内部温度传感器，起个别名方便记忆使用
#define ADC_Channel_Vrefint                         ((uint8_t)ADC_Channel_17)	// 别名：通道十七就是内部参考电压，常用来校正电压测量结果

#define IS_ADC_CHANNEL(CHANNEL) (((CHANNEL) == ADC_Channel_0) || ((CHANNEL) == ADC_Channel_1) || /* 宏：检查通道号是否落在零到十七这个合法范围之内 */ \
                                 ((CHANNEL) == ADC_Channel_2) || ((CHANNEL) == ADC_Channel_3) || /* 续行：通道二和通道三都在合法范围之内 */ \
                                 ((CHANNEL) == ADC_Channel_4) || ((CHANNEL) == ADC_Channel_5) || /* 续行：通道四和通道五也属于合法通道 */ \
                                 ((CHANNEL) == ADC_Channel_6) || ((CHANNEL) == ADC_Channel_7) || /* 续行：通道六和通道七也属于合法通道 */ \
                                 ((CHANNEL) == ADC_Channel_8) || ((CHANNEL) == ADC_Channel_9) || /* 续行：通道八和通道九也属于合法通道 */ \
                                 ((CHANNEL) == ADC_Channel_10) || ((CHANNEL) == ADC_Channel_11) || /* 续行：通道十和通道十一也属于合法通道 */ \
                                 ((CHANNEL) == ADC_Channel_12) || ((CHANNEL) == ADC_Channel_13) || /* 续行：通道十二和通道十三也属于合法通道 */ \
                                 ((CHANNEL) == ADC_Channel_14) || ((CHANNEL) == ADC_Channel_15) || /* 续行：通道十四和通道十五也属于合法通道 */ \
                                 ((CHANNEL) == ADC_Channel_16) || ((CHANNEL) == ADC_Channel_17))	// 续行：通道十六和通道十七是最后两项，判断收尾
/**  【译】开始一段文档注释，用来标记通道分组到此结束
  * @}  【译】通道分组的结束符号，本组取值到此为止
  */

/** @defgroup ADC_sampling_time  【译】定义采样时间分组，决定采样保持电路给电容充电的时长
  * @{  【译】采样时间分组的起始符号，本组取值从这一行开始
  */

#define ADC_SampleTime_1Cycles5                    ((uint8_t)0x00)	// 采样 1.5 个周期，速度最快但要求信号源内阻很小
#define ADC_SampleTime_7Cycles5                    ((uint8_t)0x01)	// 采样 7.5 个周期，适合内阻较小的信号源使用
#define ADC_SampleTime_13Cycles5                   ((uint8_t)0x02)	// 采样 13.5 个周期，是速度与精度折中的常用档位
#define ADC_SampleTime_28Cycles5                   ((uint8_t)0x03)	// 采样 28.5 个周期，适合内阻稍大的信号源
#define ADC_SampleTime_41Cycles5                   ((uint8_t)0x04)	// 采样 41.5 个周期，采样更充分，读数也更稳定
#define ADC_SampleTime_55Cycles5                   ((uint8_t)0x05)	// 采样 55.5 个周期，适合内阻较大的信号源
#define ADC_SampleTime_71Cycles5                   ((uint8_t)0x06)	// 采样 71.5 个周期，用于对精度要求较高的场合
#define ADC_SampleTime_239Cycles5                  ((uint8_t)0x07)	// 采样 239.5 个周期，最慢但最准，适合高内阻信号
#define IS_ADC_SAMPLE_TIME(TIME) (((TIME) == ADC_SampleTime_1Cycles5) || /* 宏：检查采样时间参数是不是八种合法档位之一 */ \
                                  ((TIME) == ADC_SampleTime_7Cycles5) || /* 续行：7.5 个周期这个档位也是合法取值 */ \
                                  ((TIME) == ADC_SampleTime_13Cycles5) || /* 续行：13.5 个周期这个档位也是合法取值 */ \
                                  ((TIME) == ADC_SampleTime_28Cycles5) || /* 续行：28.5 个周期这个档位也是合法取值 */ \
                                  ((TIME) == ADC_SampleTime_41Cycles5) || /* 续行：41.5 个周期这个档位也是合法取值 */ \
                                  ((TIME) == ADC_SampleTime_55Cycles5) || /* 续行：55.5 个周期这个档位也是合法取值 */ \
                                  ((TIME) == ADC_SampleTime_71Cycles5) || /* 续行：71.5 个周期这个档位也是合法取值 */ \
                                  ((TIME) == ADC_SampleTime_239Cycles5))	// 续行：239.5 个周期是最后一项，判断在此收尾
/**  【译】开始一段文档注释，用来标记采样时间分组到此结束
  * @}  【译】采样时间分组的结束符号，本组只有八个档位
  */

/** @defgroup ADC_external_trigger_sources_for_injected_channels_conversion  【译】定义注入通道外部触发源分组，注入组可以被事件立即触发
  * @{  【译】注入通道触发源分组的起始符号，本组取值从这一行开始
  */

#define ADC_ExternalTrigInjecConv_T2_TRGO           ((uint32_t)0x00002000) /*!< For ADC1 and ADC2 */	// 定时器二的触发输出触发注入组转换，用于一号和二号转换器
#define ADC_ExternalTrigInjecConv_T2_CC1            ((uint32_t)0x00003000) /*!< For ADC1 and ADC2 */	// 定时器二的捕获比较一事件触发注入组，用于一号和二号转换器
#define ADC_ExternalTrigInjecConv_T3_CC4            ((uint32_t)0x00004000) /*!< For ADC1 and ADC2 */	// 定时器三的捕获比较四事件触发注入组，用于一号和二号转换器
#define ADC_ExternalTrigInjecConv_T4_TRGO           ((uint32_t)0x00005000) /*!< For ADC1 and ADC2 */	// 定时器四的触发输出触发注入组转换，用于一号和二号转换器
#define ADC_ExternalTrigInjecConv_Ext_IT15_TIM8_CC4 ((uint32_t)0x00006000) /*!< For ADC1 and ADC2 */	// 外部中断线十五或定时器八捕获比较四触发注入组，用于一号二号

#define ADC_ExternalTrigInjecConv_T1_TRGO           ((uint32_t)0x00000000) /*!< For ADC1, ADC2 and ADC3 */	// 定时器一的触发输出触发注入组转换，三个转换器都能使用
#define ADC_ExternalTrigInjecConv_T1_CC4            ((uint32_t)0x00001000) /*!< For ADC1, ADC2 and ADC3 */	// 定时器一的捕获比较四事件触发注入组，三个转换器都能使用
#define ADC_ExternalTrigInjecConv_None              ((uint32_t)0x00007000) /*!< For ADC1, ADC2 and ADC3 */	// 不使用外部触发，注入组只能靠软件启动，三个转换器都适用

#define ADC_ExternalTrigInjecConv_T4_CC3            ((uint32_t)0x00002000) /*!< For ADC3 only */	// 定时器四的捕获比较三事件触发注入组，只有三号转换器可用
#define ADC_ExternalTrigInjecConv_T8_CC2            ((uint32_t)0x00003000) /*!< For ADC3 only */	// 定时器八的捕获比较二事件触发注入组，只有三号转换器可用
#define ADC_ExternalTrigInjecConv_T8_CC4            ((uint32_t)0x00004000) /*!< For ADC3 only */	// 定时器八的捕获比较四事件触发注入组，只有三号转换器可用
#define ADC_ExternalTrigInjecConv_T5_TRGO           ((uint32_t)0x00005000) /*!< For ADC3 only */	// 定时器五的触发输出触发注入组转换，只有三号转换器可用
#define ADC_ExternalTrigInjecConv_T5_CC4            ((uint32_t)0x00006000) /*!< For ADC3 only */	// 定时器五的捕获比较四事件触发注入组，只有三号转换器可用

#define IS_ADC_EXT_INJEC_TRIG(INJTRIG) (((INJTRIG) == ADC_ExternalTrigInjecConv_T1_TRGO) || /* 宏：检查注入组触发源参数是否属于合法取值 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T1_CC4) || /* 续行：定时器一的捕获比较四也算合法注入触发源 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T2_TRGO) || /* 续行：定时器二的触发输出也算合法注入触发源 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T2_CC1) || /* 续行：定时器二的捕获比较一也算合法注入触发源 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T3_CC4) || /* 续行：定时器三的捕获比较四也算合法注入触发源 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T4_TRGO) || /* 续行：定时器四的触发输出也算合法注入触发源 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_Ext_IT15_TIM8_CC4) || /* 续行：外部中断线十五或定时器八捕获比较四也算合法 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_None) || /* 续行：不使用外部触发这个取值同样属于合法范围 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T4_CC3) || /* 续行：定时器四的捕获比较三也是合法值，只供三号用 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T8_CC2) || /* 续行：定时器八的捕获比较二也是合法值，只供三号用 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T8_CC4) || /* 续行：定时器八的捕获比较四也是合法值，只供三号用 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T5_TRGO) || /* 续行：定时器五的触发输出也是合法值，只供三号用 */ \
                                        ((INJTRIG) == ADC_ExternalTrigInjecConv_T5_CC4))	// 续行：定时器五的捕获比较四是最后一项，判断收尾
/**  【译】开始一段文档注释，用来标记注入触发源分组到此结束
  * @}  【译】注入通道触发源分组的结束符号，本组取值到此为止
  */

/** @defgroup ADC_injected_channel_selection  【译】定义注入通道选择分组，注入组最多四路且可以单独排序
  * @{  【译】注入通道选择分组的起始符号，本组取值从这一行开始
  */

#define ADC_InjectedChannel_1                       ((uint8_t)0x14)	// 注入组第一个通道，偏移量 0x14 是注入序列专用的寄存器位置
#define ADC_InjectedChannel_2                       ((uint8_t)0x18)	// 注入组第二个通道，偏移量 0x18 对应注入数据寄存器的位置
#define ADC_InjectedChannel_3                       ((uint8_t)0x1C)	// 注入组第三个通道，偏移量 0x1C 对应注入数据寄存器位置
#define ADC_InjectedChannel_4                       ((uint8_t)0x20)	// 注入组第四个通道，偏移量 0x20 对应注入数据寄存器位置
#define IS_ADC_INJECTED_CHANNEL(CHANNEL) (((CHANNEL) == ADC_InjectedChannel_1) || /* 宏：检查注入通道参数是否在四个注入通道之内 */ \
                                          ((CHANNEL) == ADC_InjectedChannel_2) || /* 续行：注入组第二个通道也是合法取值 */ \
                                          ((CHANNEL) == ADC_InjectedChannel_3) || /* 续行：注入组第三个通道也是合法取值 */ \
                                          ((CHANNEL) == ADC_InjectedChannel_4))	// 续行：注入组第四个通道是最后一个合法值，判断收尾
/**  【译】开始一段文档注释，用来标记注入通道分组到此结束
  * @}  【译】注入通道选择分组的结束符号，本组只有四个取值
  */

/** @defgroup ADC_analog_watchdog_selection  【译】定义模拟看门狗分组，电压越限时可以自动产生中断报警
  * @{  【译】模拟看门狗分组的起始符号，本组取值从这一行开始
  */

#define ADC_AnalogWatchdog_SingleRegEnable         ((uint32_t)0x00800200)	// 只监视规则组中指定的一个通道，电压越限就置位报警标志
#define ADC_AnalogWatchdog_SingleInjecEnable       ((uint32_t)0x00400200)	// 只监视注入组中指定的一个通道，电压越限就置位报警标志
#define ADC_AnalogWatchdog_SingleRegOrInjecEnable  ((uint32_t)0x00C00200)	// 规则组或注入组中任一被选通道越限，都会触发报警
#define ADC_AnalogWatchdog_AllRegEnable            ((uint32_t)0x00800000)	// 监视规则组全部通道，其中任一通道越限都会报警
#define ADC_AnalogWatchdog_AllInjecEnable          ((uint32_t)0x00400000)	// 监视注入组全部通道，其中任一通道越限都会报警
#define ADC_AnalogWatchdog_AllRegAllInjecEnable    ((uint32_t)0x00C00000)	// 规则组和注入组全部通道都监视，任何越限都会报警
#define ADC_AnalogWatchdog_None                    ((uint32_t)0x00000000)	// 关闭模拟看门狗，不再对任何通道做越限监视

#define IS_ADC_ANALOG_WATCHDOG(WATCHDOG) (((WATCHDOG) == ADC_AnalogWatchdog_SingleRegEnable) || /* 宏：检查模拟看门狗模式参数是否属于合法取值 */ \
                                          ((WATCHDOG) == ADC_AnalogWatchdog_SingleInjecEnable) || /* 续行：只监视注入组单个通道也算合法模式 */ \
                                          ((WATCHDOG) == ADC_AnalogWatchdog_SingleRegOrInjecEnable) || /* 续行：规则组或注入组单通道越限报警也算合法模式 */ \
                                          ((WATCHDOG) == ADC_AnalogWatchdog_AllRegEnable) || /* 续行：监视全部规则通道也算合法模式 */ \
                                          ((WATCHDOG) == ADC_AnalogWatchdog_AllInjecEnable) || /* 续行：监视全部注入通道也算合法模式 */ \
                                          ((WATCHDOG) == ADC_AnalogWatchdog_AllRegAllInjecEnable) || /* 续行：全部通道都监视也算合法模式 */ \
                                          ((WATCHDOG) == ADC_AnalogWatchdog_None))	// 续行：关闭看门狗是最后一个合法取值，判断收尾
/**  【译】开始一段文档注释，用来标记模拟看门狗分组到此结束
  * @}  【译】模拟看门狗分组的结束符号，本组取值到此为止
  */

/** @defgroup ADC_interrupts_definition  【译】定义中断源分组，列出模数转换器能够产生的三种中断
  * @{  【译】中断源分组的起始符号，本组取值从这一行开始
  */

#define ADC_IT_EOC                                 ((uint16_t)0x0220)	// 规则组转换结束中断，最常用，转换完成就通知程序取结果
#define ADC_IT_AWD                                 ((uint16_t)0x0140)	// 模拟看门狗越限中断，被测电压超出设定阈值时触发
#define ADC_IT_JEOC                                ((uint16_t)0x0480)	// 注入组转换结束中断，注入组采样完成就进入中断服务函数

#define IS_ADC_IT(IT) ((((IT) & (uint16_t)0xF81F) == 0x00) && ((IT) != 0x00))	// 宏：检查中断参数非零且没有占用保留位，防止传错数值

#define IS_ADC_GET_IT(IT) (((IT) == ADC_IT_EOC) || ((IT) == ADC_IT_AWD) || /* 宏：检查查询中断状态时传入的参数是不是合法中断源 */ \
                           ((IT) == ADC_IT_JEOC))	// 续行：看门狗中断和注入组结束中断也是合法查询参数
/**  【译】开始一段文档注释，用来标记中断源分组到此结束
  * @}  【译】中断源分组的结束符号，本组只有三种中断
  */

/** @defgroup ADC_flags_definition  【译】定义标志位分组，读取状态寄存器时用来判断事件是否发生
  * @{  【译】标志位分组的起始符号，本组取值从这一行开始
  */

#define ADC_FLAG_AWD                               ((uint8_t)0x01)	// 模拟看门狗越限标志，置位说明电压已经超出设定阈值
#define ADC_FLAG_EOC                               ((uint8_t)0x02)	// 规则组转换结束标志，置位说明可以读取转换结果了
#define ADC_FLAG_JEOC                              ((uint8_t)0x04)	// 注入组转换结束标志，置位说明注入组结果已经准备好
#define ADC_FLAG_JSTRT                             ((uint8_t)0x08)	// 注入组启动标志，置位表示注入转换已经被软件启动过
#define ADC_FLAG_STRT                              ((uint8_t)0x10)	// 规则组启动标志，置位表示规则转换已经开始进行
#define IS_ADC_CLEAR_FLAG(FLAG) ((((FLAG) & (uint8_t)0xE0) == 0x00) && ((FLAG) != 0x00))	// 宏：检查清除标志的参数非零且未用保留位，避免误清别的位
#define IS_ADC_GET_FLAG(FLAG) (((FLAG) == ADC_FLAG_AWD) || ((FLAG) == ADC_FLAG_EOC) || /* 宏：检查读取标志的参数是否为已定义的五个标志之一 */ \
                               ((FLAG) == ADC_FLAG_JEOC) || ((FLAG)== ADC_FLAG_JSTRT) || /* 续行：注入组结束标志与注入组启动标志也是合法查询参数 */ \
                               ((FLAG) == ADC_FLAG_STRT))	// 续行：规则组启动标志是最后一个，判断到此结束
/**  【译】开始一段文档注释，用来标记标志位分组到此结束
  * @}  【译】标志位分组的结束符号，本组共有五个标志
  */

/** @defgroup ADC_thresholds  【译】定义阈值分组，也就是模拟看门狗用来比较的上下限数值
  * @{  【译】阈值分组的起始符号，本组取值从这一行开始
  */

#define IS_ADC_THRESHOLD(THRESHOLD) ((THRESHOLD) <= 0xFFF)	// 宏：阈值不能超过 0xFFF，也就是十二位满量程四千零九十五

/**  【译】开始一段文档注释，用来标记阈值分组到此结束
  * @}  【译】阈值分组的结束符号，本组只接受十二位以内的数值
  */

/** @defgroup ADC_injected_offset  【译】定义注入组偏移分组，给注入通道的结果减去一个固定偏移量
  * @{  【译】注入偏移分组的起始符号，本组取值从这一行开始
  */

#define IS_ADC_OFFSET(OFFSET) ((OFFSET) <= 0xFFF)	// 宏：偏移量不能超过 0xFFF，否则会溢出十二位结果

/**  【译】开始一段文档注释，用来标记注入偏移分组到此结束
  * @}  【译】注入偏移分组的结束符号，本组数值同样限十二位以内
  */

/** @defgroup ADC_injected_length  【译】定义注入组长度分组，指定一次转换几个注入通道
  * @{  【译】注入长度分组的起始符号，本组取值从这一行开始
  */

#define IS_ADC_INJECTED_LENGTH(LENGTH) (((LENGTH) >= 0x1) && ((LENGTH) <= 0x4))	// 宏：注入通道个数只能在一到四之间，因为最多四路

/**  【译】开始一段文档注释，用来标记注入长度分组到此结束
  * @}  【译】注入长度分组的结束符号，本组只有四个取值
  */

/** @defgroup ADC_injected_rank  【译】定义注入组排序分组，指定通道在注入序列中的先后次序
  * @{  【译】注入排序分组的起始符号，本组取值从这一行开始
  */

#define IS_ADC_INJECTED_RANK(RANK) (((RANK) >= 0x1) && ((RANK) <= 0x4))	// 宏：注入通道排序号只能在一到四之间，并且从一开始计

/**  【译】开始一段文档注释，用来标记注入排序分组到此结束
  * @}  【译】注入排序分组的结束符号，本组只有四个名次
  */ 


/** @defgroup ADC_regular_length  【译】定义规则组长度分组，指定一次序列转换几个规则通道
  * @{  【译】规则长度分组的起始符号，本组取值从这一行开始
  */

#define IS_ADC_REGULAR_LENGTH(LENGTH) (((LENGTH) >= 0x1) && ((LENGTH) <= 0x10))	// 宏：规则通道个数只能在一到十六之间，最多十六路
/**  【译】开始一段文档注释，用来标记规则长度分组到此结束
  * @}  【译】规则长度分组的结束符号，本组上限是十六
  */

/** @defgroup ADC_regular_rank  【译】定义规则组排序分组，指定通道在规则序列中的先后顺序
  * @{  【译】规则排序分组的起始符号，本组取值从这一行开始
  */

#define IS_ADC_REGULAR_RANK(RANK) (((RANK) >= 0x1) && ((RANK) <= 0x10))	// 宏：规则通道排序号只能在一到十六之间，并且从一开始计

/**  【译】开始一段文档注释，用来标记规则排序分组到此结束
  * @}  【译】规则排序分组的结束符号，本组上限是十六
  */

/** @defgroup ADC_regular_discontinuous_mode_number  【译】开始定义 ADC 模数转换器常规组间断转换数量这一参数分组，供文档归类
  * @{  【译】该标记表示下面这组定义正式开始，注释工具据此识别分组范围
  */

#define IS_ADC_REGULAR_DISC_NUMBER(NUMBER) (((NUMBER) >= 0x1) && ((NUMBER) <= 0x8))	// 宏定义做参数合法性检查，判断间断转换数量是否落在 1 到 8 之间

/**
  * @}  【译】该标记表示上面这组参数定义到此结束，后面的内容不再属于本组
  */

/**
  * @}  【译】结束上一个参数大组，前面所有枚举值与宏定义都归入这个大组
  */

/** @defgroup ADC_Exported_Macros  【译】开始定义 ADC 模数转换器对外导出的宏定义分组，用户工程可直接使用
  * @{  【译】该标记表示导出宏定义分组正式开始，注释工具据此归类这些宏
  */

/**
  * @}
  */

/** @defgroup ADC_Exported_Functions  【译】开始定义 ADC 模数转换器对外导出的函数声明分组，即全部库函数列表
  * @{  【译】该标记表示导出函数分组正式开始，下面都是能在工程里直接调用的函数
  */

void ADC_DeInit(ADC_TypeDef* ADCx);	// 函数 ADC_DeInit：把指定 ADC 模数转换器的寄存器全部恢复为复位默认值，参数取 ADC1 或 ADC2 或 ADC3
void ADC_Init(ADC_TypeDef* ADCx, ADC_InitTypeDef* ADC_InitStruct);	// 函数 ADC_Init：按结构体里的参数初始化指定 ADC 模数转换器，含工作模式与触发方式
void ADC_StructInit(ADC_InitTypeDef* ADC_InitStruct);	// 函数 ADC_StructInit：为初始化结构体的各个成员填入默认值，防止未赋值时出现乱码
void ADC_Cmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_Cmd：使能或关闭指定 ADC 模数转换器，第二个参数取 ENABLE 或 DISABLE
void ADC_DMACmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_DMACmd：使能或关闭 ADC 的 DMA 直接存储器访问请求，转换完自动搬运数据
void ADC_ITConfig(ADC_TypeDef* ADCx, uint16_t ADC_IT, FunctionalState NewState);	// 函数 ADC_ITConfig：使能或关闭指定 ADC 的中断，第二个参数选择中断源，最终由 NVIC 响应
void ADC_ResetCalibration(ADC_TypeDef* ADCx);	// 函数 ADC_ResetCalibration：启动 ADC 复位校准，上电后必须先做这一步再做自校准
FlagStatus ADC_GetResetCalibrationStatus(ADC_TypeDef* ADCx);	// 函数 ADC_GetResetCalibrationStatus：查询复位校准是否完成，返回 SET 表示已完成
void ADC_StartCalibration(ADC_TypeDef* ADCx);	// 函数 ADC_StartCalibration：启动 ADC 自校准，消除内部电容误差以提高测量精度
FlagStatus ADC_GetCalibrationStatus(ADC_TypeDef* ADCx);	// 函数 ADC_GetCalibrationStatus：查询自校准是否结束，返回 SET 表示校准已经完成
void ADC_SoftwareStartConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_SoftwareStartConvCmd：使能或关闭软件触发常规转换，不用外部触发源
FlagStatus ADC_GetSoftwareStartConvStatus(ADC_TypeDef* ADCx);	// 函数 ADC_GetSoftwareStartConvStatus：查询软件启动转换标志，返回 SET 表示已启动
void ADC_DiscModeChannelCountConfig(ADC_TypeDef* ADCx, uint8_t Number);	// 函数 ADC_DiscModeChannelCountConfig：设置间断模式下每次转换的通道个数，取值 1 到 8
void ADC_DiscModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_DiscModeCmd：使能或关闭常规组间断转换模式，一次触发只转换其中一部分通道
void ADC_RegularChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime);	// 函数 ADC_RegularChannelConfig：配置规则通道的转换顺序与采样时间，第三个参数是第几个转换
void ADC_ExternalTrigConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_ExternalTrigConvCmd：使能或关闭常规转换的外部触发，例如让定时器来触发
uint16_t ADC_GetConversionValue(ADC_TypeDef* ADCx);	// 函数 ADC_GetConversionValue：读取常规通道最近一次的转换结果，数值范围 0 到 4095
uint32_t ADC_GetDualModeConversionValue(void);	// 函数 ADC_GetDualModeConversionValue：读取双 ADC 模式下两个转换器合并成的 32 位结果
void ADC_AutoInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_AutoInjectedConvCmd：使能或关闭注入组自动转换，常规组结束后自动转换注入组
void ADC_InjectedDiscModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_InjectedDiscModeCmd：使能或关闭注入组间断转换模式，用于分批转换注入通道
void ADC_ExternalTrigInjectedConvConfig(ADC_TypeDef* ADCx, uint32_t ADC_ExternalTrigInjecConv);	// 函数 ADC_ExternalTrigInjectedConvConfig：选择注入组的外部触发源，如定时器比较事件
void ADC_ExternalTrigInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_ExternalTrigInjectedConvCmd：使能或关闭注入组外部触发，关闭时只能用软件启动
void ADC_SoftwareStartInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState);	// 函数 ADC_SoftwareStartInjectedConvCmd：使能或关闭软件触发注入组转换，触发后立即开始采样
FlagStatus ADC_GetSoftwareStartInjectedConvCmdStatus(ADC_TypeDef* ADCx);	// 函数 ADC_GetSoftwareStartInjectedConvCmdStatus：查询注入组软件启动标志，返回 SET 表示已触发
void ADC_InjectedChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime);	// 函数 ADC_InjectedChannelConfig：配置注入通道的转换顺序与采样时间，第三个参数是顺序号
void ADC_InjectedSequencerLengthConfig(ADC_TypeDef* ADCx, uint8_t Length);	// 函数 ADC_InjectedSequencerLengthConfig：设置注入组序列长度，即一次连续转换几个注入通道
void ADC_SetInjectedOffset(ADC_TypeDef* ADCx, uint8_t ADC_InjectedChannel, uint16_t Offset);	// 函数 ADC_SetInjectedOffset：设置注入通道转换结果要减去的偏移量，用于把测量曲线上下平移
uint16_t ADC_GetInjectedConversionValue(ADC_TypeDef* ADCx, uint8_t ADC_InjectedChannel);	// 函数 ADC_GetInjectedConversionValue：读取指定注入通道的转换结果，参数指明是第几个通道
void ADC_AnalogWatchdogCmd(ADC_TypeDef* ADCx, uint32_t ADC_AnalogWatchdog);	// 函数 ADC_AnalogWatchdogCmd：使能或关闭模拟看门狗，电压越界时自动产生中断报警
void ADC_AnalogWatchdogThresholdsConfig(ADC_TypeDef* ADCx, uint16_t HighThreshold, uint16_t LowThreshold);	// 函数 ADC_AnalogWatchdogThresholdsConfig：设置模拟看门狗的高阈值与低阈值，超出范围就报警
void ADC_AnalogWatchdogSingleChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel);	// 函数 ADC_AnalogWatchdogSingleChannelConfig：指定只看某一个通道，把它当作看门狗的监视对象
void ADC_TempSensorVrefintCmd(FunctionalState NewState);	// 函数 ADC_TempSensorVrefintCmd：使能或关闭芯片内部的温度传感器与参考电压通道
FlagStatus ADC_GetFlagStatus(ADC_TypeDef* ADCx, uint8_t ADC_FLAG);	// 函数 ADC_GetFlagStatus：查询 ADC 的某个标志位，第二个参数选择要查的是哪个标志
void ADC_ClearFlag(ADC_TypeDef* ADCx, uint8_t ADC_FLAG);	// 函数 ADC_ClearFlag：清除指定的 ADC 标志位，常用于清掉转换结束标志以便下次判断
ITStatus ADC_GetITStatus(ADC_TypeDef* ADCx, uint16_t ADC_IT);	// 函数 ADC_GetITStatus：查询 ADC 中断是否发生，返回 SET 表示该中断已经触发
void ADC_ClearITPendingBit(ADC_TypeDef* ADCx, uint16_t ADC_IT);	// 函数 ADC_ClearITPendingBit：清除 ADC 中断挂起位，中断服务函数里处理完必须调用

#ifdef __cplusplus	// 条件编译判断当前是否用 C++ 编译器，若是则按 C++ 的规则来链接下面的函数
}	// 这一行告诉编译器下面的函数按 C 语言方式命名，防止 C++ 改写函数名导致链接失败
#endif	// 结束上面的条件编译块，与前面那行条件判断配对，普通 C 编译器不会看到它

#endif /*__STM32F10x_ADC_H */	// 结束整个头文件的防重复包含判断，其中宏名是本文件专用的包含标志

/**
  * @}  【译】该标记结束导出函数分组，本文件所有函数声明都归入这个分组里
  */

/**
  * @}  【译】该标记结束上一级大分组，把前面的导出函数与导出宏定义一起收拢
  */

/**
  * @}  【译】该标记结束最外层的 ADC 总分组，整个头文件的内容到此全部归档
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权声明行，说明本文件版权归 ST 公司所有，2011 年发布的文件到此结束
