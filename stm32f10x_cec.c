/**  【译】文件最上方的说明注释块，用来记录本文件的基本信息
  ******************************************************************************  【译】星号分隔线，只是为了排版好看，没有任何代码含义
  * @file    stm32f10x_cec.c  【译】@file 标记本文件名称为 stm32f10x_cec.c，也就是 CEC 驱动的源文件
  * @author  MCD Application Team  【译】@author 说明作者是 ST 公司的 MCD 应用团队，即官方库编写者
  * @version V3.5.0  【译】@version 说明本文件属于固件库 3.5.0 版，不同版本接口有差异
  * @date    11-March-2011  【译】@date 说明发布日为 2011 年 3 月 11 日，属于较早的库版本
  * @brief   This file provides all the CEC firmware functions.  【译】@brief 简述本文件提供 CEC 外设的全部固件库函数，可直接调用
  ******************************************************************************  【译】又一条星号分隔线，把文件信息与下面的许可声明分开放
  * @attention  【译】@attention 表示下面是注意事项，即 ST 公司的法律免责声明
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】注释块的结尾分隔线，与上方的星号线成对出现
  */	// 这段注释到此结束，下面才开始写真正的 C 语言代码

/* Includes ------------------------------------------------------------------*/	// 头文件包含区，下面引入本源文件需要用到的各个头文件
#include "stm32f10x_cec.h"	// 引入 CEC 外设的寄存器定义与函数声明，本文件必须依赖它
#include "stm32f10x_rcc.h"	// 引入 RCC 复位与时钟控制头文件，因为复位函数必须用它

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】@addtogroup 把本文件归入标准外设驱动库大分组，便于生成文档
  * @{  【译】分组开始标记，表示下面的内容都属于这个文档分组
  */	// 这个分组注释块收尾，本行只起结束注释的作用

/** @defgroup CEC  【译】@defgroup 新建名为 CEC 的子分组，专门存放 CEC 驱动内容
  * @brief CEC driver modules  【译】@brief 说明该分组是 CEC 驱动模块，即消费电子控制相关函数
  * @{  【译】子分组开始标记，表示后面的类型定义都属于 CEC 分组
  */	// 该子分组注释块收尾，仅用于结束上面这段文档注释

/** @defgroup CEC_Private_TypesDefinitions  【译】@defgroup 开头的私有类型定义分组，本文件里暂时没有内容
  * @{  【译】分组开始标记，声明下面的内容属于私有类型定义范围
  */	// 分组注释块收尾，表示这一类类型定义目前是空的

/**  【译】又一段文档注释的开头，用来标记上面那个分组的结束
  * @}  【译】分组结束标记，告诉文档工具此处已经退出该分组
  */	// 注释块收尾，本行没有实际代码，只作注释结束用


/** @defgroup CEC_Private_Defines  【译】@defgroup 私有宏定义分组开始，存放只在本文件使用的宏
  * @{  【译】分组开始标记，表明下面的宏仅供本文件内部使用
  */	// 注释块收尾，结束上面这段私有宏分组的说明

/* ------------ CEC registers bit address in the alias region ----------- */	// 注释说明：下面是 CEC 寄存器在别名区里的位地址定义
#define CEC_OFFSET                (CEC_BASE - PERIPH_BASE)	// CEC_OFFSET 算出 CEC 外设相对外设基址的偏移量，供后面宏使用

/* --- CFGR Register ---*/	// 分隔注释，标明下面开始定义 CFGR 配置寄存器的位地址

/* Alias word address of PE bit */	// 说明下一行的宏是使能位的别名区字地址，可单独写这一位
#define CFGR_OFFSET                 (CEC_OFFSET + 0x00)	// CFGR_OFFSET 表示配置寄存器相对外设基址偏移为 0，是首个寄存器
#define PE_BitNumber                0x00	// PE_BitNumber 说明使能位 PE 在配置寄存器中排在第 0 位
#define CFGR_PE_BB                  (PERIPH_BB_BASE + (CFGR_OFFSET * 32) + (PE_BitNumber * 4))	// CFGR_PE_BB 算出使能位在别名区的字地址，写它就能改这一位

/* Alias word address of IE bit */	// 说明下一行的宏是中断使能位的别名区字地址
#define IE_BitNumber                0x01	// IE_BitNumber 说明中断使能位 IE 在配置寄存器中排在第 1 位
#define CFGR_IE_BB                  (PERIPH_BB_BASE + (CFGR_OFFSET * 32) + (IE_BitNumber * 4))	// CFGR_IE_BB 算出中断使能位的别名区地址，可单独开关中断

/* --- CSR Register ---*/	// 分隔注释，标明下面开始定义控制状态寄存器的位地址

/* Alias word address of TSOM bit */	// 说明下一行的宏是发送起始消息位的别名区字地址
#define CSR_OFFSET                  (CEC_OFFSET + 0x10)	// CSR_OFFSET 表示控制状态寄存器相对基址偏移 16，即第 17 字节
#define TSOM_BitNumber              0x00	// TSOM_BitNumber 说明发送起始位在控制状态寄存器中排第 0 位
#define CSR_TSOM_BB                 (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TSOM_BitNumber * 4))	// CSR_TSOM_BB 算出该位的别名区地址，写入它即启动一次发送

/* Alias word address of TEOM bit */	// 说明下一行的宏是发送结束消息位的别名区字地址
#define TEOM_BitNumber              0x01	// TEOM_BitNumber 说明发送结束位在控制状态寄存器中排第 1 位
#define CSR_TEOM_BB                 (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TEOM_BitNumber * 4))	// CSR_TEOM_BB 算出该位的别名区地址，用它控制末字节标志
  
#define CFGR_CLEAR_Mask            (uint8_t)(0xF3)        /* CFGR register Mask */	// CFGR_CLEAR_Mask 是配置寄存器的清除掩码，只清掉其中两位
#define FLAG_Mask                  ((uint32_t)0x00FFFFFF) /* CEC FLAG mask */	// FLAG_Mask 取低 24 位，用于从标志编码中取出真正的位掩码
 
/**  【译】私有宏定义分组收尾，结束上面这一大段宏的说明
  * @}  【译】该分组的结束标记，告诉文档工具退出私有宏分组
  */	// 注释块收尾，本行没有实际代码，只负责结束注释


/** @defgroup CEC_Private_Macros  【译】@defgroup 私有宏函数分组，本文件其实没有定义任何宏函数
  * @{  【译】分组开始标记，声明下面的内容属于私有宏函数范围
  */	// 注释块收尾，表示这个分组里暂时没有任何内容

/**  【译】又一段注释开头，用于标记上面那个分组的结束位置
  * @}  【译】分组结束标记，说明私有宏函数分组到此结束
  */	// 注释收尾，仅结束这段文档注释，没有实际代码


/** @defgroup CEC_Private_Variables  【译】@defgroup 私有变量分组，本文件没有定义任何私有全局变量
  * @{  【译】分组开始标记，表示下面的内容属于私有变量范围
  */	// 注释收尾，说明这个分组里的内容确实是空的

/**  【译】又一段注释开头，用来标记上面那个分组的结束
  * @}  【译】分组结束标记，告诉文档工具退出私有变量分组
  */	// 注释收尾，仅作注释结束，没有实际的代码内容


/** @defgroup CEC_Private_FunctionPrototypes  【译】@defgroup 私有函数声明分组，存放只在本文件使用的函数原型
  * @{  【译】分组开始标记，表示下面的内容属于私有函数声明范围
  */	// 注释收尾，说明本文件没有私有函数原型需要声明
 
/**  【译】又一段注释开头，用于标记上面那个分组的结束
  * @}  【译】分组结束标记，告诉文档工具退出私有函数声明分组
  */	// 注释收尾，仅作注释结束，没有实际的代码内容


/** @defgroup CEC_Private_Functions  【译】@defgroup 私有函数分组，下面开始写真正的函数实现
  * @{  【译】分组开始标记，表示下面的函数都属于私有函数范围
  */	// 注释收尾，表示分组已经开好，下面进入函数定义

/**  【译】函数说明注释开始，下面逐项列出函数作用参数与返回值
  * @brief  Deinitializes the CEC peripheral registers to their default reset  【译】@brief 翻译为：把 CEC 外设的寄存器恢复成复位后的默认值
  *         values.  【译】接上一行，说明这个默认值就是芯片刚上电复位时的状态
  * @param  None  【译】@param 翻译为：无参数，本函数不需要从外面传入任何参数
  * @retval None  【译】@retval 翻译为：无返回值，调用完不向调用者返回结果
  */	// 函数说明注释结束，下面开始写反初始化函数的定义
void CEC_DeInit(void)	// CEC_DeInit 是 CEC 反初始化函数，把外设恢复成出厂状态
{
  /* Enable CEC reset state */	// 注释说明：先让 CEC 进入复位状态，相当于按下复位按钮
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_CEC, ENABLE);	// 使能 CEC 在 APB1 总线上的复位，让寄存器回到默认值
  /* Release CEC from reset state */	// 注释说明：再把 CEC 从复位状态释放，让它恢复正常工作
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_CEC, DISABLE);	// 关闭 CEC 的复位信号，此时寄存器已保持复位后的默认值
}


/**  【译】函数说明注释开始，下面介绍 CEC 初始化函数的用法
  * @brief  Initializes the CEC peripheral according to the specified  【译】@brief 翻译为：按传入结构体里的参数来初始化 CEC 外设
  *         parameters in the CEC_InitStruct.  【译】接上一行，说明初始化内容完全由用户填好的结构体决定
  * @param  CEC_InitStruct: pointer to an CEC_InitTypeDef structure that  【译】@param 翻译为：初始化结构体指针，指向要用的配置结构体
  *         contains the configuration information for the specified  【译】接上一行：这个结构体里存放指定 CEC 外设的配置信息
  *         CEC peripheral.  【译】接上一行：结构体成员要先填好再传进来，否则配置无效
  * @retval None  【译】@retval 翻译为：无返回值，初始化只改寄存器不返回结果
  */	// 函数说明注释结束，下面开始写 CEC 初始化函数的定义
void CEC_Init(CEC_InitTypeDef* CEC_InitStruct)	// CEC_Init 是初始化函数，按结构体配置位时序与位周期模式
{
  uint16_t tmpreg = 0;	// 定义 16 位临时变量并清 0，用来暂存要写进寄存器的值
 
  /* Check the parameters */	// 注释说明：下面几行做参数合法性检查，防止传入非法值
  assert_param(IS_CEC_BIT_TIMING_ERROR_MODE(CEC_InitStruct->CEC_BitTimingMode));	// 参数合法性检查：位时序错误模式的取值是否在允许范围内
  assert_param(IS_CEC_BIT_PERIOD_ERROR_MODE(CEC_InitStruct->CEC_BitPeriodMode));	// 参数合法性检查：位周期错误模式的取值是否在允许范围内
     
  /*---------------------------- CEC CFGR Configuration -----------------*/	// 分隔注释，标明下面开始配置 CFGR 这个配置寄存器
  /* Get the CEC CFGR value */	// 注释说明：先读出配置寄存器的当前值，避免改掉别的位
  tmpreg = CEC->CFGR;	// 把配置寄存器的当前值读进临时变量，准备后面做位运算
  
  /* Clear BTEM and BPEM bits */	// 注释说明：用掩码清掉两种错误模式对应的位，其他位不变
  tmpreg &= CFGR_CLEAR_Mask;	// 与清除掩码相与，只把这两位清 0，其余的位原样保留
  
  /* Configure CEC: Bit Timing Error and Bit Period Error */	// 注释说明：把结构体里的两种错误模式写进对应的配置位
  tmpreg |= (uint16_t)(CEC_InitStruct->CEC_BitTimingMode | CEC_InitStruct->CEC_BitPeriodMode);	// 两个模式相或后写进临时变量，因为两组配置位互不重叠

  /* Write to CEC CFGR  register*/	// 注释说明：最后把临时变量整体写回配置寄存器才生效
  CEC->CFGR = tmpreg;	// 把算好的值写回配置寄存器，配置到这里才真正写入硬件
  
}

/**  【译】函数说明注释开始，下面介绍 CEC 使能控制函数的用法
  * @brief  Enables or disables the specified CEC peripheral.  【译】@brief 翻译为：使能或者失能指定的 CEC 外设，即总开关
  * @param  NewState: new state of the CEC peripheral.  【译】@param 翻译为：新状态，表示 CEC 外设要变成的状态
  *     This parameter can be: ENABLE or DISABLE.  【译】接上一行：这个参数只能取 ENABLE 或者 DISABLE 两种值
  * @retval None  【译】@retval 翻译为：无返回值，只改控制位不向调用者返回结果
  */	// 函数说明注释到此结束，下面开始写使能控制函数的定义
void CEC_Cmd(FunctionalState NewState)	// CEC_Cmd 是使能控制函数，相当于外设的总电源开关
{
  /* Check the parameters */	// 注释说明：先检查状态参数是否合法，防止传入任意数值
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查：新状态是否只取使能或失能两种值

  *(__IO uint32_t *) CFGR_PE_BB = (uint32_t)NewState;	// 通过别名区地址直接写使能位，一次操作就能开关外设

  if(NewState == DISABLE)	// 判断用户是否要关闭外设，若是则进入下面的等待流程
  {
    /* Wait until the PE bit is cleared by hardware (Idle Line detected) */	// 注释说明：等待硬件自己把使能位清零，即检测到空闲总线
    while((CEC->CFGR & CEC_CFGR_PE) != (uint32_t)RESET)	// 循环检查使能位是否还是 1，是 1 说明外设还没完全关闭
    {
    }  
  }  
}

/**  【译】函数说明注释开始，下面介绍 CEC 中断开关函数的用法
  * @brief  Enables or disables the CEC interrupt.  【译】@brief 翻译为：使能或者失能 CEC 中断，决定是否产生中断
  * @param  NewState: new state of the CEC interrupt.  【译】@param 翻译为：新状态，表示 CEC 中断要变成的状态
  *   This parameter can be: ENABLE or DISABLE.  【译】接上一行：这个参数同样只能取 ENABLE 或者 DISABLE
  * @retval None  【译】@retval 翻译为：无返回值，中断开关不返回任何结果
  */	// 函数说明注释结束，下面开始写中断开关函数的定义
void CEC_ITConfig(FunctionalState NewState)	// CEC_ITConfig 是中断配置函数，负责打开或关闭 CEC 中断
{
  /* Check the parameters */	// 注释说明：先做参数检查，保证状态只能是使能或失能
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查：新状态是否合法，不合法时断言会报错

  *(__IO uint32_t *) CFGR_IE_BB = (uint32_t)NewState;	// 通过别名区地址写中断使能位，直接打开或关闭 CEC 中断
}

/**  【译】函数说明注释开始，下面介绍设置本机地址函数的用法
  * @brief  Defines the Own Address of the CEC device.  【译】@brief 翻译为：定义 CEC 设备自己的地址，也就是本机地址
  * @param  CEC_OwnAddress: The CEC own address  【译】@param 翻译为：本机地址，表示本机要使用的 CEC 地址
  * @retval None  【译】@retval 翻译为：无返回值，本函数只往寄存器里写数据
  */	// 函数说明注释结束，下面开始写本机地址配置函数的定义
void CEC_OwnAddressConfig(uint8_t CEC_OwnAddress)	// CEC_OwnAddressConfig 是地址配置函数，设置本机在总线上的地址
{
  /* Check the parameters */	// 注释说明：先检查地址是否落在硬件允许的合法范围里
  assert_param(IS_CEC_ADDRESS(CEC_OwnAddress));	// 参数合法性检查：本机地址是否超出硬件允许范围

  /* Set the CEC own address */	// 注释说明：把地址写进地址寄存器，硬件用它比对总线地址
  CEC->OAR = CEC_OwnAddress;	// 把本机地址写入地址寄存器，接收消息时硬件自动比对
}

/**  【译】函数说明注释开始，下面介绍设置预分频值函数的用法
  * @brief  Sets the CEC prescaler value.  【译】@brief 翻译为：设置 CEC 的预分频值，它决定通信的位速率
  * @param  CEC_Prescaler: CEC prescaler new value  【译】@param 翻译为：预分频数值，表示新的预分频值
  * @retval None  【译】@retval 翻译为：无返回值，本函数只写预分频寄存器
  */	// 函数说明注释结束，下面开始写预分频设置函数的定义
void CEC_SetPrescaler(uint16_t CEC_Prescaler)	// CEC_SetPrescaler 是预分频函数，用来适配不同的系统主频
{
  /* Check the parameters */	// 注释说明：先检查预分频值是否在允许的范围之内
  assert_param(IS_CEC_PRESCALER(CEC_Prescaler));	// 参数合法性检查：预分频值是否在允许范围之内

  /* Set the  Prescaler value*/	// 注释说明：把预分频值写进预分频寄存器
  CEC->PRES = CEC_Prescaler;	// 把预分频值写入预分频寄存器，CEC 的位速率随之确定
}

/**  【译】函数说明注释开始，下面介绍发送一个字节函数的用法
  * @brief  Transmits single data through the CEC peripheral.  【译】@brief 翻译为：通过 CEC 外设发送单个数据字节
  * @param  Data: the data to transmit.  【译】@param 翻译为：要发送的数据，表示要发出去的那个字节
  * @retval None  【译】@retval 翻译为：无返回值，发送结果要靠标志位去查询
  */	// 函数说明注释结束，下面开始写单字节发送函数的定义
void CEC_SendDataByte(uint8_t Data)	// CEC_SendDataByte 是发送函数，调用前要先启动一条消息
{  
  /* Transmit Data */	// 注释说明：把数据写进发送寄存器，硬件就开始发送
  CEC->TXD = Data ;	// 把数据写入发送寄存器，硬件会自动加上校验位发出去
}


/**  【译】函数说明注释开始，下面介绍读取接收数据函数的用法
  * @brief  Returns the most recent received data by the CEC peripheral.  【译】@brief 翻译为：返回 CEC 外设最近一次接收到的数据
  * @param  None  【译】@param 翻译为：无参数，本函数不从外面接收任何输入
  * @retval The received data.  【译】@retval 翻译为：返回最近收到的那个字节数据
  */	// 函数说明注释结束，下面开始写接收数据函数的定义
uint8_t CEC_ReceiveDataByte(void)	// CEC_ReceiveDataByte 是接收函数，返回值就是收到的数据
{
  /* Receive Data */	// 注释说明：从接收寄存器里把收到的数据取出来
  return (uint8_t)(CEC->RXD);	// 读取接收寄存器并强制转成八位，丢掉没有用的高位
}

/**  【译】函数说明注释开始，下面介绍发送起始消息函数的用法
  * @brief  Starts a new message.  【译】@brief 翻译为：开始一条新消息，即发出起始位序列
  * @param  None  【译】@param 翻译为：无参数，本函数不需要任何输入
  * @retval None  【译】@retval 翻译为：无返回值，本函数只触发硬件动作
  */	// 函数说明注释结束，下面开始写起始消息函数的定义
void CEC_StartOfMessage(void)	// CEC_StartOfMessage 是起始消息函数，标志一次传输的开始
{  
  /* Starts of new message */	// 注释说明：把起始消息位写成 1，硬件随即发出起始信号
  *(__IO uint32_t *) CSR_TSOM_BB = (uint32_t)0x1;	// 通过别名区直接把这一位置 1，硬件收到后发出起始位
}

/**  【译】函数说明注释开始，下面介绍结束消息控制函数的用法
  * @brief  Transmits message with or without an EOM bit.  【译】@brief 翻译为：发送消息时决定要不要带上结束消息标志位
  * @param  NewState: new state of the CEC Tx End Of Message.  【译】@param 翻译为：新状态，表示发送结束消息标志的状态
  *     This parameter can be: ENABLE or DISABLE.  【译】接上一行：这个参数同样只能取 ENABLE 或者 DISABLE 两种值
  * @retval None  【译】@retval 翻译为：无返回值，本函数只改一个控制位
  */	// 函数说明注释结束，下面开始写结束消息函数的定义
void CEC_EndOfMessageCmd(FunctionalState NewState)	// CEC_EndOfMessageCmd 是结束消息函数，控制末字节的标志位
{   
  /* Check the parameters */	// 注释说明：先检查传进来的状态参数是否合法
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查：新状态是否只取使能或失能两种值
  
  /* The data byte will be transmitted with or without an EOM bit*/	// 注释说明：这一位置 1 时，本字节会附带结束消息标志
  *(__IO uint32_t *) CSR_TEOM_BB = (uint32_t)NewState;	// 通过别名区写这个控制位，决定本字节带不带结束标志
}

/**  【译】函数说明注释开始，下面介绍查询标志状态函数的用法
  * @brief  Gets the CEC flag status  【译】@brief 翻译为：获取 CEC 某个标志位的当前状态
  * @param  CEC_FLAG: specifies the CEC flag to check.  【译】@param 翻译为：标志编号，指定要查询的那一个标志
  *   This parameter can be one of the following values:  【译】接上一行：这个参数只能从下面列出的标志中选一个
  *     @arg CEC_FLAG_BTE: Bit Timing Error  【译】@arg 翻译为：位时序错误标志，表示位时序不符合规范
  *     @arg CEC_FLAG_BPE: Bit Period Error  【译】@arg 翻译为：位周期错误标志，表示位周期超出允许范围
  *     @arg CEC_FLAG_RBTFE: Rx Block Transfer Finished Error  【译】@arg 翻译为：接收块传输完成错误标志，表示接收出错
  *     @arg CEC_FLAG_SBE: Start Bit Error  【译】@arg 翻译为：起始位错误标志，表示起始位不合法
  *     @arg CEC_FLAG_ACKE: Block Acknowledge Error  【译】@arg 翻译为：块应答错误标志，表示对方没有正确应答
  *     @arg CEC_FLAG_LINE: Line Error  【译】@arg 翻译为：总线线路错误标志，表示线路电平不正常
  *     @arg CEC_FLAG_TBTFE: Tx Block Transfer Finished Error  【译】@arg 翻译为：发送块传输完成错误标志，表示发送出错
  *     @arg CEC_FLAG_TEOM: Tx End Of Message  【译】@arg 翻译为：发送结束消息标志，表示末字节已经发完
  *     @arg CEC_FLAG_TERR: Tx Error  【译】@arg 翻译为：发送错误标志，表示发送过程出现错误
  *     @arg CEC_FLAG_TBTRF: Tx Byte Transfer Request or Block Transfer Finished  【译】@arg 翻译为：发送字节请求或块传输完成标志
  *     @arg CEC_FLAG_RSOM: Rx Start Of Message  【译】@arg 翻译为：接收起始消息标志，表示收到了起始位
  *     @arg CEC_FLAG_REOM: Rx End Of Message  【译】@arg 翻译为：接收结束消息标志，表示收到了结束位
  *     @arg CEC_FLAG_RERR: Rx Error  【译】@arg 翻译为：接收错误标志，表示接收过程出现错误
  *     @arg CEC_FLAG_RBTF: Rx Byte/Block Transfer Finished  【译】@arg 翻译为：接收字节或块传输完成标志，表示收完一批
  * @retval The new state of CEC_FLAG (SET or RESET)  【译】@retval 翻译为：返回该标志的新状态，即置位或复位
  */	// 函数说明注释结束，下面开始写标志状态查询函数的定义
FlagStatus CEC_GetFlagStatus(uint32_t CEC_FLAG)	// CEC_GetFlagStatus 是标志查询函数，返回置位或复位状态
{
  FlagStatus bitstatus = RESET;	// 定义返回值变量并先设为复位，防止还没有赋值就返回
  uint32_t cecreg = 0, cecbase = 0;	// 定义两个 32 位变量，分别存放寄存器编号和寄存器基址
  
  /* Check the parameters */	// 注释说明：先检查传进来的标志参数是否合法
  assert_param(IS_CEC_GET_FLAG(CEC_FLAG));	// 参数合法性检查：标志参数是否属于允许的标志宏
 
  /* Get the CEC peripheral base address */	// 注释说明：取得外设的基地址，作为访问寄存器的起点
  cecbase = (uint32_t)(CEC_BASE);	// 把外设基地址转成整数存进变量，方便后面做地址加法
  
  /* Read flag register index */	// 注释说明：从标志编码里取出寄存器索引，判断在哪个寄存器
  cecreg = CEC_FLAG >> 28;	// 右移 28 位取出高四位，这四位记录标志位于哪个寄存器
  
  /* Get bit[23:0] of the flag */	// 注释说明：只保留低 24 位，也就是真正的位掩码部分
  CEC_FLAG &= FLAG_Mask;	// 与标志掩码相与，去掉高位的索引，只留下位掩码
  
  if(cecreg != 0)	// 判断寄存器索引是否为 0，为 0 说明标志在控制状态寄存器
  {
    /* Flag in CEC ESR Register */	// 注释说明：标志位于错误状态寄存器之中
    CEC_FLAG = (uint32_t)(CEC_FLAG >> 16);	// 右移 16 位，把掩码移到错误状态寄存器里对应的位置
    
    /* Get the CEC ESR register address */	// 注释说明：算出错误状态寄存器在内存里的地址
    cecbase += 0xC;	// 基址加偏移 12，得到错误状态寄存器在内存中的地址
  }
  else	// 否则分支开始，说明标志不在错误状态寄存器里
  {
    /* Get the CEC CSR register address */	// 注释说明：算出控制状态寄存器在内存里的地址
    cecbase += 0x10;	// 基址加偏移 16，得到控制状态寄存器的地址
  }
  
  if(((*(__IO uint32_t *)cecbase) & CEC_FLAG) != (uint32_t)RESET)	// 把寄存器内容与掩码相与，结果非 0 说明该标志已置位
  {
    /* CEC_FLAG is set */	// 注释说明：走到这里说明刚才读到的标志位是 1
    bitstatus = SET;	// 把返回值设为置位，表示该标志当前是有效的
  }
  else	// 否则分支开始，说明刚才读到的标志位是 0
  {
    /* CEC_FLAG is reset */	// 注释说明：走到这里说明这个标志位是 0
    bitstatus = RESET;	// 把返回值设为复位，表示该标志当前是无效的
  }
  
  /* Return the CEC_FLAG status */	// 注释说明：把查到的标志状态返回给调用者
  return  bitstatus;	// 返回标志状态，置位表示有效，复位表示无效
}

/**  【译】函数说明注释开始，下面介绍清除标志函数的用法
  * @brief  Clears the CEC's pending flags.  【译】@brief 翻译为：清除 CEC 已经挂起的那些标志位
  * @param  CEC_FLAG: specifies the flag to clear.  【译】@param 翻译为：标志编号，指定要清除的那一个标志
  *   This parameter can be any combination of the following values:  【译】接上一行：这个参数可以是下面几个标志的任意组合
  *     @arg CEC_FLAG_TERR: Tx Error  【译】@arg 翻译为：发送错误标志，清除后可以重新开始发送
  *     @arg CEC_FLAG_TBTRF: Tx Byte Transfer Request or Block Transfer Finished  【译】@arg 翻译为：发送字节请求或块传输完成标志
  *     @arg CEC_FLAG_RSOM: Rx Start Of Message  【译】@arg 翻译为：接收起始消息标志，表示收到起始位
  *     @arg CEC_FLAG_REOM: Rx End Of Message  【译】@arg 翻译为：接收结束消息标志，表示收到结束位
  *     @arg CEC_FLAG_RERR: Rx Error  【译】@arg 翻译为：接收错误标志，清除后可以继续接收
  *     @arg CEC_FLAG_RBTF: Rx Byte/Block Transfer Finished  【译】@arg 翻译为：接收字节或块传输完成标志，表示收完一批
  * @retval None  【译】@retval 翻译为：无返回值，清除完不向调用者返回结果
  */	// 函数说明注释结束，下面开始写清除标志函数的定义
void CEC_ClearFlag(uint32_t CEC_FLAG)	// CEC_ClearFlag 是清除标志函数，向对应位写 1 就能清除
{ 
  uint32_t tmp = 0x0;	// 定义临时变量并清 0，用来暂存不能随便改动的那一位
  
  /* Check the parameters */	// 注释说明：先检查要清除的标志组合是否合法
  assert_param(IS_CEC_CLEAR_FLAG(CEC_FLAG));	// 参数合法性检查：要清除的标志组合是否都在允许范围

  tmp = CEC->CSR & 0x2;	// 读出控制状态寄存器里第 1 位的值，这一位不能随便改
       
  /* Clear the selected CEC flags */	// 注释说明：把要清除的标志位写 1，其余位保持原来的值
  CEC->CSR &= (uint32_t)(((~(uint32_t)CEC_FLAG) & 0xFFFFFFFC) | tmp);	// 先取反得到清除掩码，保留最低两位，再把原值拼回去
}

/**  【译】函数说明注释开始，下面介绍查询中断状态函数的用法
  * @brief  Checks whether the specified CEC interrupt has occurred or not.  【译】@brief 翻译为：检查指定的 CEC 中断是否已经发生
  * @param  CEC_IT: specifies the CEC interrupt source to check.  【译】@param 翻译为：中断编号，指定要检查的那一个中断源
  *   This parameter can be one of the following values:  【译】接上一行：这个参数只能从下面四个中断源里选一个
  *     @arg CEC_IT_TERR: Tx Error  【译】@arg 翻译为：发送错误中断，发送出错时触发
  *     @arg CEC_IT_TBTF: Tx Block Transfer Finished  【译】@arg 翻译为：发送块传输完成中断，发送完成时触发
  *     @arg CEC_IT_RERR: Rx Error  【译】@arg 翻译为：接收错误中断，接收出错时触发
  *     @arg CEC_IT_RBTF: Rx Block Transfer Finished  【译】@arg 翻译为：接收块传输完成中断，收完一批时触发
  * @retval The new state of CEC_IT (SET or RESET).  【译】@retval 翻译为：返回中断的新状态，即置位或复位
  */	// 函数说明注释结束，下面开始写中断状态查询函数的定义
ITStatus CEC_GetITStatus(uint8_t CEC_IT)	// CEC_GetITStatus 是中断查询函数，返回中断是否真的发生
{
  ITStatus bitstatus = RESET;	// 定义中断状态变量并先设为复位，防止未赋值就返回
  uint32_t enablestatus = 0;	// 定义变量存放中断使能位的状态，先把它清零
  
  /* Check the parameters */	// 注释说明：先检查传进来的中断源参数是否合法
   assert_param(IS_CEC_GET_IT(CEC_IT));	// 参数合法性检查：中断源是否属于允许的那几个取值
   
  /* Get the CEC IT enable bit status */	// 注释说明：读出中断使能总开关的当前状态
  enablestatus = (CEC->CFGR & (uint8_t)CEC_CFGR_IE) ;	// 读取配置寄存器里的中断使能位，非 0 表示中断已允许
  
  /* Check the status of the specified CEC interrupt */	// 注释说明：检查中断标志是否置位并且中断已经使能
  if (((CEC->CSR & CEC_IT) != (uint32_t)RESET) && enablestatus)	// 中断标志非 0 且使能位有效时，才认为中断真的发生了
  {
    /* CEC_IT is set */	// 注释说明：走到这里说明中断确实已经发生了
    bitstatus = SET;	// 把返回值设为置位，表示该中断已经发生
  }
  else	// 否则分支开始，说明这个中断并没有发生
  {
    /* CEC_IT is reset */	// 注释说明：走到这里说明中断并没有发生
    bitstatus = RESET;	// 把返回值设为复位，表示该中断没有发生
  }
  /* Return the CEC_IT status */	// 注释说明：把中断状态返回给调用者使用
  return  bitstatus;	// 返回中断状态，置位表示已发生，复位表示未发生
}

/**  【译】函数说明注释开始，下面介绍清除中断挂起位函数的用法
  * @brief  Clears the CEC's interrupt pending bits.  【译】@brief 翻译为：清除 CEC 的中断挂起位，即清掉中断请求
  * @param  CEC_IT: specifies the CEC interrupt pending bit to clear.  【译】@param 翻译为：中断编号，指定要清除的那一个中断挂起位
  *   This parameter can be any combination of the following values:  【译】本参数可取下列各值的任意组合，用来指定要处理的中断源
  *     @arg CEC_IT_TERR: Tx Error  【译】参数取该值时表示发送错误中断，即发送过程出错时产生中断
  *     @arg CEC_IT_TBTF: Tx Block Transfer Finished  【译】参数取该值时表示发送块传输完成中断，一帧数据发完时产生
  *     @arg CEC_IT_RERR: Rx Error  【译】参数取该值时表示接收错误中断，接收过程出错时被置位
  *     @arg CEC_IT_RBTF: Rx Block Transfer Finished  【译】参数取该值时表示接收块传输完成中断，一帧数据收完时置位
  * @retval None  【译】本函数没有返回值，因为它的作用只是把标志位清掉
  */	// 文档注释块到此结束，下面紧跟的才是真正的函数定义
void CEC_ClearITPendingBit(uint16_t CEC_IT)	// 定义清除中断挂起标志的函数，参数是要清除的中断源编号
{
  uint32_t tmp = 0x0;	// 定义临时变量并清零，用来暂存状态寄存器的当前值
  
  /* Check the parameters */	// 这是一行英文说明，意思是检查传入的参数是否符合规定
  assert_param(IS_CEC_GET_IT(CEC_IT));	// 调用参数合法性检查宏，确认传入的中断源属于允许的取值
  
  tmp = CEC->CSR & 0x2;	// 读取 CEC 状态寄存器 CSR，只取第 1 位，即十六进制 0x2
  
  /* Clear the selected CEC interrupt pending bits */	// 这是一行英文说明，意思是清除所选中的中断挂起标志位
  CEC->CSR &= (uint32_t)(((~(uint32_t)CEC_IT) & 0xFFFFFFFC) | tmp);	// 先对参数取反并屏蔽低两位，再与状态寄存器相与后写回，实现清标志
}

/**  【译】开始一个文档注释块，用于对上面那一组函数做分组说明
  * @}  【译】本组函数的文档分组到此结束，这是文档生成工具的分组命令
  */	// 文档注释块结束，这一行只是注释的收尾符号，不参与编译

/**  【译】开始另一个文档注释块，用于更高一层的分组说明
  * @}  【译】这一层的文档分组结束，同样是文档生成工具的分组命令
  */	// 文档注释块结束，仅用于注释收尾，不会生成任何机器码

/**  【译】开始最后一个文档注释块，用于关闭最外层的分组说明
  * @}  【译】最外层的文档分组到此结束，说明本文件的内容已介绍完毕
  */	// 注释块结束，此文件中所有函数与分组说明都在此收尾

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 官方版权声明行，表明本文件由 ST 公司在二零一一年发布
