/**  【译】文档注释块的开始，下面集中说明本文件的用途和版本信息
  ******************************************************************************
  * @file    stm32f10x_spi.h  【译】文件名称：stm32f10x_spi.h，这是 SPI 串行外设接口的库头文件
  * @author  MCD Application Team  【译】编写单位：MCD 应用团队，也就是 ST 公司官方固件库的作者
  * @version V3.5.0  【译】版本号：V3.5.0，对应标准外设库的 3.5.0 版本，比较常用
  * @date    11-March-2011  【译】发布日期：2011 年 3 月 11 日，这是该版本的定稿时间
  * @brief   This file contains all the functions prototypes for the SPI firmware  【译】内容简介：本文件包含 SPI 固件库所有函数原型的声明
  *          library.  【译】续上句：即串行外设接口固件库的函数原型都写在本文件里
  ******************************************************************************
  * @attention  【译】注意事项标记：下面几行是法律声明与版权信息，与本工程无关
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 宏定义说明：用条件编译防止本头文件被重复包含，避免重复定义
#ifndef __STM32F10x_SPI_H	// 条件编译判断：若没定义过这个宏，说明本文件是第一次被包含
#define __STM32F10x_SPI_H	// 定义包含标志宏：第二次包含时上面的条件不成立，内容被跳过

#ifdef __cplusplus	// 判断当前是否由 C++ 编译器编译，以便决定函数名的链接方式
 extern "C" {	// 告诉 C++ 编译器按 C 语言规则链接下面的函数，防止名字被改编
#endif	// 结束 C++ 编译条件判断，用 C 语言编译时这一段不参与

/* Includes ------------------------------------------------------------------*/	// 头文件包含说明：下面是本文件需要依赖的头文件
#include "stm32f10x.h"	// 包含芯片总头文件，里面定义了寄存器地址和各外设的结构体类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】注释分组开始：STM32F10x 标准外设驱动库的总分组
  * @{
  */

/** @addtogroup SPI  【译】注释分组开始：SPI 串行外设接口部分，下面的内容都属于它
  * @{
  */ 

/** @defgroup SPI_Exported_Types  【译】注释分组开始：SPI 对外导出的数据类型，即结构体定义部分
  * @{
  */

/** 
  * @brief  SPI Init structure definition  【译】结构体简介：SPI 初始化参数结构体的定义，用来填写配置参数
  */

typedef struct	// 开始定义 SPI 初始化结构体，把各项配置集中在一个变量里填写
{
  uint16_t SPI_Direction;           /*!< Specifies the SPI unidirectional or bidirectional data mode.  【译】成员 SPI_Direction：指定数据方向，取两线全双工或单线单向模式
                                         This parameter can be a value of @ref SPI_data_direction */	// 该参数可填数据方向分组的宏，例如两线全双工或两线只收

  uint16_t SPI_Mode;                /*!< Specifies the SPI operating mode.  【译】成员 SPI_Mode：指定 SPI 工作在主机模式还是从机模式
                                         This parameter can be a value of @ref SPI_mode */	// 该参数可填主从模式分组的宏，单片机一般选主机模式

  uint16_t SPI_DataSize;            /*!< Specifies the SPI data size.  【译】成员 SPI_DataSize：指定一次收发数据的宽度是 8 位还是 16 位
                                         This parameter can be a value of @ref SPI_data_size */	// 该参数可填数据位宽分组的宏，多数外设用 8 位

  uint16_t SPI_CPOL;                /*!< Specifies the serial clock steady state.  【译】成员 SPI_CPOL：指定串行时钟空闲时的稳态电平，也就是极性
                                         This parameter can be a value of @ref SPI_Clock_Polarity */	// 该参数可填时钟极性分组的宏，必须与从机器件的要求一致

  uint16_t SPI_CPHA;                /*!< Specifies the clock active edge for the bit capture.  【译】成员 SPI_CPHA：指定在第几个时钟边沿采样数据，也就是相位
                                         This parameter can be a value of @ref SPI_Clock_Phase */	// 该参数可填时钟相位分组的宏，第一边沿或第二边沿要与从机相同

  uint16_t SPI_NSS;                 /*!< Specifies whether the NSS signal is managed by  【译】成员 SPI_NSS：指定片选信号由硬件引脚管理还是软件位管理
                                         hardware (NSS pin) or by software using the SSI bit.  【译】硬件方式由 NSS 引脚自动控制，软件方式用内部 SSI 位代替
                                         This parameter can be a value of @ref SPI_Slave_Select_management */	// 该参数可填片选管理分组的宏，接多个从机时通常选软件方式
 
  uint16_t SPI_BaudRatePrescaler;   /*!< Specifies the Baud Rate prescaler value which will be  【译】成员 SPI_BaudRatePrescaler：指定分频系数，决定通信时钟的快慢
                                         used to configure the transmit and receive SCK clock.  【译】分频越小时钟越快，太快可能读错数据，要按从机器件手册选取
                                         This parameter can be a value of @ref SPI_BaudRate_Prescaler.  【译】该参数可填波特率预分频分组的宏，只能取 2 到 256 的整分频值
                                         @note The communication clock is derived from the master  【译】注释提醒：通信时钟由主机时钟分频得到，从机不需要设置这一项
                                               clock. The slave clock does not need to be set. */	// 续上句：从机模式下分频参数无效，但仍要填一个合法值占位

  uint16_t SPI_FirstBit;            /*!< Specifies whether data transfers start from MSB or LSB bit.  【译】成员 SPI_FirstBit：指定先发最高位还是先发最低位，即传输顺序
                                         This parameter can be a value of @ref SPI_MSB_LSB_transmission */	// 该参数可填传输顺序分组的宏，多数 SPI 器件要求高位先行

  uint16_t SPI_CRCPolynomial;       /*!< Specifies the polynomial used for the CRC calculation. */	// 成员 SPI_CRCPolynomial：指定 CRC 校验计算所使用的多项式
}SPI_InitTypeDef;	// 结构体定义结束，类型名 SPI_InitTypeDef，供初始化函数调用

/** 
  * @brief  I2S Init structure definition  【译】结构体简介：I2S 音频接口初始化参数结构体的定义
  */

typedef struct	// 开始定义 I2S 初始化结构体，用于配置音频通信的各项参数
{

  uint16_t I2S_Mode;         /*!< Specifies the I2S operating mode.  【译】成员 I2S_Mode：指定 I2S 工作方式，即主机或从机的发送接收
                                  This parameter can be a value of @ref I2S_Mode */	// 该参数可填 I2S 模式分组的宏，例如主机发送或从机接收

  uint16_t I2S_Standard;     /*!< Specifies the standard used for the I2S communication.  【译】成员 I2S_Standard：指定 I2S 通信所遵循的时序标准，如飞利浦标准
                                  This parameter can be a value of @ref I2S_Standard */	// 该参数可填标准分组的宏，飞利浦标准最常用，另有 MSB 与 PCM

  uint16_t I2S_DataFormat;   /*!< Specifies the data format for the I2S communication.  【译】成员 I2S_DataFormat：指定每个音频声道数据的有效位数
                                  This parameter can be a value of @ref I2S_Data_Format */	// 该参数可填数据格式分组的宏，如 16 位或 24 位，要与音频器件一致

  uint16_t I2S_MCLKOutput;   /*!< Specifies whether the I2S MCLK output is enabled or not.  【译】成员 I2S_MCLKOutput：指定是否输出主时钟给外部音频器件使用
                                  This parameter can be a value of @ref I2S_MCLK_Output */	// 该参数可填主时钟输出分组的宏，使能后引脚会持续输出时钟

  uint32_t I2S_AudioFreq;    /*!< Specifies the frequency selected for the I2S communication.  【译】成员 I2S_AudioFreq：指定音频采样率，单位是赫兹，数值较大
                                  This parameter can be a value of @ref I2S_Audio_Frequency */	// 该参数可填音频频率分组的宏，例如 44100 代表 44.1 千赫兹

  uint16_t I2S_CPOL;         /*!< Specifies the idle state of the I2S clock.  【译】成员 I2S_CPOL：指定 I2S 时钟空闲时保持的电平状态
                                  This parameter can be a value of @ref I2S_Clock_Polarity */	// 该参数可填 I2S 时钟极性分组的宏，低电平或高电平空闲
}I2S_InitTypeDef;	// 结构体定义结束，类型名 I2S_InitTypeDef，供 I2S 初始化函数使用

/**
  * @}
  */

/** @defgroup SPI_Exported_Constants  【译】注释分组开始：SPI 对外导出的常量宏，也就是各项配置的可填值
  * @{
  */

#define IS_SPI_ALL_PERIPH(PERIPH) (((PERIPH) == SPI1) || /* 参数检查宏：判断传入的外设是不是 SPI1、SPI2、SPI3 之一 */ \
                                   ((PERIPH) == SPI2) || /* 条件续行：外设等于 SPI2 时该判断也成立，用于形成或关系 */ \
                                   ((PERIPH) == SPI3))	// 条件续行：外设等于 SPI3 时也成立，三者任意一个都能通过检查

#define IS_SPI_23_PERIPH(PERIPH) (((PERIPH) == SPI2) || /* 参数检查宏：判断传入的外设是不是 SPI2 或 SPI3，用于部分功能 */ \
                                  ((PERIPH) == SPI3))	// 条件续行：外设等于 SPI3 时该判断也成立，二选一即可

/** @defgroup SPI_data_direction  【译】注释分组开始：SPI 数据方向的可选宏，决定用几根线收发
  * @{
  */
  
#define SPI_Direction_2Lines_FullDuplex ((uint16_t)0x0000)	// 两线全双工模式：标准接法，收发各一根线可同时工作，最常用
#define SPI_Direction_2Lines_RxOnly     ((uint16_t)0x0400)	// 两线只收模式：时钟照常输出但只接收，用于只读不写的场合
#define SPI_Direction_1Line_Rx          ((uint16_t)0x8000)	// 单线只收模式：只用一根数据线接收，节省引脚但速度较慢
#define SPI_Direction_1Line_Tx          ((uint16_t)0xC000)	// 单线只发模式：只用一根数据线发送，适合只写不读的显示器件
#define IS_SPI_DIRECTION_MODE(MODE) (((MODE) == SPI_Direction_2Lines_FullDuplex) || /* 参数检查宏：判断数据方向取值是否落在这四个合法选项之中 */ \
                                     ((MODE) == SPI_Direction_2Lines_RxOnly) || /* 条件续行：方向为两线只收时该判断也成立，属于合法取值 */ \
                                     ((MODE) == SPI_Direction_1Line_Rx) || /* 条件续行：方向为单线只收时该判断也成立，属于合法取值 */ \
                                     ((MODE) == SPI_Direction_1Line_Tx))	// 条件续行：方向为单线只发时也成立，四个选项都合格
/**
  * @}
  */

/** @defgroup SPI_mode  【译】注释分组开始：SPI 主从模式的可选宏，决定谁产生时钟
  * @{
  */

#define SPI_Mode_Master                 ((uint16_t)0x0104)	// 主机模式：由本机产生时钟并发起通信，单片机通常做主机
#define SPI_Mode_Slave                  ((uint16_t)0x0000)	// 从机模式：时钟由外部主机提供，本机只被动收发数据
#define IS_SPI_MODE(MODE) (((MODE) == SPI_Mode_Master) || /* 参数检查宏：判断模式取值是主机还是从机，二者只能选一个 */ \
                           ((MODE) == SPI_Mode_Slave))	// 条件续行：模式为从机时判断也成立，保证只接受两个合法值
/**
  * @}
  */

/** @defgroup SPI_data_size  【译】注释分组开始：SPI 数据位宽的可选宏，决定一次收发多少位
  * @{
  */

#define SPI_DataSize_16b                ((uint16_t)0x0800)	// 16 位数据宽度：一次收发 16 位，适合数据较宽的器件
#define SPI_DataSize_8b                 ((uint16_t)0x0000)	// 8 位数据宽度：一次收发 8 位，最常用，与多数外设兼容
#define IS_SPI_DATASIZE(DATASIZE) (((DATASIZE) == SPI_DataSize_16b) || /* 参数检查宏：判断数据位宽取值是 16 位还是 8 位 */ \
                                   ((DATASIZE) == SPI_DataSize_8b))	// 条件续行：位宽为 8 位时判断也成立，只允许这两种取值
/**
  * @}
  */ 

/** @defgroup SPI_Clock_Polarity  【译】注释分组开始：SPI 时钟极性的可选宏，决定空闲电平高低
  * @{
  */

#define SPI_CPOL_Low                    ((uint16_t)0x0000)	// 时钟极性低：空闲时 SCK 保持低电平，第一个边沿是上升沿
#define SPI_CPOL_High                   ((uint16_t)0x0002)	// 时钟极性高：空闲时 SCK 保持高电平，第一个边沿是下降沿
#define IS_SPI_CPOL(CPOL) (((CPOL) == SPI_CPOL_Low) || /* 参数检查宏：判断时钟极性取值是否为低或高，不能填别的值 */ \
                           ((CPOL) == SPI_CPOL_High))	// 条件续行：极性为高时判断也成立，两种取值都合法
/**
  * @}
  */

/** @defgroup SPI_Clock_Phase  【译】注释分组开始：SPI 时钟相位的可选宏，决定采样在第几个边沿
  * @{
  */

#define SPI_CPHA_1Edge                  ((uint16_t)0x0000)	// 时钟相位第一边沿：在第一个时钟边沿采样数据，配合极性低最常用
#define SPI_CPHA_2Edge                  ((uint16_t)0x0001)	// 时钟相位第二边沿：在第二个时钟边沿采样数据，需与从机匹配
#define IS_SPI_CPHA(CPHA) (((CPHA) == SPI_CPHA_1Edge) || /* 参数检查宏：判断时钟相位取值是第一边沿还是第二边沿 */ \
                           ((CPHA) == SPI_CPHA_2Edge))	// 条件续行：相位为第二边沿时判断也成立，两种取值都合法
/**
  * @}
  */

/** @defgroup SPI_Slave_Select_management  【译】注释分组开始：SPI 片选管理方式的可选宏，决定谁控制片选
  * @{
  */

#define SPI_NSS_Soft                    ((uint16_t)0x0200)	// 软件片选：片选电平由程序写寄存器位控制，接多个从机时灵活
#define SPI_NSS_Hard                    ((uint16_t)0x0000)	// 硬件片选：由 NSS 引脚电平自动控制，单从机简单场合可用
#define IS_SPI_NSS(NSS) (((NSS) == SPI_NSS_Soft) || /* 参数检查宏：判断片选管理方式取值是软件还是硬件 */ \
                         ((NSS) == SPI_NSS_Hard))	// 条件续行：片选为硬件方式时判断也成立，两种取值都合法
/**
  * @}
  */ 

/** @defgroup SPI_BaudRate_Prescaler  【译】注释分组开始：SPI 通信时钟分频系数的可选宏，决定通信速率
  * @{
  */

#define SPI_BaudRatePrescaler_2         ((uint16_t)0x0000)	// 2 分频：通信时钟等于外设时钟除以 2，速度最快，一般慎用
#define SPI_BaudRatePrescaler_4         ((uint16_t)0x0008)	// 4 分频：通信时钟为外设时钟的四分之一，速率较高
#define SPI_BaudRatePrescaler_8         ((uint16_t)0x0010)	// 8 分频：通信时钟为外设时钟的八分之一，较常用的中速档
#define SPI_BaudRatePrescaler_16        ((uint16_t)0x0018)	// 16 分频：通信时钟为外设时钟的十六分之一，中低速比较稳定
#define SPI_BaudRatePrescaler_32        ((uint16_t)0x0020)	// 32 分频：通信时钟为外设时钟的三十二分之一，适合慢速器件
#define SPI_BaudRatePrescaler_64        ((uint16_t)0x0028)	// 64 分频：通信时钟为外设时钟的六十四分之一，属于低速档
#define SPI_BaudRatePrescaler_128       ((uint16_t)0x0030)	// 128 分频：通信时钟为外设时钟的一百二十八分之一，已经很慢
#define SPI_BaudRatePrescaler_256       ((uint16_t)0x0038)	// 256 分频：通信时钟为外设时钟的二百五十六分之一，最慢最保险
#define IS_SPI_BAUDRATE_PRESCALER(PRESCALER) (((PRESCALER) == SPI_BaudRatePrescaler_2) || /* 参数检查宏：判断分频系数是否是下面八个合法值之一，防止乱填 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_4) || /* 条件续行：分频系数为 4 时该判断也成立，属于合法取值 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_8) || /* 条件续行：分频系数为 8 时该判断也成立，属于合法取值 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_16) || /* 条件续行：分频系数为 16 时该判断也成立，属于合法取值 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_32) || /* 条件续行：分频系数为 32 时该判断也成立，属于合法取值 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_64) || /* 条件续行：分频系数为 64 时该判断也成立，属于合法取值 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_128) || /* 条件续行：分频系数为 128 时该判断也成立，属于合法取值 */ \
                                              ((PRESCALER) == SPI_BaudRatePrescaler_256))	// 条件续行：分频系数为 256 时也成立，八个值都合法
/**
  * @}
  */ 

/** @defgroup SPI_MSB_LSB_transmission  【译】注释分组开始：先发高位还是先发低位的传输顺序可选宏
  * @{
  */

#define SPI_FirstBit_MSB                ((uint16_t)0x0000)	// 高位先行：先发送最高位，多数 SPI 器件采用这种顺序
#define SPI_FirstBit_LSB                ((uint16_t)0x0080)	// 低位先行：先发送最低位，少数器件要求这种顺序
#define IS_SPI_FIRST_BIT(BIT) (((BIT) == SPI_FirstBit_MSB) || /* 参数检查宏：判断传输顺序取值是高位先行还是低位先行 */ \
                               ((BIT) == SPI_FirstBit_LSB))	// 条件续行：低位先行时判断也成立，两种取值都合法
/**
  * @}
  */

/** @defgroup I2S_Mode  【译】注释分组开始：I2S 工作模式的可选宏，区分主机从机与收发
  * @{
  */

#define I2S_Mode_SlaveTx                ((uint16_t)0x0000)	// 从机发送：本机做从机，把音频数据发给外部的主机设备
#define I2S_Mode_SlaveRx                ((uint16_t)0x0100)	// 从机接收：本机做从机，接收外部主机送来的音频数据
#define I2S_Mode_MasterTx               ((uint16_t)0x0200)	// 主机发送：本机产生时钟并向外发送音频数据，常用于放音
#define I2S_Mode_MasterRx               ((uint16_t)0x0300)	// 主机接收：本机产生时钟并接收外部音频数据，常用于录音
#define IS_I2S_MODE(MODE) (((MODE) == I2S_Mode_SlaveTx) || /* 参数检查宏：判断 I2S 模式取值是否属于下面四种合法方式 */ \
                           ((MODE) == I2S_Mode_SlaveRx) || /* 条件续行：从机接收模式时判断也成立，属于合法取值 */ \
                           ((MODE) == I2S_Mode_MasterTx) || /* 条件续行：主机发送模式时判断也成立，属于合法取值 */ \
                           ((MODE) == I2S_Mode_MasterRx) )	// 条件续行：主机接收模式时也成立，四种方式都合格
/**
  * @}
  */

/** @defgroup I2S_Standard  【译】注释分组开始：I2S 时序标准的可选宏，决定帧格式与时序
  * @{
  */

#define I2S_Standard_Phillips           ((uint16_t)0x0000)	// 飞利浦标准：最常见的 I2S 标准，绝大多数音频芯片都支持
#define I2S_Standard_MSB                ((uint16_t)0x0010)	// MSB 标准：高位对齐的格式，用于部分编码解码芯片
#define I2S_Standard_LSB                ((uint16_t)0x0020)	// LSB 标准：低位对齐的格式，数据从最低位开始排列
#define I2S_Standard_PCMShort           ((uint16_t)0x0030)	// PCM 短帧标准：同步脉冲很短的帧格式，常用于电话语音接口
#define I2S_Standard_PCMLong            ((uint16_t)0x00B0)	// PCM 长帧标准：同步脉冲较长的帧格式，一帧装两个声道数据
#define IS_I2S_STANDARD(STANDARD) (((STANDARD) == I2S_Standard_Phillips) || /* 参数检查宏：判断时序标准是否属于上面五种合法标准之一 */ \
                                   ((STANDARD) == I2S_Standard_MSB) || /* 条件续行：选择 MSB 标准时该判断也成立，属于合法取值 */ \
                                   ((STANDARD) == I2S_Standard_LSB) || /* 条件续行：选择 LSB 标准时该判断也成立，属于合法取值 */ \
                                   ((STANDARD) == I2S_Standard_PCMShort) || /* 条件续行：选择 PCM 短帧标准时该判断也成立，属合法取值 */ \
                                   ((STANDARD) == I2S_Standard_PCMLong))	// 条件续行：选择 PCM 长帧标准时也成立，五种标准都合格
/**
  * @}
  */

/** @defgroup I2S_Data_Format  【译】注释分组开始：I2S 数据格式的可选宏，决定每个声道的位数
  * @{
  */

#define I2S_DataFormat_16b              ((uint16_t)0x0000)	// 16 位格式：每个声道数据占 16 位，是最常用的音频格式
#define I2S_DataFormat_16bextended      ((uint16_t)0x0001)	// 16 位扩展格式：16 位数据放在 32 位帧里传，高位补零
#define I2S_DataFormat_24b              ((uint16_t)0x0003)	// 24 位格式：每个声道数据占 24 位，音质更好但数据更多
#define I2S_DataFormat_32b              ((uint16_t)0x0005)	// 32 位格式：每个声道数据占 32 位，数据量最大
#define IS_I2S_DATA_FORMAT(FORMAT) (((FORMAT) == I2S_DataFormat_16b) || /* 参数检查宏：判断数据格式取值是否属于下面四种合法格式 */ \
                                    ((FORMAT) == I2S_DataFormat_16bextended) || /* 条件续行：16 位扩展格式时该判断也成立，属于合法取值 */ \
                                    ((FORMAT) == I2S_DataFormat_24b) || /* 条件续行：选择 24 位格式时该判断也成立，属于合法取值 */ \
                                    ((FORMAT) == I2S_DataFormat_32b))	// 条件续行：选择 32 位格式时也成立，四种格式都合格
/**
  * @}
  */ 

/** @defgroup I2S_MCLK_Output  【译】注释分组开始：I2S 主时钟输出的可选宏，决定是否输出 MCLK
  * @{
  */

#define I2S_MCLKOutput_Enable           ((uint16_t)0x0200)	// 使能主时钟输出：额外输出一路主时钟，供音频器件内部工作
#define I2S_MCLKOutput_Disable          ((uint16_t)0x0000)	// 禁止主时钟输出：不输出主时钟，可以节省一个引脚
#define IS_I2S_MCLK_OUTPUT(OUTPUT) (((OUTPUT) == I2S_MCLKOutput_Enable) || /* 参数检查宏：判断主时钟输出设置是使能还是禁止 */ \
                                    ((OUTPUT) == I2S_MCLKOutput_Disable))	// 条件续行：设为禁止时判断也成立，两种取值都合法
/**
  * @}
  */

/** @defgroup I2S_Audio_Frequency  【译】注释分组开始：I2S 音频采样率的可选宏，单位是赫兹
  * @{
  */

#define I2S_AudioFreq_192k               ((uint32_t)192000)	// 192 千赫兹：高保真音频使用的采样率，数据量最大
#define I2S_AudioFreq_96k                ((uint32_t)96000)	// 96 千赫兹：高解析度音频常用的采样率
#define I2S_AudioFreq_48k                ((uint32_t)48000)	// 48 千赫兹：视频伴音的标准采样率，很常用
#define I2S_AudioFreq_44k                ((uint32_t)44100)	// 44.1 千赫兹：音乐光盘的标准采样率，最常见
#define I2S_AudioFreq_32k                ((uint32_t)32000)	// 32 千赫兹：较低的采样率，语音和广播节目可用
#define I2S_AudioFreq_22k                ((uint32_t)22050)	// 22.05 千赫兹：相当于调频广播的音质水平
#define I2S_AudioFreq_16k                ((uint32_t)16000)	// 16 千赫兹：语音通话级别的采样率，数据量适中
#define I2S_AudioFreq_11k                ((uint32_t)11025)	// 11.025 千赫兹：较低音质，可以节省存储空间
#define I2S_AudioFreq_8k                 ((uint32_t)8000)	// 8 千赫兹：电话语音常用的采样率，数据量最小
#define I2S_AudioFreq_Default            ((uint32_t)2)	// 默认频率：填 2 表示不指定采样率，由库自动选取默认值

#define IS_I2S_AUDIO_FREQ(FREQ) ((((FREQ) >= I2S_AudioFreq_8k) && /* 参数检查宏：判断采样率是否在 8 千到 192 千赫兹之间或为默认值 */ \
                                  ((FREQ) <= I2S_AudioFreq_192k)) || /* 条件续行：采样率不超过 192 千赫兹时判断成立 */ \
                                 ((FREQ) == I2S_AudioFreq_Default))	// 条件续行：采样率等于默认值 2 时也成立，两种情况都合法
/**
  * @}
  */ 

/** @defgroup I2S_Clock_Polarity  【译】注释分组开始：I2S 时钟极性的可选宏，决定空闲电平高还是低
  * @{
  */

#define I2S_CPOL_Low                    ((uint16_t)0x0000)	// I2S 时钟极性低：时钟空闲时保持低电平，多数器件用这一档
#define I2S_CPOL_High                   ((uint16_t)0x0008)	// I2S 时钟极性高：时钟空闲时保持高电平，需与音频器件一致
#define IS_I2S_CPOL(CPOL) (((CPOL) == I2S_CPOL_Low) || /* 参数检查宏：判断 I2S 时钟极性取值是否为低或高 */ \
                           ((CPOL) == I2S_CPOL_High))	// 条件续行：时钟极性为高时判断也成立，两种取值都合法
/**
  * @}
  */

/** @defgroup SPI_I2S_DMA_transfer_requests  【译】注释分组开始：SPI 与 I2S 的 DMA 传输请求宏，配合直接存储器访问
  * @{
  */

#define SPI_I2S_DMAReq_Tx               ((uint16_t)0x0002)	// 发送请求：允许 DMA 把要发送的数据自动搬进发送寄存器
#define SPI_I2S_DMAReq_Rx               ((uint16_t)0x0001)	// 接收请求：允许 DMA 把接收到的数据自动搬到内存缓冲区
#define IS_SPI_I2S_DMAREQ(DMAREQ) ((((DMAREQ) & (uint16_t)0xFFFC) == 0x00) && ((DMAREQ) != 0x00))	// 参数检查宏：判断请求位除收发两位外没有别的位且不为零
/**
  * @}
  */

/** @defgroup SPI_NSS_internal_software_management  【译】注释分组开始：SPI 内部软件片选电平的设置宏，软件片选时使用
  * @{
  */

#define SPI_NSSInternalSoft_Set         ((uint16_t)0x0100)	// 内部片选置位：软件方式下把内部片选电平抬高，释放从机
#define SPI_NSSInternalSoft_Reset       ((uint16_t)0xFEFF)	// 内部片选复位：软件方式下把内部片选电平拉低，选中从机
#define IS_SPI_NSS_INTERNAL(INTERNAL) (((INTERNAL) == SPI_NSSInternalSoft_Set) || /* 参数检查宏：判断内部片选操作取值是置位还是复位 */ \
                                       ((INTERNAL) == SPI_NSSInternalSoft_Reset))	// 条件续行：内部片选复位时判断也成立，两种操作都合法
/**
  * @}
  */

/** @defgroup SPI_CRC_Transmit_Receive  【译】注释分组开始：SPI 校验值读写方向的可选宏，指明读哪一路 CRC
  * @{
  */

#define SPI_CRC_Tx                      ((uint8_t)0x00)	// 发送方向校验值：表示要读取发送方向算出的 CRC 结果
#define SPI_CRC_Rx                      ((uint8_t)0x01)	// 接收方向校验值：表示要读取接收方向算出的 CRC 结果
#define IS_SPI_CRC(CRC) (((CRC) == SPI_CRC_Tx) || ((CRC) == SPI_CRC_Rx))	// 参数检查宏：判断校验方向是发送还是接收，只能二选一
/**
  * @}
  */

/** @defgroup SPI_direction_transmit_receive  【译】注释分组开始：SPI 单线模式下收发方向设置的宏，切换数据线方向
  * @{
  */

#define SPI_Direction_Rx                ((uint16_t)0xBFFF)	// 接收方向：单线模式下把数据线切成输入，宏值带有清除掩码
#define SPI_Direction_Tx                ((uint16_t)0x4000)	// 发送方向：单线模式下把数据线切成输出，准备向外发送
#define IS_SPI_DIRECTION(DIRECTION) (((DIRECTION) == SPI_Direction_Rx) || /* 参数检查宏：判断单线模式的方向取值只有接收或发送两种 */ \
                                     ((DIRECTION) == SPI_Direction_Tx))	// 条件续行：方向为发送时判断也成立，两种取值都合法
/**
  * @}
  */

/** @defgroup SPI_I2S_interrupts_definition  【译】注释分组开始：SPI 与 I2S 中断源的定义宏，配合中断函数使用
  * @{
  */

#define SPI_I2S_IT_TXE                  ((uint8_t)0x71)	// 发送空中断：发送寄存器空时可以再写一字节，适合连续发送
#define SPI_I2S_IT_RXNE                 ((uint8_t)0x60)	// 接收非空中断：收到数据时触发，提醒程序及时把数据读走
#define SPI_I2S_IT_ERR                  ((uint8_t)0x50)	// 错误中断：片选出错、校验错或溢出等异常情况时触发
#define IS_SPI_I2S_CONFIG_IT(IT) (((IT) == SPI_I2S_IT_TXE) || /* 参数检查宏：判断中断源是否属于可以配置的三种中断之一 */ \
                                 ((IT) == SPI_I2S_IT_RXNE) || /* 条件续行：接收非空中断时该判断也成立，属于可配置类型 */ \
                                 ((IT) == SPI_I2S_IT_ERR))	// 条件续行：错误中断时该判断也成立，三种中断都合格
#define SPI_I2S_IT_OVR                  ((uint8_t)0x56)	// 溢出中断：接收数据没及时读走又被新数据覆盖时触发
#define SPI_IT_MODF                     ((uint8_t)0x55)	// 模式错误中断：多主机冲突导致片选控制权丢失时触发
#define SPI_IT_CRCERR                   ((uint8_t)0x54)	// 校验错误中断：收发数据校验结果不一致时触发
#define I2S_IT_UDR                      ((uint8_t)0x53)	// 下溢中断：I2S 发送数据供不上出现欠载时触发
#define IS_SPI_I2S_CLEAR_IT(IT) (((IT) == SPI_IT_CRCERR))	// 参数检查宏：判断该中断标志能否用库函数清除，只有校验错可清
#define IS_SPI_I2S_GET_IT(IT) (((IT) == SPI_I2S_IT_RXNE) || ((IT) == SPI_I2S_IT_TXE) || /* 参数检查宏：判断中断状态能否用库函数查询，防止传错参数 */ \
                               ((IT) == I2S_IT_UDR) || ((IT) == SPI_IT_CRCERR) || /* 条件续行：下溢中断或校验错误中断可以查询 */ \
                               ((IT) == SPI_IT_MODF) || ((IT) == SPI_I2S_IT_OVR))	// 条件续行：模式错误或溢出中断也可以查询，共六种可查
/**
  * @}
  */

/** @defgroup SPI_I2S_flags_definition  【译】注释分组开始：SPI 与 I2S 状态标志位的定义宏
  * @{
  */

#define SPI_I2S_FLAG_RXNE               ((uint16_t)0x0001)	// SPI 串行外设接口接收缓冲区非空标志，置一表示已收到一个数据，可以读取
#define SPI_I2S_FLAG_TXE                ((uint16_t)0x0002)	// 发送缓冲区空标志，置一表示数据寄存器已腾空，可以写入下一个待发数据
#define I2S_FLAG_CHSIDE                 ((uint16_t)0x0004)	// I2S 通道侧标志，由硬件指示当前收发的数据属于左声道还是右声道
#define I2S_FLAG_UDR                    ((uint16_t)0x0008)	// I2S 下溢标志，置一表示发送缓冲已空仍继续发送，说明数据供给跟不上
#define SPI_FLAG_CRCERR                 ((uint16_t)0x0010)	// SPI 循环冗余校验出错标志，置一表示收到的校验值与本地计算值不一致
#define SPI_FLAG_MODF                   ((uint16_t)0x0020)	// SPI 模式错误标志，置一表示主从模式冲突，常见于主机模式下片选脚被拉低
#define SPI_I2S_FLAG_OVR                ((uint16_t)0x0040)	// SPI 与 I2S 共用的溢出标志，置一表示新数据已到而旧数据还没被读走
#define SPI_I2S_FLAG_BSY                ((uint16_t)0x0080)	// SPI 与 I2S 共用的忙碌标志，置一表示正在收发数据，此时不要改动配置
#define IS_SPI_I2S_CLEAR_FLAG(FLAG) (((FLAG) == SPI_FLAG_CRCERR))	// 参数合法性检查宏，判断该标志能否被清除，只有校验错误标志允许清除
#define IS_SPI_I2S_GET_FLAG(FLAG) (((FLAG) == SPI_I2S_FLAG_BSY) || ((FLAG) == SPI_I2S_FLAG_OVR) || /* 参数合法性检查宏的开头，用于判断传入的标志是否属于可查询的合法标志 */ \
                                   ((FLAG) == SPI_FLAG_MODF) || ((FLAG) == SPI_FLAG_CRCERR) || /* 继续列出允许查询的标志，模式错误与校验错误都属于合法输入范围 */ \
                                   ((FLAG) == I2S_FLAG_UDR) || ((FLAG) == I2S_FLAG_CHSIDE) || /* 继续列出允许查询的标志，I2S 下溢与通道侧标志也属于合法输入范围 */ \
                                   ((FLAG) == SPI_I2S_FLAG_TXE) || ((FLAG) == SPI_I2S_FLAG_RXNE))	// 宏的最后一行，接收非空与发送空标志同样合法，各条件之间用逻辑或连接
/**
  * @}
  */

/** @defgroup SPI_CRC_polynomial  【译】校验多项式参数的注释分组标记，便于文档把下面的宏归入同一小节
  * @{
  */

#define IS_SPI_CRC_POLYNOMIAL(POLYNOMIAL) ((POLYNOMIAL) >= 0x1)	// 参数合法性检查宏，要求校验多项式必须大于等于一，填零没有实际意义
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup SPI_Exported_Macros  【译】对外导出宏的注释分组标记，说明下面的内容是本头文件提供的宏定义
  * @{
  */

/**
  * @}
  */

/** @defgroup SPI_Exported_Functions  【译】对外导出函数的注释分组标记，说明下面的内容是可直接调用的函数声明
  * @{
  */

void SPI_I2S_DeInit(SPI_TypeDef* SPIx);	// 把 SPI 或 I2S 外设复位成默认值，参数填外设编号，调用后原配置全部丢失
void SPI_Init(SPI_TypeDef* SPIx, SPI_InitTypeDef* SPI_InitStruct);	// 按结构体参数初始化 SPI，参数填外设编号与配置结构体指针，之后外设才可工作
void I2S_Init(SPI_TypeDef* SPIx, I2S_InitTypeDef* I2S_InitStruct);	// 按结构体参数初始化 I2S，参数填外设编号与配置结构体指针，用于音频数据传输
void SPI_StructInit(SPI_InitTypeDef* SPI_InitStruct);	// 把 SPI 配置结构体填成默认值，参数填结构体指针，可避免成员残留随机值
void I2S_StructInit(I2S_InitTypeDef* I2S_InitStruct);	// 把 I2S 配置结构体填成默认值，参数填结构体指针，再逐项修改需要的成员
void SPI_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);	// 使能或关闭 SPI 外设，参数填外设编号与使能状态，使能后才开始产生时钟
void I2S_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);	// 使能或关闭 I2S 外设，参数填外设编号与使能状态，用来启停音频数据流
void SPI_I2S_ITConfig(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT, FunctionalState NewState);	// 配置 SPI 或 I2S 的某个中断开关，参数填外设、中断源与状态，还需在 NVIC 中使能
void SPI_I2S_DMACmd(SPI_TypeDef* SPIx, uint16_t SPI_I2S_DMAReq, FunctionalState NewState);	// 配置 SPI 或 I2S 的 DMA 直接存储器访问请求，参数填外设、请求源与使能状态
void SPI_I2S_SendData(SPI_TypeDef* SPIx, uint16_t Data);	// 通过 SPI 或 I2S 发送一个数据，参数填外设编号与数据，写入后硬件自动移位输出
uint16_t SPI_I2S_ReceiveData(SPI_TypeDef* SPIx);	// 读取 SPI 或 I2S 收到的数据，参数填外设编号，返回值为接收寄存器中的内容
void SPI_NSSInternalSoftwareConfig(SPI_TypeDef* SPIx, uint16_t SPI_NSSInternalSoft);	// 设置内部片选脚的电平，参数填外设与高低电平，只在软件从机模式下起作用
void SPI_SSOutputCmd(SPI_TypeDef* SPIx, FunctionalState NewState);	// 使能或关闭片选引脚的输出，参数填外设与使能状态，主机模式可用来驱动从机
void SPI_DataSizeConfig(SPI_TypeDef* SPIx, uint16_t SPI_DataSize);	// 设置数据帧长度，参数填外设与八位或十六位，收发双方必须设成一样
void SPI_TransmitCRC(SPI_TypeDef* SPIx);	// 让硬件立即发送当前计算的校验值，参数填外设编号，用于通信收尾时送出
void SPI_CalculateCRC(SPI_TypeDef* SPIx, FunctionalState NewState);	// 使能或关闭硬件校验值计算，参数填外设与使能状态，开启后收发数据自动参与
uint16_t SPI_GetCRC(SPI_TypeDef* SPIx, uint8_t SPI_CRC);	// 读取校验值寄存器，参数填外设与发送或接收校验选择，返回当前计算出的值
uint16_t SPI_GetCRCPolynomial(SPI_TypeDef* SPIx);	// 读取当前设置的校验多项式，参数填外设编号，返回值为多项式系数
void SPI_BiDirectionalLineConfig(SPI_TypeDef* SPIx, uint16_t SPI_Direction);	// 配置双向模式下的数据线方向，参数填外设与只发只收或单线双向
FlagStatus SPI_I2S_GetFlagStatus(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);	// 查询标志位状态，参数填外设编号与要查的标志，返回置位或复位，常用于等待
void SPI_I2S_ClearFlag(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);	// 清除指定标志位，参数填外设编号与标志，只有校验错误标志支持手动清除
ITStatus SPI_I2S_GetITStatus(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT);	// 查询中断是否真的发生，参数填外设编号与中断源，返回置位或复位
void SPI_I2S_ClearITPendingBit(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT);	// 清除中断挂起位，参数填外设编号与中断源，用于退出中断前撤销请求

#ifdef __cplusplus	// 面向 C++ 编译器的兼容判断，保证下面的函数声明按 C 语言规则生成符号
}
#endif	// 与上面的条件编译配对，结束 C++ 兼容处理，用 C 编译时这一段不起作用

#endif /*__STM32F10x_SPI_H */	// 头文件防重复包含的结束标记，注释里写了文件名，与开头的条件编译配对
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件末尾的公司版权与结束标记，表示本头文件到这一行全部结束
