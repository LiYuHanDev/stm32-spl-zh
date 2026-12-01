/**
  ******************************************************************************
  * @file    stm32f10x_can.h  【译】文件标记行，说明本头文件是 CAN 控制器局域网固件库的头文件
  * @author  MCD Application Team  【译】作者标记，标明本文件由 ST 微控制器应用团队编写
  * @version V3.5.0  【译】版本标记，本文件版本为 V3.5.0，即标准外设库三点五版
  * @date    11-March-2011  【译】日期标记，本文件发布于 2011 年 3 月 11 日，属早期版本
  * @brief   This file contains all the functions prototypes for the CAN firmware  【译】简要说明，本文件包含 CAN 固件库全部函数原型声明
  *          library.  【译】接上一行，说明这些函数原型都属于 CAN 固件库，供用户调用
  ******************************************************************************
  * @attention  【译】注意事项标记，下面是使用本固件库前需要了解的法律声明
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权标识行，2011 年 ST 半导体公司保留全部版权
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释说明，下面用条件编译宏防止本头文件被重复包含
#ifndef __STM32F10x_CAN_H	// 预处理判断，若该宏尚未定义才编译下面内容，防止重复包含
#define __STM32F10x_CAN_H	// 定义包含标记宏，首次包含后该宏存在，再次包含即被跳过

#ifdef __cplusplus	// 预处理判断，若当前按 C 加加 方式编译则进入下面分支
 extern "C" {	// 外部 C 链接声明开始，告诉编译器按 C 语言规则生成函数名
#endif	// 条件编译结束标记，C 加加 编译环境的分支到此为止

/* Includes ------------------------------------------------------------------*/	// 包含段说明，下面引入本文件依赖的其他头文件
#include "stm32f10x.h"	// 引入芯片主头文件，寄存器地址与基本类型都来自这里

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始，把本文件归入标准外设驱动组
  * @{  【译】分组开始标记，Doxygen 用它把这些内容归到上一行的组
  */

/** @addtogroup CAN  【译】文档分组，本文件全部内容归入 CAN 控制器局域网组
  * @{  【译】分组开始标记，CAN 控制器局域网组的内容从这里开始
  */

/** @defgroup CAN_Exported_Types  【译】定义导出类型分组，下面是用户可用的结构体类型
  * @{  【译】类型分组开始标记，结构体定义都归入这一组
  */

#define IS_CAN_ALL_PERIPH(PERIPH) (((PERIPH) == CAN1) || /* 宏定义参数检查，判断传入外设指针是否为 CAN1 */ \
                                   ((PERIPH) == CAN2))	// 继续判断是否为 CAN2，两个条件任一成立即认为合法

/** 
  * @brief  CAN init structure definition  【译】简要说明，这是 CAN 初始化结构体类型定义
  */

typedef struct	// 用 typedef 定义结构体类型，之后可直接用类型名声明变量
{
  uint16_t CAN_Prescaler;   /*!< Specifies the length of a time quantum.  【译】成员变量，指定分频值，它决定一个时间份额的长度
                                 It ranges from 1 to 1024. */	// 该分频值取值范围是一到 1024，越大则波特率越低
  
  uint8_t CAN_Mode;         /*!< Specifies the CAN operating mode.  【译】成员变量，指定 CAN 控制器的工作模式，共四种可选
                                 This parameter can be a value of  【译】该参数只能取工作模式枚举常量中的一个值
                                @ref CAN_operating_mode */	// 接上一行说明，具体取值见工作模式常量定义

  uint8_t CAN_SJW;          /*!< Specifies the maximum number of time quanta  【译】成员变量，指定重同步时允许跳转的最大时间份额数
                                 the CAN hardware is allowed to lengthen or  【译】即硬件可加长或缩短一个位的时间份额数，用于重同步
                                 shorten a bit to perform resynchronization.  【译】取值越大重同步能力越强，一般按总线质量取一到四
                                 This parameter can be a value of  【译】该参数只能取同步跳转宽度常量中的一个值
                                 @ref CAN_synchronisation_jump_width */	// 接上一行说明，具体取值见同步跳转宽度常量定义

  uint8_t CAN_BS1;          /*!< Specifies the number of time quanta in Bit  【译】成员变量，指定第一段位段包含的时间份额数量
                                 Segment 1. This parameter can be a value of  【译】位段一位于采样点之前，负责传播延迟补偿与相位缓冲
                                 @ref CAN_time_quantum_in_bit_segment_1 */	// 该参数只能取位段一时间份额常量中的一个值

  uint8_t CAN_BS2;          /*!< Specifies the number of time quanta in Bit  【译】成员变量，指定第二段位段包含的时间份额数量
                                 Segment 2.  【译】位段二位于采样点之后，用于吸收总线上的相位误差
                                 This parameter can be a value of  【译】该参数只能取位段二时间份额常量中的一个值
                                 @ref CAN_time_quantum_in_bit_segment_2 */	// 接上一行说明，具体取值见位段二常量定义
  
  FunctionalState CAN_TTCM; /*!< Enable or disable the time triggered  【译】成员变量，使能或禁止时间触发通信模式
                                 communication mode. This parameter can be set  【译】打开后每帧报文都带时间戳，便于多节点严格同步
                                 either to ENABLE or DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两个值，代表开或关
  
  FunctionalState CAN_ABOM;  /*!< Enable or disable the automatic bus-off  【译】成员变量，使能或禁止自动离线管理功能
                                  management. This parameter can be set either  【译】打开后节点因错误离线会自动恢复，无需软件干预
                                  to ENABLE or DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两者之一，不可省略

  FunctionalState CAN_AWUM;  /*!< Enable or disable the automatic wake-up mode.  【译】成员变量，使能或禁止自动唤醒功能，睡眠时有用
                                  This parameter can be set either to ENABLE or  【译】打开后检测到总线活动自动退出睡眠，省去手动唤醒
                                  DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两个值，代表开或关

  FunctionalState CAN_NART;  /*!< Enable or disable the no-automatic  【译】成员变量，使能或禁止非自动重传模式，提高实时性
                                  retransmission mode. This parameter can be  【译】打开后发送失败不再自动重发，每帧只发送一次
                                  set either to ENABLE or DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两者之一，不可省略

  FunctionalState CAN_RFLM;  /*!< Enable or disable the Receive FIFO Locked mode.  【译】成员变量，使能或禁止接收先进先出锁定模式
                                  This parameter can be set either to ENABLE  【译】锁定后新报文不会覆盖已满的邮箱，避免数据被冲掉
                                  or DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两个值，代表开或关

  FunctionalState CAN_TXFP;  /*!< Enable or disable the transmit FIFO priority.  【译】成员变量，使能或禁止发送先进先出优先级
                                  This parameter can be set either to ENABLE  【译】打开按请求先后发送，关闭则按标识符优先级发送
                                  or DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两者之一，不可省略
} CAN_InitTypeDef;	// 结构体定义结束，该结构体类型名为 CAN_InitTypeDef

/** 
  * @brief  CAN filter init structure definition  【译】简要说明，这是 CAN 滤波器初始化结构体类型定义
  */

typedef struct	// 用 typedef 定义滤波器初始化结构体，便于声明变量
{
  uint16_t CAN_FilterIdHigh;         /*!< Specifies the filter identification number (MSBs for a 32-bit  【译】成员变量，指定滤波器标识号的高十六位部分
                                              configuration, first one for a 16-bit configuration).  【译】三十二位配置时它是标识符高位，十六位配置时是第一个
                                              This parameter can be a value between 0x0000 and 0xFFFF */	// 标识号高位取值范围是 0x0000 到 0xFFFF，共十六位

  uint16_t CAN_FilterIdLow;          /*!< Specifies the filter identification number (LSBs for a 32-bit  【译】成员变量，指定滤波器标识号的低十六位部分
                                              configuration, second one for a 16-bit configuration).  【译】三十二位配置时它是标识符低位，十六位配置时是第二个
                                              This parameter can be a value between 0x0000 and 0xFFFF */	// 标识号低位取值范围是 0x0000 到 0xFFFF，共十六位

  uint16_t CAN_FilterMaskIdHigh;     /*!< Specifies the filter mask number or identification number,  【译】成员变量，指定滤波器屏蔽码或标识号的高十六位
                                              according to the mode (MSBs for a 32-bit configuration,  【译】掩码模式下为屏蔽码，列表模式下为要匹配的标识号
                                              first one for a 16-bit configuration).  【译】三十二位配置时是高位，十六位配置时是第一个
                                              This parameter can be a value between 0x0000 and 0xFFFF */	// 屏蔽码高位取值范围是 0x0000 到 0xFFFF，共十六位

  uint16_t CAN_FilterMaskIdLow;      /*!< Specifies the filter mask number or identification number,  【译】成员变量，指定滤波器屏蔽码或标识号的低十六位
                                              according to the mode (LSBs for a 32-bit configuration,  【译】含义同样由模式决定，掩码模式为屏蔽码，列表模式为标识号
                                              second one for a 16-bit configuration).  【译】三十二位配置时是低位，十六位配置时是第二个
                                              This parameter can be a value between 0x0000 and 0xFFFF */	// 屏蔽码低位取值范围是 0x0000 到 0xFFFF，共十六位

  uint16_t CAN_FilterFIFOAssignment; /*!< Specifies the FIFO (0 or 1) which will be assigned to the filter.  【译】成员变量，指定该滤波器把报文送入哪个接收先进先出
                                              This parameter can be a value of @ref CAN_filter_FIFO */	// 只能取先进先出零或先进先出一对应的常量
  
  uint8_t CAN_FilterNumber;          /*!< Specifies the filter which will be initialized. It ranges from 0 to 13. */	// 成员变量，指定要初始化哪一个滤波器组
	// 普通型取值零到十三，互联型最多到二十七
  uint8_t CAN_FilterMode;            /*!< Specifies the filter mode to be initialized.  【译】成员变量，指定滤波器按掩码还是按列表过滤
                                              This parameter can be a value of @ref CAN_filter_mode */	// 可取标识符掩码模式或标识符列表模式对应的常量

  uint8_t CAN_FilterScale;           /*!< Specifies the filter scale.  【译】成员变量，指定滤波器位宽是十六位还是三十二位
                                              This parameter can be a value of @ref CAN_filter_scale */	// 可取两个十六位滤波器或一个三十二位滤波器

  FunctionalState CAN_FilterActivation; /*!< Enable or disable the filter.  【译】成员变量，决定该滤波器初始化后是否启用
                                              This parameter can be set either to ENABLE or DISABLE. */	// 该参数只能填 ENABLE 或 DISABLE 两个值，代表开或关
} CAN_FilterInitTypeDef;	// 结构体定义结束，该结构体类型名为 CAN_FilterInitTypeDef

/** 
  * @brief  CAN Tx message structure definition  【译】简要说明，这是 CAN 发送报文结构体类型定义
  */

typedef struct	// 用 typedef 定义发送报文结构体，存放待发送的一帧
{
  uint32_t StdId;  /*!< Specifies the standard identifier.  【译】成员变量，指定报文的标准标识符，共十一位二进制
                        This parameter can be a value between 0 to 0x7FF. */	// 标准标识符只有十一位，取值范围是零到 0x7FF

  uint32_t ExtId;  /*!< Specifies the extended identifier.  【译】成员变量，指定报文的扩展标识符，共二十九位二进制
                        This parameter can be a value between 0 to 0x1FFFFFFF. */	// 扩展标识符有二十九位，取值范围是零到 0x1FFFFFFF

  uint8_t IDE;     /*!< Specifies the type of identifier for the message that  【译】成员变量，指定待发送报文的标识符类型
                        will be transmitted. This parameter can be a value  【译】用来区分标准帧还是扩展帧，标准库用 IDE 位表示
                        of @ref CAN_identifier_type */	// 该参数只能取标识符类型常量中的一个值

  uint8_t RTR;     /*!< Specifies the type of frame for the message that will  【译】成员变量，指定待发送报文的帧类型
                        be transmitted. This parameter can be a value of  【译】用来区分这一帧是数据帧还是远程请求帧
                        @ref CAN_remote_transmission_request */	// 该参数只能取远程请求类型常量中的一个值

  uint8_t DLC;     /*!< Specifies the length of the frame that will be  【译】成员变量，指定待发送帧的数据长度
                        transmitted. This parameter can be a value between  【译】即数据场包含的字节个数，不是整帧的总字节数
                        0 to 8 */	// 取值范围是零到八，即最多八个字节

  uint8_t Data[8]; /*!< Contains the data to be transmitted. It ranges from 0  【译】成员变量，用数组存放要发送的数据
                        to 0xFF. */	// 数组共八个元素，每个字节取值零到 0xFF
} CanTxMsg;	// 结构体定义结束，该发送报文类型名为 CanTxMsg

/** 
  * @brief  CAN Rx message structure definition  【译】简要说明，这是 CAN 接收报文结构体类型定义
  */

typedef struct	// 用 typedef 定义接收报文结构体，存放收到的一帧
{
  uint32_t StdId;  /*!< Specifies the standard identifier.  【译】成员变量，指定接收报文的标准标识符
                        This parameter can be a value between 0 to 0x7FF. */	// 标准标识符只有十一位，取值范围是零到 0x7FF

  uint32_t ExtId;  /*!< Specifies the extended identifier.  【译】成员变量，指定接收报文的扩展标识符
                        This parameter can be a value between 0 to 0x1FFFFFFF. */	// 扩展标识符有二十九位，取值范围是零到 0x1FFFFFFF

  uint8_t IDE;     /*!< Specifies the type of identifier for the message that  【译】成员变量，指定接收报文的标识符类型
                        will be received. This parameter can be a value of  【译】用来说明收到的是标准帧还是扩展帧
                        @ref CAN_identifier_type */	// 该参数会由硬件按收到的帧自动填好

  uint8_t RTR;     /*!< Specifies the type of frame for the received message.  【译】成员变量，指定接收报文用的是哪种帧类型
                        This parameter can be a value of  【译】用来说明收到的是数据帧还是远程请求帧
                        @ref CAN_remote_transmission_request */	// 该参数同样由硬件按收到的帧自动填好

  uint8_t DLC;     /*!< Specifies the length of the frame that will be received.  【译】成员变量，指定接收帧里数据场的字节长度
                        This parameter can be a value between 0 to 8 */	// 即收到的数据字节个数，取值范围零到八

  uint8_t Data[8]; /*!< Contains the data to be received. It ranges from 0 to  【译】成员变量，用数组保存从总线收到的数据
                        0xFF. */	// 数组共八个元素，每个字节取值零到 0xFF

  uint8_t FMI;     /*!< Specifies the index of the filter the message stored in  【译】成员变量，指定报文经过哪个滤波器组进入邮箱
                        the mailbox passes through. This parameter can be a  【译】用这个索引可以判断报文是被哪组滤波器放行的
                        value between 0 to 0xFF */	// 该索引编号范围是零到 0xFF，共二百五十六组
} CanRxMsg;	// 结构体定义结束，该接收报文类型名为 CanRxMsg

/**
  * @}  【译】类型分组结束标记，导出类型定义到此完毕
  */

/** @defgroup CAN_Exported_Constants  【译】定义导出常量分组，下面列出所有可配置的取值
  * @{  【译】常量分组开始标记，各常量都归入这一组
  */

/** @defgroup CAN_sleep_constants  【译】定义初始化状态常量分组，表示初始化成功或失败
  * @{  【译】初始化状态常量分组开始标记，下面给出两个状态值
  */

#define CAN_InitStatus_Failed              ((uint8_t)0x00) /*!< CAN initialization failed */	// 宏定义初始化失败返回值，数值为零，便于判断
#define CAN_InitStatus_Success             ((uint8_t)0x01) /*!< CAN initialization OK */	// 宏定义初始化成功返回值，数值为一表示成功

/**
  * @}  【译】初始化状态常量分组结束标记，下面开始工作模式分组
  */

/** @defgroup CAN_Mode  【译】定义工作模式常量分组，供初始化时选择
  * @{  【译】工作模式常量分组开始标记，下面列出四个模式值
  */

#define CAN_Mode_Normal             ((uint8_t)0x00)  /*!< normal mode */	// 宏定义普通模式，节点在总线上正常收发报文
#define CAN_Mode_LoopBack           ((uint8_t)0x01)  /*!< loopback mode */	// 宏定义回环模式，自发自收用于自测，不真正发到总线
#define CAN_Mode_Silent             ((uint8_t)0x02)  /*!< silent mode */	// 宏定义静默模式，只接收不发送，可用于监听总线
#define CAN_Mode_Silent_LoopBack    ((uint8_t)0x03)  /*!< loopback combined with silent mode */	// 宏定义静默加回环模式，自测时不干扰总线其他节点

#define IS_CAN_MODE(MODE) (((MODE) == CAN_Mode_Normal) || /* 参数合法性检查宏，判断模式是否为普通模式 */ \
                           ((MODE) == CAN_Mode_LoopBack)|| /* 继续判断是否为回环模式，第二项条件 */ \
                           ((MODE) == CAN_Mode_Silent) || /* 继续判断是否为静默模式，第三项条件 */ \
                           ((MODE) == CAN_Mode_Silent_LoopBack))	// 判断是否为静默回环模式，四项任一成立即合法
/**
  * @}  【译】工作模式常量分组结束标记，下面开始别的分组
  */


/**
  * @defgroup CAN_Operating_Mode  【译】定义操作模式分组，用它切换初始化正常睡眠模式
  * @{  【译】操作模式常量分组开始标记，共三种可用模式
  */  
#define CAN_OperatingMode_Initialization  ((uint8_t)0x00) /*!< Initialization mode */	// 宏定义初始化模式，用于配置位时序与滤波器
#define CAN_OperatingMode_Normal          ((uint8_t)0x01) /*!< Normal mode */	// 宏定义正常模式，配置完成后在此模式收发报文
#define CAN_OperatingMode_Sleep           ((uint8_t)0x02) /*!< sleep mode */	// 宏定义睡眠模式，降低功耗并等待总线活动唤醒


#define IS_CAN_OPERATING_MODE(MODE) (((MODE) == CAN_OperatingMode_Initialization) || /* 参数合法性检查宏，判断是否为初始化模式 */ \
                                    ((MODE) == CAN_OperatingMode_Normal)|| /* 继续判断是否为正常模式，第二项条件 */ \
																		((MODE) == CAN_OperatingMode_Sleep))	// 判断是否为睡眠模式，三者任一成立即合法
/**
  * @}  【译】操作模式常量分组结束标记，三种模式检查完毕
  */
  
/**
  * @defgroup CAN_Mode_Status  【译】定义模式切换状态分组，表示进入指定模式成败
  * @{  【译】模式切换状态常量分组开始标记，共两个状态值
  */  

#define CAN_ModeStatus_Failed    ((uint8_t)0x00)                /*!< CAN entering the specific mode failed */	// 宏定义进入指定模式失败返回值，数值为零
#define CAN_ModeStatus_Success   ((uint8_t)!CAN_ModeStatus_Failed)   /*!< CAN entering the specific mode Succeed */	// 宏定义进入指定模式成功返回值，对失败值取反得到


/**
  * @}  【译】模式切换状态常量分组结束标记，下面进入位时序参数
  */

/** @defgroup CAN_synchronisation_jump_width  【译】定义同步跳转宽度分组，决定重同步能力
  * @{  【译】同步跳转宽度常量分组开始标记，共四个可选值
  */

#define CAN_SJW_1tq                 ((uint8_t)0x00)  /*!< 1 time quantum */	// 宏定义跳转宽度为一个时间份额，抗干扰能力最弱
#define CAN_SJW_2tq                 ((uint8_t)0x01)  /*!< 2 time quantum */	// 宏定义跳转宽度为两个时间份额，抗干扰能力中等
#define CAN_SJW_3tq                 ((uint8_t)0x02)  /*!< 3 time quantum */	// 宏定义跳转宽度为三个时间份额，抗干扰能力较强
#define CAN_SJW_4tq                 ((uint8_t)0x03)  /*!< 4 time quantum */	// 宏定义跳转宽度为四个时间份额，抗干扰能力最强

#define IS_CAN_SJW(SJW) (((SJW) == CAN_SJW_1tq) || ((SJW) == CAN_SJW_2tq)|| /* 参数合法性检查宏，判断是否为一个时间份额 */ \
                         ((SJW) == CAN_SJW_3tq) || ((SJW) == CAN_SJW_4tq))	// 继续判断两或三个份额，四项任一成立即合法
/**
  * @}  【译】同步跳转宽度常量分组结束标记，检查宏完毕
  */

/** @defgroup CAN_time_quantum_in_bit_segment_1  【译】定义位段一时间份额分组，它决定采样点位置
  * @{  【译】位段一时间份额分组开始标记，共十六个可选值
  */

#define CAN_BS1_1tq                 ((uint8_t)0x00)  /*!< 1 time quantum */	// 宏定义位段一为 1 个时间份额，寄存器编码值为零
#define CAN_BS1_2tq                 ((uint8_t)0x01)  /*!< 2 time quantum */	// 宏定义位段一为 2 个时间份额，寄存器编码值为一
#define CAN_BS1_3tq                 ((uint8_t)0x02)  /*!< 3 time quantum */	// 宏定义位段一为 3 个时间份额，寄存器编码值为二
#define CAN_BS1_4tq                 ((uint8_t)0x03)  /*!< 4 time quantum */	// 宏定义位段一为 4 个时间份额，寄存器编码值为三
#define CAN_BS1_5tq                 ((uint8_t)0x04)  /*!< 5 time quantum */	// 宏定义位段一为 5 个时间份额，寄存器编码值为四
#define CAN_BS1_6tq                 ((uint8_t)0x05)  /*!< 6 time quantum */	// 宏定义位段一为 6 个时间份额，寄存器编码值为五
#define CAN_BS1_7tq                 ((uint8_t)0x06)  /*!< 7 time quantum */	// 宏定义位段一为 7 个时间份额，寄存器编码值为六
#define CAN_BS1_8tq                 ((uint8_t)0x07)  /*!< 8 time quantum */	// 宏定义位段一为 8 个时间份额，寄存器编码值为七
#define CAN_BS1_9tq                 ((uint8_t)0x08)  /*!< 9 time quantum */	// 宏定义位段一为 9 个时间份额，寄存器编码值为八
#define CAN_BS1_10tq                ((uint8_t)0x09)  /*!< 10 time quantum */	// 宏定义位段一为 10 个时间份额，寄存器编码值为九
#define CAN_BS1_11tq                ((uint8_t)0x0A)  /*!< 11 time quantum */	// 宏定义位段一为 11 个时间份额，寄存器编码值为十
#define CAN_BS1_12tq                ((uint8_t)0x0B)  /*!< 12 time quantum */	// 宏定义位段一为 12 个时间份额，寄存器编码值为十一
#define CAN_BS1_13tq                ((uint8_t)0x0C)  /*!< 13 time quantum */	// 宏定义位段一为 13 个时间份额，寄存器编码值为十二
#define CAN_BS1_14tq                ((uint8_t)0x0D)  /*!< 14 time quantum */	// 宏定义位段一为 14 个时间份额，寄存器编码值为十三
#define CAN_BS1_15tq                ((uint8_t)0x0E)  /*!< 15 time quantum */	// 宏定义位段一为 15 个时间份额，寄存器编码值为十四
#define CAN_BS1_16tq                ((uint8_t)0x0F)  /*!< 16 time quantum */	// 宏定义位段一为 16 个时间份额，寄存器编码值为十五

#define IS_CAN_BS1(BS1) ((BS1) <= CAN_BS1_16tq)	// 参数合法性检查宏，位段一取值不超过十六即合法
/**
  * @}  【译】位段一时间份额分组结束标记，接着看位段二
  */

/** @defgroup CAN_time_quantum_in_bit_segment_2  【译】定义位段二时间份额分组，用于吸收相位误差
  * @{  【译】位段二时间份额分组开始标记，共八个可选值
  */

#define CAN_BS2_1tq                 ((uint8_t)0x00)  /*!< 1 time quantum */	// 宏定义位段二为 1 个时间份额，寄存器编码值为零
#define CAN_BS2_2tq                 ((uint8_t)0x01)  /*!< 2 time quantum */	// 宏定义位段二为 2 个时间份额，寄存器编码值为一
#define CAN_BS2_3tq                 ((uint8_t)0x02)  /*!< 3 time quantum */	// 宏定义位段二为 3 个时间份额，寄存器编码值为二
#define CAN_BS2_4tq                 ((uint8_t)0x03)  /*!< 4 time quantum */	// 宏定义位段二为 4 个时间份额，寄存器编码值为三
#define CAN_BS2_5tq                 ((uint8_t)0x04)  /*!< 5 time quantum */	// 宏定义位段二为 5 个时间份额，寄存器编码值为四
#define CAN_BS2_6tq                 ((uint8_t)0x05)  /*!< 6 time quantum */	// 宏定义位段二为 6 个时间份额，寄存器编码值为五
#define CAN_BS2_7tq                 ((uint8_t)0x06)  /*!< 7 time quantum */	// 宏定义位段二为 7 个时间份额，寄存器编码值为六
#define CAN_BS2_8tq                 ((uint8_t)0x07)  /*!< 8 time quantum */	// 宏定义位段二为 8 个时间份额，寄存器编码值为七

#define IS_CAN_BS2(BS2) ((BS2) <= CAN_BS2_8tq)	// 参数合法性检查宏，位段二取值不超过八即合法

/**
  * @}  【译】位段二时间份额分组结束标记，位时序部分完毕
  */

/** @defgroup CAN_clock_prescaler  【译】定义分频系数分组，用分频值配合位段算出波特率
  * @{  【译】分频系数分组开始标记，下一条是取值范围检查
  */

#define IS_CAN_PRESCALER(PRESCALER) (((PRESCALER) >= 1) && ((PRESCALER) <= 1024))	// 参数合法性检查宏，分频系数须在一到 1024 之间

/**
  * @}  【译】分频系数分组结束标记，波特率参数到此为止
  */

/** @defgroup CAN_filter_number  【译】定义滤波器编号分组，用来检查编号是否越界
  * @{  【译】滤波器编号分组开始标记，下面按型号分两种情况
  */
#ifndef STM32F10X_CL	// 条件编译，若不是互联型芯片则采用下面的编号上限
  #define IS_CAN_FILTER_NUMBER(NUMBER) ((NUMBER) <= 13)	// 普通型芯片有十四个滤波器组，编号不超过十三
#else	// 否则为互联型芯片，改用下面这一行的编号上限
  #define IS_CAN_FILTER_NUMBER(NUMBER) ((NUMBER) <= 27)	// 互联型芯片有二十八个滤波器组，编号不超过二十七
#endif /* STM32F10X_CL */	// 结束型号条件编译，注释标明判断的芯片宏
/**
  * @}  【译】滤波器编号分组结束标记，两种型号都覆盖到了
  */

/** @defgroup CAN_filter_mode  【译】定义滤波器模式分组，决定报文按什么规则过滤
  * @{  【译】滤波器模式分组开始标记，共两种过滤方式
  */

#define CAN_FilterMode_IdMask       ((uint8_t)0x00)  /*!< identifier/mask mode */	// 宏定义标识符掩码模式，按屏蔽位匹配一组标识符
#define CAN_FilterMode_IdList       ((uint8_t)0x01)  /*!< identifier list mode */	// 宏定义标识符列表模式，逐个精确匹配标识符

#define IS_CAN_FILTER_MODE(MODE) (((MODE) == CAN_FilterMode_IdMask) || /* 参数合法性检查宏，判断是否为掩码模式 */ \
                                  ((MODE) == CAN_FilterMode_IdList))	// 继续判断是否为列表模式，两者任一成立即合法
/**
  * @}  【译】滤波器模式分组结束标记，两种模式检查完毕
  */

/** @defgroup CAN_filter_scale  【译】定义滤波器位宽分组，可配置为十六位或三十二位
  * @{  【译】滤波器位宽分组开始标记，下面只有两个取值
  */

#define CAN_FilterScale_16bit       ((uint8_t)0x00) /*!< Two 16-bit filters */	// 宏定义十六位位宽，一个滤波器组可拆成两个滤波器
#define CAN_FilterScale_32bit       ((uint8_t)0x01) /*!< One 32-bit filter */	// 宏定义三十二位位宽，一个滤波器组只作一个滤波器

#define IS_CAN_FILTER_SCALE(SCALE) (((SCALE) == CAN_FilterScale_16bit) || /* 参数合法性检查宏，判断是否为十六位位宽 */ \
                                    ((SCALE) == CAN_FilterScale_32bit))	// 继续判断是否为三十二位位宽，两者任一成立即合法

/**
  * @}  【译】滤波器位宽分组结束标记，位宽取值只有两种
  */

/** @defgroup CAN_filter_FIFO  【译】定义接收先进先出分组，指定滤波器把报文送哪里
  * @{  【译】接收先进先出分组开始标记，两个队列可选
  */

#define CAN_Filter_FIFO0             ((uint8_t)0x00)  /*!< Filter FIFO 0 assignment for filter x */	// 宏定义把该滤波器收到的报文送入先进先出零
#define CAN_Filter_FIFO1             ((uint8_t)0x01)  /*!< Filter FIFO 1 assignment for filter x */	// 宏定义把该滤波器收到的报文送入先进先出一
#define IS_CAN_FILTER_FIFO(FIFO) (((FIFO) == CAN_FilterFIFO0) || /* 参数合法性检查宏，判断是否为先进先出零 */ \
                                  ((FIFO) == CAN_FilterFIFO1))	// 继续判断是否为先进先出一，两者任一成立即合法
/**
  * @}  【译】接收先进先出分组结束标记，分配关系检查完毕
  */

/** @defgroup Start_bank_filter_for_slave_CAN  【译】定义从 CAN 的起始滤波器组编号分组，互联型才使用
  * @{  【译】起始滤波器组分组开始标记，下面是编号范围检查
  */
#define IS_CAN_BANKNUMBER(BANKNUMBER) (((BANKNUMBER) >= 1) && ((BANKNUMBER) <= 27))	// 参数合法性检查宏，滤波器组编号须在一到二十七
/**
  * @}  【译】起始滤波器组分组结束标记，只有互联型芯片用得到
  */

/** @defgroup CAN_Tx  【译】定义发送相关常量分组，先列出发送邮箱编号范围
  * @{  【译】发送相关常量分组开始标记，下面先是邮箱检查
  */

#define IS_CAN_TRANSMITMAILBOX(TRANSMITMAILBOX) ((TRANSMITMAILBOX) <= ((uint8_t)0x02))	// 参数合法性检查宏，发送邮箱编号不超过二，共三个
#define IS_CAN_STDID(STDID)   ((STDID) <= ((uint32_t)0x7FF))	// 参数合法性检查宏，标准标识符不超过十一位的 0x7FF
#define IS_CAN_EXTID(EXTID)   ((EXTID) <= ((uint32_t)0x1FFFFFFF))	// 该宏检查扩展帧标识符是否超长，最大值 29 位全为 1，超了就是参数非法
#define IS_CAN_DLC(DLC)       ((DLC) <= ((uint8_t)0x08))	// 该宏检查数据长度码是否超过 8 字节，超长会返回假并提示参数非法

/**  【译】开始一个文档注释块，用来说明下面这组宏定义属于哪一个类别
  * @}
  */

/** @defgroup CAN_identifier_type  【译】文档分组名：标识符类型，用来区分标准帧和扩展帧两种编号方式
  * @{
  */

#define CAN_Id_Standard             ((uint32_t)0x00000000)  /*!< Standard Id */	// 标准帧标识符常量，使用 11 位二进制编号，寄存器对应位取值为 0
#define CAN_Id_Extended             ((uint32_t)0x00000004)  /*!< Extended Id */	// 扩展帧标识符类型常量，取值 4，表示报文使用 29 位长编号
#define IS_CAN_IDTYPE(IDTYPE) (((IDTYPE) == CAN_Id_Standard) || /* 参数检查宏开头：判断标识符类型是否只取标准帧或扩展帧常量 */ \
                               ((IDTYPE) == CAN_Id_Extended))	// 参数检查宏续行：与上一行组成完整条件，两种常量之一才算合法
/**
  * @}
  */

/** @defgroup CAN_remote_transmission_request  【译】文档分组名：远程帧请求类型，说明数据帧与远程帧的根本区别
  * @{
  */

#define CAN_RTR_Data                ((uint32_t)0x00000000)  /*!< Data frame */	// 数据帧常量，取值为 0，表示本节点发送的是真实数据内容
#define CAN_RTR_Remote              ((uint32_t)0x00000002)  /*!< Remote frame */	// 远程帧常量，取值 2，只请求对方发送数据，本帧不带数据字节
#define IS_CAN_RTR(RTR) (((RTR) == CAN_RTR_Data) || ((RTR) == CAN_RTR_Remote))	// 参数检查宏：判断请求类型是否只取数据帧或远程帧两个合法值

/**
  * @}
  */

/** @defgroup CAN_transmit_constants  【译】文档分组名：发送状态常量，用于判断一帧报文最终有没有发出去
  * @{
  */

#define CAN_TxStatus_Failed         ((uint8_t)0x00)/*!< CAN transmission failed */	// 发送失败状态，值为 0，常见于总线错误或仲裁失败的情况
#define CAN_TxStatus_Ok             ((uint8_t)0x01) /*!< CAN transmission succeeded */	// 发送成功状态，值为 1，表示邮箱里的报文已被总线正确发出
#define CAN_TxStatus_Pending        ((uint8_t)0x02) /*!< CAN transmission pending */	// 发送进行中状态，值为 2，邮箱尚未空出，需要继续查询等待
#define CAN_TxStatus_NoMailBox      ((uint8_t)0x04) /*!< CAN cell did not provide an empty mailbox */	// 无空邮箱状态，值为 4，三个发送邮箱都被占用，本次发送作废

/**
  * @}
  */

/** @defgroup CAN_receive_FIFO_number_constants  【译】文档分组名：接收队列编号常量，硬件一共有两个独立的接收队列
  * @{
  */

#define CAN_FIFO0                 ((uint8_t)0x00) /*!< CAN FIFO 0 used to receive */	// 第 0 号接收队列编号，读取报文和配置中断都用这个编号来指定
#define CAN_FIFO1                 ((uint8_t)0x01) /*!< CAN FIFO 1 used to receive */	// 第 1 号接收队列编号，与 0 号队列互不干扰，可分流不同报文

#define IS_CAN_FIFO(FIFO) (((FIFO) == CAN_FIFO0) || ((FIFO) == CAN_FIFO1))	// 参数检查宏：判断队列编号参数是否只取 0 或 1 这两个合法值

/**
  * @}
  */

/** @defgroup CAN_sleep_constants  【译】文档分组名：睡眠结果常量，表示请求进入低功耗模式是否成功
  * @{
  */

#define CAN_Sleep_Failed     ((uint8_t)0x00) /*!< CAN did not enter the sleep mode */	// 进入睡眠失败，返回 0，通常是邮箱未空或总线还在活动
#define CAN_Sleep_Ok         ((uint8_t)0x01) /*!< CAN entered the sleep mode */	// 进入睡眠成功，返回 1，之后可由总线活动或软件请求唤醒

/**
  * @}
  */

/** @defgroup CAN_wake_up_constants  【译】文档分组名：唤醒结果常量，表示退出睡眠模式是否成功
  * @{
  */

#define CAN_WakeUp_Failed        ((uint8_t)0x00) /*!< CAN did not leave the sleep mode */	// 唤醒失败，返回 0，可能是等待超时或时钟还没有稳定下来
#define CAN_WakeUp_Ok            ((uint8_t)0x01) /*!< CAN leaved the sleep mode */	// 唤醒成功，返回 1，控制器恢复正常收发，可以继续通信

/**
  * @}
  */

/**
  * @defgroup   CAN_Error_Code_constants  【译】文档分组名：错误代码常量，对应最后错误代码寄存器中的编码
  * @{
  */  
                                                                
#define CAN_ErrorCode_NoErr           ((uint8_t)0x00) /*!< No Error */	// 无错误代码，值为 0，说明最近一次通信没有检测到任何错误
#define	CAN_ErrorCode_StuffErr        ((uint8_t)0x10) /*!< Stuff Error */	// 填充错误，位填充规则被破坏，多因干扰或双方波特率不一致
#define	CAN_ErrorCode_FormErr         ((uint8_t)0x20) /*!< Form Error */	// 格式错误，固定格式的位段出现非法电平，属于帧结构出错
#define	CAN_ErrorCode_ACKErr          ((uint8_t)0x30) /*!< Acknowledgment Error */	// 应答错误，发送节点没有收到任何其他节点回送的应答位
#define	CAN_ErrorCode_BitRecessiveErr ((uint8_t)0x40) /*!< Bit Recessive Error */	// 隐性位错误，想发隐性位却读回显性位，说明总线被别的节点占用
#define	CAN_ErrorCode_BitDominantErr  ((uint8_t)0x50) /*!< Bit Dominant Error */	// 显性位错误，想发显性位却读回隐性位，线路或驱动可能异常
#define	CAN_ErrorCode_CRCErr          ((uint8_t)0x60) /*!< CRC Error  */	// 循环冗余校验错误，接收帧的校验码与计算值不符，数据可疑
#define	CAN_ErrorCode_SoftwareSetErr  ((uint8_t)0x70) /*!< Software Set Error */	// 软件设置错误，由程序主动写入寄存器伪造，多用于测试场合


/**
  * @}
  */

/** @defgroup CAN_flags 
  * @{
  */
/* If the flag is 0x3XXXXXXX, it means that it can be used with CAN_GetFlagStatus()  【译】说明：标志值以 3 开头时可以查询也可以清除，接口最完整
   and CAN_ClearFlag() functions. */	// 说明：标志值以 1 开头时只能查询状态，调用清除函数无效
/* If the flag is 0x1XXXXXXX, it means that it can only be used with CAN_GetFlagStatus() function.  */	// 说明：上面两条讲的是标志编码规律，读值时不要当成数据位

/* Transmit Flags */	// 小标题：发送相关标志，三个发送邮箱各自对应一个完成标志
#define CAN_FLAG_RQCP0             ((uint32_t)0x38000001) /*!< Request MailBox0 Flag */	// 邮箱 0 发送请求完成标志，置位表示该邮箱已完成一次发送
#define CAN_FLAG_RQCP1             ((uint32_t)0x38000100) /*!< Request MailBox1 Flag */	// 邮箱 1 发送请求完成标志，含义与邮箱 0 完全相同
#define CAN_FLAG_RQCP2             ((uint32_t)0x38010000) /*!< Request MailBox2 Flag */	// 邮箱 2 发送请求完成标志，三个邮箱轮流使用，查询时注意编号

/* Receive Flags */	// 小标题：接收相关标志，两个队列各有挂起、满、溢出三种状态
#define CAN_FLAG_FMP0              ((uint32_t)0x12000003) /*!< FIFO 0 Message Pending Flag */	// 队列 0 有待处理报文标志，可配合待收数量判断收到几帧
#define CAN_FLAG_FF0               ((uint32_t)0x32000008) /*!< FIFO 0 Full Flag            */	// 队列 0 已满标志，三帧都满时置位，必须尽快读走防止溢出
#define CAN_FLAG_FOV0              ((uint32_t)0x32000010) /*!< FIFO 0 Overrun Flag         */	// 队列 0 溢出标志，新报文被丢弃，说明读取速度跟不上
#define CAN_FLAG_FMP1              ((uint32_t)0x14000003) /*!< FIFO 1 Message Pending Flag */	// 队列 1 有待处理报文标志，用法与队列 0 的对应标志相同
#define CAN_FLAG_FF1               ((uint32_t)0x34000008) /*!< FIFO 1 Full Flag            */	// 队列 1 已满标志，同样要先读走旧报文才能腾出空间
#define CAN_FLAG_FOV1              ((uint32_t)0x34000010) /*!< FIFO 1 Overrun Flag         */	// 队列 1 溢出标志，出现丢帧，应提高接收中断的处理速度

/* Operating Mode Flags */	// 小标题：工作模式相关标志，支撑睡眠和唤醒的流程判断
#define CAN_FLAG_WKU               ((uint32_t)0x31000008) /*!< Wake up Flag */	// 唤醒标志，总线出现活动时置位，表示睡眠状态可以被解除
#define CAN_FLAG_SLAK              ((uint32_t)0x31000012) /*!< Sleep acknowledge Flag */	// 睡眠应答标志，置位说明控制器硬件已经真正进入睡眠状态
/* Note: When SLAK intterupt is disabled (SLKIE=0), no polling on SLAKI is possible.  【译】说明：睡眠应答中断未使能时不能再查该中断，只能查标志位
         In this case the SLAK bit can be polled.*/	// 说明：接上一行，此时请改用睡眠应答标志做轮询判断

/* Error Flags */	// 小标题：错误状态标志，用来评估总线通信的健康程度
#define CAN_FLAG_EWG               ((uint32_t)0x10F00001) /*!< Error Warning Flag   */	// 错误警告标志，发送或接收错误计数超过 96 时置位报警
#define CAN_FLAG_EPV               ((uint32_t)0x10F00002) /*!< Error Passive Flag   */	// 错误被动标志，错误计数超过 127，节点降为被动错误状态
#define CAN_FLAG_BOF               ((uint32_t)0x10F00004) /*!< Bus-Off Flag         */	// 总线关闭标志，错误计数过高，节点自动脱离总线停止收发
#define CAN_FLAG_LEC               ((uint32_t)0x30F00070) /*!< Last error code Flag */	// 最后错误代码标志，其低三位记录最近一次错误的具体原因

#define IS_CAN_GET_FLAG(FLAG) (((FLAG) == CAN_FLAG_LEC)  || ((FLAG) == CAN_FLAG_BOF)   || /* 参数检查宏开头：判断待查询标志是否属于允许查询的标志集合 */ \
                               ((FLAG) == CAN_FLAG_EPV)  || ((FLAG) == CAN_FLAG_EWG)   || /* 参数检查续行：继续列出错误类标志，逐个比较是否相等 */ \
                               ((FLAG) == CAN_FLAG_WKU)  || ((FLAG) == CAN_FLAG_FOV0)  || /* 参数检查续行：把唤醒标志和接收类标志也纳入合法范围 */ \
                               ((FLAG) == CAN_FLAG_FF0)  || ((FLAG) == CAN_FLAG_FMP0)  || /* 参数检查续行：队列 0 的三个接收标志同样允许查询 */ \
                               ((FLAG) == CAN_FLAG_FOV1) || ((FLAG) == CAN_FLAG_FF1)   || /* 参数检查续行：队列 1 的溢出标志和满标志也在此列出 */ \
                               ((FLAG) == CAN_FLAG_FMP1) || ((FLAG) == CAN_FLAG_RQCP2) || /* 参数检查续行：队列 1 的挂起标志和邮箱 2 完成标志 */ \
                               ((FLAG) == CAN_FLAG_RQCP1)|| ((FLAG) == CAN_FLAG_RQCP0) || /* 参数检查续行：邮箱 1 和邮箱 0 的完成标志一并纳入判断 */ \
                               ((FLAG) == CAN_FLAG_SLAK ))	// 参数检查收尾：最后一个睡眠应答标志比较完即结束整个判断

#define IS_CAN_CLEAR_FLAG(FLAG)(((FLAG) == CAN_FLAG_LEC) || ((FLAG) == CAN_FLAG_RQCP2) || /* 清除标志的参数检查开头：只允许可清除的标志进入清除函数 */ \
                                ((FLAG) == CAN_FLAG_RQCP1)  || ((FLAG) == CAN_FLAG_RQCP0) || /* 检查续行：最后错误码与邮箱 2、邮箱 1 的完成标志可清除 */ \
                                ((FLAG) == CAN_FLAG_FF0)  || ((FLAG) == CAN_FLAG_FOV0) || /* 检查续行：邮箱 0 完成标志、队列 0 满标志和溢出标志 */ \
                                ((FLAG) == CAN_FLAG_FF1) || ((FLAG) == CAN_FLAG_FOV1) || /* 检查续行：队列 1 的满标志与溢出标志也属于可清除范围 */ \
                                ((FLAG) == CAN_FLAG_WKU) || ((FLAG) == CAN_FLAG_SLAK))	// 检查收尾：唤醒标志和睡眠应答标志比较完即结束整个判断
/**
  * @}
  */

  
/** @defgroup CAN_interrupts  【译】文档分组名：中断源常量，供中断使能和状态查询函数使用
  * @{
  */


  
#define CAN_IT_TME                  ((uint32_t)0x00000001) /*!< Transmit mailbox empty Interrupt*/	// 发送邮箱空中断，任一邮箱发送完成就会触发一次中断

/* Receive Interrupts */	// 小标题：接收类中断，两个队列的三种事件各自有独立中断
#define CAN_IT_FMP0                 ((uint32_t)0x00000002) /*!< FIFO 0 message pending Interrupt*/	// 队列 0 收到新报文中断，是最常用的接收方式，实时性最好
#define CAN_IT_FF0                  ((uint32_t)0x00000004) /*!< FIFO 0 full Interrupt*/	// 队列 0 满中断，适合在队列即将装满时提醒程序尽快读取
#define CAN_IT_FOV0                 ((uint32_t)0x00000008) /*!< FIFO 0 overrun Interrupt*/	// 队列 0 溢出中断，已经发生丢帧时进入此处理并记录错误
#define CAN_IT_FMP1                 ((uint32_t)0x00000010) /*!< FIFO 1 message pending Interrupt*/	// 队列 1 收到新报文中断，与队列 0 的对应中断完全对称
#define CAN_IT_FF1                  ((uint32_t)0x00000020) /*!< FIFO 1 full Interrupt*/	// 队列 1 满中断，用法与队列 0 满中断一致，只是编号不同
#define CAN_IT_FOV1                 ((uint32_t)0x00000040) /*!< FIFO 1 overrun Interrupt*/	// 队列 1 溢出中断，提示该队列曾经丢过报文，需要排查原因

/* Operating Mode Interrupts */	// 小标题：工作模式中断，用于通知睡眠和唤醒事件的发生
#define CAN_IT_WKU                  ((uint32_t)0x00010000) /*!< Wake-up Interrupt*/	// 唤醒中断，总线出现活动时触发，可在其中退出低功耗流程
#define CAN_IT_SLK                  ((uint32_t)0x00020000) /*!< Sleep acknowledge Interrupt*/	// 睡眠应答中断，硬件真正进入睡眠后触发，通知程序可以停机

/* Error Interrupts */	// 小标题：错误类中断，可按错误严重程度分别使能或屏蔽
#define CAN_IT_EWG                  ((uint32_t)0x00000100) /*!< Error warning Interrupt*/	// 错误警告中断，错误计数越过警告线时触发，提醒总线变差
#define CAN_IT_EPV                  ((uint32_t)0x00000200) /*!< Error passive Interrupt*/	// 错误被动中断，节点进入被动错误状态时触发，发送受限
#define CAN_IT_BOF                  ((uint32_t)0x00000400) /*!< Bus-off Interrupt*/	// 总线关闭中断，节点脱离总线时触发，需要重新初始化恢复
#define CAN_IT_LEC                  ((uint32_t)0x00000800) /*!< Last error code Interrupt*/	// 最后错误代码中断，进入中断后可读出本次错误的具体编码
#define CAN_IT_ERR                  ((uint32_t)0x00008000) /*!< Error Interrupt*/	// 错误中断总开关，使能后各类错误事件都能进入中断服务函数

/* Flags named as Interrupts : kept only for FW compatibility */	// 说明：下面三个名字只是旧版兼容别名，含义与邮箱空中断相同
#define CAN_IT_RQCP0   CAN_IT_TME	// 旧名，值为邮箱空中断，仅为兼容老工程保留，新代码不要用
#define CAN_IT_RQCP1   CAN_IT_TME	// 旧名，同样等价于邮箱空中断，三个邮箱共用一个中断源
#define CAN_IT_RQCP2   CAN_IT_TME	// 旧名，含义相同，看到时按发送邮箱空中断来理解即可


#define IS_CAN_IT(IT)        (((IT) == CAN_IT_TME) || ((IT) == CAN_IT_FMP0)  || /* 参数检查宏开头：判断中断源编号是否属于允许使用的中断集合 */ \
                             ((IT) == CAN_IT_FF0)  || ((IT) == CAN_IT_FOV0)  || /* 检查续行：把队列 0 的三个接收中断纳入合法范围 */ \
                             ((IT) == CAN_IT_FMP1) || ((IT) == CAN_IT_FF1)   || /* 检查续行：队列 1 的三个接收中断也逐个比较是否相等 */ \
                             ((IT) == CAN_IT_FOV1) || ((IT) == CAN_IT_EWG)   || /* 检查续行：错误警告中断与错误被动中断在此列出 */ \
                             ((IT) == CAN_IT_EPV)  || ((IT) == CAN_IT_BOF)   || /* 检查续行：总线关闭中断与最后错误代码中断也允许使用 */ \
                             ((IT) == CAN_IT_LEC)  || ((IT) == CAN_IT_ERR)   || /* 检查续行：错误中断总开关与唤醒中断一并参与判断 */ \
                             ((IT) == CAN_IT_WKU)  || ((IT) == CAN_IT_SLK))	// 检查收尾：睡眠应答中断比较完即结束，全部合法才通过

#define IS_CAN_CLEAR_IT(IT) (((IT) == CAN_IT_TME) || ((IT) == CAN_IT_FF0)    || /* 清除中断的参数检查开头：只允许可清除的中断进入清除函数 */ \
                             ((IT) == CAN_IT_FOV0)|| ((IT) == CAN_IT_FF1)    || /* 检查续行：邮箱空中断与队列 0 的满、溢出中断可清除 */ \
                             ((IT) == CAN_IT_FOV1)|| ((IT) == CAN_IT_EWG)    || /* 检查续行：队列 1 的满标志与溢出标志对应的中断也能清除 */ \
                             ((IT) == CAN_IT_EPV) || ((IT) == CAN_IT_BOF)    || /* 检查续行：错误警告中断与错误被动中断在此继续比较 */ \
                             ((IT) == CAN_IT_LEC) || ((IT) == CAN_IT_ERR)    || /* 检查续行：最后错误代码中断与错误总开关也能清除挂起位 */ \
                             ((IT) == CAN_IT_WKU) || ((IT) == CAN_IT_SLK))	// 检查收尾：唤醒中断与睡眠应答中断比较完即结束判断

/**
  * @}
  */

/** @defgroup CAN_Legacy  【译】文档分组名：旧版兼容名，升级固件后老代码仍可直接编译通过
  * @{
  */
#define CANINITFAILED               CAN_InitStatus_Failed	// 旧名，等价于初始化失败状态，新代码请改用带前缀的新名字
#define CANINITOK                   CAN_InitStatus_Success	// 旧名，等价于初始化成功状态，含义与返回值 1 相同
#define CAN_FilterFIFO0             CAN_Filter_FIFO0	// 旧名，等价于过滤器关联到队列 0，配置过滤器时用得上
#define CAN_FilterFIFO1             CAN_Filter_FIFO1	// 旧名，等价于过滤器关联到队列 1，便于把报文分流处理
#define CAN_ID_STD                  CAN_Id_Standard	// 旧名，等价于标准帧标识符类型，发送时指定 11 位编号
#define CAN_ID_EXT                  CAN_Id_Extended	// 旧名，等价于扩展帧标识符类型，发送时指定 29 位编号
#define CAN_RTR_DATA                CAN_RTR_Data	// 旧名，等价于数据帧，表示报文携带真实数据内容
#define CAN_RTR_REMOTE              CAN_RTR_Remote	// 旧名，等价于远程帧，表示只请求数据而不携带数据
#define CANTXFAILE                  CAN_TxStatus_Failed	// 旧名，等价于发送失败状态，注意名字末尾少写了一个字母
#define CANTXOK                     CAN_TxStatus_Ok	// 旧名，等价于发送成功状态，含义与返回值 1 完全相同
#define CANTXPENDING                CAN_TxStatus_Pending	// 旧名，等价于发送仍在进行状态，需要继续查询邮箱结果
#define CAN_NO_MB                   CAN_TxStatus_NoMailBox	// 旧名，等价于没有空闲邮箱，此时应等发送完成再重试
#define CANSLEEPFAILED              CAN_Sleep_Failed	// 旧名，等价于进入睡眠失败状态，可检查邮箱是否为空
#define CANSLEEPOK                  CAN_Sleep_Ok	// 旧名，等价于成功进入睡眠状态，之后等待唤醒事件发生
#define CANWAKEUPFAILED             CAN_WakeUp_Failed	// 旧名，等价于唤醒失败状态，可检查时钟与总线活动情况
#define CANWAKEUPOK                 CAN_WakeUp_Ok	// 旧名，等价于唤醒成功状态，控制器恢复正常收发能力

/**
  * @}
  */

/**
  * @}
  */

/** @defgroup CAN_Exported_Macros  【译】文档分组名：对外提供的宏，本文件里这一组为空，只有分组骨架
  * @{
  */

/**
  * @}
  */

/** @defgroup CAN_Exported_Functions  【译】文档分组名：对外提供的函数声明，下面按功能类别依次列出
  * @{
  */
/*  Function used to set the CAN configuration to the default reset state *****/	// 说明：把控制器恢复到上电默认配置，调试或重配前先调用
void CAN_DeInit(CAN_TypeDef* CANx);	// 函数声明：参数是控制器外设指针，本函数不返回任何值

/* Initialization and Configuration functions *********************************/	// 说明：初始化与配置类函数，从上电配置到过滤器设置都在这组
uint8_t CAN_Init(CAN_TypeDef* CANx, CAN_InitTypeDef* CAN_InitStruct);	// 函数声明：传入外设指针与初始化结构体，返回成功或失败状态
void CAN_FilterInit(CAN_FilterInitTypeDef* CAN_FilterInitStruct);	// 函数声明：按过滤器结构体的设置配置接收过滤规则，无返回值
void CAN_StructInit(CAN_InitTypeDef* CAN_InitStruct);	// 函数声明：把初始化结构体各成员填为默认值，避免漏填出错
void CAN_SlaveStartBank(uint8_t CAN_BankNumber);	// 函数声明：设置从机起始过滤组编号，只在双控制器芯片上有效
void CAN_DBGFreeze(CAN_TypeDef* CANx, FunctionalState NewState);	// 函数声明：调试暂停时决定控制器是否冻结，便于观察现场
void CAN_TTComModeCmd(CAN_TypeDef* CANx, FunctionalState NewState);	// 函数声明：使能或关闭时间触发通信模式，用于特殊同步场合

/* Transmit functions *********************************************************/	// 说明：发送类函数，负责装载报文、查询结果和取消发送
uint8_t CAN_Transmit(CAN_TypeDef* CANx, CanTxMsg* TxMessage);	// 函数声明：把报文写入空闲邮箱并启动发送，返回所用邮箱编号
uint8_t CAN_TransmitStatus(CAN_TypeDef* CANx, uint8_t TransmitMailbox);	// 函数声明：查询指定邮箱的发送结果，第二个参数是邮箱编号
void CAN_CancelTransmit(CAN_TypeDef* CANx, uint8_t Mailbox);	// 函数声明：撤销指定邮箱中尚未发出的报文，已发出的无效

/* Receive functions **********************************************************/	// 说明：接收类函数，负责读出数据、释放队列和查询待收帧数
void CAN_Receive(CAN_TypeDef* CANx, uint8_t FIFONumber, CanRxMsg* RxMessage);	// 函数声明：从指定队列读出一帧报文并存入接收结构体
void CAN_FIFORelease(CAN_TypeDef* CANx, uint8_t FIFONumber);	// 函数声明：释放指定队列的输出邮箱，每次读出后都要调用
uint8_t CAN_MessagePending(CAN_TypeDef* CANx, uint8_t FIFONumber);	// 函数声明：返回指定队列中待接收的报文帧数，最多三帧


/* Operation modes functions **************************************************/	// 说明：工作模式类函数，处理初始化之后的睡眠与唤醒切换
uint8_t CAN_OperatingModeRequest(CAN_TypeDef* CANx, uint8_t CAN_OperatingMode);	// 函数声明：请求切换到指定工作模式，返回本次操作的结果
uint8_t CAN_Sleep(CAN_TypeDef* CANx);	// 函数声明：请求进入睡眠模式，成功返回对应的状态常量
uint8_t CAN_WakeUp(CAN_TypeDef* CANx);	// 函数声明：请求退出睡眠模式，总线活动也能触发唤醒过程

/* Error management functions *************************************************/	// 说明：错误管理类函数，用于读取错误码和收发错误计数
uint8_t CAN_GetLastErrorCode(CAN_TypeDef* CANx);	// 函数声明：读出最后错误代码，用来判断本次出错的原因
uint8_t CAN_GetReceiveErrorCounter(CAN_TypeDef* CANx);	// 函数声明：读出接收错误计数，数值越大说明总线质量越差
uint8_t CAN_GetLSBTransmitErrorCounter(CAN_TypeDef* CANx);	// 函数声明：读出最低字节发送错误计数，评估发送侧健康度

/* Interrupts and flags management functions **********************************/	// 说明：中断与标志管理函数，是中断方式编程的核心接口
void CAN_ITConfig(CAN_TypeDef* CANx, uint32_t CAN_IT, FunctionalState NewState);	// 函数声明：按中断源编号使能或关闭中断，第三个参数为状态
FlagStatus CAN_GetFlagStatus(CAN_TypeDef* CANx, uint32_t CAN_FLAG);	// 函数声明：查询指定标志状态，返回置位或复位两种结果
void CAN_ClearFlag(CAN_TypeDef* CANx, uint32_t CAN_FLAG);	// 函数声明：清除指定标志，但只能查询的标志清除起来无效
ITStatus CAN_GetITStatus(CAN_TypeDef* CANx, uint32_t CAN_IT);	// 函数声明：查询指定中断是否已经发生并处于挂起状态
void CAN_ClearITPendingBit(CAN_TypeDef* CANx, uint32_t CAN_IT);	// 函数声明：清除中断挂起位，中断服务函数末尾必须调用

#ifdef __cplusplus	// 条件编译判断：若在 C++ 环境中编译，则按 C 规则声明函数名
}	// 与上面配对，结束外部 C 声明块，防止函数名被编译器改编
#endif	// 结束前面的条件编译判断，与第 680 行的判断成对出现

#endif /* __STM32F10x_CAN_H */	// 结束头文件防重复包含判断，与文件开头定义的同名宏配对
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，仅表明版权归属与文件末尾，不影响程序运行
