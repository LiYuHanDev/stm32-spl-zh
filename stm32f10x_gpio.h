/**
  ******************************************************************************
  * @file    stm32f10x_gpio.h  【译】文件标识：本文件是 GPIO 通用输入输出口的头文件，只放声明不放实现
  * @author  MCD Application Team  【译】作者：MCD 应用团队，也就是 ST 公司负责编写标准外设库的部门
  * @version V3.5.0  【译】版本：V3.5.0，这是 STM32F10x 标准外设库的最终稳定版本
  * @date    11-March-2011  【译】日期：2011 年 3 月 11 日，本版标准外设库的正式发布日期
  * @brief   This file contains all the functions prototypes for the GPIO  【译】功能：本文件声明 GPIO 固件库的全部函数原型，用户调用前先看这里的接口
  *          firmware library.  【译】续上句：这里的固件库指 GPIO 外设驱动库，即标准外设库中负责引脚的部分
  ******************************************************************************
  * @attention  【译】注意：下面几段是 ST 公司的法律免责条款，属于文档元信息
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权标识：版权归 2011 年 ST 微电子公司所有，属文档元信息
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/	// 防止重复包含的说明：同一头文件被多处引入时，靠下面的宏保证只展开一次
#ifndef __STM32F10x_GPIO_H	// 条件编译：如果本头文件的保护宏还没被定义过，才继续展开后面的内容
#define __STM32F10x_GPIO_H	// 定义保护宏，标记本文件已被包含；下次再引入时条件不成立，直接跳过

#ifdef __cplusplus	// 如果是 C++ 编译器在编译本文件，就进入下面的 C 链接声明区
 extern "C" {	// 按 C 语言方式链接：告诉 C++ 编译器不要改编函数名，否则链接找不到函数
#endif	// 结束上面的 C++ 判断；用纯 C 编译器时，这两行之间的内容被跳过

/* Includes ------------------------------------------------------------------*/	// 包含区：下面引入本文件所依赖的其他头文件
#include "stm32f10x.h"	// 引入标准外设库总头文件：里面有全部寄存器定义、数据类型和 GPIO 寄存器结构

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始：本文件归入 STM32F10x 标准外设驱动这一组
  * @{
  */

/** @addtogroup GPIO  【译】文档分组：以下内容是 GPIO 通用输入输出口的类型定义
  * @{
  */

/** @defgroup GPIO_Exported_Types  【译】子分组：GPIO 对外公开的类型，含速度、模式枚举与初始化结构体
  * @{
  */

#define IS_GPIO_ALL_PERIPH(PERIPH) (((PERIPH) == GPIOA) || /* 参数合法性检查：确认传入的端口是 GPIOA 到 GPIOG 之一，防止写错端口名 */ \
                                    ((PERIPH) == GPIOB) || \
                                    ((PERIPH) == GPIOC) || \
                                    ((PERIPH) == GPIOD) || \
                                    ((PERIPH) == GPIOE) || \
                                    ((PERIPH) == GPIOF) || \
                                    ((PERIPH) == GPIOG))
                                     
/** 
  * @brief  Output Maximum frequency selection  【译】功能说明：输出最大频率选择，决定引脚电平翻转的快慢，速度越高干扰越大
  */

typedef enum	// 定义速度枚举类型：给引脚配置结构体提供三个可选的输出速度档位
{ 
  GPIO_Speed_10MHz = 1,	// 10 兆赫兹：最低档速度，边沿较缓、干扰小，适合按键和低速信号
  GPIO_Speed_2MHz,	// 2 兆赫兹：中档速度，没写数值就自动取上一项加一，实际值为 2
  GPIO_Speed_50MHz	// 50 兆赫兹：最高档速度，用于 SPI 等高速信号，代价是噪声和功耗更大
}GPIOSpeed_TypeDef;	// 枚举类型定名 GPIOSpeed_TypeDef，结构体成员 GPIO_Speed 就用它声明
#define IS_GPIO_SPEED(SPEED) (((SPEED) == GPIO_Speed_10MHz) || ((SPEED) == GPIO_Speed_2MHz) || /* 参数合法性检查：确认速度只能是 10M、2M、50M 三种之一，写错会在断言处报错 */ \
                              ((SPEED) == GPIO_Speed_50MHz))

/** 
  * @brief  Configuration Mode enumeration  【译】功能说明：配置模式枚举，列出引脚可选的输入与输出工作方式
  */

typedef enum	// 定义模式枚举类型：每种模式对应寄存器中的一组位，决定引脚如何工作
{ GPIO_Mode_AIN = 0x0,	// 模拟输入：关闭数字功能，引脚直接送 ADC 模数转换器采样模拟电压
  GPIO_Mode_IN_FLOATING = 0x04,	// 浮空输入：引脚不接上下拉电阻，电平完全由外部电路决定
  GPIO_Mode_IPD = 0x28,	// 下拉输入：引脚内部接下拉电阻，悬空时读到低电平，常用于按键接地检测
  GPIO_Mode_IPU = 0x48,	// 上拉输入：引脚内部接上拉电阻，悬空时读到高电平，按键按下时变低
  GPIO_Mode_Out_OD = 0x14,	// 开漏输出：只能拉低不能主动拉高，高电平要靠外部上拉，常用于 I2C 总线
  GPIO_Mode_Out_PP = 0x10,	// 推挽输出：内部上下管轮流导通，高低电平均能输出，驱动 LED 最常用
  GPIO_Mode_AF_OD = 0x1C,	// 复用开漏：引脚交给片上外设控制且为开漏，用于 I2C 这类外设引脚
  GPIO_Mode_AF_PP = 0x18	// 复用推挽：引脚交给片上外设控制且为推挽，串口和 SPI 的引脚多用它
}GPIOMode_TypeDef;	// 枚举类型定名 GPIOMode_TypeDef，配置引脚模式时使用这个类型

#define IS_GPIO_MODE(MODE) (((MODE) == GPIO_Mode_AIN) || ((MODE) == GPIO_Mode_IN_FLOATING) || /* 参数合法性检查：确认模式值属于上面八种之一，避免把非法值写进配置寄存器 */ \
                            ((MODE) == GPIO_Mode_IPD) || ((MODE) == GPIO_Mode_IPU) || \
                            ((MODE) == GPIO_Mode_Out_OD) || ((MODE) == GPIO_Mode_Out_PP) || \
                            ((MODE) == GPIO_Mode_AF_OD) || ((MODE) == GPIO_Mode_AF_PP))

/** 
  * @brief  GPIO Init structure definition  【译】功能说明：GPIO 初始化结构体定义，把引脚、速度、模式打包成一个参数
  */

typedef struct	// 定义结构体：初始化时把要配置的引脚、速度、模式一次性传给库函数
{
  uint16_t GPIO_Pin;             /*!< Specifies the GPIO pins to be configured.  【译】成员一：要配置的引脚号，按位或可同时选多根，如 0x0005 表示 0 号和 2 号脚
                                      This parameter can be any value of @ref GPIO_pins_define */	// 该参数取 GPIO_pins_define 里的任意引脚宏，也可多个宏按位或组合

  GPIOSpeed_TypeDef GPIO_Speed;  /*!< Specifies the speed for the selected pins.  【译】成员二：所选引脚的输出速度，从 10 兆、2 兆、50 兆三档里选一个
                                      This parameter can be a value of @ref GPIOSpeed_TypeDef */	// 该参数取 GPIOSpeed_TypeDef 枚举中的一个值；配成输入模式时速度不起作用

  GPIOMode_TypeDef GPIO_Mode;    /*!< Specifies the operating mode for the selected pins.  【译】成员三：所选引脚的工作模式，决定是输入还是输出、要不要上下拉或复用
                                      This parameter can be a value of @ref GPIOMode_TypeDef */	// 该参数取 GPIOMode_TypeDef 枚举中的一个值，是整个结构体最关键的配置
}GPIO_InitTypeDef;	// 结构体类型定名 GPIO_InitTypeDef；定义变量填好三项后再调用 GPIO_Init


/** 
  * @brief  Bit_SET and Bit_RESET enumeration  【译】功能说明：位状态枚举，表示要把引脚置为高电平还是复位为低电平
  */

typedef enum	// 定义位操作枚举类型：给写引脚电平的函数提供高电平与低电平两个明确选项
{ Bit_RESET = 0,	// 低电平：数值 0，表示把引脚清成低电平；函数返回时也表示假
  Bit_SET	// 高电平：没写数值就取上一项加一得 1，表示把引脚置为高电平
}BitAction;	// 枚举类型名 BitAction，GPIO_WriteBit 的第三个参数就用它

#define IS_GPIO_BIT_ACTION(ACTION) (((ACTION) == Bit_RESET) || ((ACTION) == Bit_SET))	// 参数合法性检查：确认位动作只能是 Bit_RESET 或 Bit_SET 两个值

/**
  * @}
  */

/** @defgroup GPIO_Exported_Constants  【译】子分组：GPIO 对外公开的常量，含引脚号、重映射编码和中断源编号
  * @{
  */

/** @defgroup GPIO_pins_define  【译】引脚宏分组：每一位固定对应一根引脚，用位掩码方式可同时选中多根
  * @{
  */

#define GPIO_Pin_0                 ((uint16_t)0x0001)  /*!< Pin 0 selected */	// 引脚 0：第 0 位置 1，值为 0x0001，对应端口上的 0 号引脚
#define GPIO_Pin_1                 ((uint16_t)0x0002)  /*!< Pin 1 selected */	// 引脚 1：第 1 位置 1，值为 0x0002，位序号与引脚号一一对应
#define GPIO_Pin_2                 ((uint16_t)0x0004)  /*!< Pin 2 selected */	// 引脚 2：第 2 位置 1，值为 0x0004，多个宏按位或可一次操作多根引脚
#define GPIO_Pin_3                 ((uint16_t)0x0008)  /*!< Pin 3 selected */	// 引脚 3：第 3 位置 1，值为 0x0008，数值正好等于 2 的 3 次方
#define GPIO_Pin_4                 ((uint16_t)0x0010)  /*!< Pin 4 selected */	// 引脚 4：第 4 位置 1，值为 0x0010，位掩码中每一位都不重复
#define GPIO_Pin_5                 ((uint16_t)0x0020)  /*!< Pin 5 selected */	// 引脚 5：第 5 位置 1，值为 0x0020，选中端口上的 5 号引脚
#define GPIO_Pin_6                 ((uint16_t)0x0040)  /*!< Pin 6 selected */	// 引脚 6：第 6 位置 1，值为 0x0040，位序号越大对应引脚号越大
#define GPIO_Pin_7                 ((uint16_t)0x0080)  /*!< Pin 7 selected */	// 引脚 7：第 7 位置 1，值为 0x0080，是低 8 位里的最后一根引脚
#define GPIO_Pin_8                 ((uint16_t)0x0100)  /*!< Pin 8 selected */	// 引脚 8：第 8 位置 1，值为 0x0100，是高字节的第一根引脚
#define GPIO_Pin_9                 ((uint16_t)0x0200)  /*!< Pin 9 selected */	// 引脚 9：第 9 位置 1，值为 0x0200；PA9 常作 USART1 的发送引脚
#define GPIO_Pin_10                ((uint16_t)0x0400)  /*!< Pin 10 selected */	// 引脚 10：第 10 位置 1，值为 0x0400；PA10 常作 USART1 的接收引脚
#define GPIO_Pin_11                ((uint16_t)0x0800)  /*!< Pin 11 selected */	// 引脚 11：第 11 位置 1，值为 0x0800；PA11 常作 USB 的负数据线
#define GPIO_Pin_12                ((uint16_t)0x1000)  /*!< Pin 12 selected */	// 引脚 12：第 12 位置 1，值为 0x1000；PA12 常作 USB 的正数据线
#define GPIO_Pin_13                ((uint16_t)0x2000)  /*!< Pin 13 selected */	// 引脚 13：第 13 位置 1，值为 0x2000；PA13 是 SWD 调试的数据线
#define GPIO_Pin_14                ((uint16_t)0x4000)  /*!< Pin 14 selected */	// 引脚 14：第 14 位置 1，值为 0x4000；PA14 是 SWD 调试的时钟线
#define GPIO_Pin_15                ((uint16_t)0x8000)  /*!< Pin 15 selected */	// 引脚 15：第 15 位置 1，值为 0x8000，是 16 位掩码的最高位
#define GPIO_Pin_All               ((uint16_t)0xFFFF)  /*!< All pins selected */	// 全部引脚：16 位全为 1 即 0xFFFF，一次操作端口上所有引脚，常用于整组读写

#define IS_GPIO_PIN(PIN) ((((PIN) & (uint16_t)0x00) == 0x00) && ((PIN) != (uint16_t)0x00))	// 参数合法性检查：本意是查位掩码，实际与 0 相与恒为真，只挡住了 0 值

#define IS_GET_GPIO_PIN(PIN) (((PIN) == GPIO_Pin_0) || /* 参数合法性检查：读单根引脚前确认传入的是单个引脚宏，不能是组合值 */ \
                              ((PIN) == GPIO_Pin_1) || \
                              ((PIN) == GPIO_Pin_2) || \
                              ((PIN) == GPIO_Pin_3) || \
                              ((PIN) == GPIO_Pin_4) || \
                              ((PIN) == GPIO_Pin_5) || \
                              ((PIN) == GPIO_Pin_6) || \
                              ((PIN) == GPIO_Pin_7) || \
                              ((PIN) == GPIO_Pin_8) || \
                              ((PIN) == GPIO_Pin_9) || \
                              ((PIN) == GPIO_Pin_10) || \
                              ((PIN) == GPIO_Pin_11) || \
                              ((PIN) == GPIO_Pin_12) || \
                              ((PIN) == GPIO_Pin_13) || \
                              ((PIN) == GPIO_Pin_14) || \
                              ((PIN) == GPIO_Pin_15))

/**
  * @}
  */

/** @defgroup GPIO_Remap_define  【译】重映射分组：把外设默认占用的引脚改接到备用引脚，用来缓解引脚冲突
  * @{
  */

#define GPIO_Remap_SPI1             ((uint32_t)0x00000001)  /*!< SPI1 Alternate Function mapping */	// SPI1 重映射：把串行外设接口 1 的引脚从 PA4 到 PA7 改到 PA15、PB3 到 PB5
#define GPIO_Remap_I2C1             ((uint32_t)0x00000002)  /*!< I2C1 Alternate Function mapping */	// I2C1 重映射：把集成电路总线 1 的引脚从 PB6、PB7 改到 PB8、PB9
#define GPIO_Remap_USART1           ((uint32_t)0x00000004)  /*!< USART1 Alternate Function mapping */	// USART1 重映射：把通用同步异步收发器 1 的收发线从 PA9、PA10 改到 PB6、PB7
#define GPIO_Remap_USART2           ((uint32_t)0x00000008)  /*!< USART2 Alternate Function mapping */	// USART2 重映射：把通用同步异步收发器 2 的收发线从 PA2、PA3 改到 PD5、PD6
#define GPIO_PartialRemap_USART3    ((uint32_t)0x00140010)  /*!< USART3 Partial Alternate Function mapping */	// USART3 部分重映射：只把发送和接收两根线改到 PC10、PC11，其余保留原位
#define GPIO_FullRemap_USART3       ((uint32_t)0x00140030)  /*!< USART3 Full Alternate Function mapping */	// USART3 完全重映射：收发在 PC10、PC11，时钟与流控线再改到 PC12、PD11、PD12
#define GPIO_PartialRemap_TIM1      ((uint32_t)0x00160040)  /*!< TIM1 Partial Alternate Function mapping */	// TIM1 部分重映射：主通道留在 PA8 到 PA11，只把刹车和互补输出挪到 PA6、PA7、PB0、PB1
#define GPIO_FullRemap_TIM1         ((uint32_t)0x001600C0)  /*!< TIM1 Full Alternate Function mapping */	// TIM1 完全重映射：定时器 1 的四个通道全部搬到 PE 端口，例如 PWM 从 PE9 到 PE14 输出
#define GPIO_PartialRemap1_TIM2     ((uint32_t)0x00180100)  /*!< TIM2 Partial1 Alternate Function mapping */	// TIM2 部分重映射一：通道 1、2 改到 PA15、PB3，通道 3、4 仍留在 PA2、PA3
#define GPIO_PartialRemap2_TIM2     ((uint32_t)0x00180200)  /*!< TIM2 Partial2 Alternate Function mapping */	// TIM2 部分重映射二：通道 1、2 留在 PA0、PA1，通道 3、4 改到 PB10、PB11
#define GPIO_FullRemap_TIM2         ((uint32_t)0x00180300)  /*!< TIM2 Full Alternate Function mapping */	// TIM2 完全重映射：四个通道全部改到 PA15、PB3、PB10、PB11
#define GPIO_PartialRemap_TIM3      ((uint32_t)0x001A0800)  /*!< TIM3 Partial Alternate Function mapping */	// TIM3 部分重映射：通道 1、2 改到 PB4、PB5，通道 3、4 改到 PB0、PB1
#define GPIO_FullRemap_TIM3         ((uint32_t)0x001A0C00)  /*!< TIM3 Full Alternate Function mapping */	// TIM3 完全重映射：四个通道整体搬到 PC6 到 PC9，原来占用的 PB0、PB1 等引脚释放
#define GPIO_Remap_TIM4             ((uint32_t)0x00001000)  /*!< TIM4 Alternate Function mapping */	// TIM4 重映射：把定时器 4 的四个通道从 PB6 到 PB9 改到 PD12 到 PD15
#define GPIO_Remap1_CAN1            ((uint32_t)0x001D4000)  /*!< CAN1 Alternate Function mapping */	// CAN1 重映射一：把控制器局域网 1 的收发引脚从 PA11、PA12 改到 PB8、PB9
#define GPIO_Remap2_CAN1            ((uint32_t)0x001D6000)  /*!< CAN1 Alternate Function mapping */	// CAN1 重映射二：把控制器局域网 1 的收发引脚改到 PD0、PD1
#define GPIO_Remap_PD01             ((uint32_t)0x00008000)  /*!< PD01 Alternate Function mapping */	// PD01 重映射：把 PD0、PD1 当普通引脚用，此时时钟必须改走外部晶振输入
#define GPIO_Remap_TIM5CH4_LSI      ((uint32_t)0x00200001)  /*!< LSI connected to TIM5 Channel4 input capture for calibration */	// 把内部低速时钟 LSI 接到 TIM5 通道 4 的输入捕获，用于校准时钟频率
#define GPIO_Remap_ADC1_ETRGINJ     ((uint32_t)0x00200002)  /*!< ADC1 External Trigger Injected Conversion remapping */	// ADC1 注入组外部触发重映射：把注入通道的触发源改接到备用触发线上
#define GPIO_Remap_ADC1_ETRGREG     ((uint32_t)0x00200004)  /*!< ADC1 External Trigger Regular Conversion remapping */	// ADC1 规则组外部触发重映射：把规则通道的触发源改接到备用触发线上
#define GPIO_Remap_ADC2_ETRGINJ     ((uint32_t)0x00200008)  /*!< ADC2 External Trigger Injected Conversion remapping */	// ADC2 注入组外部触发重映射：把注入通道的触发源改接到备用触发线上
#define GPIO_Remap_ADC2_ETRGREG     ((uint32_t)0x00200010)  /*!< ADC2 External Trigger Regular Conversion remapping */	// ADC2 规则组外部触发重映射：把规则通道的触发源改接到备用触发线上
#define GPIO_Remap_ETH              ((uint32_t)0x00200020)  /*!< Ethernet remapping (only for Connectivity line devices) */	// 以太网重映射：把以太网接口的引脚改到备用位置，仅互联型芯片支持
#define GPIO_Remap_CAN2             ((uint32_t)0x00200040)  /*!< CAN2 remapping (only for Connectivity line devices) */	// CAN2 重映射：把控制器局域网 2 的收发引脚改到备用位置，仅互联型芯片支持
#define GPIO_Remap_SWJ_NoJTRST      ((uint32_t)0x00300100)  /*!< Full SWJ Enabled (JTAG-DP + SW-DP) but without JTRST */	// 保留 JTAG 和 SWD 全部功能，只把 JTRST 引脚释放出来当普通引脚用
#define GPIO_Remap_SWJ_JTAGDisable  ((uint32_t)0x00300200)  /*!< JTAG-DP Disabled and SW-DP Enabled */	// 关闭 JTAG 只留 SWD 调试：释放 PA15、PB3、PB4 三根引脚给用户
#define GPIO_Remap_SWJ_Disable      ((uint32_t)0x00300400)  /*!< Full SWJ Disabled (JTAG-DP + SW-DP) */	// 把 JTAG 和 SWD 全部关闭，释放 PA13 到 PA15 和 PB3、PB4；之后无法再调试下载
#define GPIO_Remap_SPI3             ((uint32_t)0x00201100)  /*!< SPI3/I2S3 Alternate Function mapping (only for Connectivity line devices) */	// SPI3 重映射：把串行外设接口 3 的引脚改到备用位置，仅互联型芯片支持
#define GPIO_Remap_TIM2ITR1_PTP_SOF ((uint32_t)0x00202000)  /*!< Ethernet PTP output or USB OTG SOF (Start of Frame) connected  【译】把以太网的秒脉冲或 USB 的帧起始信号接到 TIM2 内部触发 1，用于校准
                                                                 to TIM2 Internal Trigger 1 for calibration
                                                                 (only for Connectivity line devices) */
#define GPIO_Remap_PTP_PPS          ((uint32_t)0x00204000)  /*!< Ethernet MAC PPS_PTS output on PB05 (only for Connectivity line devices) */	// 以太网秒脉冲输出重映射：把 MAC 的 PPS 信号从 PB5 引脚送出去

#define GPIO_Remap_TIM15            ((uint32_t)0x80000001)  /*!< TIM15 Alternate Function mapping (only for Value line devices) */	// TIM15 重映射：把定时器 15 的通道引脚改到备用位置，仅超值型芯片支持
#define GPIO_Remap_TIM16            ((uint32_t)0x80000002)  /*!< TIM16 Alternate Function mapping (only for Value line devices) */	// TIM16 重映射：把定时器 16 的通道引脚改到备用位置，仅超值型芯片支持
#define GPIO_Remap_TIM17            ((uint32_t)0x80000004)  /*!< TIM17 Alternate Function mapping (only for Value line devices) */	// TIM17 重映射：把定时器 17 的通道引脚改到备用位置，仅超值型芯片支持
#define GPIO_Remap_CEC              ((uint32_t)0x80000008)  /*!< CEC Alternate Function mapping (only for Value line devices) */	// CEC 重映射：把消费电子控制总线的通信引脚改到备用位置，仅超值型芯片支持
#define GPIO_Remap_TIM1_DMA         ((uint32_t)0x80000010)  /*!< TIM1 DMA requests mapping (only for Value line devices) */	// TIM1 的 DMA 请求重映射：把定时器 1 的 DMA 请求线改接到备用通道

#define GPIO_Remap_TIM9             ((uint32_t)0x80000020)  /*!< TIM9 Alternate Function mapping (only for XL-density devices) */	// TIM9 重映射：把定时器 9 的通道引脚改到备用位置，仅超大容量芯片支持
#define GPIO_Remap_TIM10            ((uint32_t)0x80000040)  /*!< TIM10 Alternate Function mapping (only for XL-density devices) */	// TIM10 重映射：把定时器 10 的通道引脚改到备用位置，仅超大容量芯片支持
#define GPIO_Remap_TIM11            ((uint32_t)0x80000080)  /*!< TIM11 Alternate Function mapping (only for XL-density devices) */	// TIM11 重映射：把定时器 11 的通道引脚改到备用位置，仅超大容量芯片支持
#define GPIO_Remap_TIM13            ((uint32_t)0x80000100)  /*!< TIM13 Alternate Function mapping (only for High density Value line and XL-density devices) */	// TIM13 重映射：通道引脚改到备用位置，仅高密度超值型与超大容量芯片支持
#define GPIO_Remap_TIM14            ((uint32_t)0x80000200)  /*!< TIM14 Alternate Function mapping (only for High density Value line and XL-density devices) */	// TIM14 重映射：通道引脚改到备用位置，仅高密度超值型与超大容量芯片支持
#define GPIO_Remap_FSMC_NADV        ((uint32_t)0x80000400)  /*!< FSMC_NADV Alternate Function mapping (only for High density Value line and XL-density devices) */	// FSMC 地址有效信号重映射：把灵活静态存储器控制器的 NADV 信号改到备用引脚

#define GPIO_Remap_TIM67_DAC_DMA    ((uint32_t)0x80000800)  /*!< TIM6/TIM7 and DAC DMA requests remapping (only for High density Value line devices) */	// TIM6、TIM7 与 DAC 的 DMA 请求重映射：把这些请求所走的 DMA 通道重新分配
#define GPIO_Remap_TIM12            ((uint32_t)0x80001000)  /*!< TIM12 Alternate Function mapping (only for High density Value line devices) */	// TIM12 重映射：把定时器 12 的通道引脚改到备用位置，仅高密度超值型芯片支持
#define GPIO_Remap_MISC             ((uint32_t)0x80002000)  /*!< Miscellaneous Remap (DMA2 Channel5 Position and DAC Trigger remapping,  【译】杂项重映射：调整 DMA2 通道 5 的位置与 DAC 触发源，仅高密度超值型芯片支持
                                                                 only for High density Value line devices) */                                                       

#define IS_GPIO_REMAP(REMAP) (((REMAP) == GPIO_Remap_SPI1) || ((REMAP) == GPIO_Remap_I2C1) || /* 参数合法性检查：确认重映射参数是上面某个宏，避免非法值写进映射寄存器 */ \
                              ((REMAP) == GPIO_Remap_USART1) || ((REMAP) == GPIO_Remap_USART2) || \
                              ((REMAP) == GPIO_PartialRemap_USART3) || ((REMAP) == GPIO_FullRemap_USART3) || \
                              ((REMAP) == GPIO_PartialRemap_TIM1) || ((REMAP) == GPIO_FullRemap_TIM1) || \
                              ((REMAP) == GPIO_PartialRemap1_TIM2) || ((REMAP) == GPIO_PartialRemap2_TIM2) || \
                              ((REMAP) == GPIO_FullRemap_TIM2) || ((REMAP) == GPIO_PartialRemap_TIM3) || \
                              ((REMAP) == GPIO_FullRemap_TIM3) || ((REMAP) == GPIO_Remap_TIM4) || \
                              ((REMAP) == GPIO_Remap1_CAN1) || ((REMAP) == GPIO_Remap2_CAN1) || \
                              ((REMAP) == GPIO_Remap_PD01) || ((REMAP) == GPIO_Remap_TIM5CH4_LSI) || \
                              ((REMAP) == GPIO_Remap_ADC1_ETRGINJ) ||((REMAP) == GPIO_Remap_ADC1_ETRGREG) || \
                              ((REMAP) == GPIO_Remap_ADC2_ETRGINJ) ||((REMAP) == GPIO_Remap_ADC2_ETRGREG) || \
                              ((REMAP) == GPIO_Remap_ETH) ||((REMAP) == GPIO_Remap_CAN2) || \
                              ((REMAP) == GPIO_Remap_SWJ_NoJTRST) || ((REMAP) == GPIO_Remap_SWJ_JTAGDisable) || \
                              ((REMAP) == GPIO_Remap_SWJ_Disable)|| ((REMAP) == GPIO_Remap_SPI3) || \
                              ((REMAP) == GPIO_Remap_TIM2ITR1_PTP_SOF) || ((REMAP) == GPIO_Remap_PTP_PPS) || \
                              ((REMAP) == GPIO_Remap_TIM15) || ((REMAP) == GPIO_Remap_TIM16) || \
                              ((REMAP) == GPIO_Remap_TIM17) || ((REMAP) == GPIO_Remap_CEC) || \
                              ((REMAP) == GPIO_Remap_TIM1_DMA) || ((REMAP) == GPIO_Remap_TIM9) || \
                              ((REMAP) == GPIO_Remap_TIM10) || ((REMAP) == GPIO_Remap_TIM11) || \
                              ((REMAP) == GPIO_Remap_TIM13) || ((REMAP) == GPIO_Remap_TIM14) || \
                              ((REMAP) == GPIO_Remap_FSMC_NADV) || ((REMAP) == GPIO_Remap_TIM67_DAC_DMA) || \
                              ((REMAP) == GPIO_Remap_TIM12) || ((REMAP) == GPIO_Remap_MISC))
                              
/**
  * @}
  */ 

/** @defgroup GPIO_Port_Sources  【译】端口源分组：配置外部中断或事件输出时，用它指明信号来自哪个 GPIO 端口
  * @{
  */

#define GPIO_PortSourceGPIOA       ((uint8_t)0x00)	// 端口源 GPIOA：数值 0，配置中断线时表示信号来自 A 端口的同号引脚
#define GPIO_PortSourceGPIOB       ((uint8_t)0x01)	// 端口源 GPIOB：数值 1，表示信号来自 B 端口的同号引脚
#define GPIO_PortSourceGPIOC       ((uint8_t)0x02)	// 端口源 GPIOC：数值 2，表示信号来自 C 端口的同号引脚
#define GPIO_PortSourceGPIOD       ((uint8_t)0x03)	// 端口源 GPIOD：数值 3，表示信号来自 D 端口的同号引脚
#define GPIO_PortSourceGPIOE       ((uint8_t)0x04)	// 端口源 GPIOE：数值 4，表示信号来自 E 端口的同号引脚
#define GPIO_PortSourceGPIOF       ((uint8_t)0x05)	// 端口源 GPIOF：数值 5，表示信号来自 F 端口的同号引脚
#define GPIO_PortSourceGPIOG       ((uint8_t)0x06)	// 端口源 GPIOG：数值 6，表示信号来自 G 端口的同号引脚
#define IS_GPIO_EVENTOUT_PORT_SOURCE(PORTSOURCE) (((PORTSOURCE) == GPIO_PortSourceGPIOA) || /* 参数合法性检查：事件输出只支持 A 到 E 端口，F 和 G 不能当事件输出源 */ \
                                                  ((PORTSOURCE) == GPIO_PortSourceGPIOB) || \
                                                  ((PORTSOURCE) == GPIO_PortSourceGPIOC) || \
                                                  ((PORTSOURCE) == GPIO_PortSourceGPIOD) || \
                                                  ((PORTSOURCE) == GPIO_PortSourceGPIOE))

#define IS_GPIO_EXTI_PORT_SOURCE(PORTSOURCE) (((PORTSOURCE) == GPIO_PortSourceGPIOA) || /* 参数合法性检查：外部中断源支持 A 到 G 全部七个端口，比事件输出宽松 */ \
                                              ((PORTSOURCE) == GPIO_PortSourceGPIOB) || \
                                              ((PORTSOURCE) == GPIO_PortSourceGPIOC) || \
                                              ((PORTSOURCE) == GPIO_PortSourceGPIOD) || \
                                              ((PORTSOURCE) == GPIO_PortSourceGPIOE) || \
                                              ((PORTSOURCE) == GPIO_PortSourceGPIOF) || \
                                              ((PORTSOURCE) == GPIO_PortSourceGPIOG))

/**
  * @}
  */

/** @defgroup GPIO_Pin_sources  【译】引脚源分组：配置外部中断和事件输出时，用它指明是端口上的第几号引脚
  * @{
  */

#define GPIO_PinSource0            ((uint8_t)0x00)	// 引脚源 0：数值 0，配置中断线 0 时用它指明信号来自端口的 0 号引脚
#define GPIO_PinSource1            ((uint8_t)0x01)	// 引脚源 1：数值 1，配置中断线 1 时用它指明信号来自端口的 1 号引脚
#define GPIO_PinSource2            ((uint8_t)0x02)	// 引脚源 2：数值 2，配置中断线 2 时用它指明信号来自端口的 2 号引脚
#define GPIO_PinSource3            ((uint8_t)0x03)	// 引脚源 3：数值 3，配置中断线 3 时用它指明信号来自端口的 3 号引脚
#define GPIO_PinSource4            ((uint8_t)0x04)	// 引脚源 4：数值 4，配置中断线 4 时用它指明信号来自端口的 4 号引脚
#define GPIO_PinSource5            ((uint8_t)0x05)	// 引脚源 5：数值 5，配置中断线 5 时用它指明信号来自端口的 5 号引脚
#define GPIO_PinSource6            ((uint8_t)0x06)	// 引脚源 6：数值 6，配置中断线 6 时用它指明信号来自端口的 6 号引脚
#define GPIO_PinSource7            ((uint8_t)0x07)	// 引脚源 7：数值 7，配置中断线 7 时用它指明信号来自端口的 7 号引脚
#define GPIO_PinSource8            ((uint8_t)0x08)	// 引脚源 8：数值 8，配置中断线 8 时用它指明信号来自端口的 8 号引脚
#define GPIO_PinSource9            ((uint8_t)0x09)	// 引脚源 9：数值 9，配置中断线 9 时用它指明信号来自端口的 9 号引脚
#define GPIO_PinSource10           ((uint8_t)0x0A)	// 引脚源 10：数值 10 即十六进制 0x0A，配置中断线 10 时指明是 10 号引脚
#define GPIO_PinSource11           ((uint8_t)0x0B)	// 引脚源 11：数值 11 即十六进制 0x0B，配置中断线 11 时指明是 11 号引脚
#define GPIO_PinSource12           ((uint8_t)0x0C)	// 引脚源 12：数值 12 即十六进制 0x0C，配置中断线 12 时指明是 12 号引脚
#define GPIO_PinSource13           ((uint8_t)0x0D)	// 引脚源 13：数值 13 即十六进制 0x0D，配置中断线 13 时指明是 13 号引脚
#define GPIO_PinSource14           ((uint8_t)0x0E)	// 引脚源 14：数值 14 即十六进制 0x0E，配置中断线 14 时指明是 14 号引脚
#define GPIO_PinSource15           ((uint8_t)0x0F)	// 引脚源 15：数值 15 即十六进制 0x0F，配置中断线 15 时指明是 15 号引脚

#define IS_GPIO_PIN_SOURCE(PINSOURCE) (((PINSOURCE) == GPIO_PinSource0) || /* 参数合法性检查：引脚源只能是 0 到 15，因为每个端口最多 16 根引脚 */ \
                                       ((PINSOURCE) == GPIO_PinSource1) || \
                                       ((PINSOURCE) == GPIO_PinSource2) || \
                                       ((PINSOURCE) == GPIO_PinSource3) || \
                                       ((PINSOURCE) == GPIO_PinSource4) || \
                                       ((PINSOURCE) == GPIO_PinSource5) || \
                                       ((PINSOURCE) == GPIO_PinSource6) || \
                                       ((PINSOURCE) == GPIO_PinSource7) || \
                                       ((PINSOURCE) == GPIO_PinSource8) || \
                                       ((PINSOURCE) == GPIO_PinSource9) || \
                                       ((PINSOURCE) == GPIO_PinSource10) || \
                                       ((PINSOURCE) == GPIO_PinSource11) || \
                                       ((PINSOURCE) == GPIO_PinSource12) || \
                                       ((PINSOURCE) == GPIO_PinSource13) || \
                                       ((PINSOURCE) == GPIO_PinSource14) || \
                                       ((PINSOURCE) == GPIO_PinSource15))

/**
  * @}
  */

/** @defgroup Ethernet_Media_Interface  【译】以太网接口分组：选择用标准 MII 还是精简的 RMII 接线方式
  * @{
  */ 
#define GPIO_ETH_MediaInterface_MII    ((u32)0x00000000)	// MII 模式：4 位数据线的标准以太网接口，引脚多但兼容性最好
#define GPIO_ETH_MediaInterface_RMII   ((u32)0x00000001)	// RMII 模式：精简版以太网接口，数据线减为 2 位，省引脚，需要 50 兆时钟

#define IS_GPIO_ETH_MEDIA_INTERFACE(INTERFACE) (((INTERFACE) == GPIO_ETH_MediaInterface_MII) || /* 参数合法性检查：确认以太网接口类型只能是 MII 或 RMII 两者之一 */ \
                                                ((INTERFACE) == GPIO_ETH_MediaInterface_RMII))

/**
  * @}
  */                                                
/**
  * @}
  */

/** @defgroup GPIO_Exported_Macros  【译】宏分组：本文件对外提供的宏，当前版本为空，只作文档占位
  * @{
  */

/**
  * @}
  */

/** @defgroup GPIO_Exported_Functions  【译】函数分组：下面是 GPIO 库对外提供的全部函数声明，实现放在对应源文件里
  * @{
  */

void GPIO_DeInit(GPIO_TypeDef* GPIOx);	// 函数声明：把指定 GPIO 端口的所有寄存器恢复默认值，便于重新配置
void GPIO_AFIODeInit(void);	// 函数声明：复位复用功能寄存器，撤销全部重映射和外部中断线配置
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);	// 函数声明：按结构体里的引脚、速度、模式真正写寄存器，配置引脚工作方式
void GPIO_StructInit(GPIO_InitTypeDef* GPIO_InitStruct);	// 函数声明：给初始化结构体填默认值，防止漏填成员导致引脚配置随机
uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);	// 函数声明：读某根引脚的输入电平，返回 0 或 1，用于按键和开关检测
uint16_t GPIO_ReadInputData(GPIO_TypeDef* GPIOx);	// 函数声明：一次读整个端口的 16 位输入电平，每一位对应一根引脚
uint8_t GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);	// 函数声明：读输出寄存器的值，反映程序让它输出什么，不是外部真实电平
uint16_t GPIO_ReadOutputData(GPIO_TypeDef* GPIOx);	// 函数声明：一次读整个端口输出寄存器的 16 位值，知道当前在驱动哪些引脚
void GPIO_SetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);	// 函数声明：把指定引脚置为高电平，可传多个引脚的组合，一次拉高多根
void GPIO_ResetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);	// 函数声明：把指定引脚清为低电平，低电平点亮的 LED 就用它关灯
void GPIO_WriteBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, BitAction BitVal);	// 函数声明：按 BitAction 参数决定置位还是复位，比分开调两个函数更灵活
void GPIO_Write(GPIO_TypeDef* GPIOx, uint16_t PortVal);	// 函数声明：一次写整个端口的 16 位输出值，适合并口数据和数码管段码
void GPIO_PinLockConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);	// 函数声明：锁定引脚配置，直到复位都不能再改，防止程序跑飞后误改引脚
void GPIO_EventOutputConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource);	// 函数声明：配置事件输出，选好端口和引脚号后把芯片内部事件从该引脚送出
void GPIO_EventOutputCmd(FunctionalState NewState);	// 函数声明：打开或关闭事件输出，参数用 ENABLE 或 DISABLE
void GPIO_PinRemapConfig(uint32_t GPIO_Remap, FunctionalState NewState);	// 函数声明：按重映射宏把外设引脚改接到备用引脚，第二个参数决定开启还是关闭
void GPIO_EXTILineConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource);	// 函数声明：把外部中断线接到指定端口的同号引脚，是配置外部中断的第一步
void GPIO_ETH_MediaInterfaceConfig(uint32_t GPIO_ETH_MediaInterface);	// 函数声明：选择以太网用 MII 还是 RMII，仅带以太网控制器的互联型芯片有效

#ifdef __cplusplus	// 如果是 C++ 编译，这里要配上后面的花括号，结束前面的 C 链接声明块
}
#endif	// 结束 C++ 判断；用 C 编译器时这两行被跳过，不会生成额外代码

#endif /* __STM32F10x_GPIO_H */	// 结束最外层的头文件保护判断，与开头的 ifndef 配对
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记：再次声明版权，END OF FILE 表示本头文件到此结束
