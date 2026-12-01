/**  【译】文件头说明注释块的起始标记，用来介绍本文件的基本信息
  ******************************************************************************  【译】这是一行星号组成的分隔线，只起排版美观作用，没有代码含义
  * @file    stm32f10x_exti.c  【译】文件名标注：说明本文件是外部中断 EXTI 的驱动源文件
  * @author  MCD Application Team  【译】作者标注：本文件由 ST 微控制器应用团队编写与维护
  * @version V3.5.0  【译】版本标注：本文件属于标准外设库 3.5.0 版本
  * @date    11-March-2011  【译】日期标注：本文件最后发布于 2011 年 3 月 11 日
  * @brief   This file provides all the EXTI firmware functions.  【译】摘要标注：本文件提供外部中断 EXTI 的全部固件库函数
  ******************************************************************************  【译】星号分隔线，把文件头各条信息分隔开，仅用于排版
  * @attention  【译】注意事项标注：下面开始是使用本文件前需要了解的提示
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明，属于法律条款，与本工程无关可跳过
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */	// 文件头注释块到此结束，下面开始正式的头文件包含与代码

/* Includes ------------------------------------------------------------------*/	// 分段注释：下面是本文件需要包含的头文件部分
#include "stm32f10x_exti.h"	// 包含外部中断头文件，其中定义了寄存器结构体与函数原型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始：把本文件归入 STM32F10x 标准外设驱动总组
  * @{  【译】组起始标记，表示从下一行开始的内容都属于这个分组
  */	// 分组说明注释块到此结束，后面是可执行内容

/** @defgroup EXTI  【译】子分组开始：定义外部中断 EXTI 驱动模块这一分组
  * @brief EXTI driver modules  【译】摘要：说明这个分组是 EXTI 外部中断驱动的模块说明
  * @{  【译】子分组起始标记，表示该分组内容从下一行开始
  */	// 子分组说明注释块结束，后面是该分组的实际内容

/** @defgroup EXTI_Private_TypesDefinitions  【译】子分组开始：这里放 EXTI 驱动私有类型定义，本文件实际为空
  * @{  【译】私有类型定义分组的起始标记，表示该组从下一行开始
  */	// 私有类型分组的说明注释块结束，其后没有实际类型定义

/**  【译】空注释块起始，表示这个分组里没有定义任何私有类型
  * @}  【译】组结束标记，表示私有类型定义分组到此为止
  */	// 空注释块结束标记，分组内容为空也保留格式

/** @defgroup EXTI_Private_Defines  【译】子分组开始：存放 EXTI 驱动内部使用的私有宏定义
  * @{  【译】私有宏定义分组的起始标记，组内内容从下一行开始
  */	// 私有宏定义分组的说明注释块结束，其后是宏本身

#define EXTI_LINENONE    ((uint32_t)0x00000)  /* No interrupt selected */	// 定义宏 EXTI_LINENONE 值为零，表示没有选中任何中断线，多用作默认值

/**  【译】空注释块起始，表示这个分组里没有额外的常量定义
  * @}  【译】组结束标记，私有宏定义分组到此结束
  */	// 空注释块结束标记，保持文档结构完整

/** @defgroup EXTI_Private_Macros  【译】子分组开始：存放 EXTI 驱动内部使用的私有宏
  * @{  【译】私有宏分组的起始标记，表示该组从下一行开始
  */	// 私有宏分组的说明注释块结束标记

/**  【译】空注释块起始，表示该分组内没有定义私有宏
  * @}  【译】组结束标记，表示 EXTI 私有宏分组到此结束
  */	// 空注释块结束标记，分组为空也保留注释结构

/** @defgroup EXTI_Private_Variables  【译】子分组开始：存放 EXTI 驱动内部使用的私有变量
  * @{  【译】私有变量分组的起始标记，该组内容从下一行开始
  */	// 私有变量分组的说明注释块结束标记

/**  【译】空注释块起始，表示该分组内没有定义私有变量
  * @}  【译】组结束标记，私有变量分组到此结束
  */	// 空注释块结束标记，分组为空也保留格式

/** @defgroup EXTI_Private_FunctionPrototypes  【译】子分组开始：存放 EXTI 私有函数原型声明
  * @{  【译】私有函数原型分组的起始标记，该组从下一行开始
  */	// 私有函数原型分组的说明注释块结束标记

/**  【译】空注释块起始，表示该分组内没有私有函数原型
  * @}  【译】组结束标记，私有函数原型分组到此结束
  */	// 空注释块结束标记，分组为空也保留注释结构

/** @defgroup EXTI_Private_Functions  【译】子分组开始：存放 EXTI 驱动的私有函数实现，本文件函数都在这里
  * @{  【译】私有函数分组的起始标记，下面开始真正的函数代码
  */	// 私有函数分组的说明注释块结束标记

/**  【译】函数说明注释块起始，下面介绍 EXTI_DeInit 的作用
  * @brief  Deinitializes the EXTI peripheral registers to their default reset values.  【译】摘要：把 EXTI 外设寄存器恢复为复位默认值，相当于软件复位
  * @param  None  【译】参数说明：无，调用本函数不需要传入任何参数
  * @retval None  【译】返回值说明：无，函数不返回任何结果
  */	// 函数说明注释块到此结束，下面是函数定义
void EXTI_DeInit(void)	// 函数定义：EXTI_DeInit 无形式参数，用于复位整个外部中断外设
{
  EXTI->IMR = 0x00000000;	// 把中断屏蔽寄存器清零，关闭全部中断线的中断请求
  EXTI->EMR = 0x00000000;	// 把事件屏蔽寄存器清零，关闭全部中断线的事件请求
  EXTI->RTSR = 0x00000000;	// 把上升沿触发选择寄存器清零，取消所有线的上升沿触发
  EXTI->FTSR = 0x00000000;	// 把下降沿触发选择寄存器清零，取消所有线的下降沿触发
  EXTI->PR = 0x000FFFFF;	// 向挂起寄存器写全一，清除全部二十条中断线的挂起标志
}

/**  【译】函数说明注释块起始，下面介绍 EXTI_Init 的作用
  * @brief  Initializes the EXTI peripheral according to the specified  【译】摘要第一行：根据调用者给出的参数来初始化 EXTI 外设
  *         parameters in the EXTI_InitStruct.  【译】摘要续行：这些参数都放在 EXTI_InitStruct 结构体里传入
  * @param  EXTI_InitStruct: pointer to a EXTI_InitTypeDef structure  【译】参数说明：指向 EXTI_InitTypeDef 结构体的指针，内含配置信息
  *         that contains the configuration information for the EXTI peripheral.  【译】续行：该结构体保存模式、触发边沿、中断线与使能命令
  * @retval None  【译】返回值说明：无，函数不返回任何结果
  */	// 函数说明注释块到此结束，下面是函数定义与实现
void EXTI_Init(EXTI_InitTypeDef* EXTI_InitStruct)	// 函数定义：EXTI_Init 接收配置结构体指针，完成中断线的初始化
{
  uint32_t tmp = 0;	// 定义临时变量 tmp 并清零，稍后用来计算目标寄存器地址

  /* Check the parameters */	// 注释提示：下面开始对传入的参数做合法性检查
  assert_param(IS_EXTI_MODE(EXTI_InitStruct->EXTI_Mode));	// 检查模式参数只能是中断模式或事件模式，否则断言报错
  assert_param(IS_EXTI_TRIGGER(EXTI_InitStruct->EXTI_Trigger));	// 检查触发参数只能是上升沿、下降沿、双边沿或无效值
  assert_param(IS_EXTI_LINE(EXTI_InitStruct->EXTI_Line));	// 检查中断线参数必须是合法线号，不能超出允许的全部线掩码
  assert_param(IS_FUNCTIONAL_STATE(EXTI_InitStruct->EXTI_LineCmd));	// 检查使能命令参数只能是 ENABLE 或 DISABLE 两种取值

  tmp = (uint32_t)EXTI_BASE;	// 把 EXTI 寄存器基地址转成 32 位整数存入 tmp，作为偏移起点
     
  if (EXTI_InitStruct->EXTI_LineCmd != DISABLE)	// 若使能命令不是 DISABLE，说明本次要配置并开启这条中断线
  {
    /* Clear EXTI line configuration */	// 注释：先清除该中断线原有的模式配置，避免旧设置残留干扰
    EXTI->IMR &= ~EXTI_InitStruct->EXTI_Line;	// 先把该线在中断屏蔽寄存器里的位清零，稍后按需重新置位
    EXTI->EMR &= ~EXTI_InitStruct->EXTI_Line;	// 同时把该线在事件屏蔽寄存器里的位清零，两种模式只保留一个
    
    tmp += EXTI_InitStruct->EXTI_Mode;	// 模式参数值本身就是寄存器偏移量，加在基址上得到目标寄存器地址

    *(__IO uint32_t *) tmp |= EXTI_InitStruct->EXTI_Line;	// 向该地址按位或写入中断线掩码，把这条线在对应模式寄存器中使能

    /* Clear Rising Falling edge configuration */	// 注释：接着清除该线原有的上升沿与下降沿触发配置
    EXTI->RTSR &= ~EXTI_InitStruct->EXTI_Line;	// 先把上升沿触发选择寄存器中该线的位清零，准备重新设置
    EXTI->FTSR &= ~EXTI_InitStruct->EXTI_Line;	// 再把下降沿触发选择寄存器中该线的位清零，准备重新设置
    
    /* Select the trigger for the selected external interrupts */	// 注释：按触发方式参数，为选中的中断线指定具体的触发边沿
    if (EXTI_InitStruct->EXTI_Trigger == EXTI_Trigger_Rising_Falling)	// 若要求双边沿触发，就需要同时置位上升沿和下降沿两个寄存器
    {
      /* Rising Falling edge */	// 注释：双边沿触发，上升沿与下降沿都会产生中断请求
      EXTI->RTSR |= EXTI_InitStruct->EXTI_Line;	// 置位上升沿触发选择寄存器，让该线在信号上升沿到来时触发
      EXTI->FTSR |= EXTI_InitStruct->EXTI_Line;	// 置位下降沿触发选择寄存器，让该线在信号下降沿到来时也触发
    }
    else	// 否则是单边沿触发，直接用参数值算出对应寄存器地址再写入
    {
      tmp = (uint32_t)EXTI_BASE;	// 重新把 tmp 恢复为 EXTI 寄存器基地址，避免沿用前面算出的偏移
      tmp += EXTI_InitStruct->EXTI_Trigger;	// 触发参数值就是上升沿或下降沿寄存器的偏移，加上基址得地址

      *(__IO uint32_t *) tmp |= EXTI_InitStruct->EXTI_Line;	// 向算出的触发寄存器写入该线掩码，按位或置位完成单边沿设置
    }
  }
  else	// 否则使能命令为 DISABLE，走关闭这条中断线的分支
  {
    tmp += EXTI_InitStruct->EXTI_Mode;	// 此时 tmp 还是基地址，加上模式偏移得到要关闭的模式寄存器地址

    /* Disable the selected external lines */	// 注释：关闭选中的中断线，让它不再产生中断或事件请求
    *(__IO uint32_t *) tmp &= ~EXTI_InitStruct->EXTI_Line;	// 对目标寄存器该位取反后按位与，把这条线的使能位清零关闭
  }
}

/**  【译】函数说明注释块起始，下面介绍 EXTI_StructInit 的作用
  * @brief  Fills each EXTI_InitStruct member with its reset value.  【译】摘要：把配置结构体的每个成员都填入默认复位值，方便用户修改
  * @param  EXTI_InitStruct: pointer to a EXTI_InitTypeDef structure which will  【译】参数说明：指向待初始化的 EXTI_InitTypeDef 结构体指针
  *         be initialized.  【译】续行：该结构体的各个成员都会被写入默认值
  * @retval None  【译】返回值说明：无，函数不返回任何结果
  */	// 函数说明注释块到此结束，下面是函数定义
void EXTI_StructInit(EXTI_InitTypeDef* EXTI_InitStruct)	// 函数定义：EXTI_StructInit 给结构体成员赋默认值，用户再按需修改
{
  EXTI_InitStruct->EXTI_Line = EXTI_LINENONE;	// 中断线默认设为不选中任何线，避免误开启未配置的通道
  EXTI_InitStruct->EXTI_Mode = EXTI_Mode_Interrupt;	// 模式默认设为中断模式，触发后进入中断服务函数处理
  EXTI_InitStruct->EXTI_Trigger = EXTI_Trigger_Falling;	// 触发默认设为下降沿触发，即信号由高变低时产生请求
  EXTI_InitStruct->EXTI_LineCmd = DISABLE;	// 使能命令默认设为 DISABLE，初始化后该线暂时保持关闭
}

/**  【译】函数说明注释块起始，下面介绍软件触发中断函数的作用
  * @brief  Generates a Software interrupt.  【译】摘要：用软件方式产生一次中断请求，不需要真实引脚电平变化
  * @param  EXTI_Line: specifies the EXTI lines to be enabled or disabled.  【译】参数说明：指定要操作的 EXTI 中断线，可同时选多条组合
  *   This parameter can be any combination of EXTI_Linex where x can be (0..19).  【译】说明：取值可以是线零到线十九的任意按位或组合
  * @retval None  【译】返回值说明：无，函数不返回任何结果
  */	// 函数说明注释块到此结束，下面是函数定义
void EXTI_GenerateSWInterrupt(uint32_t EXTI_Line)	// 函数定义：EXTI_GenerateSWInterrupt 用软件触发指定中断线，常用于调试
{
  /* Check the parameters */	// 注释：写入之前先检查传入的中断线参数是否合法
  assert_param(IS_EXTI_LINE(EXTI_Line));	// 检查参数只能是合法的中断线掩码，越界时断言会报错提示
  
  EXTI->SWIER |= EXTI_Line;	// 向软件中断事件寄存器写一，硬件随即置位挂起标志并触发中断
}

/**  【译】函数说明注释块起始，下面介绍查询标志状态的函数
  * @brief  Checks whether the specified EXTI line flag is set or not.  【译】摘要：查询指定中断线的挂起标志是否置位，即是否有请求未处理
  * @param  EXTI_Line: specifies the EXTI line flag to check.  【译】参数说明：指定要查询标志位的中断线，可传单条或多条组合
  *   This parameter can be:  【译】说明：该参数可以取下面列出的这几种形式
  *     @arg EXTI_Linex: External interrupt line x where x(0..19)  【译】参数取值：线零至线十九，代表第零到第十九号外部中断线
  * @retval The new state of EXTI_Line (SET or RESET).  【译】返回值：该线标志的当前状态，SET 表示置位，RESET 表示未置位
  */	// 函数说明注释块到此结束，下面是函数定义
FlagStatus EXTI_GetFlagStatus(uint32_t EXTI_Line)	// 函数定义：读取挂起寄存器返回标志状态，不判断中断是否被屏蔽
{
  FlagStatus bitstatus = RESET;	// 定义返回变量并先设为 RESET，保证任何分支都有确定的返回值
  /* Check the parameters */	// 注释：查询之前先检查中断线参数是否合法
  assert_param(IS_GET_EXTI_LINE(EXTI_Line));	// 检查参数是否在允许查询的线号范围内，非法值会被断言拦下
  
  if ((EXTI->PR & EXTI_Line) != (uint32_t)RESET)	// 把挂起寄存器与线掩码按位与，结果非零说明对应标志已经置位
  {
    bitstatus = SET;	// 标志确实置位，把返回值设为 SET 表示检测到挂起请求
  }
  else	// 否则说明该线没有挂起请求，走另一个分支处理
  {
    bitstatus = RESET;	// 把返回值设为 RESET，表示该中断线当前没有挂起标志
  }
  return bitstatus;	// 把最终状态返回给调用者，供上层判断是否发生过中断
}

/**  【译】函数说明注释块起始，下面介绍清除挂起标志的函数
  * @brief  Clears the EXTI's line pending flags.  【译】摘要：清除指定中断线的挂起标志，避免同一请求反复进入中断
  * @param  EXTI_Line: specifies the EXTI lines flags to clear.  【译】参数说明：指定要清除挂起标志的中断线，可传多条组合值
  *   This parameter can be any combination of EXTI_Linex where x can be (0..19).  【译】说明：取值是线零至线十九的任意按位或组合，可一次清多条
  * @retval None  【译】返回值说明：无，函数不返回任何结果
  */	// 函数说明注释块到此结束，下面是函数定义
void EXTI_ClearFlag(uint32_t EXTI_Line)	// 函数定义：通过写挂起寄存器清标志，不关心该中断是否被使能
{
  /* Check the parameters */	// 注释：清除之前先检查中断线参数是否合法
  assert_param(IS_EXTI_LINE(EXTI_Line));	// 检查参数是否合法，防止误清除其它无关的中断标志位
  
  EXTI->PR = EXTI_Line;	// 向挂起寄存器对应位写一即可清除标志，这是写一清零的硬件机制
}

/**  【译】函数说明注释块起始，下面介绍判断中断状态的函数
  * @brief  Checks whether the specified EXTI line is asserted or not.  【译】摘要：判断指定中断线是否真的产生中断，同时检查标志与屏蔽位
  * @param  EXTI_Line: specifies the EXTI line to check.  【译】参数说明：指定要判断的中断线，一般只传一条以便定位中断源
  *   This parameter can be:  【译】说明：该参数可以取下面列出的这几种形式
  *     @arg EXTI_Linex: External interrupt line x where x(0..19)  【译】参数取值：线零至线十九，对应第零到第十九号中断线
  * @retval The new state of EXTI_Line (SET or RESET).  【译】返回值：中断状态，SET 表示已产生中断，RESET 表示没有中断
  */	// 函数说明注释块到此结束，下面是函数定义
ITStatus EXTI_GetITStatus(uint32_t EXTI_Line)	// 函数定义：判断中断是否发生，比只看挂起标志更严格更可靠
{
  ITStatus bitstatus = RESET;	// 定义中断状态变量并先置为 RESET，等待后面条件判断再修改
  uint32_t enablestatus = 0;	// 定义变量保存屏蔽位的值，用来确认该线是否允许产生中断
  /* Check the parameters */	// 注释：判断之前先检查中断线参数是否合法
  assert_param(IS_GET_EXTI_LINE(EXTI_Line));	// 检查中断线参数是否在允许查询的范围内，非法值直接断言
  
  enablestatus =  EXTI->IMR & EXTI_Line;	// 读出中断屏蔽寄存器并取出该线对应的位，非零表示未被屏蔽
  if (((EXTI->PR & EXTI_Line) != (uint32_t)RESET) && (enablestatus != (uint32_t)RESET))	// 标志已置位且中断未被屏蔽，两个条件同时满足才算真正中断
  {
    bitstatus = SET;	// 条件成立，返回 SET 表示该中断线确实产生了中断请求
  }
  else	// 否则条件不满足，说明没有中断或者该中断被关掉了
  {
    bitstatus = RESET;	// 把状态设为 RESET，表示该线当前没有有效的中断请求
  }
  return bitstatus;	// 返回中断状态，调用者据此决定是否执行中断处理代码
}

/**  【译】函数说明注释块起始，下面介绍清除挂起位的函数
  * @brief  Clears the EXTI's line pending bits.  【译】摘要：清除指定中断线的挂起位，通常放在中断服务函数末尾调用
  * @param  EXTI_Line: specifies the EXTI lines to clear.  【译】参数说明：指定要清除挂起位的中断线，可一次传多条组合
  *   This parameter can be any combination of EXTI_Linex where x can be (0..19).  【译】说明：取值是线零至线十九的任意按位或组合，可批量清除
  * @retval None  【译】返回值说明：无，函数不返回任何结果
  */	// 函数说明注释块到此结束，下面是函数定义
void EXTI_ClearITPendingBit(uint32_t EXTI_Line)	// 函数定义：清除挂起位，防止退出中断后立即又被同一个请求重入
{
  /* Check the parameters */	// 注释：清除之前先检查中断线参数是否合法
  assert_param(IS_EXTI_LINE(EXTI_Line));	// 检查参数是否合法，确保只清除调用者指定的那些标志位
  
  EXTI->PR = EXTI_Line;	// 向挂起寄存器写一清除对应位，硬件要求写一才有效写零无效
}

/**  【译】分组结束说明注释块起始，用于在文档中收束前面的函数分组
  * @}  【译】组结束标记，表示 EXTI 私有函数分组到此结束
  */	// 分组结束注释块到此结束，文档结构保持完整

/**  【译】外层分组结束注释块起始，准备结束 EXTI 驱动模块分组
  * @}  【译】组结束标记，结束 EXTI 驱动模块这一分组
  */	// 外层分组结束注释块到此结束，模块分组收尾

/**  【译】总分组结束注释块起始，准备结束标准外设驱动总组
  * @}  【译】组结束标记，结束 STM32F10x 标准外设驱动总分组
  */	// 总分组结束注释块到此结束，文件注释结构完整收尾

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记行，同时再次声明版权归 ST 半导体公司所有
