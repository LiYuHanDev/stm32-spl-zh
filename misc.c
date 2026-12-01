/**  【译】文件头注释开始：下面几行是 ST 官方给出的文件信息，用来交代本文件的用途与版本
  ******************************************************************************
  * @file    misc.c  【译】@file misc.c：文件名，misc 意为杂项，本文件装的是中断与滴答定时器这类零散配置函数
  * @author  MCD Application Team  【译】@author MCD Application Team：作者是 ST 的微控制器应用团队，也就是官方库的编写者
  * @version V3.5.0  【译】@version V3.5.0：库版本号 3.5.0，这是 STM32F10x 标准外设库最后一个正式版本
  * @date    11-March-2011  【译】@date 11-March-2011：发布日期 2011 年 3 月 11 日，说明这是一份比较老的库代码
  * @brief   This file provides all the miscellaneous firmware functions (add-on  【译】@brief 功能：本文件提供所有杂项固件函数，是对 CMSIS 内核函数的补充封装
  *          to CMSIS functions).  【译】接上句：这些函数不针对某个具体外设，所以单独归到 misc 里，例如中断分组和向量表
  ******************************************************************************
  * @attention  【译】@attention 注意：下面是 ST 公司的法律免责声明，只讲责任划分，与写程序无关
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权信息：版权归 ST 半导体所有，年份 2011，&copy 是版权符号的网页转义写法
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/	// 分隔注释：下面开始是头文件包含区，用来引入本文件需要的外部声明
#include "misc.h"	// 引入 misc.h：里面声明了本文件的函数原型和参数检查宏，本文件负责实现这些函数

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组注释：本文件全部内容都属于 STM32F10x 标准外设驱动这一大组，供自动生成文档用
  * @{
  */

/** @defgroup MISC  【译】分组注释：MISC 是杂项驱动模块组，下面一行说明该组的作用
  * @brief MISC driver modules  【译】@brief 功能：MISC 驱动模块，指 NVIC 与 SysTick 这类内核相关的杂项配置函数
  * @{
  */

/** @defgroup MISC_Private_TypesDefinitions  【译】分组注释：私有类型定义组，本文件没有自定义类型，所以该组里面是空的
  * @{
  */

/**
  * @}
  */ 

/** @defgroup MISC_Private_Defines  【译】分组注释：私有宏定义组，下面定义的宏只在本文件内部使用
  * @{
  */

#define AIRCR_VECTKEY_MASK    ((uint32_t)0x05FA0000)	// #define AIRCR_VECTKEY_MASK：AIRCR 寄存器写保护的密钥，高 16 位必须写 0x05FA 才允许修改，否则写入无效
/**
  * @}
  */

/** @defgroup MISC_Private_Macros  【译】分组注释：私有宏函数组，本文件没有用到宏函数，该组为空
  * @{
  */

/**
  * @}
  */

/** @defgroup MISC_Private_Variables  【译】分组注释：私有变量组，本文件不需要静态全局变量，该组为空
  * @{
  */

/**
  * @}
  */

/** @defgroup MISC_Private_FunctionPrototypes  【译】分组注释：私有函数声明组，本文件的函数已在头文件里声明，该组为空
  * @{
  */

/**
  * @}
  */

/** @defgroup MISC_Private_Functions  【译】分组注释：私有函数实现组，下面开始是本文件真正的函数代码
  * @{
  */

/**
  * @brief  Configures the priority grouping: pre-emption priority and subpriority.  【译】@brief 功能：配置优先级分组，也就是决定抢占优先级和子优先级各占几位
  * @param  NVIC_PriorityGroup: specifies the priority grouping bits length.  【译】@param NVIC_PriorityGroup：指定优先级分组方式，即抢占位与子优先位的位数分配
  *   This parameter can be one of the following values:  【译】该参数只能取下面五个值之一，数字越大抢占位越多、子优先位越少
  *     @arg NVIC_PriorityGroup_0: 0 bits for pre-emption priority  【译】@arg NVIC_PriorityGroup_0：抢占优先级 0 位、子优先级 4 位，即不划分抢占，全靠子优先级排队
  *                                4 bits for subpriority  【译】接上：4 位子优先级可排出 16 个先后次序，但任何中断都不能打断另一个
  *     @arg NVIC_PriorityGroup_1: 1 bits for pre-emption priority  【译】@arg NVIC_PriorityGroup_1：抢占优先级 1 位、子优先级 3 位，即两级抢占、八级子优先
  *                                3 bits for subpriority  【译】接上：3 位子优先级，用于同一抢占级内部再分先后
  *     @arg NVIC_PriorityGroup_2: 2 bits for pre-emption priority  【译】@arg NVIC_PriorityGroup_2：抢占 2 位、子优先 2 位，即 4 级抢占、4 级子优先，项目中最常用
  *                                2 bits for subpriority  【译】接上：2 位子优先级共 4 级，一般工程用这个分组就够了
  *     @arg NVIC_PriorityGroup_3: 3 bits for pre-emption priority  【译】@arg NVIC_PriorityGroup_3：抢占 3 位、子优先 1 位，即 8 级抢占、2 级子优先
  *                                1 bits for subpriority  【译】接上：1 位子优先级只剩两级，抢占层次更细，适合中断嵌套要求多的场合
  *     @arg NVIC_PriorityGroup_4: 4 bits for pre-emption priority  【译】@arg NVIC_PriorityGroup_4：抢占 4 位、子优先 0 位，即 16 级抢占，完全不看子优先级
  *                                0 bits for subpriority  【译】接上：0 位子优先级，同抢占级的中断彼此不能插队
  * @retval None  【译】@retval 返回值：无，配置结果直接写进硬件寄存器，不需要返回任何东西
  */
void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup)	// 函数定义：配置优先级分组，参数填上面五个宏之一，整个程序只在初始化时调用一次
{
  /* Check the parameters */	// 参数合法性检查：下面的 assert 宏在调试时验证传入值，发布版会被编译掉不占空间
  assert_param(IS_NVIC_PRIORITY_GROUP(NVIC_PriorityGroup));	// 调用参数检查宏：确认分组值确实是 0x700 到 0x300 这几个合法编号之一，否则调试时报错停机
  
  /* Set the PRIGROUP[10:8] bits according to NVIC_PriorityGroup value */	// 把分组编号写进 AIRCR 寄存器的 PRIGROUP 位，这三位决定抢占位与子优先位从哪里分界
  SCB->AIRCR = AIRCR_VECTKEY_MASK | NVIC_PriorityGroup;	// SCB 是系统控制块，AIRCR 赋值时高 16 位带密钥、低 3 位是分组号，一次写入即生效
}

/**
  * @brief  Initializes the NVIC peripheral according to the specified  【译】@brief 功能：按照 NVIC_InitStruct 里的参数初始化 NVIC 的某个中断通道
  *         parameters in the NVIC_InitStruct.  【译】接上句：初始化内容包括抢占优先级、子优先级以及是否打开该中断
  * @param  NVIC_InitStruct: pointer to a NVIC_InitTypeDef structure that contains  【译】@param NVIC_InitStruct：指向 NVIC 初始化结构体的指针，里面装着该通道的全部配置
  *         the configuration information for the specified NVIC peripheral.  【译】接上句：结构体里依次是中断通道号、抢占优先级、子优先级和使能开关四项
  * @retval None  【译】@retval 返回值：无，函数直接把配置结果写进 NVIC 寄存器
  */
void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct)	// 函数定义：初始化 NVIC 中断通道，传入结构体指针，内部按当前分组换算优先级数值
{
  uint32_t tmppriority = 0x00, tmppre = 0x00, tmpsub = 0x0F;	// 定义三个临时变量：tmppriority 存分组信息，tmppre 存抢占位要移的位数，tmpsub 存子优先掩码
  
  /* Check the parameters */	// 参数合法性检查：下面三行分别验证使能状态、抢占优先级、子优先级是否合法
  assert_param(IS_FUNCTIONAL_STATE(NVIC_InitStruct->NVIC_IRQChannelCmd));	// 检查通道使能成员：只能是 ENABLE 或 DISABLE，写别的值会在调试时被断言拦下
  assert_param(IS_NVIC_PREEMPTION_PRIORITY(NVIC_InitStruct->NVIC_IRQChannelPreemptionPriority));	// 检查抢占优先级：允许范围由当前分组决定，超出范围说明分组与优先级不匹配
  assert_param(IS_NVIC_SUB_PRIORITY(NVIC_InitStruct->NVIC_IRQChannelSubPriority));	// 检查子优先级：同样受分组限制，例如分组 4 时子优先级只能填 0
    
  if (NVIC_InitStruct->NVIC_IRQChannelCmd != DISABLE)	// 判断该中断通道是否要使能：不等于禁止就进入配置并使能的分支
  {
    /* Compute the Corresponding IRQ Priority --------------------------------*/	// 分隔注释：下面开始计算这个中断通道对应的优先级数值
    tmppriority = (0x700 - ((SCB->AIRCR) & (uint32_t)0x700))>> 0x08;	// 从 AIRCR 读出 PRIGROUP 三位，用 0x700 减它再右移 8 位，得到子优先级所占的位数
    tmppre = (0x4 - tmppriority);	// 用 4 减去子优先位数，得到抢占优先级需要左移的位数，因为优先级字节高 4 位才是抢占
    tmpsub = tmpsub >> tmppriority;	// 把初值 0x0F 右移子优先位数，得到子优先级的取位掩码，多余的高位被移掉

    tmppriority = (uint32_t)NVIC_InitStruct->NVIC_IRQChannelPreemptionPriority << tmppre;	// 把抢占优先级左移到位：移多少位由刚才算出的 tmppre 决定，保证它落在高 4 位区
    tmppriority |=  NVIC_InitStruct->NVIC_IRQChannelSubPriority & tmpsub;	// 把子优先级用掩码截断后并入，防止超范围的值串到抢占位上去
    tmppriority = tmppriority << 0x04;	// 再左移 4 位，因为 NVIC 优先级寄存器只使用高 4 位，低 4 位硬件不认
        
    NVIC->IP[NVIC_InitStruct->NVIC_IRQChannel] = tmppriority;	// 把算好的优先级写进 IP 数组：下标是中断通道号，每个通道占一个字节的优先级
    
    /* Enable the Selected IRQ Channels --------------------------------------*/	// 分隔注释：下面开始打开选中的中断通道，让它能向内核发出中断请求
    NVIC->ISER[NVIC_InitStruct->NVIC_IRQChannel >> 0x05] =	// ISER 是中断使能寄存器组，每个寄存器管 32 个通道，通道号除 32 得到该用第几个寄存器
      (uint32_t)0x01 << (NVIC_InitStruct->NVIC_IRQChannel & (uint8_t)0x1F);	// 通道号对 32 取余得到寄存器内的位序号，写 1 到该位就打开了这个中断通道
  }
  else	// 否则：说明这个通道要禁止，走下面的关闭分支
  {
    /* Disable the Selected IRQ Channels -------------------------------------*/	// 分隔注释：下面关闭选中的中断通道，让它不再产生中断请求
    NVIC->ICER[NVIC_InitStruct->NVIC_IRQChannel >> 0x05] =	// ICER 是中断禁止寄存器组，往对应位写 1 就关闭该通道的中断使能
      (uint32_t)0x01 << (NVIC_InitStruct->NVIC_IRQChannel & (uint8_t)0x1F);	// 同样用通道号除 32 选寄存器、对 32 取余定位，写 1 到该位完成关闭
  }
}

/**
  * @brief  Sets the vector table location and Offset.  【译】@brief 功能：设置中断向量表存放在哪里，以及相对基地址的偏移量
  * @param  NVIC_VectTab: specifies if the vector table is in RAM or FLASH memory.  【译】@param NVIC_VectTab：指定中断向量表位于 RAM 还是 FLASH 中，即中断入口表放在哪种存储器里
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一，芯片复位后默认在 FLASH 起始处
  *     @arg NVIC_VectTab_RAM  【译】@arg NVIC_VectTab_RAM：向量表放到 RAM 里，便于调试时把中断入口搬到内存中修改
  *     @arg NVIC_VectTab_FLASH  【译】@arg NVIC_VectTab_FLASH：向量表放在 FLASH 里，正常运行时都用这个值
  * @param  Offset: Vector Table base offset field. This value must be a multiple  【译】@param Offset：向量表基地址的偏移量，必须是 0x200 的整数倍，因为低 9 位被硬件固定为 0
  *         of 0x200.  【译】接上：偏移量用来给引导程序和应用各留一段向量表空间，互不覆盖
  * @retval None  【译】@retval 返回值：无，设置结果直接写入 VTOR 向量表偏移寄存器
  */
void NVIC_SetVectorTable(uint32_t NVIC_VectTab, uint32_t Offset)	// 函数定义：设置向量表位置和偏移，做串口或 U 盘在线升级、搬移中断向量时必须先调用它
{ 
  /* Check the parameters */	// 参数合法性检查：下面两行确认向量表位置和偏移量的取值是否合法
  assert_param(IS_NVIC_VECTTAB(NVIC_VectTab));	// 检查向量表位置：只能是 RAM 或 FLASH 两个宏之一，写错会在调试时报错
  assert_param(IS_NVIC_OFFSET(Offset));	// 检查偏移量：必须小于 0x000FFFFF，且要是 0x200 的整数倍，否则硬件不认
   
  SCB->VTOR = NVIC_VectTab | (Offset & (uint32_t)0x1FFFFF80);	// 把基地址与偏移量做或运算后写进 VTOR，低 9 位用掩码清零，强制 0x200 对齐
}

/**
  * @brief  Selects the condition for the system to enter low power mode.  【译】@brief 功能：选择系统进入低功耗模式的条件，即睡眠时内核如何响应事件
  * @param  LowPowerMode: Specifies the new mode for the system to enter low power mode.  【译】@param LowPowerMode：指定低功耗相关的一个或多个控制位，可用或运算叠加多个
  *   This parameter can be one of the following values:  【译】该参数取下面三个宏之一，也可以几个宏按位或起来一起用
  *     @arg NVIC_LP_SEVONPEND  【译】@arg NVIC_LP_SEVONPEND：事件挂起也唤醒，只要有任何中断处于挂起状态就能退出睡眠
  *     @arg NVIC_LP_SLEEPDEEP  【译】@arg NVIC_LP_SLEEPDEEP：深度睡眠位，置 1 后睡眠进入的是深度睡眠而不是普通睡眠
  *     @arg NVIC_LP_SLEEPONEXIT  【译】@arg NVIC_LP_SLEEPONEXIT：退出中断后立即睡眠，适合中断驱动、主循环空转的程序
  * @param  NewState: new state of LP condition. This parameter can be: ENABLE or DISABLE.  【译】@param NewState：新的状态，填 ENABLE 打开该条件，填 DISABLE 关闭该条件
  * @retval None  【译】@retval 返回值：无，直接修改 SCR 系统控制寄存器
  */
void NVIC_SystemLPConfig(uint8_t LowPowerMode, FunctionalState NewState)	// 函数定义：配置系统低功耗条件，参数是控制位和开关状态，通常在进入睡眠前调用
{
  /* Check the parameters */	// 参数合法性检查：下面两行分别检查低功耗控制位和开关状态是否合法
  assert_param(IS_NVIC_LP(LowPowerMode));	// 检查低功耗控制位：只能是那三个宏或它们的组合，其它位不允许写
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查开关状态：只能填 ENABLE 或 DISABLE，防止传入任意数值造成意外行为
  
  if (NewState != DISABLE)	// 判断要打开还是关闭：不等于禁止就进入置位分支，把这些控制位置 1
  {
    SCB->SCR |= LowPowerMode;	// 用或运算置位：SCR 中对应的位置 1，其余位保持原样不受影响
  }
  else	// 否则：说明要关闭这些低功耗条件，进入清零分支
  {
    SCB->SCR &= (uint32_t)(~(uint32_t)LowPowerMode);	// 先取反再与运算清零：只把参数涉及的那几位置 0，其它位一个都不动
  }
}

/**
  * @brief  Configures the SysTick clock source.  【译】@brief 功能：配置 SysTick 系统滴答定时器的时钟来源
  * @param  SysTick_CLKSource: specifies the SysTick clock source.  【译】@param SysTick_CLKSource：指定 SysTick 用哪个时钟作为计数基准，即内核时钟还是它的八分频
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一：内核时钟直接来，或者内核时钟八分频后再来
  *     @arg SysTick_CLKSource_HCLK_Div8: AHB clock divided by 8 selected as SysTick clock source.  【译】@arg SysTick_CLKSource_HCLK_Div8：用 AHB 时钟八分频，72MHz 系统下即 9MHz 计数，适合秒级延时
  *     @arg SysTick_CLKSource_HCLK: AHB clock selected as SysTick clock source.  【译】@arg SysTick_CLKSource_HCLK：直接用 AHB 时钟，72MHz 系统下就是按 72MHz 计数，分辨率更高
  * @retval None  【译】@retval 返回值：无，函数直接改 SysTick 控制寄存器 CTRL 的时钟源位，不返回状态
  */
void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource)	// 函数定义：选择 SysTick 时钟源，做毫秒延时时先调它，再按新频率算重装值
{
  /* Check the parameters */	// 参数合法性检查：确认时钟源只能是上面两个宏，写错会在调试时报错
  assert_param(IS_SYSTICK_CLK_SOURCE(SysTick_CLKSource));	// 调用检查宏：校验传入的时钟源取值，非法的值会触发断言停机
  if (SysTick_CLKSource == SysTick_CLKSource_HCLK)	// 判断是否选择内核时钟：相等说明要用不分频的 AHB 时钟
  {
    SysTick->CTRL |= SysTick_CLKSource_HCLK;	// 用或运算把 CTRL 寄存器第 2 位置 1，选择内核时钟直接作为 SysTick 计数时钟
  }
  else	// 否则：说明选的是八分频，走下面的清零分支
  {
    SysTick->CTRL &= SysTick_CLKSource_HCLK_Div8;	// 与运算把第 2 位清 0：Div8 宏实际是第 2 位为 0 的掩码，清掉后就选中八分频
  }
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记：版权归 ST 所有，这一行之后本文件没有其它代码了
