/**
  ******************************************************************************
  * @file    stm32f10x_can.c  【译】文件标头：标明本文件名称是 控制器局域网 驱动源文件，用来识别文件身份与用途。
  * @author  MCD Application Team  【译】作者栏：写明本文件由 ST 公司 MCD 应用团队编写，出问题时便于追溯来源。
  * @version V3.5.0  【译】版本栏：标明固件库版本号为 V3.5.0，不同版本的函数行为可能不一样。
  * @date    11-March-2011  【译】日期栏：标明本文件的发布日期为 2011 年 3 月 11 日，用于记录维护时间。
  * @brief   This file provides all the CAN firmware functions.  【译】功能说明：本文件提供 控制器局域网 外设的全部固件库函数，是驱动实现的总述。
  ******************************************************************************
  * @attention  【译】注意事项：下面列出法律免责声明与版权信息，使用固件库前应当先阅读。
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

/* Includes ------------------------------------------------------------------*/	// 包含头文件区：下面引入本驱动所依赖的两个头文件，先说明这一分区的作用。
#include "stm32f10x_can.h"	// 引入 控制器局域网 头文件，取得外设寄存器结构体、枚举与全部宏定义声明。
#include "stm32f10x_rcc.h"	// 引入 复位与时钟控制 头文件，因为初始化前要调用时钟与复位相关函数。

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组注释：把本文件归入 STM32F10x 标准外设驱动库这一大类，供文档归类。
  * @{
  */

/** @defgroup CAN  【译】定义分组：建立名为 CAN 的模块分组，让生成的文档把相关函数归在一起。
  * @brief CAN driver modules  【译】分组说明：本组标题为 控制器局域网 驱动模块，包含全部相关函数实现。
  * @{
  */ 

/** @defgroup CAN_Private_TypesDefinitions  【译】定义私有类型区：存放只在本文件内部使用的类型定义，此处为空。
  * @{
  */

/**
  * @}
  */

/** @defgroup CAN_Private_Defines  【译】定义私有宏区：下面给出仅在驱动内部使用的数值宏，不对外公开。
  * @{
  */

/* CAN Master Control Register bits */	// 主控寄存器位说明：下面给出主控寄存器里特殊控制位的掩码值。

#define MCR_DBF      ((uint32_t)0x00010000) /* software master reset */	// 宏：主控寄存器调试冻结位掩码，置位后调试暂停时 控制器局域网 也停止工作。

/* CAN Mailbox Transmit Request */	// 发送请求位说明：下面这个宏用于向发送邮箱寄存器写入发送请求位。
#define TMIDxR_TXRQ  ((uint32_t)0x00000001) /* Transmit mailbox request */	// 宏：发送邮箱请求位，写一表示请求硬件把该邮箱里的报文发到总线。

/* CAN Filter Master Register bits */	// 过滤器主寄存器位说明：下面这个宏是过滤器初始化模式的位掩码。
#define FMR_FINIT    ((uint32_t)0x00000001) /* Filter init mode */	// 宏：过滤器初始化模式位，置一才能修改过滤器配置，改完必须清零。

/* Time out for INAK bit */	// 超时说明：下面这个宏用于等待初始化应答标志时的循环次数上限。
#define INAK_TIMEOUT        ((uint32_t)0x0000FFFF)	// 宏：等待初始化应答位的超时计数值，取 0xFFFF 次，防止程序死等。
/* Time out for SLAK bit */	// 超时说明：下面这个宏用于等待睡眠应答标志时的循环次数上限。
#define SLAK_TIMEOUT        ((uint32_t)0x0000FFFF)	// 宏：等待睡眠应答位的超时计数值，同样取 0xFFFF 次，避免程序卡死。



/* Flags in TSR register */	// 状态标志分区：下面一组宏用高位编码区分标志属于哪一个寄存器。
#define CAN_FLAGS_TSR              ((uint32_t)0x08000000)	// 宏：表示标志位于发送状态寄存器，用第 27 位作为寄存器编号编码。
/* Flags in RF1R register */	// 寄存器说明：下面宏表示标志来自接收 FIFO1 寄存器。
#define CAN_FLAGS_RF1R             ((uint32_t)0x04000000)	// 宏：表示标志位于接收 FIFO1 寄存器，用第 26 位区分寄存器来源。
/* Flags in RF0R register */	// 寄存器说明：下面宏表示标志来自接收 FIFO0 寄存器。
#define CAN_FLAGS_RF0R             ((uint32_t)0x02000000)	// 宏：表示标志位于接收 FIFO0 寄存器，用第 25 位区分寄存器来源。
/* Flags in MSR register */	// 寄存器说明：下面宏表示标志来自主状态寄存器。
#define CAN_FLAGS_MSR              ((uint32_t)0x01000000)	// 宏：表示标志位于主状态寄存器，用第 24 位区分寄存器来源。
/* Flags in ESR register */	// 寄存器说明：下面宏表示标志来自错误状态寄存器。
#define CAN_FLAGS_ESR              ((uint32_t)0x00F00000)	// 宏：表示标志位于错误状态寄存器，用第 20 到 23 位编码寄存器来源。

/* Mailboxes definition */	// 邮箱编号说明：下面三个宏给三个发送邮箱各分配一个编号，供函数参数使用。
#define CAN_TXMAILBOX_0                   ((uint8_t)0x00)	// 宏：发送邮箱 0 的编号值，函数用这个编号选择第一个发送邮箱。
#define CAN_TXMAILBOX_1                   ((uint8_t)0x01)	// 宏：发送邮箱 1 的编号值，便于在函数参数里指明使用第二个邮箱。
#define CAN_TXMAILBOX_2                   ((uint8_t)0x02)	// 宏：发送邮箱 2 的编号值，便于在函数参数里指明使用第三个邮箱。



#define CAN_MODE_MASK              ((uint32_t) 0x00000003)	// 宏：模式位掩码，只保留低两位，用于从寄存器里取出工作模式字段。
/**
  * @}
  */

/** @defgroup CAN_Private_Macros  【译】定义私有宏函数区：存放仅内部使用的宏，此处为空，没有定义任何内容。
  * @{
  */

/**
  * @}
  */

/** @defgroup CAN_Private_Variables  【译】定义私有变量区：存放仅供本文件使用的静态变量，此处同样为空。
  * @{
  */

/**
  * @}
  */

/** @defgroup CAN_Private_FunctionPrototypes  【译】定义私有函数声明区：下面声明只在驱动内部调用的辅助函数。
  * @{
  */

static ITStatus CheckITStatus(uint32_t CAN_Reg, uint32_t It_Bit);	// 内部函数声明：检查指定寄存器里的某个中断标志是否置位，返回置位或复位状态。

/**
  * @}
  */

/** @defgroup CAN_Private_Functions  【译】定义私有函数区：从这里开始是驱动对外提供的全部函数实现，逐行讲解。
  * @{
  */

/**
  * @brief  Deinitializes the CAN peripheral registers to their default reset values.  【译】函数说明：把 控制器局域网 外设的全部寄存器恢复成复位后的默认值。
  * @param  CANx: where x can be 1 or 2 to select the CAN peripheral.  【译】参数说明：x 取 1 或 2，用来选择 控制器局域网1 或者 控制器局域网2 外设。
  * @retval None.  【译】返回值说明：本函数没有返回值，执行完就直接结束，不需要判断结果。
  */
void CAN_DeInit(CAN_TypeDef* CANx)	// 函数定义：复位指定的 控制器局域网 外设，参数是外设寄存器基址指针。
{
  /* Check the parameters */	// 参数检查：用宏核对传入的外设指针是否合法，非法时进入断言死循环。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 参数合法性检查：确认传入的是 控制器局域网1 或 控制器局域网2，防止误传空指针。
 
  if (CANx == CAN1)	// 判断分支：如果传入的是 控制器局域网1，就走 控制器局域网1 的复位流程。
  {
    /* Enable CAN1 reset state */	// 注释说明：先拉起复位信号，让 控制器局域网1 进入复位状态，寄存器被清零。
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_CAN1, ENABLE);	// 调用 复位与时钟控制 库函数，使能 控制器局域网1 的复位，强制清空其寄存器。
    /* Release CAN1 from reset state */	// 注释说明：随后必须释放复位，否则外设一直停在复位状态无法使用。
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_CAN1, DISABLE);	// 关闭 控制器局域网1 的复位信号，让它退出复位状态，可以开始正常配置。
  }
  else	// 否则分支：传入的不是 控制器局域网1 时，按 控制器局域网2 的情况处理。
  {  
    /* Enable CAN2 reset state */	// 注释说明：对 控制器局域网2 做同样的先复位再释放复位两步操作。
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_CAN2, ENABLE);	// 使能 控制器局域网2 的复位，操作方式与 控制器局域网1 完全相同。
    /* Release CAN2 from reset state */	// 注释说明：同样要在复位之后立即释放，才能让外设恢复正常工作。
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_CAN2, DISABLE);	// 释放 控制器局域网2 的复位信号，使其退出复位状态并等待后续配置。
  }
}

/**
  * @brief  Initializes the CAN peripheral according to the specified  【译】函数说明：按初始化结构体里的参数配置 控制器局域网 外设，使其可以收发报文。
  *         parameters in the CAN_InitStruct.  【译】续行说明：所有配置内容都来自 CAN_InitStruct 结构体中的各个成员。
  * @param  CANx:           where x can be 1 or 2 to to select the CAN  【译】参数说明：x 为 1 或 2，用来选择要初始化哪一个 控制器局域网 外设。
  *                         peripheral.  【译】续行说明：也就是在 控制器局域网1 与 控制器局域网2 之间做选择。
  * @param  CAN_InitStruct: pointer to a CAN_InitTypeDef structure that  【译】参数说明：指向初始化结构体的指针，里面存放全部配置参数。
  *                         contains the configuration information for the  【译】续行说明：该结构体包含 控制器局域网 外设所需的全部配置信息。
  *                         CAN peripheral.  【译】续行说明：结构体里的每个成员分别对应主控寄存器或位时序寄存器的一个字段。
  * @retval Constant indicates initialization succeed which will be  【译】返回值说明：返回常量表示初始化成功或者失败，用状态枚举值区分。
  *         CAN_InitStatus_Failed or CAN_InitStatus_Success.  【译】续行说明：返回值只有失败与成功两种情况，分别对应失败状态与成功状态两个常量。
  */
uint8_t CAN_Init(CAN_TypeDef* CANx, CAN_InitTypeDef* CAN_InitStruct)	// 函数定义：初始化 控制器局域网，参数是外设指针与配置结构体指针，返回状态字节。
{
  uint8_t InitStatus = CAN_InitStatus_Failed;	// 局部变量：初始化状态先假定为失败，只有真正成功后才改成成功值，避免误报。
  uint32_t wait_ack = 0x00000000;	// 局部变量：等待应答的循环计数器，从零开始累加，用于判断是否超时。
  /* Check the parameters */	// 参数检查：下面连续用宏核对结构体每个成员的取值，非法时进入断言死循环。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 参数合法性检查：确认外设指针是 控制器局域网1 或 控制器局域网2，否则触发断言。
  assert_param(IS_FUNCTIONAL_STATE(CAN_InitStruct->CAN_TTCM));	// 参数合法性检查：确认时间触发通信模式成员只取使能或者禁止两种值。
  assert_param(IS_FUNCTIONAL_STATE(CAN_InitStruct->CAN_ABOM));	// 参数合法性检查：确认自动离线管理成员只取使能或者禁止两种值。
  assert_param(IS_FUNCTIONAL_STATE(CAN_InitStruct->CAN_AWUM));	// 参数合法性检查：确认自动唤醒模式成员只取使能或者禁止两种值。
  assert_param(IS_FUNCTIONAL_STATE(CAN_InitStruct->CAN_NART));	// 参数合法性检查：确认禁止自动重传成员只取使能或者禁止两种值。
  assert_param(IS_FUNCTIONAL_STATE(CAN_InitStruct->CAN_RFLM));	// 参数合法性检查：确认接收 FIFO 锁定模式成员只取使能或者禁止两种值。
  assert_param(IS_FUNCTIONAL_STATE(CAN_InitStruct->CAN_TXFP));	// 参数合法性检查：确认发送 FIFO 优先级成员只取使能或者禁止两种值。
  assert_param(IS_CAN_MODE(CAN_InitStruct->CAN_Mode));	// 参数合法性检查：确认工作模式在普通、回环、静默、环回静默四种之一。
  assert_param(IS_CAN_SJW(CAN_InitStruct->CAN_SJW));	// 参数合法性检查：确认再同步跳转宽度取 1 到 4 个时间单位，决定一次修正量。
  assert_param(IS_CAN_BS1(CAN_InitStruct->CAN_BS1));	// 参数合法性检查：确认时间段 1 取 1 到 16 个时间单位，它包含传播段与相位段一。
  assert_param(IS_CAN_BS2(CAN_InitStruct->CAN_BS2));	// 参数合法性检查：确认时间段 2 取 1 到 8 个时间单位，它位于采样点之后。
  assert_param(IS_CAN_PRESCALER(CAN_InitStruct->CAN_Prescaler));	// 参数合法性检查：确认分频系数取 1 到 1024，它决定一个时间单位的长度。

  /* Exit from sleep mode */	// 注释说明：先让外设退出睡眠模式，然后才能请求进入初始化模式。
  CANx->MCR &= (~(uint32_t)CAN_MCR_SLEEP);	// 清零主控寄存器里的睡眠位，把 控制器局域网 从睡眠状态唤醒到正常工作状态。

  /* Request initialisation */	// 注释说明：下面向硬件发出进入初始化模式的请求，为写配置做准备。
  CANx->MCR |= CAN_MCR_INRQ ;	// 置位初始化请求位，通知硬件准备进入初始化模式，只有该模式才能改配置。

  /* Wait the acknowledge */	// 注释说明：下面循环等待硬件回送初始化应答，确认已经进入初始化模式。
  while (((CANx->MSR & CAN_MSR_INAK) != CAN_MSR_INAK) && (wait_ack != INAK_TIMEOUT))	// 循环等待：反复读主状态寄存器，直到初始化应答位置一或者计数达到超时值。
  {
    wait_ack++;	// 每轮循环把计数器加一，为等待设一个上限，避免硬件异常时程序死循环。
  }

  /* Check acknowledge */	// 注释说明：下面判断等待结果，确认硬件到底有没有进入初始化模式。
  if ((CANx->MSR & CAN_MSR_INAK) != CAN_MSR_INAK)	// 判断：若超时后应答位仍未置一，说明硬件没进入初始化模式，只能判定失败。
  {
    InitStatus = CAN_InitStatus_Failed;	// 状态赋值为失败，函数最后会把这个结果返回给调用者，让其决定如何处理。
  }
  else	// 否则说明已成功进入初始化模式，可以继续写入各项配置参数。
  {
    /* Set the time triggered communication mode */	// 注释说明：下面按结构体设置时间触发通信模式，决定报文是否由时间触发发送。
    if (CAN_InitStruct->CAN_TTCM == ENABLE)	// 判断：若用户选择使能时间触发通信模式，就把主控寄存器对应位置一。
    {
      CANx->MCR |= CAN_MCR_TTCM;	// 置位时间触发通信模式位，报文发送由时间戳触发，适合对时序要求严格的场合。
    }
    else	// 否则用户选择禁止该模式，需要把主控寄存器里对应的控制位清零。
    {
      CANx->MCR &= ~(uint32_t)CAN_MCR_TTCM;	// 清零时间触发通信模式位，恢复为由软件请求发送的普通工作方式。
    }

    /* Set the automatic bus-off management */	// 注释说明：下面设置自动离线管理，决定总线故障恢复后是否自动退出离线状态。
    if (CAN_InitStruct->CAN_ABOM == ENABLE)	// 判断：若使能自动离线管理，硬件会在故障消失后自行恢复，无需软件干预。
    {
      CANx->MCR |= CAN_MCR_ABOM;	// 置位自动离线管理位，总线错误计数恢复正常后 控制器局域网 自动重新上线。
    }
    else	// 否则用户选择禁止自动离线管理，需要把该控制位清零。
    {
      CANx->MCR &= ~(uint32_t)CAN_MCR_ABOM;	// 清零自动离线管理位，进入离线状态后必须由软件请求才能恢复。
    }

    /* Set the automatic wake-up mode */	// 注释说明：下面设置自动唤醒模式，决定检测到总线活动时是否自动退出睡眠。
    if (CAN_InitStruct->CAN_AWUM == ENABLE)	// 判断：若使能自动唤醒模式，就把主控寄存器里对应的控制位置一。
    {
      CANx->MCR |= CAN_MCR_AWUM;	// 置位自动唤醒位，检测到总线活动时硬件自动唤醒，省去软件发命令的步骤。
    }
    else	// 否则用户选择禁止自动唤醒，需要把该控制位清零。
    {
      CANx->MCR &= ~(uint32_t)CAN_MCR_AWUM;	// 清零自动唤醒位，改为必须由软件写唤醒命令才能让外设退出睡眠。
    }

    /* Set the no automatic retransmission */	// 注释说明：下面设置禁止自动重传，决定发送失败后硬件是否自动重发。
    if (CAN_InitStruct->CAN_NART == ENABLE)	// 判断：若使能禁止自动重传，就把主控寄存器里对应的控制位置一。
    {
      CANx->MCR |= CAN_MCR_NART;	// 置位禁止自动重传位，报文只发一次，失败也不重发，适合实时性要求高的场合。
    }
    else	// 否则保持允许自动重传，需要把该控制位清零。
    {
      CANx->MCR &= ~(uint32_t)CAN_MCR_NART;	// 清零该位后允许硬件在发送出错后自动重发，可靠性更高但耗时可能变长。
    }

    /* Set the receive FIFO locked mode */	// 注释说明：下面设置接收 FIFO 锁定模式，决定溢出时丢弃新报文还是旧报文。
    if (CAN_InitStruct->CAN_RFLM == ENABLE)	// 判断：若使能接收 FIFO 锁定模式，就把主控寄存器里对应的控制位置一。
    {
      CANx->MCR |= CAN_MCR_RFLM;	// 置位锁定模式位，FIFO 满后新报文被丢弃，已有报文保持不变，便于定位问题。
    }
    else	// 否则用户选择禁止锁定模式，需要把该控制位清零。
    {
      CANx->MCR &= ~(uint32_t)CAN_MCR_RFLM;	// 清零锁定模式位，FIFO 满时新报文覆盖最旧报文，总能读到最新的数据。
    }

    /* Set the transmit FIFO priority */	// 注释说明：下面设置发送 FIFO 优先级，决定三个邮箱按什么顺序发出。
    if (CAN_InitStruct->CAN_TXFP == ENABLE)	// 判断：若使能发送 FIFO 优先级，就把主控寄存器里对应的控制位置一。
    {
      CANx->MCR |= CAN_MCR_TXFP;	// 置位发送 FIFO 优先级位，三个邮箱按请求先后顺序发送，而不是按标识符。
    }
    else	// 否则按标识符优先级发送，需要把该控制位清零。
    {
      CANx->MCR &= ~(uint32_t)CAN_MCR_TXFP;	// 清零该位后按标识符数值决定发送顺序，标识符小的报文优先发出。
    }

    /* Set the bit timing register */	// 注释说明：下面一次性写位时序寄存器，把模式、跳转宽度和各时间段拼起来。
    CANx->BTR = (uint32_t)((uint32_t)CAN_InitStruct->CAN_Mode << 30) | /* 写位时序寄存器：把工作模式左移 30 位放到最高两位，模式字段占两位。 */ \
                ((uint32_t)CAN_InitStruct->CAN_SJW << 24) | /* 续行：再同步跳转宽度左移 24 位放在其次，占三位，决定一次可修正的时间量。 */ \
                ((uint32_t)CAN_InitStruct->CAN_BS1 << 16) | /* 续行：时间段 1 左移 16 位放在中间，占四位，包含传播段与相位段一。 */ \
                ((uint32_t)CAN_InitStruct->CAN_BS2 << 20) | /* 续行：时间段 2 左移 20 位，占三位，位于采样点之后，决定采样点位置。 */ \
               ((uint32_t)CAN_InitStruct->CAN_Prescaler - 1);	// 续行：分频系数减一后放在最低十位，硬件内部按加一计算，所以必须先减一。

    /* Request leave initialisation */	// 注释说明：下面清零初始化请求位，请求硬件退出初始化模式并开始正常工作。
    CANx->MCR &= ~(uint32_t)CAN_MCR_INRQ;	// 清零初始化请求位，让 控制器局域网 退出初始化模式，配置在这时正式生效。

   /* Wait the acknowledge */	// 注释说明：再次循环等待硬件应答，确认已经真正退出初始化模式。
   wait_ack = 0;	// 把超时计数器重新清零，为第二次等待应答做好准备，避免沿用旧值。

   while (((CANx->MSR & CAN_MSR_INAK) == CAN_MSR_INAK) && (wait_ack != INAK_TIMEOUT))	// 循环等待：等应答位变为零表示已退出初始化，或者计数达到超时值就结束等待。
   {
     wait_ack++;	// 每轮把计数器加一，保证等待有上限，防止硬件异常时程序卡在这段循环里。
   }

    /* ...and check acknowledged */	// 注释说明：下面检查等待结果，判断外设是否已经成功退出初始化模式。
    if ((CANx->MSR & CAN_MSR_INAK) == CAN_MSR_INAK)	// 判断：若应答位仍然为一，说明没能退出初始化，只能把状态判为失败。
    {
      InitStatus = CAN_InitStatus_Failed;	// 状态再次赋值为失败，说明外设仍停在初始化模式，不能正常收发报文。
    }
    else	// 否则说明已经成功退出初始化模式，外设可以开始正常收发。
    {
      InitStatus = CAN_InitStatus_Success ;	// 状态改为成功，表示配置已生效，外设进入正常工作状态。
    }
  }

  /* At this step, return the status of initialization */	// 注释说明：到这里初始化流程全部结束，下面把结果返回给调用者。
  return InitStatus;	// 返回初始化状态，调用者据此判断是否需要重新配置或者报错并停止继续操作。
}

/**
  * @brief  Initializes the CAN peripheral according to the specified  【译】函数说明：按过滤器初始化结构体里的参数配置一个 控制器局域网 接收过滤器。
  *         parameters in the CAN_FilterInitStruct.  【译】续行说明：配置内容决定哪些标识符的报文能被这个过滤器接收进来。
  * @param  CAN_FilterInitStruct: pointer to a CAN_FilterInitTypeDef  【译】参数说明：指向过滤器配置结构体，内含编号、模式、尺度、FIFO 分配等。
  *                               structure that contains the configuration  【译】续行说明：该结构体保存过滤器所需的全部配置信息，共五个关键成员。
  *                               information.  【译】续行说明：五个成员分别对应编号、模式、尺度、FIFO 分配与激活开关。
  * @retval None.  【译】返回值说明：本函数没有返回值，配置完成后直接结束。
  */
void CAN_FilterInit(CAN_FilterInitTypeDef* CAN_FilterInitStruct)	// 函数定义：初始化一个接收过滤器，无返回值，参数是过滤器配置结构体指针。
{
  uint32_t filter_number_bit_pos = 0;	// 局部变量：保存过滤器编号对应的位位置，后面用它去置位或者清零寄存器。
  /* Check the parameters */	// 参数检查：下面连续用宏核对五个成员，取值非法时进入断言死循环。
  assert_param(IS_CAN_FILTER_NUMBER(CAN_FilterInitStruct->CAN_FilterNumber));	// 参数合法性检查：确认过滤器编号在允许范围内，大容量产品为 0 到 13。
  assert_param(IS_CAN_FILTER_MODE(CAN_FilterInitStruct->CAN_FilterMode));	// 参数合法性检查：确认过滤器模式取标识符屏蔽模式或标识符列表模式之一。
  assert_param(IS_CAN_FILTER_SCALE(CAN_FilterInitStruct->CAN_FilterScale));	// 参数合法性检查：确认过滤器尺度只取 16 位或者 32 位两种之一。
  assert_param(IS_CAN_FILTER_FIFO(CAN_FilterInitStruct->CAN_FilterFIFOAssignment));	// 参数合法性检查：确认接收 FIFO 分配只能选 FIFO0 或者 FIFO1。
  assert_param(IS_FUNCTIONAL_STATE(CAN_FilterInitStruct->CAN_FilterActivation));	// 参数合法性检查：确认过滤器激活开关只取使能或者禁止两种值。

  filter_number_bit_pos = ((uint32_t)1) << CAN_FilterInitStruct->CAN_FilterNumber;	// 计算位位置：把一左移过滤器编号位，得到该过滤器在寄存器里的独占位。

  /* Initialisation mode for the filter */	// 注释说明：下面进入过滤器初始化模式，只有该模式才能修改过滤器配置。
  CAN1->FMR |= FMR_FINIT;	// 给过滤器主寄存器置初始化位，进入配置模式，此时过滤器暂时不参与筛选。

  /* Filter Deactivation */	// 注释说明：修改配置之前要先把该过滤器停用，否则写入的内容不会生效。
  CAN1->FA1R &= ~(uint32_t)filter_number_bit_pos;	// 在激活寄存器里清零对应位，先关闭这个过滤器，为后面写配置做准备。

  /* Filter Scale */	// 注释说明：下面按用户选择设置过滤器尺度，即一个组当几个过滤器用。
  if (CAN_FilterInitStruct->CAN_FilterScale == CAN_FilterScale_16bit)	// 判断：若选择 16 位尺度，一个过滤器组就当作两个独立的 16 位过滤器。
  {
    /* 16-bit scale for the filter */	// 注释说明：下面按 16 位尺度填写两个过滤寄存器，每个装标识符与屏蔽码。
    CAN1->FS1R &= ~(uint32_t)filter_number_bit_pos;	// 清零尺度寄存器对应位，把该过滤器组设为两个 16 位过滤器的工作方式。

    /* First 16-bit identifier and First 16-bit mask */	// 注释说明：第一个 16 位寄存器可以放标识符加屏蔽码，也可以放两个标识符。
    /* Or First 16-bit identifier and Second 16-bit identifier */	// 注释说明：具体是标识符配屏蔽码还是两个标识符，取决于刚才选的过滤器模式。
    CAN1->sFilterRegister[CAN_FilterInitStruct->CAN_FilterNumber].FR1 =	// 写第一个过滤寄存器：低半字放低 16 位标识符，高半字放低 16 位屏蔽码。
    ((0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterMaskIdLow) << 16) |	// 续行：取屏蔽码的低 16 位并左移 16 位，放到寄存器的高半字位置。
        (0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterIdLow);	// 续行：取标识符低 16 位放在低半字，与屏蔽码拼接成一个完整的寄存器值。

    /* Second 16-bit identifier and Second 16-bit mask */	// 注释说明：第二个 16 位寄存器同样放第二组标识符与屏蔽码。
    /* Or Third 16-bit identifier and Fourth 16-bit identifier */	// 注释说明：列表模式下这个寄存器则放第三和第四个标识符，用途随模式变化。
    CAN1->sFilterRegister[CAN_FilterInitStruct->CAN_FilterNumber].FR2 =	// 写第二个过滤寄存器：拼接高 16 位标识符与高 16 位屏蔽码。
    ((0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterMaskIdHigh) << 16) |	// 续行：取屏蔽码高 16 位并左移 16 位，放到寄存器的高半字位置。
        (0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterIdHigh);	// 续行：取标识符高 16 位放在低半字，与屏蔽码拼接成第二个寄存器值。
  }

  if (CAN_FilterInitStruct->CAN_FilterScale == CAN_FilterScale_32bit)	// 判断：若选择 32 位尺度，一个过滤器组只当作一个 32 位过滤器使用。
  {
    /* 32-bit scale for the filter */	// 注释说明：下面按 32 位尺度填写寄存器，一个寄存器装一个完整标识符。
    CAN1->FS1R |= filter_number_bit_pos;	// 置位尺度寄存器对应位，把该过滤器组切换为单个 32 位过滤器模式。
    /* 32-bit identifier or First 32-bit identifier */	// 注释说明：32 位尺度下第一个寄存器放标识符，屏蔽模式时也可以放第一个标识符。
    CAN1->sFilterRegister[CAN_FilterInitStruct->CAN_FilterNumber].FR1 =	// 写第一个过滤寄存器：高半字放标识符高 16 位，低半字放标识符低 16 位。
    ((0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterIdHigh) << 16) |	// 续行：取标识符高 16 位并左移 16 位，放到寄存器的高半字位置。
        (0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterIdLow);	// 续行：取标识符低 16 位放在低半字，拼成一个完整的 32 位标识符。
    /* 32-bit mask or Second 32-bit identifier */	// 注释说明：第二个寄存器在屏蔽模式下放 32 位屏蔽码，列表模式下放第二个标识符。
    CAN1->sFilterRegister[CAN_FilterInitStruct->CAN_FilterNumber].FR2 =	// 写第二个过滤寄存器：存放 32 位屏蔽码，屏蔽位为一表示该位必须匹配。
    ((0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterMaskIdHigh) << 16) |	// 续行：取屏蔽码高 16 位并左移 16 位，放到寄存器的高半字位置。
        (0x0000FFFF & (uint32_t)CAN_FilterInitStruct->CAN_FilterMaskIdLow);	// 续行：取屏蔽码低 16 位放在低半字，屏蔽位为零表示该位不关心。
  }

  /* Filter Mode */	// 注释说明：下面设置过滤器模式，决定寄存器里的值是屏蔽码还是标识符列表。
  if (CAN_FilterInitStruct->CAN_FilterMode == CAN_FilterMode_IdMask)	// 判断：若选择标识符屏蔽模式，就用标识符加屏蔽码的组合来筛选报文。
  {
    /*Id/Mask mode for the filter*/	// 注释说明：屏蔽模式下一个寄存器里既有标识符也有屏蔽码，按位比较。
    CAN1->FM1R &= ~(uint32_t)filter_number_bit_pos;	// 清零模式寄存器对应位，选择标识符屏蔽模式，只接收符合掩码规则的报文。
  }
  else /* CAN_FilterInitStruct->CAN_FilterMode == CAN_FilterMode_IdList */	// 否则就是标识符列表模式，一条报文必须与列表中某个标识符完全相等。
  {
    /*Identifier list mode for the filter*/	// 注释说明：列表模式下寄存器里每个 16 位或 32 位值都是一个精确的标识符。
    CAN1->FM1R |= (uint32_t)filter_number_bit_pos;	// 置位模式位，选择标识符列表模式，寄存器里每个值都要与报文标识符完全相等。
  }

  /* Filter FIFO assignment */	// 注释说明：下面把该过滤器收到的报文分配到 FIFO0 或者 FIFO1。
  if (CAN_FilterInitStruct->CAN_FilterFIFOAssignment == CAN_Filter_FIFO0)	// 判断：若用户选择 FIFO0，说明希望把匹配的报文存进接收 FIFO0。
  {
    /* FIFO 0 assignation for the filter */	// 注释说明：清零对应分配位就表示送到 FIFO0，置位则表示送到 FIFO1。
    CAN1->FFA1R &= ~(uint32_t)filter_number_bit_pos;	// 清零 FIFO 分配位，把通过该过滤器的报文送到接收 FIFO0 缓存。
  }

  if (CAN_FilterInitStruct->CAN_FilterFIFOAssignment == CAN_Filter_FIFO1)	// 判断：若用户选择 FIFO1，说明希望把匹配的报文存进接收 FIFO1。
  {
    /* FIFO 1 assignation for the filter */	// 注释说明：置位对应分配位就表示这个过滤器的报文改走 FIFO1。
    CAN1->FFA1R |= (uint32_t)filter_number_bit_pos;	// 置位 FIFO 分配位，把匹配的报文改送到接收 FIFO1 缓存，便于分开处理。
  }
  
  /* Filter activation */	// 注释说明：最后一步按用户选择决定该过滤器是否立即投入工作。
  if (CAN_FilterInitStruct->CAN_FilterActivation == ENABLE)	// 判断：若用户选择使能，就把该过滤器真正打开，开始参与报文筛选。
  {
    CAN1->FA1R |= filter_number_bit_pos;	// 置位激活寄存器对应位，使能该过滤器，从此进入它的报文才会被接收。
  }

  /* Leave the initialisation mode for the filter */	// 注释说明：配置写完要退出初始化模式，否则过滤器不会真正生效。
  CAN1->FMR &= ~FMR_FINIT;	// 清零过滤器主寄存器的初始化位，退出配置模式，过滤规则立即生效。
}

/**
  * @brief  Fills each CAN_InitStruct member with its default value.  【译】函数说明：把初始化结构体的每个成员都填上默认值，用户只需修改关心的项。
  * @param  CAN_InitStruct: pointer to a CAN_InitTypeDef structure which  【译】参数说明：指向待初始化的结构体，函数会逐个成员写入默认值。
  *                         will be initialized.  【译】续行说明：该结构体由本函数负责填充，用户随后可按需要修改其中几项。
  * @retval None.  【译】返回值说明：本函数没有返回值，执行完后结构体即具备默认配置。
  */
void CAN_StructInit(CAN_InitTypeDef* CAN_InitStruct)	// 函数定义：给初始化结构体填默认值，无返回值，参数是结构体指针。
{
  /* Reset CAN init structure parameters values */	// 注释说明：下面把初始化结构体里的参数逐个恢复为默认取值。
  
  /* Initialize the time triggered communication mode */	// 注释说明：先设置时间触发通信模式的默认值，默认关闭该功能。
  CAN_InitStruct->CAN_TTCM = DISABLE;	// 默认禁止时间触发通信模式，普通应用不需要由时间戳触发发送报文。
  
  /* Initialize the automatic bus-off management */	// 注释说明：接着设置自动离线管理的默认值，默认不让硬件自动恢复。
  CAN_InitStruct->CAN_ABOM = DISABLE;	// 默认禁止自动离线管理，进入离线后需要软件参与恢复，行为更可控。
  
  /* Initialize the automatic wake-up mode */	// 注释说明：再设置自动唤醒模式的默认值，默认关闭自动唤醒功能。
  CAN_InitStruct->CAN_AWUM = DISABLE;	// 默认禁止自动唤醒，睡眠后必须由软件发命令唤醒，避免总线噪声误唤醒。
  
  /* Initialize the no automatic retransmission */	// 注释说明：然后设置禁止自动重传的默认值，默认允许硬件自动重发。
  CAN_InitStruct->CAN_NART = DISABLE;	// 默认允许自动重传，发送失败时硬件会自动重发，优先保证报文送达。
  
  /* Initialize the receive FIFO locked mode */	// 注释说明：下面继续设置接收 FIFO 锁定模式的默认值，默认关闭锁定。
  CAN_InitStruct->CAN_RFLM = DISABLE;	// 接收 FIFO 不锁定：新报文直接覆盖旧报文，初始化时先关掉锁定模式
  
  /* Initialize the transmit FIFO priority */	// 英文注释：初始化发送 FIFO 的优先级，决定三个邮箱谁先被发送
  CAN_InitStruct->CAN_TXFP = DISABLE;	// 关闭发送优先级：三个邮箱按请求先后顺序发送，先请求的报文先发
  
  /* Initialize the CAN_Mode member */	// 英文注释：初始化工作模式成员，决定 CAN 处于正常、环回还是静默
  CAN_InitStruct->CAN_Mode = CAN_Mode_Normal;	// 默认设为正常工作模式：既能向总线上发送报文，也能从总线接收报文
  
  /* Initialize the CAN_SJW member */	// 英文注释：初始化重新同步跳转宽度，它限定一次可弥补的相位误差
  CAN_InitStruct->CAN_SJW = CAN_SJW_1tq;	// 跳转宽度取 1 个时间份额：补偿量最小，抗时钟抖动能力较弱
  
  /* Initialize the CAN_BS1 member */	// 英文注释：初始化位段 1，它是传播段与相位缓冲段 1 合起来的长度
  CAN_InitStruct->CAN_BS1 = CAN_BS1_4tq;	// 位段 1 取 4 个时间份额：与同步段和位段 2 一起拼成一个位时间
  
  /* Initialize the CAN_BS2 member */	// 英文注释：初始化位段 2，它是在采样点之后留出的相位缓冲段
  CAN_InitStruct->CAN_BS2 = CAN_BS2_3tq;	// 位段 2 取 3 个时间份额：采样点之后留 3 份时间用于吸收抖动
  
  /* Initialize the CAN_Prescaler member */	// 英文注释：初始化波特率预分频，把外设时钟分频到总线速率
  CAN_InitStruct->CAN_Prescaler = 1;	// 预分频值取 1 即不分频：波特率最高，实际使用要按外设时钟重算
}

/**
  * @brief  Select the start bank filter for slave CAN.  【译】函数功能：选择从 CAN 的起始筛选器组编号，仅互联型芯片支持
  * @note   This function applies only to STM32 Connectivity line devices.  【译】注意：本函数只适用于 STM32 互联型芯片，其他型号调用没有意义
  * @param  CAN_BankNumber: Select the start slave bank filter from 1..27.  【译】参数：在 1 到 27 之间给出从 CAN 的起始筛选器组编号
  * @retval None.  【译】返回值：无，函数只改动筛选器主寄存器，不返回任何结果
  */
void CAN_SlaveStartBank(uint8_t CAN_BankNumber)	// 函数声明：形参是 8 位的起始组编号，取值范围由后面的检查保证
{
  /* Check the parameters */	// 以下做参数合法性检查：确认传入的组编号落在 1 到 27 之间
  assert_param(IS_CAN_BANKNUMBER(CAN_BankNumber));	// 调用参数合法性检查宏：编号越界时在调试版本中触发断言报错
  
  /* Enter Initialisation mode for the filter */	// 英文注释：先进入筛选器初始化模式，只有此时才能改筛选器配置
  CAN1->FMR |= FMR_FINIT;	// 把筛选器主寄存器的 FINIT 位置 1：这里固定操作 CAN1，从 CAN 共用
  
  /* Select the start slave bank */	// 英文注释：选择从 CAN 使用的起始筛选器组编号
  CAN1->FMR &= (uint32_t)0xFFFFC0F1 ;	// 先清掉第 8 到 13 位：这段位域专门存放从 CAN 的起始组编号
  CAN1->FMR |= (uint32_t)(CAN_BankNumber)<<8;	// 把编号左移 8 位后写入这段位域：移位是为了让编号对准第 8 位起点
  
  /* Leave Initialisation mode for the filter */	// 英文注释：退出筛选器初始化模式，让新写入的配置立即生效
  CAN1->FMR &= ~FMR_FINIT;	// 把 FINIT 位清 0：退出初始化后筛选器马上按新设置开始工作
}

/**
  * @brief  Enables or disables the DBG Freeze for CAN.  【译】函数功能：使能或关闭 CAN 的调试冻结，调试暂停时让 CAN 也停下来
  * @param  CANx:     where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，用来选择要操作的 CAN 控制器
  * @param  NewState: new state of the CAN peripheral. This parameter can  【译】参数：NewState 是外设的新状态，本行与下一行一起说明它的取值
  *                   be: ENABLE or DISABLE.  【译】取值只能是 ENABLE 或 DISABLE：前者开启，后者关闭，不能写其他值
  * @retval None.  【译】返回值：无，函数只修改控制寄存器中的一位，没有返回结果
  */
void CAN_DBGFreeze(CAN_TypeDef* CANx, FunctionalState NewState)	// 函数声明：两个形参分别是外设寄存器指针和功能状态，均无返回值
{
  /* Check the parameters */	// 以下做参数合法性检查：确认外设指针和新状态都落在允许范围内
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 检查外设指针：只允许 CAN1 或 CAN2，防止把位写到别的外设寄存器
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态：只接受 ENABLE 和 DISABLE，其他值直接断言报错
  
  if (NewState != DISABLE)	// 判断：只要新状态不等于 DISABLE，就进入开启调试冻结的分支
  {
    /* Enable Debug Freeze  */	// 英文注释：使能调试冻结，内核被调试器暂停时 CAN 也随之停止
    CANx->MCR |= MCR_DBF;	// 把主控制寄存器的 DBF 位置 1：调试暂停时 CAN 停住，便于观察现场
  }
  else	// 否则是关闭分支：新状态为 DISABLE 时执行下面的清除操作
  {
    /* Disable Debug Freeze */	// 英文注释：关闭调试冻结，调试暂停时 CAN 仍按原来的节奏运行
    CANx->MCR &= ~MCR_DBF;	// 把 DBF 位清 0：恢复调试时不冻结 CAN，总线通信不被打断
  }
}


/**
  * @brief  Enables or disabes the CAN Time TriggerOperation communication mode.  【译】函数功能：使能或关闭时间触发通信模式，属于 CAN 的时间触发协议功能
  * @param  CANx:      where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，指定要配置的 CAN 控制器
  * @param  NewState : Mode new state , can be one of @ref FunctionalState.  【译】参数：新状态取自功能状态枚举，也就是 ENABLE 或 DISABLE 两种
  * @note   when enabled, Time stamp (TIME[15:0]) value is sent in the last  【译】注意：开启后时间戳的低 16 位会附在报文最后两个数据字节里发出
  *         two data bytes of the 8-byte message: TIME[7:0] in data byte 6  【译】具体位置：时间戳低 8 位放在数据字节 6，也就是第 7 个数据字节
  *         and TIME[15:8] in data byte 7  【译】时间戳高 8 位放在数据字节 7，即 8 字节报文的最后一个字节
  * @note   DLC must be programmed as 8 in order Time Stamp (2 bytes) to be  【译】注意：数据长度必须写成 8，否则这两个字节的时间戳没有位置放
  *         sent over the CAN bus.  【译】只有长度等于 8 时，时间戳才能随报文一起发送到总线上
  * @retval None  【译】返回值：无，本函数只配置模式总开关位和三个邮箱的触发位
  */
void CAN_TTComModeCmd(CAN_TypeDef* CANx, FunctionalState NewState)	// 函数声明：形参为外设指针和新状态，返回 void 表示不返回结果
{
  /* Check the parameters */	// 以下做参数合法性检查：逐个确认外设指针和状态参数
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 检查外设指针是否为 CAN1 或 CAN2，避免误操作其他外设
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态参数只能是 ENABLE 或 DISABLE，其他取值视为非法
  if (NewState != DISABLE)	// 判断分支：新状态不等于关闭，就执行开启时间触发模式的操作
  {
    /* Enable the TTCM mode */	// 英文注释：使能时间触发通信模式，报文的发送由时间窗来决定
    CANx->MCR |= CAN_MCR_TTCM;	// 把主控制寄存器的 TTCM 位置 1：这一位是时间触发模式的总开关

    /* Set TGT bits */	// 英文注释：设置三个发送邮箱的触发使能位，让发送受时间窗约束
    CANx->sTxMailBox[0].TDTR |= ((uint32_t)CAN_TDT0R_TGT);	// 给邮箱 0 的数据长度寄存器 TGT 位置 1：该邮箱改为时间触发发送
    CANx->sTxMailBox[1].TDTR |= ((uint32_t)CAN_TDT1R_TGT);	// 给邮箱 1 设置同样的 TGT 位：三个邮箱要逐个设置，没有批量位
    CANx->sTxMailBox[2].TDTR |= ((uint32_t)CAN_TDT2R_TGT);	// 给邮箱 2 也置上 TGT 位：三个发送邮箱至此全部进入时间触发模式
  }
  else	// 否则是关闭分支：下面把时间触发相关的位逐项清掉
  {
    /* Disable the TTCM mode */	// 英文注释：关闭时间触发通信模式，恢复为普通的立即发送方式
    CANx->MCR &= (uint32_t)(~(uint32_t)CAN_MCR_TTCM);	// 把 TTCM 位清 0：先取反再按位与，只清这一位而不动其他配置

    /* Reset TGT bits */	// 英文注释：复位三个邮箱的触发使能位，避免残留设置影响下次发送
    CANx->sTxMailBox[0].TDTR &= ((uint32_t)~CAN_TDT0R_TGT);	// 把邮箱 0 的 TGT 位清 0：取反后按位与，只改这一位
    CANx->sTxMailBox[1].TDTR &= ((uint32_t)~CAN_TDT1R_TGT);	// 把邮箱 1 的 TGT 位清 0：与邮箱 0 完全对应，逐个邮箱处理
    CANx->sTxMailBox[2].TDTR &= ((uint32_t)~CAN_TDT2R_TGT);	// 把邮箱 2 的 TGT 位清 0：三个邮箱全部恢复成普通发送方式
  }
}
/**
  * @brief  Initiates the transmission of a message.  【译】函数功能：启动一帧报文发送，把内容装进空闲邮箱并请求硬件发送
  * @param  CANx:      where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，指定用哪个控制器发送这帧报文
  * @param  TxMessage: pointer to a structure which contains CAN Id, CAN  【译】参数：TxMessage 是报文结构体指针，内含编号、帧类型和长度等信息
  *                    DLC and CAN data.  【译】结构体里还有数据长度和数据数组，数据最多 8 个字节
  * @retval The number of the mailbox that is used for transmission  【译】返回值：本次发送占用的邮箱编号，成功时是 0、1 或 2 三个之一
  *                    or CAN_TxStatus_NoMailBox if there is no empty mailbox.  【译】三个邮箱都满时返回无空邮箱的状态值，表示这帧报文没有排上队
  */
uint8_t CAN_Transmit(CAN_TypeDef* CANx, CanTxMsg* TxMessage)	// 函数声明：传入外设指针和待发报文指针，返回 8 位的邮箱编号
{
  uint8_t transmit_mailbox = 0;	// 定义局部变量存放选中的邮箱号，先给 0 只是占位，后面会改写
  /* Check the parameters */	// 以下做参数合法性检查：外设指针、帧类型、帧用途和长度都要检查
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 检查外设指针是 CAN1 或 CAN2，防止把报文写到错误的控制器
  assert_param(IS_CAN_IDTYPE(TxMessage->IDE));	// 检查帧类型位：只能是标准帧或扩展帧两种取值，其他值视为非法
  assert_param(IS_CAN_RTR(TxMessage->RTR));	// 检查帧用途位：数据帧或远程帧，远程帧只请求数据不带数据
  assert_param(IS_CAN_DLC(TxMessage->DLC));	// 检查数据长度不超过 8，超过 8 说明报文参数填错了

  /* Select one empty transmit mailbox */	// 英文注释：从三个发送邮箱中挑一个空闲的，按 0 到 2 的顺序查找
  if ((CANx->TSR&CAN_TSR_TME0) == CAN_TSR_TME0)	// 先看发送状态寄存器的 TME0 位是否置 1，也就是邮箱 0 是否为空
  {
    transmit_mailbox = 0;	// 邮箱 0 空闲，就把编号 0 记下来，后面都针对这个邮箱操作
  }
  else if ((CANx->TSR&CAN_TSR_TME1) == CAN_TSR_TME1)	// 邮箱 0 不空，再查邮箱 1 的空标志 TME1 是否为 1
  {
    transmit_mailbox = 1;	// 邮箱 1 空闲，记下编号 1，用它来装这一帧待发报文
  }
  else if ((CANx->TSR&CAN_TSR_TME2) == CAN_TSR_TME2)	// 最后检查邮箱 2 的空标志 TME2，三个邮箱里总可能有一个空着
  {
    transmit_mailbox = 2;	// 邮箱 2 空闲，记下编号 2，作为本次发送使用的邮箱
  }
  else	// 三个邮箱都不空闲，只能走失败分支，把结果设成无空邮箱
  {
    transmit_mailbox = CAN_TxStatus_NoMailBox;	// 用无空邮箱的状态值做标记，后面据此跳过所有装填报文的动作
  }

  if (transmit_mailbox != CAN_TxStatus_NoMailBox)	// 只有真的找到空邮箱才继续装填报文，否则直接返回失败标记
  {
    /* Set up the Id */	// 英文注释：开始设置标识符，先清掉旧的编号和发送请求位
    CANx->sTxMailBox[transmit_mailbox].TIR &= TMIDxR_TXRQ;	// 保留发送请求位并清掉标识符域：这样可以重新填写报文主体内容
    if (TxMessage->IDE == CAN_Id_Standard)	// 判断用标准帧还是扩展帧：标准帧 11 位编号，扩展帧 29 位编号
    {
      assert_param(IS_CAN_STDID(TxMessage->StdId));	// 检查标准帧编号是否超出 11 位能表示的范围，最大是十六进制 7FF
      CANx->sTxMailBox[transmit_mailbox].TIR |= ((TxMessage->StdId << 21) | /* 把 11 位标准编号左移 21 位写入标识符寄存器，移位是为了对准位域 */ \
                                                  TxMessage->RTR);	// 同时把远程帧标志位一并写进去：0 是数据帧，1 是远程帧
    }
    else	// 否则是扩展帧分支：扩展帧要按 29 位编号的方式来填写
    {
      assert_param(IS_CAN_EXTID(TxMessage->ExtId));	// 检查扩展帧编号是否超出 29 位能表示的范围，超出就断言报错
      CANx->sTxMailBox[transmit_mailbox].TIR |= ((TxMessage->ExtId << 3) | /* 扩展编号左移 3 位后写入：低 3 位要留给帧类型和远程帧标志 */ \
                                                  TxMessage->IDE | /* 再或上帧类型位，把扩展帧标志一起写进标识符寄存器 */ \
                                                  TxMessage->RTR);	// 最后或上远程帧标志位，标识符寄存器到这里填写完毕
    }
    
    /* Set up the DLC */	// 英文注释：设置数据长度，告诉总线这帧报文实际带了几个字节
    TxMessage->DLC &= (uint8_t)0x0000000F;	// 把长度限制在低 4 位，最大 15，但 CAN 只允许 0 到 8 这个范围
    CANx->sTxMailBox[transmit_mailbox].TDTR &= (uint32_t)0xFFFFFFF0;	// 先清空长度寄存器低 4 位，避免旧的长度值残留造成误发
    CANx->sTxMailBox[transmit_mailbox].TDTR |= TxMessage->DLC;	// 再把新长度写进低 4 位，长度和标识符到此都准备好了

    /* Set up the data field */	// 英文注释：开始填数据域，8 个字节分成低 4 字节和高 4 字节
    CANx->sTxMailBox[transmit_mailbox].TDLR = (((uint32_t)TxMessage->Data[3] << 24) |	// 把数据字节 3 放到低字寄存器的最高 8 位，正好凑成 32 位数据
                                             ((uint32_t)TxMessage->Data[2] << 16) |	// 数据字节 2 左移 16 位后放进去，四个字节里已就位两个
                                             ((uint32_t)TxMessage->Data[1] << 8) |	// 数据字节 1 左移 8 位后放进去，只剩最低的一个字节待填
                                             ((uint32_t)TxMessage->Data[0]));	// 数据字节 0 放在最低 8 位，低字节在低位是为了对应总线的发送顺序
    CANx->sTxMailBox[transmit_mailbox].TDHR = (((uint32_t)TxMessage->Data[7] << 24) |	// 高字寄存器装数据字节 4 到 7，先把字节 7 放到最高 8 位
                                             ((uint32_t)TxMessage->Data[6] << 16) |	// 数据字节 6 左移 16 位后放进去，依旧遵循高字节占高位的规律
                                             ((uint32_t)TxMessage->Data[5] << 8) |	// 数据字节 5 左移 8 位后放进去，只剩最低一个字节没用上
                                             ((uint32_t)TxMessage->Data[4]));	// 数据字节 4 放在最低 8 位，8 个数据字节到这里全部写入邮箱
    /* Request transmission */	// 英文注释：请求发送，只有把请求位置 1 邮箱才真正把报文送上总线
    CANx->sTxMailBox[transmit_mailbox].TIR |= TMIDxR_TXRQ;	// 把发送请求位置 1：硬件看到这一位才去占线发送，之前只是准备
  }
  return transmit_mailbox;	// 返回邮箱编号便于后续查询：成功时是 0 到 2，失败时是无可用邮箱
}

/**
  * @brief  Checks the transmission of a message.  【译】函数功能：查询某封邮箱里报文的发送结果，成功、失败还是仍在等待
  * @param  CANx:            where x can be 1 or 2 to to select the  【译】参数：CANx 取 CAN1 或 CAN2，表示要查询哪个 CAN 控制器
  *                          CAN peripheral.  【译】本行承接上一行，继续说明该参数用来选择 CAN 外设
  * @param  TransmitMailbox: the number of the mailbox that is used for  【译】参数：TransmitMailbox 是发送时占用的邮箱编号，取值 0 到 2
  *                          transmission.  【译】这个编号就是发送函数返回的值，查询时要原样传进来
  * @retval CAN_TxStatus_Ok if the CAN driver transmits the message, CAN_TxStatus_Failed  【译】返回值：发送成功时返回成功状态，发送失败则返回失败状态
  *         in an other case.  【译】除成功之外的其余情况都按失败处理，比如仲裁丢失或出错
  */
uint8_t CAN_TransmitStatus(CAN_TypeDef* CANx, uint8_t TransmitMailbox)	// 函数声明：传入外设指针和邮箱编号，返回 8 位的发送状态码
{
  uint32_t state = 0;	// 定义 32 位变量暂存状态寄存器里的相关位，初值 0 表示尚未读取

  /* Check the parameters */	// 以下做参数合法性检查：外设指针和邮箱编号都要在允许范围内
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 确认外设是 CAN1 或 CAN2，避免读到别的外设的状态寄存器
  assert_param(IS_CAN_TRANSMITMAILBOX(TransmitMailbox));	// 确认邮箱编号合法，防止后面按数组下标访问时越界
 
  switch (TransmitMailbox)	// 按邮箱编号分支处理：不同邮箱的状态位在寄存器里位置不同
  {
    case (CAN_TXMAILBOX_0):	// 邮箱 0 的情况：下面读取它对应的三个状态位组合
      state =   CANx->TSR &  (CAN_TSR_RQCP0 | CAN_TSR_TXOK0 | CAN_TSR_TME0);	// 一次取出请求完成、发送成功、邮箱变空三个位，拼成一小组状态码
      break;	// 跳出分支，不再和后面两个邮箱的状态比较
    case (CAN_TXMAILBOX_1):	// 邮箱 1 的情况：换成邮箱 1 对应的那一组状态位
      state =   CANx->TSR &  (CAN_TSR_RQCP1 | CAN_TSR_TXOK1 | CAN_TSR_TME1);	// 同样把请求完成、发送成功、邮箱空三位取出来备用
      break;	// 跳出分支，继续执行后面的状态判断逻辑
    case (CAN_TXMAILBOX_2):	// 邮箱 2 的情况：再换一组状态位来读取
      state =   CANx->TSR &  (CAN_TSR_RQCP2 | CAN_TSR_TXOK2 | CAN_TSR_TME2);	// 取出邮箱 2 的三个关键状态位，组成与前面相同结构的状态码
      break;	// 跳出分支，三个邮箱都汇入统一的判断流程
    default:	// 邮箱编号不在这三个之内时走默认分支，属于非法情况
      state = CAN_TxStatus_Failed;	// 直接把状态记为失败，避免返回一个不确定的结果
      break;	// 跳出分支，第一次按邮箱取状态位的判断结束
  }
  switch (state)	// 根据取到的状态位组合再判断：不同组合代表不同的发送结局
  {
      /* transmit pending  */	// 英文注释：下面这个分支对应发送还在等待中，尚未有最终结果
    case (0x0): state = CAN_TxStatus_Pending;	// 三个状态位全为 0 说明报文还在排队等待，尚未发上总线
      break;	// 跳出分支，把等待状态保留下来作为最终结果
      /* transmit failed  */	// 英文注释：下面三个分支对应发送失败，请求完成但没收到成功标志
     case (CAN_TSR_RQCP0 | CAN_TSR_TME0): state = CAN_TxStatus_Failed;	// 请求完成且邮箱又空却没有成功标志，说明发送失败，例如仲裁丢失
      break;	// 跳出分支，把失败结果保留下来准备返回
     case (CAN_TSR_RQCP1 | CAN_TSR_TME1): state = CAN_TxStatus_Failed;	// 邮箱 1 出现同样的两位组合，同样判定为发送失败
      break;	// 跳出分支，邮箱 1 也保持失败结果不变
     case (CAN_TSR_RQCP2 | CAN_TSR_TME2): state = CAN_TxStatus_Failed;	// 邮箱 2 的两位组合也判失败，三个邮箱的判断逻辑一致
      break;	// 跳出分支，邮箱 2 的处理到此结束
      /* transmit succeeded  */	// 英文注释：下面三个分支对应发送成功，三个状态位同时成立
    case (CAN_TSR_RQCP0 | CAN_TSR_TXOK0 | CAN_TSR_TME0):state = CAN_TxStatus_Ok;	// 请求完成、发送成功、邮箱变空三位齐全，说明邮箱 0 发送成功
      break;	// 跳出分支，邮箱 0 的成功结果准备返回
    case (CAN_TSR_RQCP1 | CAN_TSR_TXOK1 | CAN_TSR_TME1):state = CAN_TxStatus_Ok;	// 邮箱 1 三位齐全同样判为成功，说明报文已经发上总线
      break;	// 跳出分支，邮箱 1 的成功结果已经确定
    case (CAN_TSR_RQCP2 | CAN_TSR_TXOK2 | CAN_TSR_TME2):state = CAN_TxStatus_Ok;	// 邮箱 2 三位齐全也判成功，三个邮箱到此全部处理完
      break;	// 跳出分支，异常组合以外的成功判断到此结束
    default: state = CAN_TxStatus_Failed;	// 其余状态组合属于异常情况，统一按失败处理，保证有确定返回值
      break;	// 跳出分支，所有分支处理完毕准备返回
  }
  return (uint8_t) state;	// 把 32 位状态码截断成 8 位返回，调用者靠它判断发送结果
}

/**
  * @brief  Cancels a transmit request.  【译】函数功能：取消某个邮箱里的发送请求，把还没发出的报文撤下来
  * @param  CANx:     where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，指定要取消哪个控制器的报文
  * @param  Mailbox:  Mailbox number.  【译】参数：Mailbox 是邮箱编号，取 0、1 或 2，对应三个发送邮箱
  * @retval None.  【译】返回值：无，函数只改状态寄存器里的中止请求位
  */
void CAN_CancelTransmit(CAN_TypeDef* CANx, uint8_t Mailbox)	// 函数声明：形参为外设指针和邮箱编号，返回类型为 void
{
  /* Check the parameters */	// 以下做参数合法性检查：先查外设指针，再查邮箱编号
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 确认外设指针指向 CAN1 或 CAN2，防止误改其他外设的寄存器
  assert_param(IS_CAN_TRANSMITMAILBOX(Mailbox));	// 确认邮箱编号合法，只允许 0 到 2 三个取值
  /* abort transmission */	// 英文注释：中止发送，也就是撤销这个邮箱的发送请求
  switch (Mailbox)	// 按邮箱编号分别处理：每个邮箱有自己独立的中止请求位
  {
    case (CAN_TXMAILBOX_0): CANx->TSR |= CAN_TSR_ABRQ0;	// 邮箱 0 就把中止请求位 ABRQ0 置 1，硬件随即撤销它的发送
      break;	// 跳出分支，邮箱 0 的取消动作到此完成
    case (CAN_TXMAILBOX_1): CANx->TSR |= CAN_TSR_ABRQ1;	// 邮箱 1 把中止请求位 ABRQ1 置 1，同样撤销它的待发报文
      break;	// 跳出分支，邮箱 1 的处理到此结束
    case (CAN_TXMAILBOX_2): CANx->TSR |= CAN_TSR_ABRQ2;	// 邮箱 2 把中止请求位 ABRQ2 置 1，三个邮箱写法完全一致
      break;	// 跳出分支，邮箱 2 的处理到此结束
    default:	// 编号非法时走默认分支，什么也不做，避免误伤其他寄存器位
      break;	// 跳出分支，编号非法时函数直接结束并返回
  }
}


/**
  * @brief  Receives a message.  【译】函数功能：从接收 FIFO 里取出一帧报文，写入调用者给的结构体
  * @param  CANx:       where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，指定从哪个控制器读取报文
  * @param  FIFONumber: Receive FIFO number, CAN_FIFO0 or CAN_FIFO1.  【译】参数：接收 FIFO 编号，取 CAN_FIFO0 或 CAN_FIFO1 两个之一
  * @param  RxMessage:  pointer to a structure receive message which contains  【译】参数：RxMessage 是结构体指针，用来带回编号、长度、数据和筛选器号
  *                     CAN Id, CAN DLC, CAN datas and FMI number.  【译】结构体成员依次是编号、数据长度、数据内容和筛选器匹配序号
  * @retval None.  【译】返回值：无，报文的全部信息都通过结构体指针带回给调用者
  */
void CAN_Receive(CAN_TypeDef* CANx, uint8_t FIFONumber, CanRxMsg* RxMessage)	// 函数声明：三个形参分别是外设指针、FIFO 编号和接收结构体指针
{
  /* Check the parameters */	// 以下做参数合法性检查：确认外设指针和 FIFO 编号都合法
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 确认外设是 CAN1 或 CAN2，防止读错控制器的接收邮箱
  assert_param(IS_CAN_FIFO(FIFONumber));	// 确认 FIFO 编号只能是 0 或 1，其他值不允许访问
  /* Get the Id */	// 英文注释：开始取标识符，先判断帧类型再决定按哪种编号解析
  RxMessage->IDE = (uint8_t)0x04 & CANx->sFIFOMailBox[FIFONumber].RIR;	// 取出标识符寄存器的第 2 位作为帧类型：0 是标准帧，1 是扩展帧
  if (RxMessage->IDE == CAN_Id_Standard)	// 如果是标准帧，就按 11 位编号的方式去解析后面的位
  {
    RxMessage->StdId = (uint32_t)0x000007FF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 21);	// 右移 21 位再与上 11 位掩码，取出标准帧编号，其他位全部屏蔽
  }
  else	// 否则是扩展帧，转入 29 位编号的解析分支
  {
    RxMessage->ExtId = (uint32_t)0x1FFFFFFF & (CANx->sFIFOMailBox[FIFONumber].RIR >> 3);	// 右移 3 位再与上 29 位掩码，取出扩展帧编号，低位标志已被排除
  }
  
  RxMessage->RTR = (uint8_t)0x02 & CANx->sFIFOMailBox[FIFONumber].RIR;	// 取出第 1 位作为远程帧标志：0 表示数据帧，1 表示远程帧
  /* Get the DLC */	// 英文注释：接下来取数据长度，长度存放在数据长度寄存器的低 4 位
  RxMessage->DLC = (uint8_t)0x0F & CANx->sFIFOMailBox[FIFONumber].RDTR;	// 与上 4 位掩码取出数据长度，就是这帧报文实际带的字节数
  /* Get the FMI */	// 英文注释：再取筛选器匹配序号，用它知道是哪组筛选器放行的
  RxMessage->FMI = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDTR >> 8);	// 右移 8 位再取低 8 位，得到筛选器匹配序号，便于区分报文来源
  /* Get the data field */	// 英文注释：最后取数据内容，8 个字节分低字和高字两个寄存器存放
  RxMessage->Data[0] = (uint8_t)0xFF & CANx->sFIFOMailBox[FIFONumber].RDLR;	// 取低字寄存器最低 8 位作为数据字节 0，与掩码后直接得到
  RxMessage->Data[1] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDLR >> 8);	// 低字寄存器右移 8 位再取低 8 位，得到数据字节 1
  RxMessage->Data[2] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDLR >> 16);	// 低字寄存器右移 16 位再取低 8 位，得到数据字节 2
  RxMessage->Data[3] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDLR >> 24);	// 右移 24 位取低 8 位，得到低字里位置最高的数据字节 3
  RxMessage->Data[4] = (uint8_t)0xFF & CANx->sFIFOMailBox[FIFONumber].RDHR;	// 转到高字寄存器，它的最低 8 位就是数据字节 4
  RxMessage->Data[5] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDHR >> 8);	// 高字寄存器右移 8 位取低 8 位，得到数据字节 5
  RxMessage->Data[6] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDHR >> 16);	// 高字寄存器右移 16 位取低 8 位，得到数据字节 6
  RxMessage->Data[7] = (uint8_t)0xFF & (CANx->sFIFOMailBox[FIFONumber].RDHR >> 24);	// 高字寄存器右移 24 位取低 8 位，得到最后一个数据字节 7
  /* Release the FIFO */	// 英文注释：准备释放 FIFO，不释放的话后面的报文就进不来
  /* Release FIFO0 */	// 英文注释：下面处理读取完 FIFO0 之后的释放动作
  if (FIFONumber == CAN_FIFO0)	// 如果读的是 FIFO0，就给 FIFO0 的状态寄存器写释放位
  {
    CANx->RF0R |= CAN_RF0R_RFOM0;	// 把 FIFO0 的释放位置 1：硬件随即腾出一个位置给后面的报文
  }
  /* Release FIFO1 */	// 英文注释：下面处理读取完 FIFO1 之后的释放动作
  else /* FIFONumber == CAN_FIFO1 */	// 否则说明用的是 FIFO1，进入 FIFO1 的释放分支
  {
    CANx->RF1R |= CAN_RF1R_RFOM1;	// 把 FIFO1 的释放位置 1，刚读出的报文正式从队列里移除
  }
}

/**
  * @brief  Releases the specified FIFO.  【译】函数功能：释放指定的接收 FIFO，把已经读走的报文位置腾出来
  * @param  CANx:       where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，指定要操作哪个控制器
  * @param  FIFONumber: FIFO to release, CAN_FIFO0 or CAN_FIFO1.  【译】参数：要释放的 FIFO 编号，取 CAN_FIFO0 或 CAN_FIFO1
  * @retval None.  【译】返回值：无，只是写释放位，不返回任何状态
  */
void CAN_FIFORelease(CAN_TypeDef* CANx, uint8_t FIFONumber)	// 函数声明：形参为外设指针和 FIFO 编号，返回类型为 void
{
  /* Check the parameters */	// 以下做参数合法性检查：外设和 FIFO 编号都必须在允许范围内
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 确认外设指针是 CAN1 或 CAN2，避免误写其他外设的寄存器
  assert_param(IS_CAN_FIFO(FIFONumber));	// 确认 FIFO 编号只有 0 和 1 两种合法取值
  /* Release FIFO0 */	// 英文注释：下面处理 FIFO0 这一路的释放动作
  if (FIFONumber == CAN_FIFO0)	// 编号是 FIFO0 时，进入 FIFO0 的释放代码段
  {
    CANx->RF0R |= CAN_RF0R_RFOM0;	// 把 FIFO0 释放位置 1，让硬件收回这个已经读完的报文位置
  }
  /* Release FIFO1 */	// 英文注释：下面处理 FIFO1 这一路的释放动作
  else /* FIFONumber == CAN_FIFO1 */	// 否则就是 FIFO1，转向它自己的状态寄存器
  {
    CANx->RF1R |= CAN_RF1R_RFOM1;	// 把 FIFO1 释放位置 1，与 FIFO0 的操作完全对应
  }
}

/**
  * @brief  Returns the number of pending messages.  【译】函数功能：返回某个接收 FIFO 里还没被读走的报文数量
  * @param  CANx:       where x can be 1 or 2 to to select the CAN peripheral.  【译】参数：CANx 取 CAN1 或 CAN2，指定查询哪个控制器
  * @param  FIFONumber: Receive FIFO number, CAN_FIFO0 or CAN_FIFO1.  【译】参数：接收 FIFO 编号，取 CAN_FIFO0 或 CAN_FIFO1
  * @retval NbMessage : which is the number of pending message.  【译】返回值：待处理报文个数，最大 3，因为每个 FIFO 只有 3 级深度
  */
uint8_t CAN_MessagePending(CAN_TypeDef* CANx, uint8_t FIFONumber)	// 函数声明：传入外设指针和 FIFO 编号，返回 8 位的报文个数
{
  uint8_t message_pending=0;	// 定义变量保存报文个数，先清 0 作为默认值
  /* Check the parameters */	// 以下做参数合法性检查：外设指针和 FIFO 编号都要确认
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 确认外设是 CAN1 或 CAN2，防止访问到不存在的寄存器
  assert_param(IS_CAN_FIFO(FIFONumber));	// 确认 FIFO 编号只能是 0 或 1，其他值不合法
  if (FIFONumber == CAN_FIFO0)	// 如果查询的是 FIFO0，就读 FIFO0 的状态寄存器
  {
    message_pending = (uint8_t)(CANx->RF0R&(uint32_t)0x03);	// 取低 2 位即待处理报文个数，硬件用这两位表示 0 到 3 帧
  }
  else if (FIFONumber == CAN_FIFO1)	// 否则再判断是否为 FIFO1，是的话去读另一个状态寄存器
  {
    message_pending = (uint8_t)(CANx->RF1R&(uint32_t)0x03);	// 同样取低 2 位，得到 FIFO1 里等待读取的报文个数
  }
  else	// 编号既不是 0 也不是 1 时走默认分支，属于异常情况
  {
    message_pending = 0;	// 返回 0 表示没有待处理报文，避免给出错误的数量
  }
  return message_pending;	// 把统计到的报文个数返回，调用者可以据此循环读取报文
}


/**
  * @brief   Select the CAN Operation mode.  【译】函数功能：请求 CAN 进入指定工作模式，并等待硬件给出确认
  * @param CAN_OperatingMode : CAN Operating Mode. This parameter can be one  【译】参数：要请求的工作模式，取值来自工作模式枚举类型
  *                            of @ref CAN_OperatingMode_TypeDef enumeration.  【译】可选值包括初始化、正常和睡眠三种，由枚举统一定义
  * @retval status of the requested mode which can be  【译】返回值：本次模式请求的结果状态，告诉调用者是否切换成功
  *         - CAN_ModeStatus_Failed    CAN failed entering the specific mode  【译】返回失败状态说明 CAN 没能进入所要求的模式，通常要检查时钟
  *         - CAN_ModeStatus_Success   CAN Succeed entering the specific mode  【译】返回成功状态说明 CAN 已经进入所要求的模式，可以继续配置

  */
uint8_t CAN_OperatingModeRequest(CAN_TypeDef* CANx, uint8_t CAN_OperatingMode)	// 函数声明：两个形参分别是外设指针和目标模式，返回 8 位状态码
{
  uint8_t status = CAN_ModeStatus_Failed;	// 状态变量先假定为失败，只有硬件确认之后才改成成功
  
  /* Timeout for INAK or also for SLAK bits*/	// 英文注释：为等待确认位准备超时计数，防止硬件异常时死等
  uint32_t timeout = INAK_TIMEOUT;	// 超时初值取自宏 INAK_TIMEOUT，是软件约定的循环次数上限

  /* Check the parameters */	// 以下做参数合法性检查：外设指针和目标模式都要合法
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 确认外设是 CAN1 或 CAN2，避免操作错误的控制器
  assert_param(IS_CAN_OPERATING_MODE(CAN_OperatingMode));	// 确认模式取值在初始化、正常、睡眠三种之内

  if (CAN_OperatingMode == CAN_OperatingMode_Initialization)	// 如果请求的是初始化模式，就进入下面这条分支
  {
    /* Request initialisation */	// 英文注释：发出进入初始化模式的请求，先清睡眠位再置请求位
    CANx->MCR = (uint32_t)((CANx->MCR & (uint32_t)(~(uint32_t)CAN_MCR_SLEEP)) | CAN_MCR_INRQ);	// 清睡眠位并置初始化请求位：两种模式不能同时请求，所以先清一个

    /* Wait the acknowledge */	// 英文注释：等待硬件确认，确认位由硬件在进入模式后自动置起
    while (((CANx->MSR & CAN_MODE_MASK) != CAN_MSR_INAK) && (timeout != 0))	// 轮询状态寄存器的模式位是否变成初始化确认，同时不让超时归零
    {
      timeout--;	// 每循环一次把超时计数减 1，减到 0 就放弃等待
    }
    if ((CANx->MSR & CAN_MODE_MASK) != CAN_MSR_INAK)	// 循环结束后再查一次：模式位不是初始化确认说明等待已超时
    {
      status = CAN_ModeStatus_Failed;	// 超时就把状态记为失败，调用者据此知道模式没有切换成功
    }
    else	// 否则说明硬件确认了初始化请求，进入成功处理分支
    {
      status = CAN_ModeStatus_Success;	// 把状态变量置为模式成功，表示刚才的模式请求已被硬件确认。
    }
  }
  else  if (CAN_OperatingMode == CAN_OperatingMode_Normal)	// 否则如果目标模式是正常模式，就进入正常模式的处理分支。
  {
    /* Request leave initialisation and sleep mode  and enter Normal mode */	// 原注释翻译：请求退出初始化模式与睡眠模式，进入正常模式。
    CANx->MCR &= (uint32_t)(~(CAN_MCR_SLEEP|CAN_MCR_INRQ));	// 向主控制寄存器写零，把睡眠位和初始化请求位同时清零。

    /* Wait the acknowledge */	// 原注释翻译：等待硬件给出应答，确认模式已经切换。
    while (((CANx->MSR & CAN_MODE_MASK) != 0) && (timeout!=0))	// 只要模式状态位不为零且超时计数未到零，就继续循环等待。
    {
      timeout--;	// 每循环一次把超时计数减一，防止硬件异常时一直死等。
    }
    if ((CANx->MSR & CAN_MODE_MASK) != 0)	// 若模式状态位仍然不为零，说明等待超时，切换没有完成。
    {
      status = CAN_ModeStatus_Failed;	// 把返回值置为模式切换失败，供调用者判断本次结果。
    }
    else	// 否则说明模式状态位已清零，正常模式确实生效了。
    {
      status = CAN_ModeStatus_Success;	// 把返回值置为模式切换成功，表示本次切换有效。
    }
  }
  else  if (CAN_OperatingMode == CAN_OperatingMode_Sleep)	// 否则如果目标模式是睡眠模式，就进入睡眠模式的处理分支。
  {
    /* Request Sleep mode */	// 原注释翻译：向硬件请求进入睡眠模式，以降低功耗。
    CANx->MCR = (uint32_t)((CANx->MCR & (uint32_t)(~(uint32_t)CAN_MCR_INRQ)) | CAN_MCR_SLEEP);	// 先清零初始化请求位再置位睡眠位，然后整体写回控制寄存器。

    /* Wait the acknowledge */	// 原注释翻译：等待硬件应答，即等待睡眠确认位生效。
    while (((CANx->MSR & CAN_MODE_MASK) != CAN_MSR_SLAK) && (timeout!=0))	// 只要模式状态不等于睡眠确认值且超时计数不为零，就继续等。
    {
      timeout--;	// 每轮循环把超时计数减一，硬件不响应时也能退出等待。
    }
    if ((CANx->MSR & CAN_MODE_MASK) != CAN_MSR_SLAK)	// 若模式状态不等于睡眠确认值，说明没能进入睡眠模式。
    {
      status = CAN_ModeStatus_Failed;	// 把返回值置为模式切换失败，通知上层本次切换未成功。
    }
    else	// 否则说明睡眠确认位已置位，睡眠模式确实已经进入。
    {
      status = CAN_ModeStatus_Success;	// 把返回值置为模式切换成功，表示睡眠模式已经生效。
    }
  }
  else	// 目标模式不属于以上三种，落到最后的错误处理分支。
  {
    status = CAN_ModeStatus_Failed;	// 参数不合法时把返回值置为失败，保证函数有确定结果。
  }

  return  (uint8_t) status;	// 把状态值强制转换为八位无符号数后返回给调用者。
}

/**  【译】以下是进入低功耗模式函数的说明注释块，逐项翻译。
  * @brief  Enters the low power mode.  【译】简要说明：让 CAN 外设进入低功耗的睡眠模式以节省电流。
  * @param  CANx:   where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @retval status: CAN_Sleep_Ok if sleep entered, CAN_Sleep_Failed in an  【译】返回值 status：进入睡眠返回睡眠成功，其他情况返回失败。
  *                 other case.  【译】返回值的补充说明：除去成功以外的情形都算睡眠失败。
  */	// 说明注释块到此结束，下面是函数本体。
uint8_t CAN_Sleep(CAN_TypeDef* CANx)	// 函数定义：进入睡眠模式，形参是 CAN 寄存器结构体指针。
{
  uint8_t sleepstatus = CAN_Sleep_Failed;	// 先假定睡眠失败，等真正确认成功后再改写这个变量。
  
  /* Check the parameters */	// 原注释翻译：检查参数合法性，避免传入非法外设指针。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 用参数断言确认 CANx 是 CAN1 或 CAN2，非法就报错停机。
    
  /* Request Sleep mode */	// 原注释翻译：向硬件请求进入睡眠模式。
   CANx->MCR = (((CANx->MCR) & (uint32_t)(~(uint32_t)CAN_MCR_INRQ)) | CAN_MCR_SLEEP);	// 清零初始化请求位并置位睡眠位，一次性写入主控制寄存器。
   
  /* Sleep mode status */	// 原注释翻译：读取睡眠模式的状态位，判断是否进入。
  if ((CANx->MSR & (CAN_MSR_SLAK|CAN_MSR_INAK)) == CAN_MSR_SLAK)	// 睡眠确认位为一且初始化确认位为零，说明已进入睡眠模式。
  {
    /* Sleep mode not entered */	// 原注释写的是未进入睡眠，实际此处表示已成功进入睡眠。
    sleepstatus =  CAN_Sleep_Ok;	// 把状态变量改为睡眠成功，与上面的判断保持一致。
  }
  /* return sleep mode status */	// 原注释翻译：返回睡眠模式的状态值。
   return (uint8_t)sleepstatus;	// 把八位状态变量强转后返回，供调用者判断是否睡下。
}

/**  【译】以下是唤醒 CAN 外设函数的说明注释块，逐项翻译。
  * @brief  Wakes the CAN up.  【译】简要说明：把 CAN 外设从睡眠模式唤醒，恢复正常工作。
  * @param  CANx:    where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @retval status:  CAN_WakeUp_Ok if sleep mode left, CAN_WakeUp_Failed in an  【译】返回值 status：离开睡眠返回唤醒成功，其他情况返回失败。
  *                  other case.  【译】返回值的补充说明：其余情况都表示唤醒动作没有成功。
  */	// 说明注释块到此结束，下面开始函数实现。
uint8_t CAN_WakeUp(CAN_TypeDef* CANx)	// 函数定义：唤醒 CAN 外设，形参是寄存器结构体指针。
{
  uint32_t wait_slak = SLAK_TIMEOUT;	// 定义等待计数初值，取超时宏的值，用来限制等待时间。
  uint8_t wakeupstatus = CAN_WakeUp_Failed;	// 先假定唤醒失败，等确认成功后才会改成唤醒成功。
  
  /* Check the parameters */	// 原注释翻译：检查参数合法性，确认外设选择有效。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 检查外设指针是否为 CAN1 或 CAN2，不合法就触发断言。
    
  /* Wake up request */	// 原注释翻译：向硬件发出唤醒请求，退出睡眠模式。
  CANx->MCR &= ~(uint32_t)CAN_MCR_SLEEP;	// 只把睡眠位清零，其余控制位保持原样，从而发起唤醒。
    
  /* Sleep mode status */	// 原注释翻译：查询睡眠模式状态，并循环等待其变化。
  while(((CANx->MSR & CAN_MSR_SLAK) == CAN_MSR_SLAK)&&(wait_slak!=0x00))	// 只要睡眠确认位仍为一且等待计数未到零，就继续循环。
  {
   wait_slak--;	// 每轮把等待计数减一，超时后自然退出循环而不会死等。
  }
  if((CANx->MSR & CAN_MSR_SLAK) != CAN_MSR_SLAK)	// 若睡眠确认位已变为零，说明唤醒动作已经生效。
  {
   /* wake up done : Sleep mode exited */	// 原注释翻译：唤醒完成，也就是睡眠模式已经退出。
    wakeupstatus = CAN_WakeUp_Ok;	// 把状态变量改为唤醒成功，表示外设已可正常收发。
  }
  /* return wakeup status */	// 原注释翻译：把唤醒的状态值返回给调用者。
  return (uint8_t)wakeupstatus;	// 把八位状态强转后返回，成功与失败的取值由宏定义。
}


/**  【译】以下是读取最后错误码函数的说明注释块，逐项翻译。
  * @brief  Returns the CANx's last error code (LEC).  【译】简要说明：返回 CAN 控制器最近一次记录的错误代码。
  * @param  CANx:          where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @retval CAN_ErrorCode: specifies the Error code :  【译】返回值：具体的错误代码，各个取值的含义见下面几行。
  *                        - CAN_ERRORCODE_NoErr            No Error  【译】无错误：总线通信正常，没有检测到任何错误。
  *                        - CAN_ERRORCODE_StuffErr         Stuff Error  【译】填充错误：位填充规则被破坏，收发双方同步失败。
  *                        - CAN_ERRORCODE_FormErr          Form Error  【译】格式错误：帧中固定格式的位不符合 CAN 协议规范。
  *                        - CAN_ERRORCODE_ACKErr           Acknowledgment Error  【译】应答错误：发送之后没有收到其他节点的应答位。
  *                        - CAN_ERRORCODE_BitRecessiveErr  Bit Recessive Error  【译】位隐性错误：想发隐性位却检测到显性位，说明冲突。
  *                        - CAN_ERRORCODE_BitDominantErr   Bit Dominant Error  【译】位显性错误：想发显性位却检测到隐性位，同样说明冲突。
  *                        - CAN_ERRORCODE_CRCErr           CRC Error  【译】循环冗余校验错误：帧内校验和与实际计算值不一致。
  *                        - CAN_ERRORCODE_SoftwareSetErr   Software Set Error  【译】软件设置错误：错误码由软件主动写入，不是硬件检测。
  */	// 说明注释块到此结束，下面是函数本体。
 
uint8_t CAN_GetLastErrorCode(CAN_TypeDef* CANx)	// 函数定义：读取最后错误码，返回值是八位错误代码。
{
  uint8_t errorcode=0;	// 先定义错误码变量并清零，避免返回未初始化的值。
  
  /* Check the parameters */	// 原注释翻译：检查参数合法性，这是标准库的固定检查步骤。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 断言检查外设指针是否指向 CAN1 或 CAN2，否则报错。
  
  /* Get the error code*/	// 原注释翻译：从寄存器中取出错误码字段。
  errorcode = (((uint8_t)CANx->ESR) & (uint8_t)CAN_ESR_LEC);	// 读错误状态寄存器并与错误码掩码相与，只保留低三位。
  
  /* Return the error code*/	// 原注释翻译：把取到的错误码返回，交给上层判断故障。
  return errorcode;	// 把错误码返回给调用者，便于判断故障的具体类型。
}
/**  【译】以下是读取接收错误计数器函数的说明注释块。
  * @brief  Returns the CANx Receive Error Counter (REC).  【译】简要说明：返回 CAN 外设的接收错误计数器数值。
  * @note   In case of an error during reception, this counter is incremented  【译】注意：接收过程中一旦出错，这个计数器就会增加。
  *         by 1 or by 8 depending on the error condition as defined by the CAN  【译】增加量为一或八，具体取决于 CAN 标准定义的错误条件。
  *         standard. After every successful reception, the counter is  【译】标准还规定每成功接收一帧后，计数器要相应减一。
  *         decremented by 1 or reset to 120 if its value was higher than 128.  【译】若计数值原本高于一百二十八，则直接复位为一百二十。
  *         When the counter value exceeds 127, the CAN controller enters the  【译】当计数器数值超过一百二十七时，控制器进入错误被动状态。
  *         error passive state.  【译】错误被动状态是错误严重程度升高后的降级工作状态。
  * @param  CANx: where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @retval CAN Receive Error Counter.  【译】返回值：CAN 接收错误计数器的当前数值。
  */	// 说明注释块到此结束，下面是函数实现。
uint8_t CAN_GetReceiveErrorCounter(CAN_TypeDef* CANx)	// 函数定义：读取接收错误计数器，返回值范围是零到二百五十五。
{
  uint8_t counter=0;	// 计数变量先清零，保证没有取到值时也返回确定结果。
  
  /* Check the parameters */	// 原注释翻译：检查参数合法性，这是标准库的固定检查步骤。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 用参数断言确认外设是 CAN1 或 CAN2，防止越界访问。
  
  /* Get the Receive Error Counter*/	// 原注释翻译：读取接收错误计数器的值。
  counter = (uint8_t)((CANx->ESR & CAN_ESR_REC)>> 24);	// 从错误状态寄存器取出接收错误计数位段并右移二十四位。
  
  /* Return the Receive Error Counter*/	// 原注释翻译：返回接收错误计数器的值。
  return counter;	// 把计数返回给调用者，可用于判断总线错误的严重程度。
}


/**  【译】以下是读取发送错误计数器低字节函数的说明注释块。
  * @brief  Returns the LSB of the 9-bit CANx Transmit Error Counter(TEC).  【译】简要说明：返回九位发送错误计数器的最低八位。
  * @param  CANx:   where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @retval LSB of the 9-bit CAN Transmit Error Counter.  【译】返回值：九位发送错误计数器的最低八位数值。
  */	// 说明注释块到此结束，下面是读取发送错误计数器的函数本体。
uint8_t CAN_GetLSBTransmitErrorCounter(CAN_TypeDef* CANx)	// 函数定义：读取发送错误计数器的低字节。
{
  uint8_t counter=0;	// 计数变量先清零，避免返回未初始化的随机值。
  
  /* Check the parameters */	// 原注释翻译：检查参数合法性，这是标准库的固定检查步骤。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 断言检查外设指针是否指向 CAN1 或 CAN2 这两个外设。
  
  /* Get the LSB of the 9-bit CANx Transmit Error Counter(TEC) */	// 原注释翻译：取出九位发送错误计数器的低八位。
  counter = (uint8_t)((CANx->ESR & CAN_ESR_TEC)>> 16);	// 从错误状态寄存器取发送错误计数位段并右移十六位。
  
  /* Return the LSB of the 9-bit CANx Transmit Error Counter(TEC) */	// 原注释翻译：把取到的计数值返回，供上层判断发送错误程度。
  return counter;	// 把计数器的低八位返回，最高位需要另想办法读取。
}


/**  【译】以下是使能或关闭 CAN 中断函数的说明注释块。
  * @brief  Enables or disables the specified CANx interrupts.  【译】简要说明：按位使能或关闭指定的 CAN 中断源。
  * @param  CANx:   where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @param  CAN_IT: specifies the CAN interrupt sources to be enabled or disabled.  【译】参数 CAN_IT：指定要使能或关闭的那个 CAN 中断源。
  *                 This parameter can be:  【译】这个参数可以取下面列出的中断源之一，也可按位组合。
  *                 - CAN_IT_TME,  【译】发送邮箱空中断：有发送邮箱空出来可以写入新报文。
  *                 - CAN_IT_FMP0,  【译】先进先出邮箱零有新报文中断：邮箱零收到一帧数据。
  *                 - CAN_IT_FF0,  【译】先进先出邮箱零满中断：邮箱零里的报文已经存满。
  *                 - CAN_IT_FOV0,  【译】先进先出邮箱零溢出中断：新报文因邮箱满被丢弃。
  *                 - CAN_IT_FMP1,  【译】先进先出邮箱一有新报文中断：邮箱一收到一帧数据。
  *                 - CAN_IT_FF1,  【译】先进先出邮箱一满中断：邮箱一里的报文已经存满。
  *                 - CAN_IT_FOV1,  【译】先进先出邮箱一溢出中断：新报文因邮箱一满被丢弃。
  *                 - CAN_IT_EWG,  【译】错误警告中断：错误计数超过警告阈值时触发。
  *                 - CAN_IT_EPV,  【译】错误被动中断：节点进入错误被动状态时触发。
  *                 - CAN_IT_LEC,  【译】最后错误码中断：硬件记录下新的错误码时触发。
  *                 - CAN_IT_ERR,  【译】错误中断：用于集中处理上面这几类总线错误。
  *                 - CAN_IT_WKU or  【译】唤醒中断：检测到总线活动而唤醒外设时触发。
  *                 - CAN_IT_SLK.  【译】睡眠中断：外设真正进入睡眠模式时触发。
  * @param  NewState: new state of the CAN interrupts.  【译】参数 NewState：CAN 中断的新状态，即使能还是关闭。
  *                   This parameter can be: ENABLE or DISABLE.  【译】这个参数只能取 ENABLE 使能或 DISABLE 关闭两个值。
  * @retval None.  【译】返回值：无，本函数只改寄存器，不返回任何结果。
  */	// 说明注释块到此结束，下面是函数实现。
void CAN_ITConfig(CAN_TypeDef* CANx, uint32_t CAN_IT, FunctionalState NewState)	// 函数定义：配置 CAN 中断，形参为外设、中断源与状态。
{
  /* Check the parameters */	// 原注释翻译：检查参数合法性，这是标准库的固定检查步骤。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 断言检查外设参数是否为 CAN1 或 CAN2，防止写错寄存器。
  assert_param(IS_CAN_IT(CAN_IT));	// 断言检查中断源参数是否落在允许的取值范围内。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 断言检查状态参数只能是 ENABLE 使能或 DISABLE 关闭。

  if (NewState != DISABLE)	// 若新状态不是关闭，也就是要求使能这个中断。
  {
    /* Enable the selected CANx interrupt */	// 原注释翻译：使能所选的 CAN 中断，使对应事件能触发中断。
    CANx->IER |= CAN_IT;	// 用按位或把中断使能寄存器对应的那一位置一，其他位不变。
  }
  else	// 否则表示要求关闭该中断，进入关闭处理分支。
  {
    /* Disable the selected CANx interrupt */	// 原注释翻译：关闭所选的 CAN 中断，屏蔽对应事件的中断请求。
    CANx->IER &= ~CAN_IT;	// 把中断掩码取反后相与，只清掉对应位而不影响其他位。
  }
}
/**  【译】以下是查询 CAN 标志位状态函数的说明注释块。
  * @brief  Checks whether the specified CAN flag is set or not.  【译】简要说明：检查指定的 CAN 标志位当前是置位还是复位。
  * @param  CANx:     where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @param  CAN_FLAG: specifies the flag to check.  【译】参数 CAN_FLAG：指定要查询的那个标志位，取值为下面列出的宏。
  *                   This parameter can be one of the following flags:  【译】这个参数可以取下面列出的标志之一。
  *                  - CAN_FLAG_EWG  【译】错误警告标志：错误计数超过警告阈值时置位。
  *                  - CAN_FLAG_EPV  【译】错误被动标志：节点进入错误被动状态时置位。
  *                  - CAN_FLAG_BOF  【译】总线关闭标志：发送错误过多导致节点离线时置位。
  *                  - CAN_FLAG_RQCP0  【译】发送邮箱零请求完成标志：邮箱零的发送请求已处理完毕。
  *                  - CAN_FLAG_RQCP1  【译】发送邮箱一请求完成标志：邮箱一的发送请求已处理完毕。
  *                  - CAN_FLAG_RQCP2  【译】发送邮箱二请求完成标志：邮箱二的发送请求已处理完毕。
  *                  - CAN_FLAG_FMP1  【译】先进先出邮箱一有待处理报文的标志。
  *                  - CAN_FLAG_FF1  【译】先进先出邮箱一已经存满报文的标志。
  *                  - CAN_FLAG_FOV1  【译】先进先出邮箱一出现溢出的标志，新报文会被丢弃。
  *                  - CAN_FLAG_FMP0  【译】先进先出邮箱零有待处理报文的标志。
  *                  - CAN_FLAG_FF0  【译】先进先出邮箱零已经存满报文的标志。
  *                  - CAN_FLAG_FOV0  【译】先进先出邮箱零出现溢出的标志，新报文会被丢弃。
  *                  - CAN_FLAG_WKU  【译】唤醒标志：检测到总线活动而唤醒外设时置位。
  *                  - CAN_FLAG_SLAK  【译】睡眠确认标志：外设进入睡眠模式时置位。
  *                  - CAN_FLAG_LEC  【译】最后错误码标志：硬件记录下新的错误码时置位。
  * @retval The new state of CAN_FLAG (SET or RESET).  【译】返回值：标志的新状态，置位返回 SET，复位返回 RESET。
  */	// 说明注释块到此结束，下面是函数实现。
FlagStatus CAN_GetFlagStatus(CAN_TypeDef* CANx, uint32_t CAN_FLAG)	// 函数定义：查询标志状态，返回值是枚举类型 FlagStatus。
{
  FlagStatus bitstatus = RESET;	// 先把结果假定为复位，真正查到置位后再改写。
  
  /* Check the parameters */	// 原注释翻译：检查参数合法性，这是标准库的固定检查步骤。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 断言检查外设参数是否为 CAN1 或 CAN2，写错会写坏寄存器。
  assert_param(IS_CAN_GET_FLAG(CAN_FLAG));	// 断言检查标志参数是否在允许查询的范围内。
  

  if((CAN_FLAG & CAN_FLAGS_ESR) != (uint32_t)RESET)	// 若标志参数带有错误状态寄存器的标记，就去读该寄存器。
  { 
    /* Check the status of the specified CAN flag */	// 原注释翻译：检查指定标志的状态，看它是置位还是复位。
    if ((CANx->ESR & (CAN_FLAG & 0x000FFFFF)) != (uint32_t)RESET)	// 把标志掩码与寄存器相与，结果非零说明该位已置位。
    { 
      /* CAN_FLAG is set */	// 原注释翻译：说明这个标志已经置位。
      bitstatus = SET;	// 把返回值记为置位状态，常量 SET 表示标志有效。
    }
    else	// 否则说明该标志没有置位，按复位处理。
    { 
      /* CAN_FLAG is reset */	// 原注释翻译：标志处于复位状态，也就是该位为零。
      bitstatus = RESET;	// 把返回值记为复位状态，常量 RESET 表示标志无效。
    }
  }
  else if((CAN_FLAG & CAN_FLAGS_MSR) != (uint32_t)RESET)	// 否则若标志带主状态寄存器标记，就去读主状态寄存器。
  { 
    /* Check the status of the specified CAN flag */	// 原注释翻译：检查指定标志的状态，看它是置位还是复位。
    if ((CANx->MSR & (CAN_FLAG & 0x000FFFFF)) != (uint32_t)RESET)	// 相与结果非零表示主状态寄存器中对应位已经置位。
    { 
      /* CAN_FLAG is set */	// 原注释翻译：说明这个标志已经置位。
      bitstatus = SET;	// 把返回值记为置位状态，常量 SET 表示标志有效。
    }
    else	// 否则说明该标志没有置位，按复位处理。
    { 
      /* CAN_FLAG is reset */	// 原注释翻译：标志处于复位状态，也就是该位为零。
      bitstatus = RESET;	// 把返回值记为复位状态，常量 RESET 表示标志无效。
    }
  }
  else if((CAN_FLAG & CAN_FLAGS_TSR) != (uint32_t)RESET)	// 否则若标志带发送状态寄存器标记，就去读发送状态寄存器。
  { 
    /* Check the status of the specified CAN flag */	// 原注释翻译：检查指定标志的状态，看它是置位还是复位。
    if ((CANx->TSR & (CAN_FLAG & 0x000FFFFF)) != (uint32_t)RESET)	// 同样相与判断发送状态寄存器里的对应位是否置位。
    { 
      /* CAN_FLAG is set */	// 原注释翻译：说明这个标志已经置位。
      bitstatus = SET;	// 把返回值记为置位状态，常量 SET 表示标志有效。
    }
    else	// 否则说明该标志没有置位，按复位处理。
    { 
      /* CAN_FLAG is reset */	// 原注释翻译：标志处于复位状态，也就是该位为零。
      bitstatus = RESET;	// 把返回值记为复位状态，常量 RESET 表示标志无效。
    }
  }
  else if((CAN_FLAG & CAN_FLAGS_RF0R) != (uint32_t)RESET)	// 否则若标志带接收邮箱零寄存器标记，就去读该寄存器。
  { 
    /* Check the status of the specified CAN flag */	// 原注释翻译：检查指定标志的状态，看它是置位还是复位。
    if ((CANx->RF0R & (CAN_FLAG & 0x000FFFFF)) != (uint32_t)RESET)	// 相与判断接收邮箱零寄存器中对应位是否置位。
    { 
      /* CAN_FLAG is set */	// 原注释翻译：说明这个标志已经置位。
      bitstatus = SET;	// 把返回值记为置位状态，常量 SET 表示标志有效。
    }
    else	// 否则说明该标志没有置位，按复位处理。
    { 
      /* CAN_FLAG is reset */	// 原注释翻译：标志处于复位状态，也就是该位为零。
      bitstatus = RESET;	// 把返回值记为复位状态，常量 RESET 表示标志无效。
    }
  }
  else /* If(CAN_FLAG & CAN_FLAGS_RF1R != (uint32_t)RESET) */	// 剩下的情况就是接收邮箱一寄存器标记，直接查这个寄存器。
  { 
    /* Check the status of the specified CAN flag */	// 原注释翻译：检查指定标志的状态，看它是置位还是复位。
    if ((uint32_t)(CANx->RF1R & (CAN_FLAG & 0x000FFFFF)) != (uint32_t)RESET)	// 相与判断接收邮箱一寄存器中对应位是否置位。
    { 
      /* CAN_FLAG is set */	// 原注释翻译：说明这个标志已经置位。
      bitstatus = SET;	// 把返回值记为置位状态，常量 SET 表示标志有效。
    }
    else	// 否则说明该标志没有置位，按复位处理。
    { 
      /* CAN_FLAG is reset */	// 原注释翻译：标志处于复位状态，也就是该位为零。
      bitstatus = RESET;	// 把返回值记为复位状态，常量 RESET 表示标志无效。
    }
  }
  /* Return the CAN_FLAG status */	// 原注释翻译：返回这个标志的状态，供调用者进一步判断。
  return  bitstatus;	// 把最终得到的状态返回给调用者，取值只有两种。
}

/**  【译】以下是清除 CAN 挂起标志函数的说明注释块。
  * @brief  Clears the CAN's pending flags.  【译】简要说明：清除 CAN 外设中已经置位的待处理标志。
  * @param  CANx:     where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @param  CAN_FLAG: specifies the flag to clear.  【译】参数 CAN_FLAG：指定要清除的那个标志位，取值为下面列出的宏。
  *                   This parameter can be one of the following flags:  【译】这个参数可以取下面列出的标志之一。
  *                    - CAN_FLAG_RQCP0  【译】可清除标志之一：发送邮箱零的请求完成标志。
  *                    - CAN_FLAG_RQCP1  【译】可清除标志之一：发送邮箱一的请求完成标志。
  *                    - CAN_FLAG_RQCP2  【译】可清除标志之一：发送邮箱二的请求完成标志。
  *                    - CAN_FLAG_FF1  【译】可清除标志之一：先进先出邮箱一已满的标志。
  *                    - CAN_FLAG_FOV1  【译】可清除标志之一：先进先出邮箱一溢出的标志。
  *                    - CAN_FLAG_FF0  【译】可清除标志之一：先进先出邮箱零已满的标志。
  *                    - CAN_FLAG_FOV0  【译】可清除标志之一：先进先出邮箱零溢出的标志。
  *                    - CAN_FLAG_WKU  【译】可清除标志之一：唤醒标志，总线活动唤醒外设时置位。
  *                    - CAN_FLAG_SLAK  【译】可清除标志之一：睡眠确认标志，进入睡眠模式时置位。
  *                    - CAN_FLAG_LEC  【译】可清除标志之一：最后错误码标志，它放在错误状态寄存器。
  * @retval None.  【译】返回值：无，清除动作通过写寄存器直接完成。
  */	// 说明注释块到此结束，下面是函数实现。
void CAN_ClearFlag(CAN_TypeDef* CANx, uint32_t CAN_FLAG)	// 函数定义：清除标志，两个形参为外设指针与标志掩码。
{
  uint32_t flagtmp=0;	// 定义临时变量，用来存放标志掩码里有效的低二十位。
  /* Check the parameters */	// 原注释翻译：检查参数合法性，这是标准库的固定检查步骤。
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 断言检查外设参数是否为 CAN1 或 CAN2，写错会写坏寄存器。
  assert_param(IS_CAN_CLEAR_FLAG(CAN_FLAG));	// 断言检查标志参数是否属于可以清除的范围。
  
  if (CAN_FLAG == CAN_FLAG_LEC) /* ESR register */	// 若要清的是最后错误码标志，它放在错误状态寄存器里。
  {
    /* Clear the selected CAN flags */	// 原注释翻译：清除所选的 CAN 标志，让它回到复位状态。
    CANx->ESR = (uint32_t)RESET;	// 直接向错误状态寄存器写零，即可清掉记录的错误码。
  }
  else /* MSR or TSR or RF0R or RF1R */	// 否则标志位于主状态、发送状态或两个接收邮箱寄存器中。
  {
    flagtmp = CAN_FLAG & 0x000FFFFF;	// 取出掩码的低二十位，去掉用来区分寄存器的那些标记位。

    if ((CAN_FLAG & CAN_FLAGS_RF0R)!=(uint32_t)RESET)	// 若标志带接收邮箱零寄存器标记，就写该寄存器清标志。
    {
      /* Receive Flags */	// 原注释翻译：这些是接收相关的标志。
      CANx->RF0R = (uint32_t)(flagtmp);	// 向接收邮箱零寄存器写入掩码位，写一就是清除对应标志。
    }
    else if ((CAN_FLAG & CAN_FLAGS_RF1R)!=(uint32_t)RESET)	// 否则若标志带接收邮箱一寄存器标记，就操作邮箱一寄存器。
    {
      /* Receive Flags */	// 原注释翻译：这些同样属于接收相关的标志。
      CANx->RF1R = (uint32_t)(flagtmp);	// 向接收邮箱一寄存器写入掩码位来清除对应的标志。
    }
    else if ((CAN_FLAG & CAN_FLAGS_TSR)!=(uint32_t)RESET)	// 否则若标志带发送状态寄存器标记，就操作发送状态寄存器。
    {
      /* Transmit Flags */	// 原注释翻译：这些是发送相关的标志。
      CANx->TSR = (uint32_t)(flagtmp);	// 向发送状态寄存器写入掩码位，清除发送完成类标志。
    }
    else /* If((CAN_FLAG & CAN_FLAGS_MSR)!=(uint32_t)RESET) */	// 剩下的情况标志落在主状态寄存器，例如唤醒与睡眠标志。
    {
      /* Operating mode Flags */	// 原注释翻译：这些是工作模式相关的标志。
      CANx->MSR = (uint32_t)(flagtmp);	// 向主状态寄存器写入掩码位，清除唤醒或睡眠确认标志。
    }
  }
}

/**  【译】以下是查询 CAN 中断是否发生函数的说明注释块。
  * @brief  Checks whether the specified CANx interrupt has occurred or not.  【译】简要说明：检查指定的 CAN 中断源是否已经产生中断。
  * @param  CANx:    where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx：其中 x 可以取一或二，用来选择 CAN1 或 CAN2 外设。
  * @param  CAN_IT:  specifies the CAN interrupt source to check.  【译】参数 CAN_IT：指定要检查的那个 CAN 中断源，取值见下面列表。
  *                  This parameter can be one of the following flags:  【译】这个参数可以取下面列出的中断源之一。
  *                 -  CAN_IT_TME  【译】待检查中断源之一：发送邮箱空中断。
  *                 -  CAN_IT_FMP0  【译】待检查中断源之一：先进先出邮箱零有新报文的中断。
  *                 -  CAN_IT_FF0  【译】待检查中断源之一：先进先出邮箱零已经存满的中断。
  *                 -  CAN_IT_FOV0  【译】待检查中断源之一：先进先出邮箱零出现溢出的中断。
  *                 -  CAN_IT_FMP1  【译】待检查中断源之一：先进先出邮箱一有新报文的中断。
  *                 -  CAN_IT_FF1  【译】待检查中断源之一：先进先出邮箱一已经存满的中断。
  *                 -  CAN_IT_FOV1  【译】待检查中断源之一：先进先出邮箱一出现溢出的中断。
  *                 -  CAN_IT_WKU  【译】待检查中断源之一：唤醒中断，检测到总线活动时产生。
  *                 -  CAN_IT_SLK  【译】待检查中断源之一：睡眠中断，外设进入睡眠模式时产生。
  *                 -  CAN_IT_EWG  【译】待检查中断源之一：错误警告中断，错误计数超过阈值时产生。
  *                 -  CAN_IT_EPV  【译】待检查中断源之一：错误被动中断，节点进入错误被动状态时产生。
  *                 -  CAN_IT_BOF  【译】待检查中断源之一：总线关闭中断，发送错误过多节点离线时产生。
  *                 -  CAN_IT_LEC  【译】待检查中断源之一：最后错误码中断。
  *                 -  CAN_IT_ERR  【译】待检查中断源之一：错误中断，集中处理各类总线错误时产生。
  * @retval The current state of CAN_IT (SET or RESET).  【译】返回值说明：返回该中断当前状态，SET 表示已触发，RESET 表示未触发
  */	// 这段说明注释到此结束，下一行开始写函数的定义
ITStatus CAN_GetITStatus(CAN_TypeDef* CANx, uint32_t CAN_IT)	// 函数定义：查询 CANx 指定中断是否已经触发，并把结果返回给调用者
{
  ITStatus itstatus = RESET;	// 先定义局部变量存放查询结果，默认值设为 RESET 表示尚未触发
  /* Check the parameters */	// 先检查传入的各个参数是否合法，这是标准库的固定写法
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 检查 CANx 参数，只允许填 CAN1 或者 CAN2 的外设指针
  assert_param(IS_CAN_IT(CAN_IT));	// 检查中断标志参数是否属于头文件里允许的 CAN 中断源列表
  
  /* check the enable interrupt bit */	// 第一步先确认该中断是否已被使能，没有使能就不必再查状态
 if((CANx->IER & CAN_IT) != RESET)	// 读中断使能寄存器对应位，该位为 1 说明这个中断已经被打开
 {
   /* in case the Interrupt is enabled, .... */	// 中断已使能的情况下，再按具体的中断类型逐个读取状态位
    switch (CAN_IT)	// 用 switch 按传入的中断源编号分支，逐项比对后分别处理
    {
      case CAN_IT_TME:	// 发送邮箱空中断：三个发送邮箱都完成发送时才会置位
               /* Check CAN_TSR_RQCPx bits */	// 检查发送状态寄存器里三个邮箱各自的请求完成位
	             itstatus = CheckITStatus(CANx->TSR, CAN_TSR_RQCP0|CAN_TSR_RQCP1|CAN_TSR_RQCP2);	// 把三个完成位按位或后送入检查函数，任意一位为 1 即视为有中断
	      break;	// 该类型处理完毕就跳出，避免继续匹配后面的分支
      case CAN_IT_FMP0:	// 接收先进先出 0 收到新报文的中断源，适用于队列零
               /* Check CAN_RF0R_FMP0 bit */	// 检查接收先进先出 0 寄存器里的报文挂起个数标志位
	             itstatus = CheckITStatus(CANx->RF0R, CAN_RF0R_FMP0);	// 读取该标志位，非零说明队列中还有报文没有被读走
	      break;	// 处理完这个中断类型就跳出，继续执行后面的代码
      case CAN_IT_FF0:	// 接收先进先出 0 满载中断源，队列装满时由硬件置位
               /* Check CAN_RF0R_FULL0 bit */	// 检查接收先进先出 0 寄存器里的队列已满标志位
               itstatus = CheckITStatus(CANx->RF0R, CAN_RF0R_FULL0);	// 读队列满标志，返回 SET 说明应当尽快取走数据
	      break;	// 跳出分支，结束本类型的判断并继续往下走
      case CAN_IT_FOV0:	// 接收先进先出 0 溢出中断源，报文因队列满被丢弃时置位
               /* Check CAN_RF0R_FOVR0 bit */	// 检查接收先进先出 0 寄存器里的溢出标志位
               itstatus = CheckITStatus(CANx->RF0R, CAN_RF0R_FOVR0);	// 判断溢出位，置位表示曾有报文因为队列满而丢失
	      break;	// 跳出分支，让程序进入下面的收尾处理部分
      case CAN_IT_FMP1:	// 接收先进先出 1 收到新报文的中断源，与队列零用法相同
               /* Check CAN_RF1R_FMP1 bit */	// 检查接收先进先出 1 寄存器里的报文挂起个数标志位
               itstatus = CheckITStatus(CANx->RF1R, CAN_RF1R_FMP1);	// 读取队列 1 的挂起标志，非零表示有新报文等待处理
	      break;	// 该分支处理完毕，跳出多分支结构以免误判
      case CAN_IT_FF1:	// 接收先进先出 1 满载中断源，队列装满时由硬件置位
               /* Check CAN_RF1R_FULL1 bit */	// 检查接收先进先出 1 寄存器里的队列已满标志位
	             itstatus = CheckITStatus(CANx->RF1R, CAN_RF1R_FULL1);	// 读队列 1 满标志，提示上层应尽快读取数据
	      break;	// 结束本分支的处理，回到外层的查询流程中去
      case CAN_IT_FOV1:	// 接收先进先出 1 溢出中断源，报文被丢弃时置位
               /* Check CAN_RF1R_FOVR1 bit */	// 检查接收先进先出 1 寄存器里的溢出标志位
	             itstatus = CheckITStatus(CANx->RF1R, CAN_RF1R_FOVR1);	// 判断队列 1 的溢出位，提示曾经有报文丢失
	      break;	// 本分支处理结束，继续向下匹配其他中断类型
      case CAN_IT_WKU:	// 唤醒中断源，CAN 从睡眠状态被总线唤醒时置位
               /* Check CAN_MSR_WKUI bit */	// 检查主状态寄存器里的唤醒中断标志位
               itstatus = CheckITStatus(CANx->MSR, CAN_MSR_WKUI);	// 读唤醒标志，返回 SET 表示曾经发生过唤醒事件
	      break;	// 跳出这个分支，继续走完整个判断流程
      case CAN_IT_SLK:	// 睡眠中断源，CAN 成功进入睡眠模式之后置位
               /* Check CAN_MSR_SLAKI bit */	// 检查主状态寄存器里的睡眠确认标志位
	             itstatus = CheckITStatus(CANx->MSR, CAN_MSR_SLAKI);	// 读睡眠标志，返回 SET 说明外设已进入睡眠状态
	      break;	// 处理完睡眠中断的判断，跳出这个分支结构
      case CAN_IT_EWG:	// 错误警告中断源，发送或接收错误计数超过九十六时置位
               /* Check CAN_ESR_EWGF bit */	// 检查错误状态寄存器里的错误警告标志位
	             itstatus = CheckITStatus(CANx->ESR, CAN_ESR_EWGF);	// 读错误警告标志，用于观察总线错误是否持续增加
	      break;	// 结束错误警告分支，继续判断其他中断来源
      case CAN_IT_EPV:	// 错误被动中断源，节点由主动错误降为被动错误时置位
               /* Check CAN_ESR_EPVF bit */	// 检查错误状态寄存器里的错误被动标志位
	             itstatus = CheckITStatus(CANx->ESR, CAN_ESR_EPVF);	// 读被动错误标志，判断节点是否已被总线降级
	      break;	// 跳出分支，避免多个分支之间互相穿透
      case CAN_IT_BOF:	// 总线关闭中断源，发送错误计数溢出使节点脱离总线时置位
               /* Check CAN_ESR_BOFF bit */	// 检查错误状态寄存器里的总线关闭标志位
	             itstatus = CheckITStatus(CANx->ESR, CAN_ESR_BOFF);	// 读总线关闭标志，置位说明节点已停止收发报文
	      break;	// 处理完总线关闭的判断，跳出这个分支结构
      case CAN_IT_LEC:	// 最后错误代码中断源，用来读取最近一次错误的具体类型
               /* Check CAN_ESR_LEC bit */	// 检查错误状态寄存器里的最后错误代码位段
	             itstatus = CheckITStatus(CANx->ESR, CAN_ESR_LEC);	// 读最后错误代码，非零即表示硬件记录了错误
	      break;	// 结束本分支，继续向下比对其他中断源
      case CAN_IT_ERR:	// 错误中断源，任意一个错误标志成立时由硬件汇总置位
               /* Check CAN_MSR_ERRI bit */	// 检查主状态寄存器里的错误中断汇总标志位
               itstatus = CheckITStatus(CANx->MSR, CAN_MSR_ERRI);	// 读总错误标志，判断是否发生了任意一类错误
	      break;	// 跳出分支，进入函数返回之前的收尾步骤
      default :	// 传入的中断源不在上面的列表里，进入默认分支处理
               /* in case of error, return RESET */	// 参数异常时把状态直接当作未触发处理，避免误报
              itstatus = RESET;	// 保持 RESET 状态，防止局部变量带着随机值返回
              break;	// 默认分支处理结束，跳出整个多分支结构
    }
  }
  else	// 否则说明该中断没有使能，不可能产生这个中断
  {
   /* in case the Interrupt is not enabled, return RESET */	// 中断未使能时直接返回未触发，省去多余的状态查询
    itstatus  = RESET;	// 把查询结果强制写为 RESET，保证返回的值可靠
  }
  
  /* Return the CAN_IT status */	// 把最终查询到的中断状态返回给调用这个函数的人
  return  itstatus;	// 函数返回 SET 或 RESET，上层据此决定是否处理中断
}

/**  【译】开始一段文档注释，下面介绍清除中断挂起位的函数
  * @brief  Clears the CANx's interrupt pending bits.  【译】简述：清除 CANx 外设指定中断的挂起标志位
  * @param  CANx:    where x can be 1 or 2 to to select the CAN peripheral.  【译】参数 CANx 说明：x 可以取 1 或者 2，用于选择 CAN1 与 CAN2 外设
  * @param  CAN_IT: specifies the interrupt pending bit to clear.  【译】参数 CAN_IT 说明：指定准备清除的那一个中断挂起位
  *                  -  CAN_IT_TME  【译】可选取值之一：发送邮箱空中断对应的挂起位
  *                  -  CAN_IT_FF0  【译】可选取值之二：接收先进先出 0 满载对应的挂起位
  *                  -  CAN_IT_FOV0  【译】可选取值之三：接收先进先出 0 溢出对应的挂起位
  *                  -  CAN_IT_FF1  【译】可选取值之四：接收先进先出 1 满载对应的挂起位
  *                  -  CAN_IT_FOV1  【译】可选取值之五：接收先进先出 1 溢出对应的挂起位
  *                  -  CAN_IT_WKU  【译】可选取值之六：唤醒事件对应的中断挂起位
  *                  -  CAN_IT_SLK  【译】可选取值之七：进入睡眠状态对应的中断挂起位
  *                  -  CAN_IT_EWG  【译】可选取值之八：错误警告事件对应的中断挂起位
  *                  -  CAN_IT_EPV  【译】可选取值之九：错误被动状态对应的中断挂起位
  *                  -  CAN_IT_BOF  【译】可选取值之十：总线关闭事件对应的中断挂起位
  *                  -  CAN_IT_LEC  【译】可选取值十一：最后错误代码对应的中断挂起位
  *                  -  CAN_IT_ERR  【译】可选取值十二：错误汇总中断对应的挂起位
  * @retval None.  【译】返回值：本函数没有返回值，只执行清除动作
  */	// 这段文档注释到此结束，下一行开始写函数的定义
void CAN_ClearITPendingBit(CAN_TypeDef* CANx, uint32_t CAN_IT)	// 函数定义：清除 CANx 指定中断的挂起标志位
{
  /* Check the parameters */	// 先检查传入的参数是否合法，避免误写寄存器
  assert_param(IS_CAN_ALL_PERIPH(CANx));	// 检查 CANx 参数，只允许填 CAN1 或者 CAN2 的外设指针
  assert_param(IS_CAN_CLEAR_IT(CAN_IT));	// 检查中断标志参数是否在允许清除的列表范围之内

  switch (CAN_IT)	// 按传入的中断源编号分支，准备清除对应的挂起位
  {
      case CAN_IT_TME:	// 分支一：清除发送邮箱空中断的挂起位
              /* Clear CAN_TSR_RQCPx (rc_w1)*/	// 写 1 清除发送状态寄存器中三个邮箱的请求完成位
	      CANx->TSR = CAN_TSR_RQCP0|CAN_TSR_RQCP1|CAN_TSR_RQCP2;	// 一次写入三位，把三个邮箱的完成标志同时清掉
	      break;	// 清除动作做完就跳出，避免影响其他分支
      case CAN_IT_FF0:	// 分支二：清除接收先进先出 0 满载中断的挂起位
              /* Clear CAN_RF0R_FULL0 (rc_w1)*/	// 写 1 清除接收先进先出 0 寄存器里的队列满标志
	      CANx->RF0R = CAN_RF0R_FULL0;	// 这种位是写 1 清零，必须置 1 才能清掉挂起状态
	      break;	// 清完队列满标志之后跳出这个分支结构
      case CAN_IT_FOV0:	// 分支三：清除接收先进先出 0 溢出中断的挂起位
              /* Clear CAN_RF0R_FOVR0 (rc_w1)*/	// 写 1 清除接收先进先出 0 寄存器里的溢出标志
	      CANx->RF0R = CAN_RF0R_FOVR0;	// 用同样的写 1 方式把溢出中断的挂起位清掉
	      break;	// 溢出位清除完成，跳出当前这个分支
      case CAN_IT_FF1:	// 分支四：清除接收先进先出 1 满载中断的挂起位
              /* Clear CAN_RF1R_FULL1 (rc_w1)*/	// 写 1 清除接收先进先出 1 寄存器里的队列满标志
	      CANx->RF1R = CAN_RF1R_FULL1;	// 写 1 清除队列 1 的满标志，恢复接收能力
	      break;	// 队列满标志清完之后，跳出这个分支结构
      case CAN_IT_FOV1:	// 分支五：清除接收先进先出 1 溢出中断的挂起位
              /* Clear CAN_RF1R_FOVR1 (rc_w1)*/	// 写 1 清除接收先进先出 1 寄存器里的溢出标志
	      CANx->RF1R = CAN_RF1R_FOVR1;	// 写 1 清溢出标志，表示报文丢失已经处理完毕
	      break;	// 溢出标志处理完毕，跳出当前这个分支结构
      case CAN_IT_WKU:	// 分支六：清除唤醒事件中断的挂起位
              /* Clear CAN_MSR_WKUI (rc_w1)*/	// 写 1 清除主状态寄存器里的唤醒中断标志
	      CANx->MSR = CAN_MSR_WKUI;	// 写 1 到唤醒标志位，把这个挂起状态清掉
	      break;	// 唤醒中断清除完毕，跳出这个分支结构
      case CAN_IT_SLK:	// 分支七：清除睡眠事件中断的挂起位
              /* Clear CAN_MSR_SLAKI (rc_w1)*/	// 写 1 清除主状态寄存器里的睡眠确认标志
	      CANx->MSR = CAN_MSR_SLAKI;	// 同样用写 1 的方式清掉睡眠中断的挂起位
	      break;	// 睡眠中断清除完毕，跳出当前分支结构
      case CAN_IT_EWG:	// 分支八：清除错误警告中断的挂起位
              /* Clear CAN_MSR_ERRI (rc_w1) */	// 注意这里清的是主状态寄存器里的错误中断汇总位
	      CANx->MSR = CAN_MSR_ERRI;	// 写 1 清汇总标志，硬件随后会更新具体的错误位
              /* Note : the corresponding Flag is cleared by hardware depending  【译】注释说明：具体的错误警告标志由硬件按总线状态清除
                        of the CAN Bus status*/	// 所以软件只需清汇总位，不必手动去清错误状态位
	      break;	// 错误警告分支处理完成，跳出这个分支结构
      case CAN_IT_EPV:	// 分支九：清除错误被动中断的挂起位
              /* Clear CAN_MSR_ERRI (rc_w1) */	// 写法与错误警告一样，先清主状态寄存器的汇总位
	      CANx->MSR = CAN_MSR_ERRI;	// 写 1 清汇总标志，让硬件重新评估当前的错误状态
              /* Note : the corresponding Flag is cleared by hardware depending  【译】注释说明：错误被动标志同样由硬件按总线状态清除
                        of the CAN Bus status*/	// 软件不用手动清零，避免与硬件的状态判定冲突
	      break;	// 错误被动分支结束，跳出当前的分支结构
      case CAN_IT_BOF:	// 分支十：清除总线关闭中断的挂起位
              /* Clear CAN_MSR_ERRI (rc_w1) */	// 仍然先清主状态寄存器里的错误中断汇总标志
	      CANx->MSR = CAN_MSR_ERRI;	// 写 1 清汇总标志，节点能否恢复要等硬件判定
              /* Note : the corresponding Flag is cleared by hardware depending  【译】注释说明：总线关闭标志由硬件依据总线状态自动清除
                        of the CAN Bus status*/	// 因此软件只清汇总位，不要强行改写错误状态寄存器
	      break;	// 总线关闭分支处理完，跳出这个分支结构
      case CAN_IT_LEC:	// 分支十一：清除最后错误代码中断的挂起位
              /*  Clear LEC bits */	// 先把错误状态寄存器整字写零，清掉最后错误代码位段
	      CANx->ESR = RESET;	// 整字清零可以一并清掉错误代码，写法最简单
              /* Clear CAN_MSR_ERRI (rc_w1) */	// 再写 1 清主状态寄存器里的错误中断汇总标志
	      CANx->MSR = CAN_MSR_ERRI;	// 两个寄存器都要清，否则中断会反复进入
	      break;	// 最后错误代码分支处理完，跳出这个分支
      case CAN_IT_ERR:	// 分支十二：清除错误汇总中断的挂起位
              /*Clear LEC bits */	// 同样先把错误状态寄存器整字清零
	      CANx->ESR = RESET;	// 错误代码位段被一并清掉，便于下次重新记录
              /* Clear CAN_MSR_ERRI (rc_w1) */	// 再清主状态寄存器里的错误中断汇总标志
	      CANx->MSR = CAN_MSR_ERRI;	// 汇总位不清的话，错误中断请求会一直保持
	      /* Note : BOFF, EPVF and EWGF Flags are cleared by hardware depending  【译】注释说明：总线关闭、错误被动、错误警告三个标志由硬件清除
                  of the CAN Bus status*/	// 软件无法直接清零，只能通过清汇总位间接处理
	      break;	// 错误分支到此处理完毕，跳出这个分支结构
      default :	// 传入的中断源不在可清除列表里则进入默认分支
	      break;	// 默认情况什么都不做，直接跳出，防止误写寄存器
   }
}

/**  【译】开始一段文档注释，说明下面的中断状态检查函数
  * @brief  Checks whether the CAN interrupt has occurred or not.  【译】简述：判断 CAN 中断是否已经发生，并返回对应状态
  * @param  CAN_Reg: specifies the CAN interrupt register to check.  【译】参数 CAN_Reg 说明：指定要检查的是哪一个中断寄存器
  * @param  It_Bit:  specifies the interrupt source bit to check.  【译】参数 It_Bit 说明：指定要检查的中断来源具体位
  * @retval The new state of the CAN Interrupt (SET or RESET).  【译】返回值：CAN 中断的新状态，SET 表示置位，RESET 表示复位
  */	// 文档注释结束，下一行开始写内部的静态函数
static ITStatus CheckITStatus(uint32_t CAN_Reg, uint32_t It_Bit)	// 用 static 定义的内部辅助函数，在文件之外不可见
{
  ITStatus pendingbitstatus = RESET;	// 先定义局部变量，默认按未触发来处理
  
  if ((CAN_Reg & It_Bit) != (uint32_t)RESET)	// 把寄存器值与掩码按位相与，结果非零说明相应位为 1
  {
    /* CAN_IT is set */	// 注释说明：该位已经被置位，中断确实发生了
    pendingbitstatus = SET;	// 把状态改成 SET，表示确实检测到了这个中断
  }
  else	// 否则说明对应位是零，这次没有发生中断
  {
    /* CAN_IT is reset */	// 注释说明：该位处于复位状态，中断没有发生
    pendingbitstatus = RESET;	// 把状态写成 RESET，表示这次没有检测到中断
  }
  return pendingbitstatus;	// 把检查结果返回，交给上面的函数继续使用
}


/**  【译】开始一段分组注释标记，表示这组函数的说明到此结束
  * @}  【译】这里只是文档分组用的结束标记，没有实际的代码含义
  */	// 分组注释块到此闭合，下面重新开始另一个分组

/**  【译】再开一个文档注释，用于结束上一级的分组
  * @}  【译】同样是分组标记的结束行，只影响文档结构
  */	// 这一层分组注释到这里闭合，不再有代码

/**  【译】最后一个文档注释开始，用于关闭最外层分组
  * @}  【译】最外层分组标记结束，整份文件正文到此为止
  */	// 分组结构全部闭合，下面是版权结尾行

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾的版权声明行，标志整个源文件结束
