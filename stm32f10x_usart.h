/**
  ******************************************************************************
  * @file    stm32f10x_usart.h  【译】文件说明：本文件是 USART 通用同步异步收发器的标准库头文件，集中声明相关函数与宏
  * @author  MCD Application Team  【译】作者说明：由 MCD 应用团队编写，属于 ST 官方标准外设库的原始开发者
  * @version V3.5.0  【译】版本说明：当前库版本为 V3 点 5 点 0，版本不同函数名与参数可能略有差异
  * @date    11-March-2011  【译】日期说明：本文件发布于 2011 年 3 月 11 日，是长期使用的稳定版本
  * @brief   This file contains all the functions prototypes for the USART  【译】内容摘要：本文件包含 USART 固件库全部函数原型，写串口程序时要常来查
  *          firmware library.  【译】补充说明：这些函数原型供你直接调用，只要包含本头文件就能使用
  ******************************************************************************
  * @attention  【译】注意事项：下面是 ST 公司的法律声明段落，与编程无关，可以整体跳过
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 头文件保护开始：防止本文件被重复包含，避免出现重复定义的编译错误
#ifndef __STM32F10x_USART_H	// 条件编译判断：如果保护宏还没定义就继续向下编译，这是防重复包含的第一步
#define __STM32F10x_USART_H	// 定义保护宏：首次包含时定义它，第二次再包含就会被上面的判断挡住

#ifdef __cplusplus	// 判断是否在 C 加加 编译环境，是的话下面函数改用 C 语言规则链接
 extern "C" {	// 按 C 语言方式声明链接，避免 C 加加 的名字修饰导致函数找不到
#endif	// 结束 C 加加 环境判断，C 语言编译器会直接跳过这两行

/* Includes ------------------------------------------------------------------*/	// 包含区开始：引入外设库公共头文件，用来获得寄存器结构体定义
#include "stm32f10x.h"	// 引入芯片总头文件，它提供了 USART 寄存器结构体与外设基地址

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记：把下面内容归入标准外设驱动库分组，只影响说明文档
  * @{  【译】分组开始标记：告诉文档生成工具以下定义属于上面这个分组
  */

/** @addtogroup USART  【译】文档分组标记：以下内容属于 USART 通用同步异步收发器模块
  * @{  【译】分组开始标记：USART 模块的公开成员从这里正式展开
  */ 

/** @defgroup USART_Exported_Types  【译】分组标记：下面是对外公开的 USART 配置结构体类型定义
  * @{  【译】分组开始标记：类型定义部分从这里开始写具体结构体
  */ 

/** 
  * @brief  USART Init Structure definition  【译】结构体说明：USART 初始化结构体，用来一次配置波特率等六项参数
  */ 
  
typedef struct	// 开始定义结构体类型，成员顺序对应初始化函数要读的六项配置
{
  uint32_t USART_BaudRate;            /*!< This member configures the USART communication baud rate.  【译】波特率成员：每秒传输的位数，常用 9600 或 115200，决定通信快慢
                                           The baud rate is computed using the following formula:  【译】计算原理说明：库函数会用外设时钟除以 16 倍波特率算出分频值
                                            - IntegerDivider = ((PCLKx) / (16 * (USART_InitStruct->USART_BaudRate)))  【译】整数分频：外设时钟除以 16 倍波特率，取整数部分写进波特率寄存器
                                            - FractionalDivider = ((IntegerDivider - ((u32) IntegerDivider)) * 16) + 0.5 */	// 小数分频：取整数分频的小数部分乘 16 再加 0 点 5 做四舍五入

  uint16_t USART_WordLength;          /*!< Specifies the number of data bits transmitted or received in a frame.  【译】字长成员：一帧数据里数据位的个数，可选 8 位或者 9 位
                                           This parameter can be a value of @ref USART_Word_Length */	// 取值来源：填 USART_WordLength 开头的两个宏，8 位是最常用的一种

  uint16_t USART_StopBits;            /*!< Specifies the number of stop bits transmitted.  【译】停止位成员：一帧数据末尾停止位的长度，用于帧同步与线路恢复
                                           This parameter can be a value of @ref USART_Stop_Bits */	// 取值来源：可填 1 位、0 点 5 位、2 位、1 点 5 位四个宏，常用 1 位

  uint16_t USART_Parity;              /*!< Specifies the parity mode.  【译】校验位成员：选择无校验、偶校验或奇校验，用来发现传输错误
                                           This parameter can be a value of @ref USART_Parity  【译】取值来源：填 USART_Parity 开头的三个宏，调试串口多选无校验
                                           @note When parity is enabled, the computed parity is inserted  【译】注意：一旦使能校验，硬件会自动把校验位插到数据的最高位上
                                                 at the MSB position of the transmitted data (9th bit when  【译】补充：字长设 9 位时校验占第 9 位，设 8 位时校验占第 8 位
                                                 the word length is set to 9 data bits; 8th bit when the  【译】结果：实际有效数据因此少一位，算数据长度时不要重复计算这一位
                                                 word length is set to 8 data bits). */	// 收尾：这句说明字长 8 位时校验位放在第 8 位，与上一句互相对应
 
  uint16_t USART_Mode;                /*!< Specifies wether the Receive or Transmit mode is enabled or disabled.  【译】模式成员：决定使能接收还是使能发送，两个宏可以相加一起开
                                           This parameter can be a value of @ref USART_Mode */	// 取值来源：接收宏与发送宏可以相加，需要同时收发就把两个宏都写上

  uint16_t USART_HardwareFlowControl; /*!< Specifies wether the hardware flow control mode is enabled  【译】硬件流控成员：是否用 RTS 与 CTS 引脚握手控制收发节奏防丢数据
                                           or disabled.  【译】取值：不流控、只用 RTS、只用 CTS、两者都用，共四种组合
                                           This parameter can be a value of @ref USART_Hardware_Flow_Control */	// 使用建议：串口调试选不流控，与调制解调器通信时才需要开启
} USART_InitTypeDef;	// 结构体类型名：以后声明变量就用这个名字，并配合初始化函数传入

/** 
  * @brief  USART Clock Init Structure definition  【译】结构体说明：同步模式下的时钟初始化结构体，异步串口一般用不到
  */ 
  
typedef struct	// 开始定义时钟结构体，只有串口工作在同步模式时才开始关心它
{

  uint16_t USART_Clock;   /*!< Specifies whether the USART clock is enabled or disabled.  【译】时钟输出成员：同步模式下是否在 SCLK 引脚输出时钟给从机
                               This parameter can be a value of @ref USART_Clock */	// 取值来源：时钟关闭宏与时钟开启宏两个，异步通信时一律填关闭

  uint16_t USART_CPOL;    /*!< Specifies the steady state value of the serial clock.  【译】时钟极性成员：规定串行时钟空闲时保持高电平还是低电平
                               This parameter can be a value of @ref USART_Clock_Polarity */	// 取值来源：极性低宏表示空闲时为低电平，极性高宏表示空闲为高电平

  uint16_t USART_CPHA;    /*!< Specifies the clock transition on which the bit capture is made.  【译】时钟相位成员：规定在第几个时钟边沿采样数据位，决定采样时刻
                               This parameter can be a value of @ref USART_Clock_Phase */	// 取值来源：第一个边沿采样填 USART_CPHA_1Edge，第二个边沿填 2Edge

  uint16_t USART_LastBit; /*!< Specifies whether the clock pulse corresponding to the last transmitted  【译】末位时钟成员：同步模式下最后一位数据是否也输出一个时钟脉冲
                               data bit (MSB) has to be output on the SCLK pin in synchronous mode.  【译】说明：最后一位是最高位，部分从机芯片要求这一位必须配时钟
                               This parameter can be a value of @ref USART_Last_Bit */	// 取值来源：末位不输出宏与末位输出宏两个，按从机芯片要求来选
} USART_ClockInitTypeDef;	// 结构体类型名：同步时钟配置专用，异步通信时整份结构体都不用填

/**
  * @}  【译】分组结束标记：公开类型定义部分到这里结束，下面是常量宏
  */ 

/** @defgroup USART_Exported_Constants  【译】分组标记：下面是 USART 对外公开的常量宏，配置时都从这里取值
  * @{  【译】分组开始标记：常量宏定义部分从这里正式展开
  */ 
  
#define IS_USART_ALL_PERIPH(PERIPH) (((PERIPH) == USART1) || /* 参数合法性检查宏：判断传入外设是否为 USART1 到 UART5 之一 */ \
                                     ((PERIPH) == USART2) || /* 逐项比较：等于 USART2 也算通过，这是检查链的第二个条件 */ \
                                     ((PERIPH) == USART3) || /* 逐项比较：等于 USART3 也算通过，这三个串口在 F103 上最常见 */ \
                                     ((PERIPH) == UART4) || /* 逐项比较：等于 UART4 也算通过，4 号口只能异步收发不支持同步 */ \
                                     ((PERIPH) == UART5))	// 最后一项：等于 UART5 也返回真，五项中任一项成立就算合法

#define IS_USART_123_PERIPH(PERIPH) (((PERIPH) == USART1) || /* 参数检查宏：只允许 USART1 到 USART3，因为只有它们支持同步时钟 */ \
                                     ((PERIPH) == USART2) || /* 逐项比较：等于 USART2 成立，检查链按逻辑或依次判断 */ \
                                     ((PERIPH) == USART3))	// 收尾：等于 USART3 成立，不在这三个里的外设会触发参数错误

#define IS_USART_1234_PERIPH(PERIPH) (((PERIPH) == USART1) || /* 参数检查宏：允许 USART1 到 UART4，供只支持这四个口的函数使用 */ \
                                      ((PERIPH) == USART2) || /* 逐项比较：等于 USART2 成立，依次判断每个候选外设编号 */ \
                                      ((PERIPH) == USART3) || /* 逐项比较：等于 USART3 成立，继续向下检查下一个候选值 */ \
                                      ((PERIPH) == UART4))	// 收尾：等于 UART4 成立，注意 5 号口不在本检查范围之内
/** @defgroup USART_Word_Length  【译】分组标记：字长宏定义组，决定一帧数据里包含几个数据位
  * @{  【译】分组开始标记：字长相关宏从这里开始定义
  */ 
  
#define USART_WordLength_8b                  ((uint16_t)0x0000)	// 字长 8 位：一帧传送 8 个数据位，是串口调试最常用的取值
#define USART_WordLength_9b                  ((uint16_t)0x1000)	// 字长 9 位：一帧传送 9 个数据位，多用于带校验或地址唤醒的场合
                                    
#define IS_USART_WORD_LENGTH(LENGTH) (((LENGTH) == USART_WordLength_8b) || /* 参数检查宏：确认字长只能取 8 位或 9 位这两个宏中的一个 */ \
                                      ((LENGTH) == USART_WordLength_9b))	// 检查链收尾：等于 9 位也合法，两个取值之外一律判为参数错误
/**
  * @}  【译】分组结束标记：字长宏定义到此处结束，后面是停止位分组
  */ 

/** @defgroup USART_Stop_Bits  【译】分组标记：停止位宏定义组，决定一帧结尾的停止位长度
  * @{  【译】分组开始标记：停止位相关宏从这里开始定义
  */ 
  
#define USART_StopBits_1                     ((uint16_t)0x0000)	// 停止位 1 位：最常用配置，速度快且绝大多数设备都兼容
#define USART_StopBits_0_5                   ((uint16_t)0x1000)	// 停止位 0 点 5 位：半位停止，仅在智能卡等特殊协议里使用
#define USART_StopBits_2                     ((uint16_t)0x2000)	// 停止位 2 位：抗干扰强、容错时间更长，低速长线通信可以选它
#define USART_StopBits_1_5                   ((uint16_t)0x3000)	// 停止位 1 点 5 位：一位半停止位，智能卡模式下会配合使用
#define IS_USART_STOPBITS(STOPBITS) (((STOPBITS) == USART_StopBits_1) || /* 参数检查宏：确认停止位只填上面四个宏中的某一个，防止填错 */ \
                                     ((STOPBITS) == USART_StopBits_0_5) || /* 检查链：等于 0 点 5 位也合法，各项用逻辑或连接起来判断 */ \
                                     ((STOPBITS) == USART_StopBits_2) || /* 检查链：等于 2 位也合法，继续比较下一个候选值 */ \
                                     ((STOPBITS) == USART_StopBits_1_5))	// 收尾：等于 1 点 5 位也合法，四项之外的值会让参数检查失败
/**
  * @}  【译】分组结束标记：停止位宏定义到此处结束，后面是校验位分组
  */ 

/** @defgroup USART_Parity  【译】分组标记：校验位宏定义组，决定是否启用以及用奇校验还是偶校验
  * @{  【译】分组开始标记：校验相关宏从这里开始定义
  */ 
  
#define USART_Parity_No                      ((uint16_t)0x0000)	// 无校验：不传输校验位，数据位全部用于有效数据，调试时最常用
#define USART_Parity_Even                    ((uint16_t)0x0400)	// 偶校验：保证一帧中 1 的个数为偶数，接收端据此发现位错误
#define USART_Parity_Odd                     ((uint16_t)0x0600)	// 奇校验：保证一帧中 1 的个数为奇数，原理与偶校验相同方向相反
#define IS_USART_PARITY(PARITY) (((PARITY) == USART_Parity_No) || /* 参数检查宏：确认校验方式只能是上面三个宏之一，避免乱填 */ \
                                 ((PARITY) == USART_Parity_Even) || /* 检查链：等于偶校验也合法，三个候选值依次判断 */ \
                                 ((PARITY) == USART_Parity_Odd))	// 收尾：等于奇校验也合法，其余取值将触发参数检查失败提示
/**
  * @}  【译】分组结束标记：校验位宏定义到此处结束，后面是工作模式分组
  */ 

/** @defgroup USART_Mode  【译】分组标记：工作模式宏定义组，决定使能接收还是使能发送
  * @{  【译】分组开始标记：发送与接收模式宏从这里开始定义
  */ 
  
#define USART_Mode_Rx                        ((uint16_t)0x0004)	// 接收模式：使能接收器，让串口能把线路上的数据收进寄存器
#define USART_Mode_Tx                        ((uint16_t)0x0008)	// 发送模式：使能发送器，让串口能把寄存器数据送到引脚上
#define IS_USART_MODE(MODE) ((((MODE) & (uint16_t)0xFFF3) == 0x00) && ((MODE) != (uint16_t)0x00))	// 参数检查宏：要求模式值只含接收与发送两个位而且不能全为零
/**
  * @}  【译】分组结束标记：工作模式宏定义到此处结束，后面是硬件流控分组
  */ 

/** @defgroup USART_Hardware_Flow_Control  【译】分组标记：硬件流控宏定义组，用引脚握手控制收发节奏
  * @{  【译】分组开始标记：硬件流控相关宏从这里开始定义
  */ 
#define USART_HardwareFlowControl_None       ((uint16_t)0x0000)	// 不流控：不使用 RTS 与 CTS 引脚，最常见也最省引脚的配置
#define USART_HardwareFlowControl_RTS        ((uint16_t)0x0100)	// 仅 RTS：只用请求发送引脚告诉对方本机是否准备好接收数据
#define USART_HardwareFlowControl_CTS        ((uint16_t)0x0200)	// 仅 CTS：只用清除发送引脚，听对方指示决定能否继续发送
#define USART_HardwareFlowControl_RTS_CTS    ((uint16_t)0x0300)	// 双向流控：RTS 与 CTS 两个引脚都用，适合高速大数据量传输
#define IS_USART_HARDWARE_FLOW_CONTROL(CONTROL) /* 参数检查宏：确认流控取值只能是上面四种组合中的一种 */ \
                              (((CONTROL) == USART_HardwareFlowControl_None) || /* 检查链：等于不流控也合法，四种取值依次用逻辑或判断 */ \
                               ((CONTROL) == USART_HardwareFlowControl_RTS) || /* 检查链：等于仅 RTS 也合法，继续比较下一个候选值 */ \
                               ((CONTROL) == USART_HardwareFlowControl_CTS) || /* 检查链：等于仅 CTS 也合法，还没匹配就继续往下判断 */ \
                               ((CONTROL) == USART_HardwareFlowControl_RTS_CTS))	// 收尾：等于双向流控也合法，四种之外的值会让参数检查失败
/**
  * @}  【译】分组结束标记：硬件流控宏定义到此处结束，后面是时钟分组
  */ 

/** @defgroup USART_Clock  【译】分组标记：同步时钟使能宏定义组，只有同步模式才需要关心
  * @{  【译】分组开始标记：时钟使能相关宏从这里开始定义
  */ 
#define USART_Clock_Disable                  ((uint16_t)0x0000)	// 关闭时钟输出：串口按异步方式工作，不去驱动 SCLK 引脚
#define USART_Clock_Enable                   ((uint16_t)0x0800)	// 开启时钟输出：同步模式下由 SCLK 引脚输出时钟信号给从机
#define IS_USART_CLOCK(CLOCK) (((CLOCK) == USART_Clock_Disable) || /* 参数检查宏：确认时钟使能取值只能是关闭或者开启之一 */ \
                               ((CLOCK) == USART_Clock_Enable))	// 收尾：等于开启也合法，两个候选值判断到此结束
/**
  * @}  【译】分组结束标记：时钟使能宏定义到此处结束，后面是极性分组
  */ 

/** @defgroup USART_Clock_Polarity  【译】分组标记：时钟极性宏定义组，规定串行时钟空闲时的电平高低
  * @{  【译】分组开始标记：时钟极性相关宏从这里开始定义
  */
  
#define USART_CPOL_Low                       ((uint16_t)0x0000)	// 极性低：串行时钟空闲时保持低电平，起始沿由低电平变高电平
#define USART_CPOL_High                      ((uint16_t)0x0400)	// 极性高：串行时钟空闲时保持高电平，起始沿由高电平变低电平
#define IS_USART_CPOL(CPOL) (((CPOL) == USART_CPOL_Low) || ((CPOL) == USART_CPOL_High))	// 参数检查宏：确认时钟极性只能是低电平或者高电平之一

/**
  * @}  【译】分组结束标记：时钟极性宏定义到此处结束，后面是相位分组
  */ 

/** @defgroup USART_Clock_Phase  【译】分组标记：时钟相位宏定义组，规定在哪个边沿采样数据位
  * @{  【译】分组开始标记：时钟相位相关宏从这里开始定义
  */

#define USART_CPHA_1Edge                     ((uint16_t)0x0000)	// 相位一边沿：在第一个时钟边沿采样数据位，多数从机用这种配置
#define USART_CPHA_2Edge                     ((uint16_t)0x0200)	// 相位二边沿：在第二个时钟边沿采样数据位，抗干扰能力更好
#define IS_USART_CPHA(CPHA) (((CPHA) == USART_CPHA_1Edge) || ((CPHA) == USART_CPHA_2Edge))	// 参数检查宏：确认相位只能取第一个边沿或者第二个边沿

/**
  * @}  【译】分组结束标记：时钟相位宏定义到此处结束，后面是末位时钟分组
  */

/** @defgroup USART_Last_Bit  【译】分组标记：末位时钟宏定义组，决定最后一位是否也输出时钟
  * @{  【译】分组开始标记：末位时钟相关宏从这里开始定义
  */

#define USART_LastBit_Disable                ((uint16_t)0x0000)	// 不输出末位时钟：最后一位数据期间不产生额外的时钟脉冲
#define USART_LastBit_Enable                 ((uint16_t)0x0100)	// 输出末位时钟：最后一位数据期间也给出一个时钟脉冲给从机
#define IS_USART_LASTBIT(LASTBIT) (((LASTBIT) == USART_LastBit_Disable) || /* 参数检查宏：确认末位时钟设置只能是关闭或者开启 */ \
                                   ((LASTBIT) == USART_LastBit_Enable))	// 收尾：等于开启也合法，两个候选值判断到此结束
/**
  * @}  【译】分组结束标记：末位时钟宏定义到此处结束，后面是中断分组
  */ 

/** @defgroup USART_Interrupt_definition  【译】分组标记：中断源宏定义组，供中断配置函数选择要开启哪个中断
  * @{  【译】分组开始标记：中断相关宏从这里开始定义
  */
  
#define USART_IT_PE                          ((uint16_t)0x0028)	// 校验错误中断：检测到校验位不对时触发，用来提高通信可靠性
#define USART_IT_TXE                         ((uint16_t)0x0727)	// 发送寄存器空中断：数据搬进移位寄存器后触发，用来连续发下一字节
#define USART_IT_TC                          ((uint16_t)0x0626)	// 发送完成中断：整帧数据全部发完才触发，可用来切换收发方向
#define USART_IT_RXNE                        ((uint16_t)0x0525)	// 接收非空中断：收到一个字节时触发，是最常用的接收中断
#define USART_IT_IDLE                        ((uint16_t)0x0424)	// 空闲线路中断：总线连续空闲一帧时间触发，常配合 DMA 收不定长数据
#define USART_IT_LBD                         ((uint16_t)0x0846)	// 断开检测中断：检测到 LIN 总线的断开字符时触发，属 LIN 模式专用
#define USART_IT_CTS                         ((uint16_t)0x096A)	// CTS 变化中断：清除发送引脚电平变化时触发，属于硬件流控中断
#define USART_IT_ERR                         ((uint16_t)0x0060)	// 错误中断总开关：先使能它，下面三种具体错误才能进入中断服务程序
#define USART_IT_ORE                         ((uint16_t)0x0360)	// 溢出错误中断：新数据到来时旧数据还没读走，说明程序处理太慢
#define USART_IT_NE                          ((uint16_t)0x0260)	// 噪声错误中断：采样时检测到线路噪声干扰，出现多位同时跳变
#define USART_IT_FE                          ((uint16_t)0x0160)	// 帧错误中断：停止位位置检测不到高电平，多为波特率不匹配造成
#define IS_USART_CONFIG_IT(IT) (((IT) == USART_IT_PE) || ((IT) == USART_IT_TXE) || /* 参数检查宏：确认中断配置函数只接受可以开启的那几类中断源 */ \
                               ((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || /* 检查链：发送完成与接收非空这两个常用中断也合法 */ \
                               ((IT) == USART_IT_IDLE) || ((IT) == USART_IT_LBD) || /* 检查链：空闲与断开检测中断也合法，继续往后判断 */ \
                               ((IT) == USART_IT_CTS) || ((IT) == USART_IT_ERR))	// 收尾：CTS 与错误总中断也合法，错误细项不能直接传给配置函数
#define IS_USART_GET_IT(IT) (((IT) == USART_IT_PE) || ((IT) == USART_IT_TXE) || /* 参数检查宏：查询中断状态时可接受的取值，比配置多三个错误细项 */ \
                            ((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || /* 检查链：发送空中断与发送完成中断也允许查询状态 */ \
                            ((IT) == USART_IT_IDLE) || ((IT) == USART_IT_LBD) || /* 检查链：接收非空与空闲中断也允许查询状态 */ \
                            ((IT) == USART_IT_CTS) || ((IT) == USART_IT_ORE) || /* 检查链：CTS 与溢出错误中断也允许查询状态 */ \
                            ((IT) == USART_IT_NE) || ((IT) == USART_IT_FE))	// 收尾：噪声与帧错误中断也允许查询，一共十个可查项
#define IS_USART_CLEAR_IT(IT) (((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || /* 参数检查宏：只有下面这四个中断可以手动清除挂起标志 */ \
                               ((IT) == USART_IT_LBD) || ((IT) == USART_IT_CTS))	// 收尾：断开检测与 CTS 中断也可清除，其余中断由硬件自动清
/**
  * @}  【译】分组结束标记：中断源宏定义到此处结束，后面是 DMA 请求分组
  */

/** @defgroup USART_DMA_Requests  【译】分组标记：DMA 请求宏定义组，决定哪个方向的收发使用直接存储器访问
  * @{  【译】分组开始标记：DMA 请求相关宏从这里开始定义
  */

#define USART_DMAReq_Tx                      ((uint16_t)0x0080)	// 发送 DMA 请求：让发送数据由 DMA 搬运，不占用 CPU 时间
#define USART_DMAReq_Rx                      ((uint16_t)0x0040)	// 接收 DMA 请求：让接收数据由 DMA 搬运，适合大批量接收数据
#define IS_USART_DMAREQ(DMAREQ) ((((DMAREQ) & (uint16_t)0xFF3F) == 0x00) && ((DMAREQ) != (uint16_t)0x00))	// 参数检查宏：要求 DMA 请求只含发送与接收两位而且不能全为零

/**
  * @}  【译】分组结束标记：DMA 请求宏定义到此处结束，后面是唤醒方式分组
  */ 

/** @defgroup USART_WakeUp_methods  【译】分组标记：唤醒方式宏定义组，多机通信时用来叫醒休眠的从机
  * @{  【译】分组开始标记：唤醒方式相关宏从这里开始定义
  */

#define USART_WakeUp_IdleLine                ((uint16_t)0x0000)	// 空闲线唤醒：总线出现空闲电平时唤醒从机，是最简单的方式
#define USART_WakeUp_AddressMark             ((uint16_t)0x0800)	// 地址标记唤醒：收到特定地址字节才唤醒从机，适合多机寻址
#define IS_USART_WAKEUP(WAKEUP) (((WAKEUP) == USART_WakeUp_IdleLine) || /* 参数检查宏：确认唤醒方式只能是空闲线或者地址标记 */ \
                                 ((WAKEUP) == USART_WakeUp_AddressMark))	// 收尾：等于地址标记也合法，两个候选值判断到此结束
/**
  * @}  【译】分组结束标记：唤醒方式宏定义到此处结束，后面是 LIN 检测分组
  */

/** @defgroup USART_LIN_Break_Detection_Length  【译】分组标记：LIN 断开检测长度宏定义组，只有 LIN 总线模式使用
  * @{  【译】分组开始标记：LIN 断开检测长度宏从这里开始定义
  */
  
#define USART_LINBreakDetectLength_10b      ((uint16_t)0x0000)	// 断开检测长度 10 位：以 10 个位时间判定断开，是复位后的默认值
#define USART_LINBreakDetectLength_11b      ((uint16_t)0x0020)	// 断开检测长度 11 位：以 11 个位时间判定断开，判定条件更严格
#define IS_USART_LIN_BREAK_DETECT_LENGTH(LENGTH) /* 参数检查宏：确认断开检测长度只能是 10 位或者 11 位 */ \
                               (((LENGTH) == USART_LINBreakDetectLength_10b) || /* 检查链：等于 10 位合法，两个候选值依次判断 */ \
                                ((LENGTH) == USART_LINBreakDetectLength_11b))	// 收尾：等于 11 位也合法，其他数值会触发参数错误
/**
  * @}  【译】分组结束标记：LIN 断开检测长度宏定义到此处结束，后面是红外分组
  */

/** @defgroup USART_IrDA_Low_Power  【译】分组标记：红外 IrDA 模式宏定义组，决定红外收发是否低功耗
  * @{  【译】分组开始标记：红外模式相关宏从这里开始定义
  */

#define USART_IrDAMode_LowPower              ((uint16_t)0x0004)	// 红外低功耗模式：缩短红外脉冲宽度以降低功耗，速率限制较低
#define USART_IrDAMode_Normal                ((uint16_t)0x0000)	// 红外正常模式：按标准红外协议给出脉冲宽度，兼容性更好
#define IS_USART_IRDA_MODE(MODE) (((MODE) == USART_IrDAMode_LowPower) || /* 参数检查宏：确认红外模式只能是低功耗或者正常模式 */ \
                                  ((MODE) == USART_IrDAMode_Normal))	// 收尾：等于正常模式也合法，两个候选值判断到此结束
/**
  * @}  【译】分组结束标记：红外模式宏定义到此处结束，后面是状态标志分组
  */ 

/** @defgroup USART_Flags  【译】分组标记：状态标志宏定义组，查询串口运行状态时按位判断
  * @{  【译】分组开始标记：状态标志相关宏从这里开始定义
  */

#define USART_FLAG_CTS                       ((uint16_t)0x0200)	// CTS 标志：反映清除发送引脚当前电平，用于硬件流控判断
#define USART_FLAG_LBD                       ((uint16_t)0x0100)	// 断开检测标志：检测到 LIN 断开字符后置位，需要软件清除
#define USART_FLAG_TXE                       ((uint16_t)0x0080)	// 发送寄存器空标志：置位表示可以写入下一个待发送字节
#define USART_FLAG_TC                        ((uint16_t)0x0040)	// 发送完成标志：置位表示整帧发送结束，切换方向前要等它
#define USART_FLAG_RXNE                      ((uint16_t)0x0020)	// 接收非空标志：置位表示收到一个字节，读数据寄存器后自动清
#define USART_FLAG_IDLE                      ((uint16_t)0x0010)	// 空闲标志：总线空闲一帧时间后置位，常用来判断一包数据结束
#define USART_FLAG_ORE                       ((uint16_t)0x0008)	// 溢出错误标志：数据未被及时读走又收到新数据时置位
#define USART_FLAG_NE                        ((uint16_t)0x0004)	// 噪声错误标志：接收采样时发现噪声干扰时置位
#define USART_FLAG_FE                        ((uint16_t)0x0002)	// 帧错误标志：停止位检测失败时置位，多为波特率不匹配造成
#define USART_FLAG_PE                        ((uint16_t)0x0001)	// 校验错误标志：校验位与计算结果不符时置位，说明数据可能出错
#define IS_USART_FLAG(FLAG) (((FLAG) == USART_FLAG_PE) || ((FLAG) == USART_FLAG_TXE) || /* 参数检查宏：确认查询的标志在允许的十个状态标志之内 */ \
                             ((FLAG) == USART_FLAG_TC) || ((FLAG) == USART_FLAG_RXNE) || /* 检查链：发送完成与接收非空标志也允许查询 */ \
                             ((FLAG) == USART_FLAG_IDLE) || ((FLAG) == USART_FLAG_LBD) || /* 检查链：空闲与断开检测标志也允许查询 */ \
                             ((FLAG) == USART_FLAG_CTS) || ((FLAG) == USART_FLAG_ORE) || /* 检查链：CTS 与溢出错误标志也允许查询 */ \
                             ((FLAG) == USART_FLAG_NE) || ((FLAG) == USART_FLAG_FE))	// 收尾：噪声与帧错误标志也允许查询，取值范围判断结束
                              
#define IS_USART_CLEAR_FLAG(FLAG) ((((FLAG) & (uint16_t)0xFC9F) == 0x00) && ((FLAG) != (uint16_t)0x00))	// 参数检查宏：要求清除标志时只选可写清零的那些位且不能为空
#define IS_USART_PERIPH_FLAG(PERIPH, USART_FLAG) ((((*(uint32_t*)&(PERIPH)) != UART4_BASE) && /* 参数检查宏：UART4 与 UART5 没有 CTS 引脚，不能查询该标志 */ \
                                                  ((*(uint32_t*)&(PERIPH)) != UART5_BASE)) /* 检查链：再比较一次外设基地址，确认既不是 4 号口也不是 5 号口 */ \
                                                  || ((USART_FLAG) != USART_FLAG_CTS))	// 结论：外设合法或者查询的不是 CTS 标志，两种情况都放行
#define IS_USART_BAUDRATE(BAUDRATE) (((BAUDRATE) > 0) && ((BAUDRATE) < 0x0044AA21))	// 参数检查宏：波特率必须大于零且小于 450 万，超范围会算错分频
#define IS_USART_ADDRESS(ADDRESS) ((ADDRESS) <= 0xF)	// 参数检查宏：地址必须不超过十六进制 0F，即最多十六个地址
#define IS_USART_DATA(DATA) ((DATA) <= 0x1FF)	// 参数检查宏：发送数据必须不超过十六进制 1FF，即最大九位

/**
  * @}  【译】分组结束标记：状态标志与检查宏定义到此处结束
  */ 

/**
  * @}  【译】分组结束标记：常量宏定义这个大的分组到此处结束
  */ 

/** @defgroup USART_Exported_Macros  【译】分组标记：对外公开的宏函数分组开始，本版本没有具体的宏函数
  * @{  【译】分组开始标记：对外公开的宏函数分组从这里开始
  */ 

/**
  * @}  【译】分组结束标记：宏函数分组内容是空的，直接在此结束
  */ 

/** @defgroup USART_Exported_Functions  【译】分组标记：对外公开的函数原型分组，写代码时最常来查的部分
  * @{  【译】分组开始标记：下面按顺序列出所有可以调用的串口库函数
  */

void USART_DeInit(USART_TypeDef* USARTx);	// 函数功能：把指定串口全部寄存器恢复默认值，相当于让该外设复位
void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);	// 函数功能：按初始化结构体写入波特率、字长、停止位等参数并生效
void USART_StructInit(USART_InitTypeDef* USART_InitStruct);	// 函数功能：给初始化结构体填默认值，调用后可在此基础上改几项
void USART_ClockInit(USART_TypeDef* USARTx, USART_ClockInitTypeDef* USART_ClockInitStruct);	// 函数功能：配置同步模式的时钟极性、相位与末位时钟，异步时不用调
void USART_ClockStructInit(USART_ClockInitTypeDef* USART_ClockInitStruct);	// 函数功能：把时钟初始化结构体填成默认值，默认是关闭时钟输出
void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：使能或关闭串口，参数填 ENABLE 或 DISABLE，配置完要使能
void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);	// 函数功能：开启或关闭某个中断源，第二个参数填中断宏，第三个填状态
void USART_DMACmd(USART_TypeDef* USARTx, uint16_t USART_DMAReq, FunctionalState NewState);	// 函数功能：开启或关闭串口的发送与接收 DMA 请求，配合 DMA 搬数据
void USART_SetAddress(USART_TypeDef* USARTx, uint8_t USART_Address);	// 函数功能：设置本机地址，多机通信做地址唤醒用，参数范围 0 到 15
void USART_WakeUpConfig(USART_TypeDef* USARTx, uint16_t USART_WakeUp);	// 函数功能：选择唤醒从机的方式，可选空闲线或者地址标记两种
void USART_ReceiverWakeUpCmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：让接收器进入或退出静默模式，多机通信时忽略无关数据
void USART_LINBreakDetectLengthConfig(USART_TypeDef* USARTx, uint16_t USART_LINBreakDetectLength);	// 函数功能：设置 LIN 模式下断开检测的长度，可选 10 位或者 11 位
void USART_LINCmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启或关闭 LIN 总线模式，开启后串口按 LIN 协议工作
void USART_SendData(USART_TypeDef* USARTx, uint16_t Data);	// 函数功能：向数据寄存器写一个字节，调用后硬件自动串行发出，最多 9 位
uint16_t USART_ReceiveData(USART_TypeDef* USARTx);	// 函数功能：读出接收到的数据，返回值就是收到的字节，读操作清标志
void USART_SendBreak(USART_TypeDef* USARTx);	// 函数功能：发送一个断开字符，把线路拉低超过一帧时间，用于唤醒
void USART_SetGuardTime(USART_TypeDef* USARTx, uint8_t USART_GuardTime);	// 函数功能：设置智能卡模式的保护时间，单位是波特率时钟的个数
void USART_SetPrescaler(USART_TypeDef* USARTx, uint8_t USART_Prescaler);	// 函数功能：设置智能卡模式的时钟预分频值，用来调节智能卡时钟频率
void USART_SmartCardCmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启或关闭智能卡模式，开启后串口按智能卡协议工作
void USART_SmartCardNACKCmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启或关闭智能卡应答否定发送，用于告诉卡片数据有误
void USART_HalfDuplexCmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启或关闭半双工模式，只用一根线分时收发，节省引脚
void USART_OverSampling8Cmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启 8 倍过采样，可在相同时钟下得到更高的波特率
void USART_OneBitMethodCmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启单采样位方法，简化采样逻辑，一般保持关闭即可
void USART_IrDAConfig(USART_TypeDef* USARTx, uint16_t USART_IrDAMode);	// 函数功能：设置红外 IrDA 模式为低功耗或者正常，配合红外收发器
void USART_IrDACmd(USART_TypeDef* USARTx, FunctionalState NewState);	// 函数功能：开启或关闭红外 IrDA 模式，开启后串口按红外协议调制
FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG);	// 函数功能：查询某个状态标志是否置位，返回 SET 或 RESET 供判断
void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG);	// 函数功能：手动清除状态标志，只能清那些不能由硬件自动清除的标志
ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);	// 函数功能：查询某个中断是否真的发生，返回 SET 表示需要处理
void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);	// 函数功能：清除中断挂起标志，处理完中断后调用，避免反复进入中断

#ifdef __cplusplus	// 再次判断是否在 C 加加 编译环境，是的话结束上面的链接方式声明
}
#endif	// 结束 C 加加 环境的条件编译，C 语言编译器到这里直接跳过

#endif /* __STM32F10x_USART_H */	// 头文件保护结束：与开头的判断配对，保证本文件只被展开一次
/**
  * @}  【译】结束通用同步异步收发器函数声明的文档分组，接口说明在此收尾
  */ 

/**
  * @}  【译】再闭合一层文档分组，让说明文档的分组层级逐级向上收拢
  */ 

/**
  * @}  【译】最后一层文档分组也在此闭合，头文件里的全部声明都结束了
  */ 

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权声明与文件结束标记，说明头文件到此写完，不必逐字细看
