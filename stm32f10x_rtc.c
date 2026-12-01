/**  【译】文件头注释块的起始标记，供 Doxygen 工具自动生成帮助文档
  ******************************************************************************  【译】星号分隔横线，只是为了把注释块排成整齐的边框
  * @file    stm32f10x_rtc.c  【译】注明文件名，本文件是 RTC 实时时钟的外设驱动源文件
  * @author  MCD Application Team  【译】注明作者，本文件由 ST 微控制器应用团队编写
  * @version V3.5.0  【译】注明版本，本文件属于标准外设库 3.5.0 版本
  * @date    11-March-2011  【译】注明日期，本文件由 ST 公司发布于 2011 年 3 月 11 日
  * @brief   This file provides all the RTC firmware functions.  【译】简述本文件作用，提供 RTC 实时时钟的全部固件函数
  ******************************************************************************  【译】星号分隔横线，结束文件的基本信息段落
  * @attention  【译】注意事项段的标题行，下面开始法律免责条款内容
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】星号分隔横线，法律声明的排版边框到此结束
  */	// 文件头注释块结束标记，关闭最外层的大段说明注释

/* Includes ------------------------------------------------------------------*/	// 包含头文件区的分隔注释，提示下面开始引入头文件
#include "stm32f10x_rtc.h"	// 引入 RTC 实时时钟的头文件，得到函数与宏的声明

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把本文件归入标准外设驱动这个文档分组，便于分类查阅
  * @{  【译】分组起始标记，表示下面这些内容都属于该文档分组
  */	// 分组说明注释块结束标记，关闭本行上方的说明文字

/** @defgroup RTC  【译】定义 RTC 实时时钟的独立文档分组，用于分类函数说明
  * @brief RTC driver modules  【译】简述本分组，这里是 RTC 实时时钟的驱动模块说明
  * @{  【译】分组起始标记，表示 RTC 驱动模块的内容从此开始
  */	// 注释块结束标记，结束 RTC 驱动模块的分组说明段

/** @defgroup RTC_Private_TypesDefinitions  【译】定义私有类型分组，存放仅供本文件内部使用的类型
  * @{  【译】私有类型分组的起始标记，内容从下一行开始记录
  */	// 注释块结束标记，本分组暂时没有实际内容需要说明
/**  【译】注释块起始标记，准备关闭上面的私有类型定义分组
  * @}  【译】分组结束标记，私有类型定义分组到此收尾
  */	// 注释块结束标记，关闭私有类型分组的说明段

/** @defgroup RTC_Private_Defines  【译】定义私有宏分组，存放只有本文件内部才会用到的宏
  * @{  【译】私有宏分组的起始标记，宏定义从下一行开始书写
  */	// 注释块结束标记，结束私有宏分组的说明段落
#define RTC_LSB_MASK     ((uint32_t)0x0000FFFF)  /*!< RTC LSB Mask */	// 定义低 16 位掩码，用来取计数值低半字并屏蔽高半字
#define PRLH_MSB_MASK    ((uint32_t)0x000F0000)  /*!< RTC Prescaler MSB Mask */	// 定义高 4 位掩码，只保留预分频值的第 16 到 19 位

/**  【译】注释块起始标记，准备关闭上面的私有宏定义分组
  * @}  【译】分组结束标记，私有宏定义分组到此收尾
  */	// 注释块结束标记，关闭私有宏分组的说明段落

/** @defgroup RTC_Private_Macros  【译】定义私有宏定义分组，本文件没有额外的宏需要说明
  * @{  【译】私有宏分组的起始标记，内容从下一行开始记录
  */	// 注释块结束标记，结束私有宏分组的标题说明

/**  【译】注释块起始标记，准备关闭上面的私有宏定义分组
  * @}  【译】分组结束标记，私有宏分组到此收尾
  */	// 注释块结束标记，关闭私有宏分组的说明段落

/** @defgroup RTC_Private_Variables  【译】定义私有变量分组，本文件没有静态变量需要声明
  * @{  【译】私有变量分组的起始标记，变量从下一行开始声明
  */	// 注释块结束标记，结束私有变量分组的说明段落

/**  【译】注释块起始标记，准备关闭上面的私有变量分组
  * @}  【译】分组结束标记，私有变量分组到此收尾
  */	// 注释块结束标记，关闭私有变量分组的说明段落

/** @defgroup RTC_Private_FunctionPrototypes  【译】定义私有函数原型分组，本文件没有内部函数要声明
  * @{  【译】私有函数原型分组的起始标记，声明从下一行开始
  */	// 注释块结束标记，结束私有函数原型分组的说明段

/**  【译】注释块起始标记，准备关闭上面的私有函数原型分组
  * @}  【译】分组结束标记，私有函数原型分组到此收尾
  */	// 注释块结束标记，关闭私有函数原型分组的说明段

/** @defgroup RTC_Private_Functions  【译】定义私有函数分组，下面开始本文件各个函数的实现
  * @{  【译】私有函数分组的起始标记，函数实现从下面开始记录
  */	// 注释块结束标记，结束私有函数分组的标题说明

/**  【译】函数的说明注释块起始标记，下面开始第一个函数
  * @brief  Enables or disables the specified RTC interrupts.  【译】简述函数作用，用于使能或禁用指定的 RTC 实时时钟中断
  * @param  RTC_IT: specifies the RTC interrupts sources to be enabled or disabled.  【译】参数 RTC_IT 指定要开启或关闭的中断来源，可多个组合
  *   This parameter can be any combination of the following values:  【译】说明本参数可以取下列各值的任意组合，用按位或连接
  *     @arg RTC_IT_OW: Overflow interrupt  【译】取值 RTC_IT_OW，表示计数器溢出中断，可与其他位组合
  *     @arg RTC_IT_ALR: Alarm interrupt  【译】取值 RTC_IT_ALR，表示闹钟中断，计数值等于闹钟值时触发
  *     @arg RTC_IT_SEC: Second interrupt  【译】取值 RTC_IT_SEC，表示秒中断，预分频计满一秒触发一次
  * @param  NewState: new state of the specified RTC interrupts.  【译】参数 NewState 指定中断的新状态，即打开还是关闭中断
  *   This parameter can be: ENABLE or DISABLE.  【译】说明本参数只能是 ENABLE 使能或 DISABLE 禁用两类取值
  * @retval None  【译】返回值说明，本函数没有返回值，执行完即可返回
  */	// 本函数的说明注释块到此结束，下面开始函数正文
void RTC_ITConfig(uint16_t RTC_IT, FunctionalState NewState)	// 函数定义，按位配置控制寄存器高位来打开或关闭中断
{
  /* Check the parameters */	// 检查传入的参数是否合法，只在调试版本中真正起作用
  assert_param(IS_RTC_IT(RTC_IT));	// 参数合法性检查，确认中断来源取值在允许的范围内
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认状态只能是使能或禁用两种取值
  
  if (NewState != DISABLE)	// 判断新状态不是禁用，也就是要打开所选的中断来源
  {
    RTC->CRH |= RTC_IT;	// 用按位或把控制寄存器高位对应位置一，从而打开中断
  }
  else	// 否则说明新状态是禁用，需要走下面关闭中断的分支
  {
    RTC->CRH &= (uint16_t)~RTC_IT;	// 先把中断掩码取反，再按位与清零对应位以关闭中断
  }
}

/**  【译】函数说明注释块起始标记，下面开始第二个函数的说明
  * @brief  Enters the RTC configuration mode.  【译】简述函数作用，用于进入 RTC 实时时钟的配置模式
  * @param  None  【译】参数说明，本函数不需要传入任何参数即可调用
  * @retval None  【译】返回值说明，本函数没有返回值，直接返回即可
  */	// 注释块结束标记，关闭进入配置模式函数的说明段
void RTC_EnterConfigMode(void)	// 函数定义，只有进入配置模式后才能改写计数相关寄存器
{
  /* Set the CNF flag to enter in the Configuration Mode */	// 注释说明，置位配置标志位，从而进入配置模式
  RTC->CRL |= RTC_CRL_CNF;	// 向控制寄存器低位写入配置标志，允许修改 RTC 寄存器
}

/**  【译】函数说明注释块起始标记，下面开始退出配置模式函数
  * @brief  Exits from the RTC configuration mode.  【译】简述函数作用，用于退出 RTC 实时时钟的配置模式
  * @param  None  【译】参数说明，本函数不需要传入任何参数即可调用
  * @retval None  【译】返回值说明，本函数没有返回值，执行完即返回
  */	// 注释块结束标记，关闭退出配置模式函数的说明段
void RTC_ExitConfigMode(void)	// 函数定义，退出配置模式让计数器恢复正常计数工作
{
  /* Reset the CNF flag to exit from the Configuration Mode */	// 注释说明，清零配置标志位，从而退出配置模式
  RTC->CRL &= (uint16_t)~((uint16_t)RTC_CRL_CNF);	// 先把配置标志取反，再按位与把它清零以退出配置模式
}

/**  【译】函数说明注释块起始标记，下面开始读取计数器函数
  * @brief  Gets the RTC counter value.  【译】简述函数作用，用于读取 RTC 实时时钟的计数器当前值
  * @param  None  【译】参数说明，本函数不需要传入任何参数即可调用
  * @retval RTC counter value.  【译】返回值说明，返回 RTC 计数器的 32 位计数值
  */	// 注释块结束标记，关闭读取计数器函数的说明段
uint32_t RTC_GetCounter(void)	// 函数定义，返回类型为无符号 32 位整数即计数值
{
  uint16_t tmp = 0;	// 定义 16 位临时变量并清零，用来暂存计数器的低半字
  tmp = RTC->CNTL;	// 先把低半字读入临时变量，避免高低字读出不同步的值
  return (((uint32_t)RTC->CNTH << 16 ) | tmp) ;	// 高半字左移 16 位后与低半字按位或，拼成 32 位计数值
}

/**  【译】函数说明注释块起始标记，下面开始写入计数器函数
  * @brief  Sets the RTC counter value.  【译】简述函数作用，用于设置 RTC 实时时钟的计数器值
  * @param  CounterValue: RTC counter new value.  【译】参数说明，要写入的计数器新值，为 32 位无符号数
  * @retval None  【译】返回值说明，本函数没有返回值，写完即返回
  */	// 注释块结束标记，关闭写入计数器函数的说明段
void RTC_SetCounter(uint32_t CounterValue)	// 函数定义，写入计数值之前必须先进入配置模式
{ 
  RTC_EnterConfigMode();	// 先调用进入配置模式函数，否则后面的写入不会生效
  /* Set RTC COUNTER MSB word */	// 注释说明，下面设置计数器的高半字，即高 16 位
  RTC->CNTH = CounterValue >> 16;	// 把新值右移 16 位取出高半字，写入计数器高字寄存器
  /* Set RTC COUNTER LSB word */	// 注释说明，下面设置计数器的低半字，即低 16 位
  RTC->CNTL = (CounterValue & RTC_LSB_MASK);	// 与低 16 位掩码相与只留低半字，写入计数器低字寄存器
  RTC_ExitConfigMode();	// 退出配置模式，让计数器按新写入的值继续往下计数
}

/**  【译】函数说明注释块起始标记，下面开始设置预分频函数
  * @brief  Sets the RTC prescaler value.  【译】简述函数作用，用于设置 RTC 实时时钟的预分频值
  * @param  PrescalerValue: RTC prescaler new value.  【译】参数说明，预分频新值，决定计数时钟被分频的系数
  * @retval None  【译】返回值说明，本函数没有返回值，写完即返回
  */	// 注释块结束标记，关闭设置预分频函数的说明段
void RTC_SetPrescaler(uint32_t PrescalerValue)	// 函数定义，预分频值决定了秒计数所使用的时钟频率
{
  /* Check the parameters */	// 检查传入的参数是否合法，只在调试版本中真正起作用
  assert_param(IS_RTC_PRESCALER(PrescalerValue));	// 参数合法性检查，确认预分频值在允许的范围内
  
  RTC_EnterConfigMode();	// 先进入配置模式，否则不能修改预分频寄存器内容
  /* Set RTC PRESCALER MSB word */	// 注释说明，下面设置预分频值的高位部分，共 4 位
  RTC->PRLH = (PrescalerValue & PRLH_MSB_MASK) >> 16;	// 用高位掩码取出这 4 位，右移 16 位后写入高位寄存器
  /* Set RTC PRESCALER LSB word */	// 注释说明，下面设置预分频值的低半字部分，共 16 位
  RTC->PRLL = (PrescalerValue & RTC_LSB_MASK);	// 与低 16 位掩码相与只留低半字，写入预分频低位寄存器
  RTC_ExitConfigMode();	// 退出配置模式，新的分频系数立即参与计数工作
}

/**  【译】函数说明注释块起始标记，下面开始设置闹钟函数
  * @brief  Sets the RTC alarm value.  【译】简述函数作用，用于设置 RTC 实时时钟的闹钟值
  * @param  AlarmValue: RTC alarm new value.  【译】参数说明，闹钟新值，计数值等于它时产生闹钟事件
  * @retval None  【译】返回值说明，本函数没有返回值，写完即返回
  */	// 注释块结束标记，关闭设置闹钟函数的说明段
void RTC_SetAlarm(uint32_t AlarmValue)	// 函数定义，写闹钟寄存器前同样要先进入配置模式
{  
  RTC_EnterConfigMode();	// 先进入配置模式，否则闹钟寄存器无法写入新值
  /* Set the ALARM MSB word */	// 注释说明，下面设置闹钟值的高半字，即高 16 位
  RTC->ALRH = AlarmValue >> 16;	// 把闹钟值右移 16 位取出高半字，写入闹钟高字寄存器
  /* Set the ALARM LSB word */	// 注释说明，下面设置闹钟值的低半字，即低 16 位
  RTC->ALRL = (AlarmValue & RTC_LSB_MASK);	// 与低 16 位掩码相与只留低半字，写入闹钟低字寄存器
  RTC_ExitConfigMode();	// 退出配置模式，让新的闹钟值参与与计数值的比较
}

/**  【译】函数说明注释块起始标记，下面开始读预分频余数函数
  * @brief  Gets the RTC divider value.  【译】简述函数作用，用于读取 RTC 预分频余数计数器当前值
  * @param  None  【译】参数说明，本函数不需要传入任何参数即可调用
  * @retval RTC Divider value.  【译】返回值说明，返回 20 位余数值，可用来算亚秒时间
  */	// 注释块结束标记，关闭读取余数计数器函数的说明段
uint32_t RTC_GetDivider(void)	// 函数定义，返回预分频余数计数器的当前值
{
  uint32_t tmp = 0x00;	// 定义 32 位临时变量并清零，用于拼接余数计数值
  tmp = ((uint32_t)RTC->DIVH & (uint32_t)0x000F) << 16;	// 取高位寄存器低 4 位并左移 16 位，放到结果的高位
  tmp |= RTC->DIVL;	// 与低字寄存器按位或，拼出完整的 20 位余数值
  return tmp;	// 把拼好的余数计数值返回给调用者使用
}

/**  【译】函数说明注释块起始标记，下面开始等待写完成函数
  * @brief  Waits until last write operation on RTC registers has finished.  【译】简述函数作用，等待对 RTC 寄存器的最后一次写操作完成
  * @note   This function must be called before any write to RTC registers.  【译】注意事项，任何写 RTC 寄存器之前都必须先调用本函数
  * @param  None  【译】参数说明，本函数不需要传入任何参数即可调用
  * @retval None  【译】返回值说明，本函数没有返回值，等待完即返回
  */	// 注释块结束标记，关闭等待写完成函数的说明段
void RTC_WaitForLastTask(void)	// 函数定义，通过查询操作完成标志实现写操作的同步
{
  /* Loop until RTOFF flag is set */	// 注释说明，循环等待，直到寄存器操作完成标志被置位
  while ((RTC->CRL & RTC_FLAG_RTOFF) == (uint16_t)RESET)	// 只要操作完成标志为零就一直死等，以此实现写操作同步
  {
  }
}

/**  【译】函数说明注释块起始标记，下面开始等待寄存器同步函数
  * @brief  Waits until the RTC registers (RTC_CNT, RTC_ALR and RTC_PRL)  【译】简述函数作用，等待计数闹钟预分频寄存器与总线时钟同步
  *   are synchronized with RTC APB clock.  【译】续行说明，同步的对象是 RTC 所挂接的 APB 总线时钟
  * @note   This function must be called before any read operation after an APB reset  【译】注意事项，APB 复位或时钟停止后读寄存器前必须先调用
  *   or an APB clock stop.  【译】续行说明，继续补充总线时钟停止这种需要同步的情形
  * @param  None  【译】参数说明，本函数不需要传入任何参数即可调用
  * @retval None  【译】返回值说明，本函数没有返回值，同步完即返回
  */	// 注释块结束标记，关闭等待寄存器同步函数的说明段
void RTC_WaitForSynchro(void)	// 函数定义，先清同步标志再等它被硬件重新置位
{
  /* Clear RSF flag */	// 注释说明，先清除寄存器同步完成标志，便于重新检测
  RTC->CRL &= (uint16_t)~RTC_FLAG_RSF;	// 先把同步标志取反，再按位与把它清零，准备重新等待
  /* Loop until RSF flag is set */	// 注释说明，循环等待，直到硬件重新把同步标志置位
  while ((RTC->CRL & RTC_FLAG_RSF) == (uint16_t)RESET)	// 只要同步标志为零就继续等待，直到寄存器完成同步
  {
  }
}

/**  【译】函数说明注释块起始标记，下面开始查询标志状态函数
  * @brief  Checks whether the specified RTC flag is set or not.  【译】简述函数作用，检查指定的 RTC 实时时钟标志是否置位
  * @param  RTC_FLAG: specifies the flag to check.  【译】参数说明，指定要检查的标志位，可以用按位或组合
  *   This parameter can be one the following values:  【译】说明本参数可以取下列各值之一，组合时用按位或连接
  *     @arg RTC_FLAG_RTOFF: RTC Operation OFF flag  【译】取值 RTC_FLAG_RTOFF，表示 RTC 操作完成标志，写操作已结束
  *     @arg RTC_FLAG_RSF: Registers Synchronized flag  【译】取值 RTC_FLAG_RSF，表示寄存器与总线时钟同步完成的标志
  *     @arg RTC_FLAG_OW: Overflow flag  【译】取值 RTC_FLAG_OW，表示计数器溢出标志，计数回绕时置位
  *     @arg RTC_FLAG_ALR: Alarm flag  【译】取值 RTC_FLAG_ALR，表示闹钟匹配标志，计数值等于闹钟时置位
  *     @arg RTC_FLAG_SEC: Second flag  【译】取值 RTC_FLAG_SEC，表示秒中断标志，每过一秒由硬件置位
  * @retval The new state of RTC_FLAG (SET or RESET).  【译】返回值说明，返回标志的新状态，即置位或复位
  */	// 注释块结束标记，关闭查询标志状态函数的说明段
FlagStatus RTC_GetFlagStatus(uint16_t RTC_FLAG)	// 函数定义，返回枚举类型的状态值表示置位或复位
{
  FlagStatus bitstatus = RESET;	// 定义状态变量并先设为复位，默认认为标志没有置位
  
  /* Check the parameters */	// 检查传入的参数是否合法，只在调试版本中真正起作用
  assert_param(IS_RTC_GET_FLAG(RTC_FLAG));	// 参数合法性检查，确认要查询的标志取值在允许范围内
  
  if ((RTC->CRL & RTC_FLAG) != (uint16_t)RESET)	// 用按位与读出对应的标志位，再判断结果是否非零
  {
    bitstatus = SET;	// 标志位非零说明已经置位，把状态变量改成置位
  }
  else	// 否则说明对应的标志位为零，即该标志并没有置位
  {
    bitstatus = RESET;	// 把状态保持为复位，表示查询的标志没有置位
  }
  return bitstatus;	// 把查到并整理好的标志状态返回给调用者判断
}

/**  【译】函数说明注释块起始标记，下面开始清除标志函数
  * @brief  Clears the RTC's pending flags.  【译】简述函数作用，清除 RTC 实时时钟已经记录下来的标志
  * @param  RTC_FLAG: specifies the flag to clear.  【译】参数说明，指定要清除的标志位，可以用按位或组合
  *   This parameter can be any combination of the following values:  【译】说明本参数可以取下列各值的任意组合，用按位或连接
  *     @arg RTC_FLAG_RSF: Registers Synchronized flag. This flag is cleared only after  【译】取值 RTC_FLAG_RSF 表示寄存器同步标志，清除方式特殊
  *                        an APB reset or an APB Clock stop.  【译】续行说明，这个同步标志只在总线复位或时钟停止后才清除
  *     @arg RTC_FLAG_OW: Overflow flag  【译】取值 RTC_FLAG_OW，表示计数器溢出标志，写零可清除
  *     @arg RTC_FLAG_ALR: Alarm flag  【译】取值 RTC_FLAG_ALR，表示闹钟匹配标志，写零可清除
  *     @arg RTC_FLAG_SEC: Second flag  【译】取值 RTC_FLAG_SEC，表示秒中断标志，向该位写零即可清除
  * @retval None  【译】返回值说明，本函数没有返回值，清完即返回
  */	// 注释块结束标记，关闭清除标志函数的说明段
void RTC_ClearFlag(uint16_t RTC_FLAG)	// 函数定义，通过向控制寄存器写零来清除选中的标志
{
  /* Check the parameters */	// 检查传入的参数是否合法，只在调试版本中真正起作用
  assert_param(IS_RTC_CLEAR_FLAG(RTC_FLAG));	// 参数合法性检查，确认要清除的标志取值合法
    
  /* Clear the corresponding RTC flag */	// 注释说明，清除对应的 RTC 标志位，写零即可复位
  RTC->CRL &= (uint16_t)~RTC_FLAG;	// 先把标志掩码取反，再按位与把选中的标志位清零
}

/**  【译】函数说明注释块起始标记，下面开始查询中断状态函数
  * @brief  Checks whether the specified RTC interrupt has occurred or not.  【译】简述函数作用，检查指定的 RTC 中断是否已经发生
  * @param  RTC_IT: specifies the RTC interrupts sources to check.  【译】参数说明，指定要检查的中断来源，可以多个组合
  *   This parameter can be one of the following values:  【译】说明本参数可以取下列各值之一，用来选择中断来源
  *     @arg RTC_IT_OW: Overflow interrupt  【译】取值 RTC_IT_OW，表示计数器溢出中断，计数回绕时产生
  *     @arg RTC_IT_ALR: Alarm interrupt  【译】取值 RTC_IT_ALR，表示闹钟中断，计数值等于闹钟值时产生
  *     @arg RTC_IT_SEC: Second interrupt  【译】取值 RTC_IT_SEC，表示秒中断，每计满一秒产生一次
  * @retval The new state of the RTC_IT (SET or RESET).  【译】返回值说明，返回中断的新状态，即置位或复位
  */	// 注释块结束标记，关闭查询中断状态函数的说明段
ITStatus RTC_GetITStatus(uint16_t RTC_IT)	// 函数定义，同时判断标志位与使能位才认为中断发生
{
  ITStatus bitstatus = RESET;	// 定义中断状态变量并先设为复位，默认认为没有发生
  /* Check the parameters */	// 检查传入的参数是否合法，只在调试版本中真正起作用
  assert_param(IS_RTC_GET_IT(RTC_IT));	// 参数合法性检查，确认中断来源取值在允许的范围内
  
  bitstatus = (ITStatus)(RTC->CRL & RTC_IT);	// 先用按位与取出控制寄存器低位里的中断标志
  if (((RTC->CRH & RTC_IT) != (uint16_t)RESET) && (bitstatus != (uint16_t)RESET))	// 使能位与标志位都非零，才能判定中断真的发生了
  {
    bitstatus = SET;	// 两个条件都满足，把状态设为置位表示中断已发生
  }
  else	// 否则说明标志或使能缺一，视为中断并没有发生
  {
    bitstatus = RESET;	// 把状态设为复位，表示该中断确实没有发生
  }
  return bitstatus;	// 把整理好的中断状态返回给调用者判断是否需要处理
}

/**  【译】函数说明注释块起始标记，下面开始清除中断标志函数
  * @brief  Clears the RTC's interrupt pending bits.  【译】简述函数作用，清除 RTC 实时时钟的中断未处理位
  * @param  RTC_IT: specifies the interrupt pending bit to clear.  【译】参数说明，指定要清除的中断未处理位，可多个组合
  *   This parameter can be any combination of the following values:  【译】说明本参数可以取下列各值的任意组合，用按位或连接
  *     @arg RTC_IT_OW: Overflow interrupt  【译】取值 RTC_IT_OW，表示溢出中断的未处理位，写零清除
  *     @arg RTC_IT_ALR: Alarm interrupt  【译】取值 RTC_IT_ALR，表示闹钟中断的未处理位，写零清除
  *     @arg RTC_IT_SEC: Second interrupt  【译】取值 RTC_IT_SEC，表示秒中断的未处理位，写零清除
  * @retval None  【译】返回值说明，本函数没有返回值，清完即返回
  */	// 注释块结束标记，关闭清除中断标志函数的说明段
void RTC_ClearITPendingBit(uint16_t RTC_IT)	// 函数定义，写零清除中断标志以退出中断服务程序
{
  /* Check the parameters */	// 检查传入的参数是否合法，只在调试版本中真正起作用
  assert_param(IS_RTC_IT(RTC_IT));	// 参数合法性检查，确认中断来源取值在允许的范围内
  
  /* Clear the corresponding RTC pending bit */	// 注释说明，清除对应的中断未处理位，避免中断反复触发
  RTC->CRL &= (uint16_t)~RTC_IT;	// 先把中断掩码取反，再按位与把中断标志位清零
}

/**  【译】注释块起始标记，准备结束本文件的函数文档分组
  * @}  【译】分组结束标记，私有函数文档分组到此收尾
  */	// 注释块结束标记，关闭私有函数分组的收尾说明

/**  【译】注释块起始标记，准备关闭 RTC 驱动模块的分组
  * @}  【译】分组结束标记，RTC 实时时钟驱动模块文档组收尾
  */	// 注释块结束标记，关闭 RTC 驱动模块分组说明

/**  【译】注释块起始标记，准备关闭最外层的驱动文档分组
  * @}  【译】分组结束标记，标准外设驱动文档组到此收尾
  */	// 注释块结束标记，关闭最外层的驱动分组说明

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，声明 ST 公司版权并提示本文件到此结束
