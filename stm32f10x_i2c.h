/**  【译】文件说明注释块的开始标记，后面每行以星号开头介绍本头文件
  ******************************************************************************  【译】注释块顶部的星号装饰线，只用于排版，不含任何代码含义
  * @file    stm32f10x_i2c.h  【译】@file 文件名，说明本文件是 I2C 外设的头文件
  * @author  MCD Application Team  【译】@author 作者，标明本文件由 ST 公司 MCD 应用团队编写
  * @version V3.5.0  【译】@version 版本号，本文件版本为 V3.5.0，属标准外设库
  * @date    11-March-2011  【译】@date 日期，标明本头文件的发布日期为 2011 年 3 月 11 日
  * @brief   This file contains all the functions prototypes for the I2C firmware  【译】@brief 摘要，本文件包含 I2C 固件库全部函数原型声明
  *          library.  【译】摘要的续行，补充说明本文件是 I2C 固件库的函数原型
  ******************************************************************************  【译】注释块中间的星号分隔线，把文件信息与注意事项分开
  * @attention  【译】@attention 注意事项，下面是 ST 公司给出的法律免责声明
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】注释块结尾的星号分隔线，与开头的装饰线相互呼应
  */	// 文件头注释块的结束标记，关闭上面这段说明注释

/* Define to prevent recursive inclusion -------------------------------------*/	// 防止头文件重复包含的说明注释，下面用宏做真正保护
#ifndef __STM32F10x_I2C_H	// 条件编译，若没有定义过本头文件宏，才继续编译下面内容
#define __STM32F10x_I2C_H	// 定义头文件保护宏，保证本文件在一次编译中只展开一次

#ifdef __cplusplus	// 条件编译，判断当前是否由 C++ 编译器来编译本文件
 extern "C" {	// C++ 编译时用 extern C 声明，让函数按 C 语言规则链接
#endif	// 结束上面的 C++ 条件编译判断块，回到普通编译流程

/* Includes ------------------------------------------------------------------*/	// 包含文件说明注释，下面引入芯片的总头文件
#include "stm32f10x.h"	// 包含 stm32f10x.h，取得 I2C 寄存器地址与数据类型定义

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】@addtogroup 分组标记，把本文件归入标准外设驱动库分组
  * @{  【译】该分组的开始标记，表示下面内容都属于这个分组
  */	// 分组注释的结束标记，关闭上面标准外设库分组说明

/** @addtogroup I2C  【译】@addtogroup 分组标记，把下面的内容归入 I2C 驱动分组
  * @{  【译】I2C 分组的开始标记，表示下面都是 I2C 相关内容
  */	// 分组注释的结束标记，关闭上面 I2C 分组说明

/** @defgroup I2C_Exported_Types  【译】@defgroup 定义分组，本文件对外提供的各种类型
  * @{  【译】类型分组的开始标记，表示下面是类型定义
  */	// 分组注释的结束标记，关闭对外类型分组说明

/**  【译】开始一段注释，说明 I2C 初始化结构体的用途
  * @brief  I2C Init structure definition  【译】@brief 摘要，这里是 I2C 初始化结构体的定义说明
  */	// 注释块结束标记，关闭结构体说明注释

typedef struct	// 用 typedef struct 关键字开始定义 I2C 初始化结构体类型
{
  uint32_t I2C_ClockSpeed;          /*!< Specifies the clock frequency.  【译】成员一 I2C_ClockSpeed，设定 I2C 的时钟频率，也就是总线传输速率
                                         This parameter must be set to a value lower than 400kHz */	// 该参数必须取小于 400 千赫兹的值，否则通信会出错

  uint16_t I2C_Mode;                /*!< Specifies the I2C mode.  【译】成员二 I2C_Mode，设定 I2C 工作模式，取值见模式分组
                                         This parameter can be a value of @ref I2C_mode */	// 该参数只能取 I2C 模式或 SMBus 从机或 SMBus 主机之一

  uint16_t I2C_DutyCycle;           /*!< Specifies the I2C fast mode duty cycle.  【译】成员三 I2C_DutyCycle，设定快速模式下低高电平时间比
                                         This parameter can be a value of @ref I2C_duty_cycle_in_fast_mode */	// 该参数只能取占空比 16 比 9 或 2 比 1 两种之一

  uint16_t I2C_OwnAddress1;         /*!< Specifies the first device own address.  【译】成员四 I2C_OwnAddress1，设定本机作从机时的第一个地址
                                         This parameter can be a 7-bit or 10-bit address. */	// 该参数既可以是 7 位地址，也可以是 10 位地址

  uint16_t I2C_Ack;                 /*!< Enables or disables the acknowledgement.  【译】成员五 I2C_Ack，设定收到数据后是否回送应答信号
                                         This parameter can be a value of @ref I2C_acknowledgement */	// 该参数只能取应答使能或应答禁止两个值之一

  uint16_t I2C_AcknowledgedAddress; /*!< Specifies if 7-bit or 10-bit address is acknowledged.  【译】成员六 I2C_AcknowledgedAddress，设定本机应答的地址是 7 位还是 10 位
                                         This parameter can be a value of @ref I2C_acknowledged_address */	// 该参数只能取应答 7 位地址或应答 10 位地址之一
}I2C_InitTypeDef;	// I2C_InitTypeDef 是这个结构体的别名，供初始化函数使用

/**  【译】开始一段注释，用来结束对外类型分组前的说明
  * @}  【译】分组结束标记，表示对外类型分组的说明到此为止
  */	// 注释块结束标记，关闭上面类型分组的说明注释


/** @defgroup I2C_Exported_Constants  【译】@defgroup 定义分组，本文件对外提供的各种常量宏
  * @{  【译】常量分组的开始标记，表示下面是常量宏定义
  */	// 分组注释的结束标记，关闭对外常量分组说明

#define IS_I2C_ALL_PERIPH(PERIPH) (((PERIPH) == I2C1) || /* 定义宏，检查传入的外设是不是 I2C1 或 I2C2 之一 */ \
                                   ((PERIPH) == I2C2))	// 宏的续行，判断外设等于 I2C2 的情况，与上一行共同检查
/** @defgroup I2C_mode  【译】@defgroup 定义分组，给出 I2C 工作模式可以选取的各个值
  * @{  【译】模式分组的开始标记，表示下面是模式取值宏
  */	// 分组注释的结束标记，关闭 I2C 模式分组说明

#define I2C_Mode_I2C                    ((uint16_t)0x0000)	// 宏取值 0x0000，表示工作在标准 I2C 模式，最常用
#define I2C_Mode_SMBusDevice            ((uint16_t)0x0002)	// 宏取值 0x0002，表示该器件工作在 SMBus 从机模式下
#define I2C_Mode_SMBusHost              ((uint16_t)0x000A)	// 宏取值 0x000A，表示该器件工作在 SMBus 主机模式下
#define IS_I2C_MODE(MODE) (((MODE) == I2C_Mode_I2C) || /* 定义宏，检查模式参数是否只取上面三个合法值之一 */ \
                           ((MODE) == I2C_Mode_SMBusDevice) || /* 宏的续行，判断模式是否为 SMBus 从机，参与合法性检查 */ \
                           ((MODE) == I2C_Mode_SMBusHost))	// 宏的续行，判断模式是否为 SMBus 主机，检查到此结束
/**  【译】开始一段注释，表示 I2C 模式取值的说明到此结束
  * @}  【译】分组结束标记，关闭上面 I2C 模式宏定义分组
  */	// 注释块结束标记，关闭上面模式分组的说明注释

/** @defgroup I2C_duty_cycle_in_fast_mode  【译】@defgroup 定义分组，快速模式下的高低电平占空比
  * @{  【译】占空比分组的开始标记，表示下面是占空比取值
  */	// 分组注释的结束标记，关闭占空比分组说明

#define I2C_DutyCycle_16_9              ((uint16_t)0x4000) /*!< I2C fast mode Tlow/Thigh = 16/9 */	// 宏取值 0x4000，快速模式低电平与高电平时间比为 16 比 9
#define I2C_DutyCycle_2                 ((uint16_t)0xBFFF) /*!< I2C fast mode Tlow/Thigh = 2 */	// 宏取值 0xBFFF，快速模式低电平与高电平时间比为 2 比 1
#define IS_I2C_DUTY_CYCLE(CYCLE) (((CYCLE) == I2C_DutyCycle_16_9) || /* 定义宏，检查占空比参数是否只取上面两个值之一 */ \
                                  ((CYCLE) == I2C_DutyCycle_2))	// 宏的续行，判断是否为 2 比 1 的占空比取值
/**  【译】开始一段注释，表示占空比取值的说明到此结束
  * @}  【译】分组结束标记，关闭快速模式占空比定义分组
  */	// 注释块结束标记，关闭上面占空比分组的说明注释

/** @defgroup I2C_acknowledgement  【译】@defgroup 定义分组，规定应答信号的使能与禁止两种状态
  * @{  【译】应答分组的开始标记，表示下面是应答状态取值
  */	// 分组注释的结束标记，关闭应答信号分组说明

#define I2C_Ack_Enable                  ((uint16_t)0x0400)	// 宏取值 0x0400，表示使能收到数据后自动回送应答
#define I2C_Ack_Disable                 ((uint16_t)0x0000)	// 宏取值 0x0000，表示收到数据后不再回送应答信号
#define IS_I2C_ACK_STATE(STATE) (((STATE) == I2C_Ack_Enable) || /* 定义宏，检查应答状态参数是否只取上面两个值之一 */ \
                                 ((STATE) == I2C_Ack_Disable))	// 宏的续行，判断应答状态是否为禁止应答，检查到此结束
/**  【译】开始一段注释，表示应答状态取值的说明到此结束
  * @}  【译】分组结束标记，关闭应答信号定义分组
  */	// 注释块结束标记，关闭上面应答分组的说明注释

/** @defgroup I2C_transfer_direction  【译】@defgroup 定义分组，数据传输方向，即发送还是接收
  * @{  【译】传输方向分组的开始标记，表示下面是方向取值
  */	// 分组注释的结束标记，关闭传输方向分组说明

#define  I2C_Direction_Transmitter      ((uint8_t)0x00)	// 宏取值 0x00，表示主机发送方向，把数据写向从机
#define  I2C_Direction_Receiver         ((uint8_t)0x01)	// 宏取值 0x01，表示主机接收方向，从从机读取数据
#define IS_I2C_DIRECTION(DIRECTION) (((DIRECTION) == I2C_Direction_Transmitter) || /* 定义宏，检查传输方向参数是否只取上面两个值之一 */ \
                                     ((DIRECTION) == I2C_Direction_Receiver))	// 宏的续行，判断方向是否为接收，与上一行一起检查
/**  【译】开始一段注释，表示传输方向取值的说明到此结束
  * @}  【译】分组结束标记，关闭传输方向定义分组
  */	// 注释块结束标记，关闭上面传输方向分组的说明注释

/** @defgroup I2C_acknowledged_address  【译】@defgroup 定义分组，本机应答的是 7 位还是 10 位地址
  * @{  【译】应答地址位数分组的开始标记，表示下面是取值
  */	// 分组注释的结束标记，关闭应答地址位数分组说明

#define I2C_AcknowledgedAddress_7bit    ((uint16_t)0x4000)	// 宏取值 0x4000，表示本机只应答 7 位格式的地址
#define I2C_AcknowledgedAddress_10bit   ((uint16_t)0xC000)	// 宏取值 0xC000，表示本机只应答 10 位格式的地址
#define IS_I2C_ACKNOWLEDGE_ADDRESS(ADDRESS) (((ADDRESS) == I2C_AcknowledgedAddress_7bit) || /* 定义宏，检查应答地址位数是否只取上面两个值之一 */ \
                                             ((ADDRESS) == I2C_AcknowledgedAddress_10bit))	// 宏的续行，判断是否为 10 位地址，与上一行一起检查
/**  【译】开始一段注释，表示应答地址位数说明到此结束
  * @}  【译】分组结束标记，关闭应答地址位数定义分组
  */	// 注释块结束标记，关闭上面地址位数分组的说明注释

/** @defgroup I2C_registers  【译】@defgroup 定义分组，I2C 各内部寄存器相对基址的偏移
  * @{  【译】寄存器分组的开始标记，表示下面是寄存器偏移
  */	// 分组注释的结束标记，关闭寄存器分组说明

#define I2C_Register_CR1                ((uint8_t)0x00)	// 偏移 0x00，控制寄存器一 CR1，配置使能与中断
#define I2C_Register_CR2                ((uint8_t)0x04)	// 偏移 0x04，控制寄存器二 CR2，用来配置中断与 DMA 请求
#define I2C_Register_OAR1               ((uint8_t)0x08)	// 偏移 0x08，自身地址寄存器一 OAR1，存本机地址一
#define I2C_Register_OAR2               ((uint8_t)0x0C)	// 偏移 0x0C，自身地址寄存器二 OAR2，存本机地址二
#define I2C_Register_DR                 ((uint8_t)0x10)	// 偏移 0x10，数据寄存器 DR，收发数据都经过它
#define I2C_Register_SR1                ((uint8_t)0x14)	// 偏移 0x14，状态寄存器一 SR1，含各类错误与事件标志
#define I2C_Register_SR2                ((uint8_t)0x18)	// 偏移 0x18，状态寄存器二 SR2，含总线状态与模式标志
#define I2C_Register_CCR                ((uint8_t)0x1C)	// 偏移 0x1C，时钟控制寄存器 CCR，设定总线时钟
#define I2C_Register_TRISE              ((uint8_t)0x20)	// 偏移 0x20，上升沿时间寄存器 TRISE，设定最大上升时间
#define IS_I2C_REGISTER(REGISTER) (((REGISTER) == I2C_Register_CR1) || /* 定义宏，检查寄存器参数是否在合法偏移范围内 */ \
                                   ((REGISTER) == I2C_Register_CR2) || /* 宏的续行，判断寄存器是否为控制寄存器二 CR2 */ \
                                   ((REGISTER) == I2C_Register_OAR1) || /* 宏的续行，判断寄存器是否为自身地址寄存器一 OAR1 */ \
                                   ((REGISTER) == I2C_Register_OAR2) || /* 宏的续行，判断寄存器是否为自身地址寄存器二 OAR2 */ \
                                   ((REGISTER) == I2C_Register_DR) || /* 宏的续行，判断寄存器是否为数据寄存器 DR */ \
                                   ((REGISTER) == I2C_Register_SR1) || /* 宏的续行，判断寄存器是否为状态寄存器一 SR1 */ \
                                   ((REGISTER) == I2C_Register_SR2) || /* 宏的续行，判断寄存器是否为状态寄存器二 SR2 */ \
                                   ((REGISTER) == I2C_Register_CCR) || /* 宏的续行，判断寄存器是否为时钟控制寄存器 CCR */ \
                                   ((REGISTER) == I2C_Register_TRISE))	// 宏的续行，判断寄存器是否为上升沿时间寄存器 TRISE
/**  【译】开始一段注释，表示寄存器偏移的说明到此结束
  * @}  【译】分组结束标记，关闭寄存器定义分组
  */	// 注释块结束标记，关闭上面寄存器分组的说明注释

/** @defgroup I2C_SMBus_alert_pin_level  【译】@defgroup 定义分组，用来规定 SMBus 报警引脚的有效电平
  * @{  【译】SMBus 报警分组的开始标记，表示下面是电平取值
  */	// 分组注释的结束标记，关闭报警引脚分组说明

#define I2C_SMBusAlert_Low              ((uint16_t)0x2000)	// 宏取值 0x2000，表示报警引脚低电平为有效电平
#define I2C_SMBusAlert_High             ((uint16_t)0xDFFF)	// 宏取值 0xDFFF，表示报警引脚高电平为有效电平
#define IS_I2C_SMBUS_ALERT(ALERT) (((ALERT) == I2C_SMBusAlert_Low) || /* 定义宏，检查报警电平参数是否只取上面两个值之一 */ \
                                   ((ALERT) == I2C_SMBusAlert_High))	// 宏的续行，判断报警电平是否为高电平有效
/**  【译】开始一段注释，表示报警引脚电平的说明到此结束
  * @}  【译】分组结束标记，关闭 SMBus 报警引脚定义分组
  */	// 注释块结束标记，关闭上面报警引脚分组的说明注释

/** @defgroup I2C_PEC_position  【译】@defgroup 定义分组，PEC 校验字节在帧中的发送位置
  * @{  【译】PEC 位置分组的开始标记，表示下面是位置取值
  */	// 分组注释的结束标记，关闭 PEC 位置分组说明

#define I2C_PECPosition_Next            ((uint16_t)0x0800)	// 宏取值 0x0800，表示下一个字节发送的是 PEC 校验值
#define I2C_PECPosition_Current         ((uint16_t)0xF7FF)	// 宏取值 0xF7FF，表示当前这个字节就是 PEC 校验值
#define IS_I2C_PEC_POSITION(POSITION) (((POSITION) == I2C_PECPosition_Next) || /* 定义宏，检查 PEC 位置参数是否只取上面两个值之一 */ \
                                       ((POSITION) == I2C_PECPosition_Current))	// 宏的续行，判断 PEC 位置是否为当前字节
/**  【译】开始一段注释，表示 PEC 位置取值的说明到此结束
  * @}  【译】分组结束标记，关闭上面 PEC 位置宏定义分组
  */	// 注释块结束标记，关闭上面 PEC 位置分组的说明注释

/** @defgroup I2C_NCAK_position  【译】@defgroup 定义分组，说明非应答信号 NACK 的返回位置
  * @{  【译】NACK 位置分组的开始标记，表示下面是位置取值
  */	// 分组注释的结束标记，关闭 NACK 位置分组说明

#define I2C_NACKPosition_Next           ((uint16_t)0x0800)	// 宏取值 0x0800，表示在下一字节回送非应答信号
#define I2C_NACKPosition_Current        ((uint16_t)0xF7FF)	// 宏取值 0xF7FF，表示在当前字节回送非应答信号
#define IS_I2C_NACK_POSITION(POSITION)  (((POSITION) == I2C_NACKPosition_Next) || /* 定义宏，检查 NACK 位置参数是否只取上面两值之一 */ \
                                         ((POSITION) == I2C_NACKPosition_Current))	// 宏的续行，判断非应答位置是否为当前字节，检查结束
/**  【译】开始一段注释，表示非应答位置取值的说明到此结束
  * @}  【译】分组结束标记，关闭上面 NACK 位置定义分组
  */	// 注释块结束标记，关闭上面非应答位置分组的说明注释

/** @defgroup I2C_interrupts_definition  【译】@defgroup 定义分组，说明 I2C 三大类中断各自的使能位
  * @{  【译】中断使能分组的开始标记，表示下面是使能位取值
  */	// 分组注释的结束标记，关闭中断使能位分组说明

#define I2C_IT_BUF                      ((uint16_t)0x0400)	// 宏取值 0x0400，缓冲区空中断位，用于控制发送流程
#define I2C_IT_EVT                      ((uint16_t)0x0200)	// 宏取值 0x0200，事件中断位，用于处理各类通信事件
#define I2C_IT_ERR                      ((uint16_t)0x0100)	// 宏取值 0x0100，错误中断位，用于处理总线与校验错误
#define IS_I2C_CONFIG_IT(IT) ((((IT) & (uint16_t)0xF8FF) == 0x00) && ((IT) != 0x00))	// 定义宏，检查中断配置参数是否为上面三类使能位组合
/**  【译】开始一段注释，表示中断使能位取值的说明到此结束
  * @}  【译】分组结束标记，关闭中断使能位定义分组
  */	// 注释块结束标记，关闭上面中断使能分组的说明注释

/** @defgroup I2C_interrupts_definition  【译】@defgroup 定义分组，各具体中断源对应的编码
  * @{  【译】中断源分组的开始标记，表示下面是中断源代码
  */	// 分组注释的结束标记，关闭中断源分组说明

#define I2C_IT_SMBALERT                 ((uint32_t)0x01008000)	// 编码 0x01008000，SMBus 报警中断，报警引脚出现有效电平时触发
#define I2C_IT_TIMEOUT                  ((uint32_t)0x01004000)	// 编码 0x01004000，超时中断，SMBus 通信等待超过时限后触发
#define I2C_IT_PECERR                   ((uint32_t)0x01001000)	// 编码 0x01001000，PEC 校验错误中断，校验不匹配时触发
#define I2C_IT_OVR                      ((uint32_t)0x01000800)	// 编码 0x01000800，溢出错误中断，数据未及时读写时触发
#define I2C_IT_AF                       ((uint32_t)0x01000400)	// 编码 0x01000400，应答失败中断，从机没有应答时触发
#define I2C_IT_ARLO                     ((uint32_t)0x01000200)	// 编码 0x01000200，仲裁丢失中断，多主机竞争失败时触发
#define I2C_IT_BERR                     ((uint32_t)0x01000100)	// 编码 0x01000100，总线错误中断，起始或停止异常时触发
#define I2C_IT_TXE                      ((uint32_t)0x06000080)	// 编码 0x06000080，发送寄存器空中断，可以写下一字节
#define I2C_IT_RXNE                     ((uint32_t)0x06000040)	// 编码 0x06000040，接收寄存器非空中断，说明收到了字节
#define I2C_IT_STOPF                    ((uint32_t)0x02000010)	// 编码 0x02000010，停止条件中断，检测到停止信号时触发
#define I2C_IT_ADD10                    ((uint32_t)0x02000008)	// 编码 0x02000008，10 位地址头中断，地址头发完时触发
#define I2C_IT_BTF                      ((uint32_t)0x02000004)	// 编码 0x02000004，字节传输完成中断，可继续下一步操作
#define I2C_IT_ADDR                     ((uint32_t)0x02000002)	// 编码 0x02000002，地址中断，地址被从机应答时触发
#define I2C_IT_SB                       ((uint32_t)0x02000001)	// 编码 0x02000001，起始条件中断，起始信号发出时触发

#define IS_I2C_CLEAR_IT(IT) ((((IT) & (uint16_t)0x20FF) == 0x00) && ((IT) != (uint16_t)0x00))	// 定义宏，检查要清除的中断源编码是否合法

#define IS_I2C_GET_IT(IT) (((IT) == I2C_IT_SMBALERT) || ((IT) == I2C_IT_TIMEOUT) || /* 定义宏，检查要查询的中断源编码是否合法 */ \
                           ((IT) == I2C_IT_PECERR) || ((IT) == I2C_IT_OVR) || /* 宏的续行，判断是否为 PEC 校验错误或溢出错误中断 */ \
                           ((IT) == I2C_IT_AF) || ((IT) == I2C_IT_ARLO) || /* 宏的续行，判断是否为应答失败或仲裁丢失中断 */ \
                           ((IT) == I2C_IT_BERR) || ((IT) == I2C_IT_TXE) || /* 宏的续行，判断是否为总线错误或发送寄存器空中断 */ \
                           ((IT) == I2C_IT_RXNE) || ((IT) == I2C_IT_STOPF) || /* 宏的续行，判断是否为接收非空或停止条件中断 */ \
                           ((IT) == I2C_IT_ADD10) || ((IT) == I2C_IT_BTF) || /* 宏的续行，判断是否为 10 位地址头或字节完成中断 */ \
                           ((IT) == I2C_IT_ADDR) || ((IT) == I2C_IT_SB))	// 宏的续行，判断是否为地址或起始条件中断，检查结束
/**  【译】开始一段注释，表示各中断源代码的说明到此结束
  * @}  【译】分组结束标记，关闭中断源定义分组
  */	// 注释块结束标记，关闭上面中断源分组的说明注释

/** @defgroup I2C_flags_definition  【译】@defgroup 定义分组，状态寄存器中的各种标志位
  * @{  【译】标志位分组的开始标记，表示下面是标志位取值
  */	// 分组注释的结束标记，关闭标志位分组说明

/**  【译】开始一段注释，说明下面是状态寄存器二的标志位
  * @brief  SR2 register flags  【译】@brief 摘要，SR2 状态寄存器二中的各个标志位
  */	// 注释块结束标记，关闭 SR2 标志位说明注释

#define I2C_FLAG_DUALF                  ((uint32_t)0x00800000)	// 双地址标志，表示从机被第二个自身地址寻址
#define I2C_FLAG_SMBHOST                ((uint32_t)0x00400000)	// SMBus 主机头标志，表示已经收到了 SMBus 主机头字节
#define I2C_FLAG_SMBDEFAULT             ((uint32_t)0x00200000)	// SMBus 默认地址标志，表示收到了默认设备地址
#define I2C_FLAG_GENCALL                ((uint32_t)0x00100000)	// 广播呼叫标志，表示收到了通用呼叫广播地址
#define I2C_FLAG_TRA                    ((uint32_t)0x00040000)	// 发送方向标志，表示当前处于发送状态而不是接收
#define I2C_FLAG_BUSY                   ((uint32_t)0x00020000)	// 总线忙标志，表示总线正被某个设备占用
#define I2C_FLAG_MSL                    ((uint32_t)0x00010000)	// 主机模式标志，表示本机当前是主机角色

/**  【译】开始一段注释，说明下面是状态寄存器一的标志位
  * @brief  SR1 register flags  【译】@brief 摘要，SR1 状态寄存器一中的各个标志位
  */	// 注释块结束标记，关闭 SR1 标志位说明注释

#define I2C_FLAG_SMBALERT               ((uint32_t)0x10008000)	// SMBus 报警标志，表示报警引脚上出现了报警电平
#define I2C_FLAG_TIMEOUT                ((uint32_t)0x10004000)	// 超时错误标志，表示 SMBus 通信等待已经超时
#define I2C_FLAG_PECERR                 ((uint32_t)0x10001000)	// PEC 校验错误标志，表示收到的校验字节不匹配
#define I2C_FLAG_OVR                    ((uint32_t)0x10000800)	// 溢出错误标志，表示数据未及时读写而丢失
#define I2C_FLAG_AF                     ((uint32_t)0x10000400)	// 应答失败标志，表示目标从机没有回送应答
#define I2C_FLAG_ARLO                   ((uint32_t)0x10000200)	// 仲裁丢失标志，表示多主机竞争总线时失败
#define I2C_FLAG_BERR                   ((uint32_t)0x10000100)	// 总线错误标志，表示总线上起始或停止条件异常
#define I2C_FLAG_TXE                    ((uint32_t)0x10000080)	// 发送寄存器空标志，表示可以写入下一个字节
#define I2C_FLAG_RXNE                   ((uint32_t)0x10000040)	// 接收寄存器非空标志，表示已经收到一个字节
#define I2C_FLAG_STOPF                  ((uint32_t)0x10000010)	// 停止条件标志，表示总线上检测到停止信号
#define I2C_FLAG_ADD10                  ((uint32_t)0x10000008)	// 10 位地址头标志，表示 10 位地址头已发送出去
#define I2C_FLAG_BTF                    ((uint32_t)0x10000004)	// 字节传输完成标志，表示数据已从寄存器移出
#define I2C_FLAG_ADDR                   ((uint32_t)0x10000002)	// 地址标志，表示地址已发送并被从机应答
#define I2C_FLAG_SB                     ((uint32_t)0x10000001)	// 起始位标志，表示起始条件已成功发送到总线

#define IS_I2C_CLEAR_FLAG(FLAG) ((((FLAG) & (uint16_t)0x20FF) == 0x00) && ((FLAG) != (uint16_t)0x00))	// 定义宏，检查要清除的标志位编码是否合法

#define IS_I2C_GET_FLAG(FLAG) (((FLAG) == I2C_FLAG_DUALF) || ((FLAG) == I2C_FLAG_SMBHOST) || /* 定义宏，检查要查询的标志位编码是否合法 */ \
                               ((FLAG) == I2C_FLAG_SMBDEFAULT) || ((FLAG) == I2C_FLAG_GENCALL) || /* 宏的续行，判断是否为 SMBus 默认地址或广播呼叫标志 */ \
                               ((FLAG) == I2C_FLAG_TRA) || ((FLAG) == I2C_FLAG_BUSY) || /* 宏的续行，判断是否为发送方向或总线忙标志 */ \
                               ((FLAG) == I2C_FLAG_MSL) || ((FLAG) == I2C_FLAG_SMBALERT) || /* 宏的续行，判断是否为主机模式或 SMBus 报警标志 */ \
                               ((FLAG) == I2C_FLAG_TIMEOUT) || ((FLAG) == I2C_FLAG_PECERR) || /* 宏的续行，判断是否为超时错误或 PEC 校验错误标志 */ \
                               ((FLAG) == I2C_FLAG_OVR) || ((FLAG) == I2C_FLAG_AF) || /* 宏的续行，判断是否为溢出错误或应答失败标志 */ \
                               ((FLAG) == I2C_FLAG_ARLO) || ((FLAG) == I2C_FLAG_BERR) || /* 宏的续行，判断是否为仲裁丢失或总线错误标志 */ \
                               ((FLAG) == I2C_FLAG_TXE) || ((FLAG) == I2C_FLAG_RXNE) || /* 宏的续行，判断是否为发送寄存器空或接收非空标志 */ \
                               ((FLAG) == I2C_FLAG_STOPF) || ((FLAG) == I2C_FLAG_ADD10) || /* 宏的续行，判断是否为停止条件或 10 位地址头标志 */ \
                               ((FLAG) == I2C_FLAG_BTF) || ((FLAG) == I2C_FLAG_ADDR) || /* 宏的续行，判断是否为字节完成或地址标志 */ \
                               ((FLAG) == I2C_FLAG_SB))	// 宏的续行，判断是否为起始位标志，检查范围到此结束
/**  【译】开始一段注释，表示状态标志位定义的说明到此结束
  * @}  【译】分组结束标记，关闭状态标志位定义分组
  */	// 注释块结束标记，关闭上面状态标志分组的说明注释

/** @defgroup I2C_Events  【译】@defgroup 定义分组，各通信事件对应的标志位组合
  * @{  【译】事件分组的开始标记，表示下面是事件编码
  */	// 分组注释的结束标记，关闭通信事件分组说明

/*========================================  【译】注释块开始，说明下面按通信顺序列出主机事件
     
                     I2C Master Events (Events grouped in order of communication)  【译】这一段列出的是主机通信事件，并按通信顺序排列
                                                        ==========================================*/	// 这段说明文字的等号装饰线，表示注释内容结束
/**  【译】开始一段注释，说明起始条件产生后要等待的事件
  * @brief  Communication start  【译】@brief 摘要，通信开始事件，即起始条件发送成功
  * 
  * After sending the START condition (I2C_GenerateSTART() function) the master  【译】调用产生起始条件函数之后，主机必须等待这个事件
  * has to wait for this event. It means that the Start condition has been correctly  【译】该事件表示起始条件已在 I2C 总线上正确释放
  * released on the I2C bus (the bus is free, no other devices is communicating).  【译】释放成功意味着总线空闲，没有别的设备在通信
  * 
  */
/* --EV5 */	// 注释标记 EV5，是起始条件发送成功对应的事件编号
#define  I2C_EVENT_MASTER_MODE_SELECT                      ((uint32_t)0x00030001)  /* BUSY, MSL and SB flag */	// 事件编码 0x00030001，对应忙、主机与起始位三个标志

/**  【译】开始一段注释，说明从机地址被应答后产生的事件
  * @brief  Address Acknowledge  【译】@brief 摘要，地址应答事件，从机回送应答后置位
  * 
  * After checking on EV5 (start condition correctly released on the bus), the  【译】在确认 EV5 之后，主机发送要通信的从机地址
  * master sends the address of the slave(s) with which it will communicate  【译】调用发送 7 位地址函数，同时决定本次通信的方向
  * (I2C_Send7bitAddress() function, it also determines the direction of the communication:  【译】方向分为主机发送和主机接收，由函数参数指定
  * Master transmitter or Receiver). Then the master has to wait that a slave acknowledges  【译】随后主机要等待从机对自己的地址回送应答信号
  * his address. If an acknowledge is sent on the bus, one of the following events will  【译】若总线上出现应答，就会置位下面列出的某个事件
  * be set:  【译】这一句的续行，即下面几种情况之一会被置位
  * 
  *  1) In case of Master Receiver (7-bit addressing): the I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED  【译】情况一，7 位地址且主机接收时，置位接收模式事件
  *     event is set.  【译】该事件表示主机接收模式已选中，说明从机应答成功
  *  
  *  2) In case of Master Transmitter (7-bit addressing): the I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED  【译】情况二，7 位地址且主机发送时，置位发送模式事件
  *     is set  【译】该事件表示主机已切到发送模式，可以开始写数据
  *  
  *  3) In case of 10-Bit addressing mode, the master (just after generating the START  【译】情况三，使用 10 位地址时，主机产生起始条件后
  *  and checking on EV5) has to send the header of 10-bit addressing mode (I2C_SendData()  【译】先调用发送数据函数，送出 10 位地址的头一个字节
  *  function). Then master should wait on EV9. It means that the 10-bit addressing  【译】然后主机应当等待 EV9 事件出现，再继续下一步
  *  header has been correctly sent on the bus. Then master should send the second part of  【译】EV9 表示 10 位地址头已在总线上正确发送完毕
  *  the 10-bit address (LSB) using the function I2C_Send7bitAddress(). Then master  【译】接着主机用发送 7 位地址函数送出地址的低字节
  *  should wait for event EV6.  【译】最后主机等待 EV6 事件，确认地址被从机应答
  *     
  */	// 注释块结束标记，关闭上面地址应答说明注释

/* --EV6 */	// 注释标记 EV6，是地址发送完成并被应答的事件编号
#define  I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED        ((uint32_t)0x00070082)  /* BUSY, MSL, ADDR, TXE and TRA flags */	// 事件编码 0x00070082，发送模式选中，含发送空标志
#define  I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED           ((uint32_t)0x00030002)  /* BUSY, MSL and ADDR flags */	// 事件编码 0x00030002，接收模式选中，含地址标志
/* --EV9 */	// 注释标记 EV9，是 10 位地址头发送完成的事件编号
#define  I2C_EVENT_MASTER_MODE_ADDRESS10                   ((uint32_t)0x00030008)  /* BUSY, MSL and ADD10 flags */	// 事件编码 0x00030008，地址头已发送，含地址头标志

/**  【译】开始一段注释，说明通信建立后要检查的各个事件
  * @brief Communication events  【译】@brief 摘要，通信过程中的事件，用于收发数据
  * 
  * If a communication is established (START condition generated and slave address  【译】若通信已建立，即起始条件已产生且从机地址被应答
  * acknowledged) then the master has to check on one of the following events for  【译】主机就要按下面列出的事件来推进收发流程
  * communication procedures:
  *  
  * 1) Master Receiver mode: The master has to wait on the event EV7 then to read  【译】情况一，主机接收模式下先等待 EV7 事件出现
  *    the data received from the slave (I2C_ReceiveData() function).  【译】然后用接收数据函数读走从机送来的那个字节
  * 
  * 2) Master Transmitter mode: The master has to send data (I2C_SendData()  【译】情况二，主机发送模式下先调用发送数据函数写字节
  *    function) then to wait on event EV8 or EV8_2.  【译】然后等待 EV8 或 EV8_2 事件，用来确认数据已经送出
  *    These two events are similar:  【译】这两个事件含义相近，区别在于数据所处的位置
  *     - EV8 means that the data has been written in the data register and is  【译】EV8 表示数据已写入数据寄存器，正在被移位送出
  *       being shifted out.  【译】这句是 EV8 含义的续行，数据正在从寄存器移出
  *     - EV8_2 means that the data has been physically shifted out and output  【译】EV8_2 表示数据已真正移出并输出到总线上
  *       on the bus.  【译】这句是 EV8_2 含义的续行，数据已出现在总线上
  *     In most cases, using EV8 is sufficient for the application.  【译】多数情况下使用 EV8 事件就足以满足应用需求
  *     Using EV8_2 leads to a slower communication but ensure more reliable test.  【译】使用 EV8_2 通信会慢一些，但检查结果更可靠
  *     EV8_2 is also more suitable than EV8 for testing on the last data transmission  【译】发送最后一个字节时，用 EV8_2 比用 EV8 更合适
  *     (before Stop condition generation).  【译】上面一句的续行，即在产生停止条件之前的那次发送
  *     
  *  @note In case the  user software does not guarantee that this event EV7 is  【译】@note 注意，若软件不能保证在当前字节传完前处理完 EV7
  *  managed before the current byte end of transfer, then user may check on EV7  【译】那么用户可以同时检查 EV7 事件和字节传输完成标志
  *  and BTF flag at the same time (ie. (I2C_EVENT_MASTER_BYTE_RECEIVED | I2C_FLAG_BTF)).  【译】也就是把接收事件与字节完成标志按位或后一起判断
  *  In this case the communication may be slower.  【译】采用这种同时检查的办法时，通信速度可能会变慢
  * 
  */	// 注释块结束标记，关闭上面通信事件说明注释

/* Master RECEIVER mode -----------------------------*/	// 注释行，说明下面是主机接收模式相关的事件
/* --EV7 */	// 注释标记 EV7，是主机收到一个字节对应的事件编号
#define  I2C_EVENT_MASTER_BYTE_RECEIVED                    ((uint32_t)0x00030040)  /* BUSY, MSL and RXNE flags */	// 事件编码 0x00030040，收到字节，含接收非空标志

/* Master TRANSMITTER mode --------------------------*/	// 注释行，说明下面是主机发送模式相关的事件
/* --EV8 */	// 注释标记 EV8，是数据正在发送中对应的事件编号
#define I2C_EVENT_MASTER_BYTE_TRANSMITTING                 ((uint32_t)0x00070080) /* TRA, BUSY, MSL, TXE flags */	// 事件编码 0x00070080，发送中，数据已写入数据寄存器
/* --EV8_2 */	// 注释标记 EV8_2，是数据完全发送完成对应的事件编号
#define  I2C_EVENT_MASTER_BYTE_TRANSMITTED                 ((uint32_t)0x00070084)  /* TRA, BUSY, MSL, TXE and BTF flags */	// 事件编码 0x00070084，发送完成，多一个字节完成标志


/*========================================  【译】注释块开始，说明下面按通信顺序列出从机事件
     
                     I2C Slave Events (Events grouped in order of communication)  【译】这一段列出的是从机通信事件，并按通信顺序排列
                                                        ==========================================*/	// 这段说明文字的等号装饰线，表示注释内容结束

/**  【译】开始一段注释，说明通信开始阶段要等待的从机事件
  * @brief  Communication start events  【译】@brief 摘要，通信开始事件，从机被主机寻址时触发
  * 
  * Wait on one of these events at the start of the communication. It means that  【译】在通信开始时等待下面某个事件，它表示从机已被选中
  * the I2C peripheral detected a Start condition on the bus (generated by master  【译】此处承接上句：从机检测到主机在总线上发出了起始条件，这是寻址的第一步。
  * device) followed by the peripheral address. The peripheral generates an ACK  【译】接着总线上出现器件地址；若使能了应答功能，从机会自动回一个应答位。
  * condition on the bus (if the acknowledge feature is enabled through function  【译】若应答功能已经使能，从机就在总线上给出应答条件，让主机知道从机在线。
  * I2C_AcknowledgeConfig()) and the events listed above are set :  【译】使能应答要用 I2C_AcknowledgeConfig 函数；条件满足后下面的各事件被置位。
  *  【译】这里是文档注释中的空行，只起分段作用，没有实际代码含义。
  * 1) In normal case (only one address managed by the slave), when the address  【译】情况一：从机只使用一个自身地址时，主机发来的地址若与之一致即匹配成功。
  *   sent by the master matches the own address of the peripheral (configured by  【译】主机发来的地址要与外设自身地址比较，是否一致由硬件自动完成。
  *   I2C_OwnAddress1 field) the I2C_EVENT_SLAVE_XXX_ADDRESS_MATCHED event is set  【译】自身地址由 I2C_OwnAddress1 字段配置；匹配后置起地址匹配事件，XXX 是方向。
  *   (where XXX could be TRANSMITTER or RECEIVER).  【译】XXX 具体取发送器或接收器，取决于主机本次是让从机发数据还是收数据。
  *  【译】这里是文档注释里的空行，用于把第 1 种和第 2 种情况隔开，便于阅读。
  * 2) In case the address sent by the master matches the second address of the  【译】情况二：主机发来的地址与从机第二个自身地址相同，需先使能双地址功能。
  *   peripheral (configured by the function I2C_OwnAddress2Config() and enabled  【译】第二个地址通过 I2C_OwnAddress2Config 函数写入，参数只能给七位地址值。
  *   by the function I2C_DualAddressCmd()) the events I2C_EVENT_SLAVE_XXX_SECONDADDRESS_MATCHED  【译】双地址模式还必须用 I2C_DualAddressCmd 打开，否则第二个地址不参与比较。
  *   (where XXX could be TRANSMITTER or RECEIVER) are set.  【译】匹配第二个地址后，硬件会置起从机第二地址匹配事件，同样分收发两种方向。
  *  【译】这是文档注释的空行分隔，仅为把三种地址匹配情况分开，方便对照阅读。
  * 3) In case the address sent by the master is General Call (address 0x00) and  【译】情况三：主机广播的是通用呼叫地址 0x00，即总线上所有从机都要响应。
  *   if the General Call is enabled for the peripheral (using function I2C_GeneralCallCmd())  【译】通用呼叫必须先用 I2C_GeneralCallCmd 使能，从机才会对地址 0 作出应答。
  *   the following event is set I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED.  【译】此时硬件置起通用呼叫地址匹配事件，从机据此判断自己正被广播寻址。
  *  【译】这是文档注释的空行，表示上述说明到此结束，下面开始定义具体事件宏。
  */	// 文档注释块到此结束，下一行开始是真正的宏定义代码。

/* --EV1  (all the events below are variants of EV1) */	// EV1 事件组：下面这些宏都是 EV1 的不同变体，本质是比较状态寄存器。
/* 1) Case of One Single Address managed by the slave */	// 第一种情形：从机只用一个自身地址，分接收和发送两个地址匹配事件。
#define  I2C_EVENT_SLAVE_RECEIVER_ADDRESS_MATCHED          ((uint32_t)0x00020002) /* BUSY and ADDR flags */	// 从机接收模式地址匹配：数值含总线忙和地址标志，供事件比较使用。
#define  I2C_EVENT_SLAVE_TRANSMITTER_ADDRESS_MATCHED       ((uint32_t)0x00060082) /* TRA, BUSY, TXE and ADDR flags */	// 从机发送模式地址匹配：还含发送模式和发送寄存器空这两个标志位。

/* 2) Case of Dual address managed by the slave */	// 第二种情形：从机启用了双地址，第二个地址被主机寻址时使用这些事件。
#define  I2C_EVENT_SLAVE_RECEIVER_SECONDADDRESS_MATCHED    ((uint32_t)0x00820000)  /* DUALF and BUSY flags */	// 从机接收模式第二地址匹配：含双地址标志和总线忙标志，用于判定。
#define  I2C_EVENT_SLAVE_TRANSMITTER_SECONDADDRESS_MATCHED ((uint32_t)0x00860080)  /* DUALF, TRA, BUSY and TXE flags */	// 从机发送模式第二地址匹配：含双地址、发送模式、总线忙和发送空标志。

/* 3) Case of General Call enabled for the slave */	// 第三种情形：从机使能了通用呼叫，收到地址 0x00 广播时使用这些事件。
#define  I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED        ((uint32_t)0x00120000)  /* GENCALL and BUSY flags */	// 通用呼叫地址匹配事件：含通用呼叫标志和总线忙标志，用于确认广播。

/**  【译】以下一段文档注释集中说明 I2C 通信事件的含义与使用时机。
  * @brief  Communication events  【译】简要说明标签的翻译：本段介绍 I2C 通信过程中各类事件的用途。
  *  【译】文档注释空行，用于把标题与正文内容分开，便于查看。
  * Wait on one of these events when EV1 has already been checked and:  【译】当 EV1 事件已经检查通过后，再等待下面这些事件之一，这就是判断顺序。
  *  【译】文档空行，作用是把总述与从机各模式的分述隔开，层次更清楚。
  * - Slave RECEIVER mode:  【译】从机处于接收模式时，程序要关注 EV2 和 EV4 这两类事件。
  *     - EV2: When the application is expecting a data byte to be received.  【译】EV2：程序正等待接收一个数据字节，接收寄存器非空时就产生此事件。
  *     - EV4: When the application is expecting the end of the communication: master  【译】EV4：程序等待通信结束，主机发出停止条件后数据传送随之停止。
  *       sends a stop condition and data transmission is stopped.  【译】收到停止条件说明本次传输被主机终止，从机应结束当前收发流程。
  *  【译】文档注释空行，用来分隔从机接收模式与发送模式两段说明。
  * - Slave Transmitter mode:  【译】从机处于发送模式时，程序要关注 EV3 和 EV3_2 这两类事件。
  *    - EV3: When a byte has been transmitted by the slave and the application is expecting  【译】EV3：从机已经发完一个字节，程序据此准备下一个要发送的数据。
  *      the end of the byte transmission. The two events I2C_EVENT_SLAVE_BYTE_TRANSMITTED and  【译】字节发送完成和正在发送这两个事件含义相近，区别在判断的时机不同。
  *      I2C_EVENT_SLAVE_BYTE_TRANSMITTING are similar. The second one can optionally be  【译】后一个事件可在软件来不及在字节传完前处理 EV3 时作补充判断。
  *      used when the user software doesn't guarantee the EV3 is managed before the  【译】若软件不能保证在当前字节传完前响应 EV3，就可以改用后一个事件。
  *      current byte end of transfer.  【译】这句接上句：即在当前字节传输结束之前，软件可能来不及处理 EV3 事件。
  *    - EV3_2: When the master sends a NACK in order to tell slave that data transmission  【译】EV3_2：主机用非应答通知从机，数据传送必须结束，也就是让从机停止发送。
  *      shall end (before sending the STOP condition). In this case slave has to stop sending  【译】非应答发生在停止条件之前；此时从机必须停止继续发送数据字节。
  *      data bytes and expect a Stop condition on the bus.  【译】从机停止发送后要转为等待总线上的停止条件，本次通信随即结束。
  *  【译】文档注释空行，用于把事件说明与下面的注意事项分开。
  *  @note In case the  user software does not guarantee that the event EV2 is  【译】注意标签的翻译：若软件可能来不及在字节传完前处理 EV2，需另作处理。
  *  managed before the current byte end of transfer, then user may check on EV2  【译】若软件来不及在当前字节传完前处理 EV2，用户可以改为同时检查两项。
  *  and BTF flag at the same time (ie. (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_BTF)).  【译】也就是把字节接收事件与字节传输完成标志按位或起来一起判断。
  * In this case the communication may be slower.  【译】这样判断更稳妥，但通信速度会变慢，属于用速度换可靠性的做法。
  *  【译】文档注释的空行，此处只有一个星号，用于收尾排版。
  */	// 这段关于事件的文档注释结束，接下来定义具体的从机事件宏。

/* Slave RECEIVER mode --------------------------*/	// 从机接收模式的事件分组标记，下面先定义 EV2，再定义 EV4。
/* --EV2 */	// EV2 事件标签：表示从机等待接收一个数据字节的时刻。
#define  I2C_EVENT_SLAVE_BYTE_RECEIVED                     ((uint32_t)0x00020040)  /* BUSY and RXNE flags */	// 从机收到一个字节：总线忙且接收寄存器非空时成立，可据此读取数据。
/* --EV4  */	// EV4 事件标签：表示从机等待通信结束、即主机发停止条件的时刻。
#define  I2C_EVENT_SLAVE_STOP_DETECTED                     ((uint32_t)0x00000010)  /* STOPF flag */	// 从机检测到停止条件：只看停止标志是否置位，成立说明本次通信结束。

/* Slave TRANSMITTER mode -----------------------*/	// 从机发送模式的事件分组标记，下面依次定义 EV3 和 EV3_2。
/* --EV3 */	// EV3 事件标签：表示一个字节已经从从机发送出去的时刻。
#define  I2C_EVENT_SLAVE_BYTE_TRANSMITTED                  ((uint32_t)0x00060084)  /* TRA, BUSY, TXE and BTF flags */	// 从机字节发送完成：含发送模式、总线忙、发送空和字节传输完成标志。
#define  I2C_EVENT_SLAVE_BYTE_TRANSMITTING                 ((uint32_t)0x00060080)  /* TRA, BUSY and TXE flags */	// 从机字节正在发送：比上一个少了传输完成标志，判断条件更宽松。
/* --EV3_2 */	// EV3_2 事件标签：表示主机用非应答告诉从机停止发送的时刻。
#define  I2C_EVENT_SLAVE_ACK_FAILURE                       ((uint32_t)0x00000400)  /* AF flag */	// 从机应答失败：应答失败标志置位，说明主机没有应答本次发送。

/*===========================      End of Events Description           ==========================================*/	// 事件定义部分到此结束，这行是分隔用的注释横线，没有代码作用。

#define IS_I2C_EVENT(EVENT) (((EVENT) == I2C_EVENT_SLAVE_TRANSMITTER_ADDRESS_MATCHED) || /* 参数合法性检查宏：判断传入的事件值是否属于已定义的 I2C 事件之一。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_RECEIVER_ADDRESS_MATCHED) || /* 再比较从机接收模式地址匹配事件，相等则参数合法、检查通过。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_TRANSMITTER_SECONDADDRESS_MATCHED) || /* 继续比较从机第二地址发送模式匹配事件，双地址模式下使用。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_RECEIVER_SECONDADDRESS_MATCHED) || /* 继续比较从机第二地址接收模式匹配事件，同样属于合法取值。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED) || /* 继续比较从机通用呼叫地址匹配事件，广播寻址时使用该值。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_BYTE_RECEIVED) || /* 继续比较从机收到一个字节的事件，从机接收数据时常用它判断。 */ \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_DUALF)) || /* 在字节接收事件上叠加双地址标志，用于第二地址下的接收判断。 */ \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_GENCALL)) || /* 在字节接收事件上叠加通用呼叫标志，用于广播寻址下的接收判断。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_BYTE_TRANSMITTED) || /* 继续比较从机字节发送完成事件，判断从机是否已把数据发出去。 */ \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_TRANSMITTED | I2C_FLAG_DUALF)) || /* 在发送完成事件上叠加双地址标志，用于第二地址下的发送判断。 */ \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_TRANSMITTED | I2C_FLAG_GENCALL)) || /* 在发送完成事件上叠加通用呼叫标志，用于广播寻址下的发送判断。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_STOP_DETECTED) || /* 继续比较从机检测到停止条件的事件，通信结束时会出现该值。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_MODE_SELECT) || /* 继续比较主机模式选择事件，主机产生起始条件后会得到该值。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED) || /* 继续比较主机发送模式已选中事件，主机寻址完成后进入发送状态。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED) || /* 继续比较主机接收模式已选中事件，主机寻址完成后进入接收状态。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_BYTE_RECEIVED) || /* 继续比较主机收到一个字节的事件，主机接收数据时查询它。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_BYTE_TRANSMITTED) || /* 继续比较主机字节发送完成事件，发送结束时该事件成立。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_BYTE_TRANSMITTING) || /* 继续比较主机字节正在发送事件，发送过程中即可查到该值。 */ \
                             ((EVENT) == I2C_EVENT_MASTER_MODE_ADDRESS10) || /* 继续比较主机十位地址模式事件，使用十位地址寻址时出现。 */ \
                             ((EVENT) == I2C_EVENT_SLAVE_ACK_FAILURE))	// 最后比较从机应答失败事件，右括号收尾，表示整个判断表达式结束。
/**  【译】开始一段文档注释，只为给下面的分组关闭标记提供注释容器。
  * @}  【译】分组结束标记：关闭上面的 I2C 事件定义分组，该组内容到此为止。
  */	// 文档注释的结束符号，本段注释到此闭合，后面是空行。

/** @defgroup I2C_own_address1  【译】开启新分组：本组只定义自身地址 1 的合法性检查宏。
  * @{  【译】分组开始标记，表示下面这些内容属于同一个文档分组。
  */	// 分组说明注释结束，随后写真正的宏定义代码。

#define IS_I2C_OWN_ADDRESS1(ADDRESS1) ((ADDRESS1) <= 0x3FF)	// 检查自身地址 1 的取值：地址不能超过十位能表示的最大值 0x3FF。
/**  【译】开始一段注释，用于关闭上方的自身地址参数检查分组。
  * @}  【译】分组结束标记，表示自身地址检查这一组的内容已经写完。
  */	// 注释闭合符号，这段关闭分组用的注释到此结束。

/** @defgroup I2C_clock_speed  【译】开启新分组：本组定义 I2C 时钟速度参数的合法性检查宏。
  * @{  【译】分组开始标记，表示下面是同一组与时钟速度有关的内容。
  */	// 分组说明注释结束，下面紧接时钟速度的检查宏。

#define IS_I2C_CLOCK_SPEED(SPEED) (((SPEED) >= 0x1) && ((SPEED) <= 400000))	// 检查时钟速度取值：必须不小于 1 赫兹且不大于 40 万赫兹。
/**  【译】开始一段注释，用于关闭上面的时钟速度参数检查分组。
  * @}  【译】分组结束标记，表示时钟速度检查这一组内容已经写完。
  */	// 注释闭合符号，这段关闭分组用的注释到此结束。

/**  【译】开始一段注释，作用是把上面两个参数分组统一收尾。
  * @}  【译】分组结束标记，关闭包含上述参数检查宏的那个大分组。
  */	// 注释闭合符号，这段用于收尾的注释到此结束。

/** @defgroup I2C_Exported_Macros  【译】开启新分组：本组原本用于放置对外提供的宏，实际内容为空。
  * @{  【译】分组开始标记，表示下面属于对外宏这一组。
  */	// 分组说明注释结束，本组没有具体的宏定义。

/**  【译】开始一段注释，用于关闭上方内容为空的对外宏分组。
  * @}  【译】分组结束标记，关闭对外宏分组，说明该组没有成员。
  */	// 注释闭合符号，这段收尾注释到此结束。

/** @defgroup I2C_Exported_Functions  【译】开启新分组：下面列出本文件对外提供的全部 I2C 库函数声明。
  * @{  【译】分组开始标记，表示后续函数声明都属于同一组。
  */	// 分组说明注释结束，紧接着就是各个函数的原型声明。

void I2C_DeInit(I2C_TypeDef* I2Cx);	// 函数声明：把指定 I2C 外设的寄存器恢复为复位默认值，参数填 I2C1 或 I2C2。
void I2C_Init(I2C_TypeDef* I2Cx, I2C_InitTypeDef* I2C_InitStruct);	// 函数声明：用结构体参数初始化 I2C，配置时钟、地址、占空比等。
void I2C_StructInit(I2C_InitTypeDef* I2C_InitStruct);	// 函数声明：给初始化结构体填默认值，防止成员未赋值导致配置错乱。
void I2C_Cmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭 I2C 外设，参数填 ENABLE 或 DISABLE。
void I2C_DMACmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭 I2C 的 DMA 请求，用直接存储器访问搬数据时打开。
void I2C_DMALastTransferCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：设置最后一次传输，让 DMA 在结束时自动发出停止条件。
void I2C_GenerateSTART(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：由软件产生起始条件，主机开始一次通信时调用。
void I2C_GenerateSTOP(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：由软件产生停止条件，用来结束一次通信并释放总线。
void I2C_AcknowledgeConfig(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭应答，接收数据时一般要保持应答使能。
void I2C_OwnAddress2Config(I2C_TypeDef* I2Cx, uint8_t Address);	// 函数声明：配置从机第二个自身地址，参数给七位地址值。
void I2C_DualAddressCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭双地址模式，允许从机响应两个自身地址。
void I2C_GeneralCallCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭通用呼叫，收到地址 0 的广播时才会响应。
void I2C_ITConfig(I2C_TypeDef* I2Cx, uint16_t I2C_IT, FunctionalState NewState);	// 函数声明：配置并打开指定的 I2C 中断，第二个参数是中断源掩码。
void I2C_SendData(I2C_TypeDef* I2Cx, uint8_t Data);	// 函数声明：向数据寄存器写一个字节，用于主机或从机发送数据。
uint8_t I2C_ReceiveData(I2C_TypeDef* I2Cx);	// 函数声明：从数据寄存器读出一个字节，接收数据时调用。
void I2C_Send7bitAddress(I2C_TypeDef* I2Cx, uint8_t Address, uint8_t I2C_Direction);	// 函数声明：发送七位地址，第三个参数指明本次是发送还是接收方向。
uint16_t I2C_ReadRegister(I2C_TypeDef* I2Cx, uint8_t I2C_Register);	// 函数声明：读取指定寄存器的值，主要用于调试时查看寄存器内容。
void I2C_SoftwareResetCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：软件复位 I2C，总线卡死或出错时用它恢复外设状态。
void I2C_NACKPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_NACKPosition);	// 函数声明：设置非应答位的位置，决定第几个字节之后回非应答。
void I2C_SMBusAlertConfig(I2C_TypeDef* I2Cx, uint16_t I2C_SMBusAlert);	// 函数声明：配置 SMBus 总线告警，选择告警信号来自哪个引脚。
void I2C_TransmitPEC(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭数据包校验传送，发送时自动附带校验字节。
void I2C_PECPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_PECPosition);	// 函数声明：设置校验字节的位置，决定它在当前字节前还是后发送。
void I2C_CalculatePEC(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：让硬件计算数据包校验值，收发过程中会自动更新。
uint8_t I2C_GetPEC(I2C_TypeDef* I2Cx);	// 函数声明：读回硬件算出的数据包校验值，用于校验收发是否正确。
void I2C_ARPCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭地址应答，让从机对任意地址都回应答。
void I2C_StretchClockCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);	// 函数声明：使能或关闭时钟延展，从机来不及时可拉低时钟线等待。
void I2C_FastModeDutyCycleConfig(I2C_TypeDef* I2Cx, uint16_t I2C_DutyCycle);	// 函数声明：配置快速模式的占空比，两个可选值决定高低电平比例。

/**  【译】下面用一段较长的文档注释，说明 I2C 状态监测的三种方式。
 * @brief  【译】文档注释中的简要说明标签，本行不带具体内容，只作分节引入。
 ****************************************************************************************  【译】一排星号组成的分隔线，用于把标题与上下文隔开，无代码含义。
 *  【译】文档注释的空行，只有起始星号，用来留白。
 *                         I2C State Monitoring Functions  【译】本段标题：I2C 状态监测函数，下面说明这些函数的使用方法。
 *  【译】文档注释中只有星号和空格的留白行，起排版作用。
 ****************************************************************************************  【译】又一排星号分隔线，标志标题区结束、正文说明开始。
 * This I2C driver provides three different ways for I2C state monitoring  【译】说明本驱动提供三种不同的 I2C 状态监测方式，可按需选择。
 *  depending on the application requirements and constraints:  【译】选择依据是应用的具体需求和限制条件，接着逐一介绍三种方式。
 *  【译】文档注释的留白行，仅含星号与空格，用来分段。
 *  【译】文档注释的留白行，只有星号，用于让后面编号条目更醒目。
 * 1) Basic state monitoring:  【译】第一种方式：基础状态监测，直接比较状态寄存器与给定事件。
 *    Using I2C_CheckEvent() function:  【译】使用 I2C_CheckEvent 函数完成基础状态监测，用法见下面说明。
 *    It compares the status registers (SR1 and SR2) content to a given event  【译】该函数把两个状态寄存器的内容与给定的事件值逐位比较。
 *    (can be the combination of one or more flags).  【译】给定事件可以是一个标志，也可以是多个标志按位或的组合。
 *    It returns SUCCESS if the current status includes the given flags  【译】当前状态包含全部给定标志时函数返回成功，表示事件已发生。
 *    and returns ERROR if one or more flags are missing in the current status.  【译】只要缺少任意一个标志就返回错误，程序据此继续等待。
 *    - When to use:  【译】使用场合：下面说明该函数适合用在哪些地方。
 *      - This function is suitable for most applications as well as for startup  【译】适合大多数应用，也适合启动阶段的流程，因为事件定义明确。
 *      activity since the events are fully described in the product reference manual  【译】各事件的详细含义在产品参考手册中有完整说明，可对照查阅。
 *      (RM0008).  【译】参考手册编号为 RM0008，查事件定义时以它为准。
 *      - It is also suitable for users who need to define their own events.  【译】同样适合需要自己定义事件取值的用户，可自定义判断条件。
 *    - Limitations:  【译】局限之处：下面说明该函数存在的不足，使用时要注意。
 *      - If an error occurs (ie. error flags are set besides to the monitored flags),  【译】若除被监测标志外还置位了错误标志，函数可能仍然判为成功。
 *        the I2C_CheckEvent() function may return SUCCESS despite the communication  【译】这时通信实际可能已经挂起或数据出错，但函数并不报告问题。
 *        hold or corrupted real state.  【译】所以仅靠该函数无法发现总线异常，可靠性上存在隐患。
 *        In this case, it is advised to use error interrupts to monitor the error  【译】遇到这种情况建议改用错误中断来监视错误事件的发生。
 *        events and handle them in the interrupt IRQ handler.  【译】在中断服务函数里处理错误，能及时把总线恢复为正常状态。
 *  【译】文档注释的留白行，用于分开局限说明与下面的注意事项。
 *        @note  【译】注意事项标签，下面列出处理错误时推荐使用的几个函数。
 *        For error management, it is advised to use the following functions:  【译】进行错误管理时，建议按下面几个步骤调用相应的库函数。
 *          - I2C_ITConfig() to configure and enable the error interrupts (I2C_IT_ERR).  【译】先用 I2C_ITConfig 配置并使能错误中断，参数指明错误中断源。
 *          - I2Cx_ER_IRQHandler() which is called when the error interrupt occurs.  【译】错误中断发生后会进入对应服务函数，函数名中的 x 是外设编号。
 *            Where x is the peripheral instance (I2C1, I2C2 ...)  【译】x 代表具体的 I2C 外设实例，写代码时要换成 1 或 2 等编号。
 *          - I2C_GetFlagStatus() or I2C_GetITStatus() to be called into I2Cx_ER_IRQHandler()  【译】在中断服务函数里调用查标志或查中断状态函数，用来定位错误来源。
 *            in order to determine which error occurred.  【译】这样做的目的是确定究竟发生了哪一种错误，便于分别处理。
 *          - I2C_ClearFlag() or I2C_ClearITPendingBit() and/or I2C_SoftwareResetCmd()  【译】确认后调用清标志或清中断挂起位的函数，避免反复进入中断。
 *            and/or I2C_GenerateStop() in order to clear the error flag and source,  【译】必要时再配合软件复位和产生停止条件的函数，彻底释放总线。
 *            and return to correct communication status.  【译】这样能把错误标志和错误源清掉，让通信回到正确状态。
 *  【译】文档注释的留白行，用于结束错误处理说明这一段。
 *  【译】文档注释的留白行，只有星号，用来分隔第一与第二种方式。
 *  2) Advanced state monitoring:  【译】第二种方式：高级状态监测，一次取出两个状态寄存器的完整内容。
 *     Using the function I2C_GetLastEvent() which returns the image of both status  【译】使用 I2C_GetLastEvent 函数，它返回两个状态寄存器的合成镜像。
 *     registers in a single word (uint32_t) (Status Register 2 value is shifted left  【译】合成结果放在一个三十二位无符号整数里，高十六位放状态寄存器二。
 *     by 16 bits and concatenated to Status Register 1).  【译】状态寄存器二左移十六位后与状态寄存器一拼接，得到完整状态字。
 *     - When to use:  【译】使用场合：下面说明这种高级方式适合什么情况。
 *       - This function is suitable for the same applications above but it allows to  【译】适合与前面相同的应用，但能弥补只查单个标志时的不足。
 *         overcome the limitations of I2C_GetFlagStatus() function (see below).  【译】它绕过了逐个查标志的局限，可以一次看到全部状态位。
 *         The returned value could be compared to events already defined in the  【译】返回值可以直接与库中已定义的事件值比较，判断是否匹配。
 *         library (stm32f10x_i2c.h) or to custom values defined by user.  【译】也可以与自己定义的数值比较，灵活性更高，便于定制判断。
 *       - This function is suitable when multiple flags are monitored at the same time.  【译】需要同时监测多个标志时，用这种方式最方便。
 *       - At the opposite of I2C_CheckEvent() function, this function allows user to  【译】与基础方式相反，它把何时认为事件成立的判断权交给用户。
 *         choose when an event is accepted (when all events flags are set and no  【译】用户可以要求全部标志都置位且没有其他标志置位的严格条件。
 *         other flags are set or just when the needed flags are set like  【译】也可以放宽条件，只要求所需标志置位，两种做法自由选择。
 *         I2C_CheckEvent() function).  【译】后一种宽松做法与基础监测函数的效果一致，按需取舍即可。
 *     - Limitations:  【译】局限之处：这种高级方式也有需要注意的地方。
 *       - User may need to define his own events.  【译】用户可能需要自己定义专用的事件值，库中没有现成的组合。
 *       - Same remark concerning the error management is applicable for this  【译】错误管理方面的提醒同样适用于这种高级监测方式。
 *         function if user decides to check only regular communication flags (and  【译】若只检查正常通信标志而不看错误标志，仍可能漏判故障。
 *         ignores error flags).  【译】被忽略的错误标志会让程序误以为一切正常，需要额外留意。
 *  【译】文档注释的留白行，用于分隔第二种与第三种方式。
 *  【译】文档注释的留白行，只有星号，起排版作用。
 *  3) Flag-based state monitoring:  【译】第三种方式：基于单个标志的状态监测，逐个查看标志位。
 *     Using the function I2C_GetFlagStatus() which simply returns the status of  【译】使用 I2C_GetFlagStatus 函数，它只返回某一个标志的状态。
 *     one single flag (ie. I2C_FLAG_RXNE ...).  【译】例如查询接收寄存器非空标志，就能知道是否可以读取数据。
 *     - When to use:  【译】使用场合：下面说明这种逐标志查询方式的适用场景。
 *        - This function could be used for specific applications or in debug phase.  【译】可用于特定应用，也适合在调试阶段逐位确认硬件状态。
 *        - It is suitable when only one flag checking is needed (most I2C events  【译】只需要检查一个标志时最合适，简单直接、代码也好写。
 *          are monitored through multiple flags).  【译】但多数 I2C 事件要靠多个标志共同判断，单看一个往往不够。
 *     - Limitations:  【译】局限之处：下面说明逐标志查询的副作用与不足。
 *        - When calling this function, the Status register is accessed. Some flags are  【译】调用该函数会访问状态寄存器，而访问动作本身可能改变标志。
 *          cleared when the status register is accessed. So checking the status  【译】有些标志在读取状态寄存器时会被自动清除，这是硬件特性。
 *          of one Flag, may clear other ones.  【译】所以查询一个标志时可能顺带清掉了其他标志，导致信息丢失。
 *        - Function may need to be called twice or more in order to monitor one  【译】要判断一个完整事件，可能需要反复调用多次才能凑齐各个标志。
 *          single event.  【译】频繁调用既费时间又可能丢信息，这是该方式的主要缺点。
 *  【译】文档注释的留白行，本段关于三种监测方式的说明到此结束。
 */	// 大段说明注释的闭合符号，下面开始写具体的函数声明。

/**  【译】开始一段注释，用来引出下面第一种状态监测函数的声明。
 *  【译】文档注释的留白行，只有星号，起排版作用。
 *  1) Basic state monitoring  【译】小标题：第一种基础状态监测，对应下面的检查事件函数。
 *******************************************************************************  【译】星号分隔线，用来把标题与函数声明隔开，无代码含义。
 */	// 本段注释闭合，紧接着声明检查事件的函数原型。
ErrorStatus I2C_CheckEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT);	// 声明基础状态监测函数：比较当前状态与给定事件，返回成功或错误。
/**  【译】开始一段注释，用来引出下面第二种状态监测函数的声明。
 *  【译】文档注释的留白行，只有星号，起排版作用。
 *  2) Advanced state monitoring  【译】小标题：第二种高级状态监测，对应下面的取最后事件函数。
 *******************************************************************************  【译】星号分隔线，用于把标题与函数声明分开，没有代码作用。
 */	// 本段注释闭合，紧接着声明返回状态合成字的函数原型。
uint32_t I2C_GetLastEvent(I2C_TypeDef* I2Cx);	// 声明高级状态监测函数：返回两个状态寄存器拼接后的完整状态字。
/**  【译】开始一段注释，用来引出下面第三种状态监测函数的声明。
 *  【译】文档注释的留白行，只有星号，起排版作用。
 *  3) Flag-based state monitoring  【译】小标题：第三种基于单个标志的状态监测，对应下面的查标志函数。
 *******************************************************************************  【译】星号分隔线，用于分隔标题与函数声明，不含代码逻辑。
 */	// 本段注释闭合，紧接着声明查询单个标志的函数原型。
FlagStatus I2C_GetFlagStatus(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG);	// 声明逐标志查询函数：返回指定标志是置位还是复位的状态。
/**  【译】开始一段注释，用于引出下面几个清除与查询中断的函数。
 *  【译】文档注释的留白行，只有星号，起排版作用。
 *******************************************************************************  【译】星号分隔线，表示说明结束，下面直接给出函数声明。
 */	// 注释闭合符号，这段说明状态的注释到此结束。

void I2C_ClearFlag(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG);	// 声明清标志函数：清除指定的 I2C 标志位，第二个参数是标志掩码。
ITStatus I2C_GetITStatus(I2C_TypeDef* I2Cx, uint32_t I2C_IT);	// 声明查中断状态函数：判断指定中断是否发生，返回置位或复位。
void I2C_ClearITPendingBit(I2C_TypeDef* I2Cx, uint32_t I2C_IT);	// 声明清中断挂起位函数：清除指定中断的挂起标志，防止重复进中断。

#ifdef __cplusplus	// C++ 编译条件判断：用 C++ 编译器编译时，需按 C++ 规则处理。
}	// 与前面配对的右大括号，用于结束 C++ 下的外部声明包裹。
#endif	// 结束 C++ 条件编译，普通 C 编译器不会编译上面的括号。

#endif /*__STM32F10x_I2C_H */	// 头文件包含保护结束，防止本文件被重复包含造成重复定义。
/**  【译】开始一段注释，用于关闭最外层的说明分组。
  * @}  【译】分组结束标记，关闭本文件最外层的 I2C 驱动分组。
  */	// 注释闭合符号，这段收尾注释到此结束。

/**  【译】开始一段注释，用于关闭上一层的说明分组。
  * @}  【译】分组结束标记，表示该层分组的内容也已经写完。
  */	// 注释闭合符号，这段收尾注释到此结束。

/**  【译】开始又一段注释，用于关闭下层的说明分组。
  * @}  【译】分组结束标记，逐层收尾，保证每个分组都有对应结束。
  */	// 注释闭合符号，这段收尾注释到此结束。

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束注释：标明版权归 ST 公司所有，本行是文件最后一行。
