/**  【译】文件级注释开始，下面依次标注文件名、作者、版本、日期和简介
  ******************************************************************************  【译】注释框的分隔线，仅用于排版美化，没有实际代码含义
  * @file    stm32f10x_iwdg.c  【译】文件标签，声明本文件名为 stm32f10x_iwdg.c，即独立看门狗驱动源文件
  * @author  MCD Application Team  【译】作者标签，说明本文件由 ST 公司 MCD 应用团队编写
  * @version V3.5.0  【译】版本标签，本驱动属于标准外设库 3.5.0 版
  * @date    11-March-2011  【译】日期标签，本版本于 2011 年 3 月 11 日正式发布
  * @brief   This file provides all the IWDG firmware functions.  【译】简介标签，说明本文件提供独立看门狗的全部固件函数
  ******************************************************************************  【译】注释框结尾分隔线，下面开始写注意事项段落
  * @attention  【译】注意事项标签，其下为 ST 公司的法律免责声明段落
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】注释框结尾分隔线，文件头注释到此结束
  */

/* Includes ------------------------------------------------------------------*/	// 包含段的分隔注释，提示下面开始写头文件包含
#include "stm32f10x_iwdg.h"	// 包含独立看门狗头文件，引入寄存器定义与函数声明

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组注释开始，把本文件归入标准外设驱动分组便于生成文档
  * @{  【译】分组开始的配对标记，表示该文档分组从这里开始
  */

/** @defgroup IWDG  【译】定义独立看门狗文档分组，组名为 IWDG，即驱动模块名
  * @brief IWDG driver modules  【译】分组说明，指明本组内容为独立看门狗驱动模块
  * @{  【译】该文档分组从这里开始，与结尾处的结束标记配对
  */ 

/** @defgroup IWDG_Private_TypesDefinitions  【译】定义私有类型分组，本文件实际没有定义任何类型
  * @{  【译】私有类型分组的开始配对标记，与结束标记成对出现
  */

/**  【译】私有类型分组内容区开始，此处为空，没有内容可写
  * @}  【译】分组结束配对标记，私有类型分组到此关闭
  */

/** @defgroup IWDG_Private_Defines  【译】定义私有宏分组，存放寄存器位掩码等内部常量
  * @{  【译】私有宏分组的开始配对标记，与下方的结束标记配对
  */ 

/* ---------------------- IWDG registers bit mask ----------------------------*/	// 分隔注释，说明下面给出的是独立看门狗寄存器的位掩码

/* KR register bit mask */	// 说明这些掩码用于密钥寄存器 KR，写入特定值才能解锁或启动
#define KR_KEY_Reload    ((uint16_t)0xAAAA)	// 重装计数器的密钥值 0xAAAA，写入 KR 即喂狗一次
#define KR_KEY_Enable    ((uint16_t)0xCCCC)	// 启动看门狗的密钥值 0xCCCC，写入 KR 后看门狗开始计数

/**  【译】私有宏分组的结束注释开始，下面紧跟结束标记
  * @}  【译】分组结束配对标记，私有宏分组到此关闭
  */ 

/** @defgroup IWDG_Private_Macros  【译】定义私有宏函数分组，本文件未使用任何宏函数
  * @{  【译】私有宏函数分组的开始配对标记，与结束标记成对出现
  */

/**  【译】私有宏函数分组内容区开始，此处为空，没有内容可写
  * @}  【译】分组结束配对标记，私有宏函数分组到此关闭
  */

/** @defgroup IWDG_Private_Variables  【译】定义私有变量分组，本驱动不需要内部变量
  * @{  【译】私有变量分组的开始配对标记，与结束标记成对出现
  */

/**  【译】私有变量分组内容区开始，此处为空，没有内容可写
  * @}  【译】分组结束配对标记，私有变量分组到此关闭
  */

/** @defgroup IWDG_Private_FunctionPrototypes  【译】定义私有函数声明分组，本文件无需前置声明
  * @{  【译】私有函数声明分组的开始配对标记，成对出现
  */

/**  【译】私有函数声明分组内容区开始，此处为空，没有内容可写
  * @}  【译】分组结束配对标记，私有函数声明分组到此关闭
  */

/** @defgroup IWDG_Private_Functions  【译】定义私有函数分组，下面开始各驱动函数的具体实现
  * @{  【译】私有函数分组的开始配对标记，与结束标记成对出现
  */

/**  【译】函数注释开始，下面逐项说明写保护函数的用途与参数
  * @brief  Enables or disables write access to IWDG_PR and IWDG_RLR registers.  【译】函数简介，用于使能或关闭对预分频寄存器与重装寄存器的写访问
  * @param  IWDG_WriteAccess: new state of write access to IWDG_PR and IWDG_RLR registers.  【译】入口参数 IWDG_WriteAccess 表示写访问的新状态，即密钥值
  *   This parameter can be one of the following values:  【译】参数取值只能在下面列出的两个常量中选择一个，不能随意填数
  *     @arg IWDG_WriteAccess_Enable: Enable write access to IWDG_PR and IWDG_RLR registers  【译】参数取值一：使能写访问，之后才能修改预分频值与重装值
  *     @arg IWDG_WriteAccess_Disable: Disable write access to IWDG_PR and IWDG_RLR registers  【译】参数取值二：关闭写访问，防止运行中被误改成这两处数值
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不产生结果
  */
void IWDG_WriteAccessCmd(uint16_t IWDG_WriteAccess)	// 函数定义，参数为 16 位无符号数，实际只写密钥寄存器
{
  /* Check the parameters */	// 注释提醒：下面先做参数合法性检查，然后再写寄存器
  assert_param(IS_IWDG_WRITE_ACCESS(IWDG_WriteAccess));	// 参数合法性检查，取值非法时由 assert_param 报错便于调试
  IWDG->KR = IWDG_WriteAccess;	// 把密钥值写入密钥寄存器 KR，从而打开或关闭写保护
}

/**  【译】函数注释开始，下面说明预分频设置函数的用法
  * @brief  Sets IWDG Prescaler value.  【译】函数简介：设置独立看门狗的分频系数，决定计数时钟快慢
  * @param  IWDG_Prescaler: specifies the IWDG Prescaler value.  【译】入口参数 IWDG_Prescaler 指定分频值，取值范围由下表给出
  *   This parameter can be one of the following values:  【译】参数只能取下面七个常量之一，不能随意填写数字
  *     @arg IWDG_Prescaler_4: IWDG prescaler set to 4  【译】取值一：分频系数为 4，计数时钟最快，溢出时间最短
  *     @arg IWDG_Prescaler_8: IWDG prescaler set to 8  【译】取值二：分频系数为 8，计数时钟比上一档慢一倍
  *     @arg IWDG_Prescaler_16: IWDG prescaler set to 16  【译】取值三：分频系数为 16，计数时钟继续减半
  *     @arg IWDG_Prescaler_32: IWDG prescaler set to 32  【译】取值四：分频系数为 32，是工程中最常用的档位之一
  *     @arg IWDG_Prescaler_64: IWDG prescaler set to 64  【译】取值五：分频系数为 64，计数时钟进一步变慢
  *     @arg IWDG_Prescaler_128: IWDG prescaler set to 128  【译】取值六：分频系数为 128，适合需要较长溢出时间的场合
  *     @arg IWDG_Prescaler_256: IWDG prescaler set to 256  【译】取值七：分频系数为 256，计数时钟最慢，溢出时间最长
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不产生结果
  */
void IWDG_SetPrescaler(uint8_t IWDG_Prescaler)	// 函数定义，参数为 8 位无符号数，只写预分频寄存器低三位
{
  /* Check the parameters */	// 注释提醒：写寄存器前先把参数检查一遍，防止传错值
  assert_param(IS_IWDG_PRESCALER(IWDG_Prescaler));	// 参数合法性检查，确保只传入七个合法分频常量之一
  IWDG->PR = IWDG_Prescaler;	// 把分频值写入预分频寄存器 PR，低位有效，高位保留
}

/**  【译】函数注释开始，下面说明重装值设置函数的用法
  * @brief  Sets IWDG Reload value.  【译】函数简介：设置看门狗计数器的重装初值，决定溢出时间
  * @param  Reload: specifies the IWDG Reload value.  【译】入口参数 Reload 指定重装值，也就是计数器的初值
  *   This parameter must be a number between 0 and 0x0FFF.  【译】参数范围说明：取值必须是 0 到 0x0FFF 之间的整数，即十二位
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不产生结果
  */
void IWDG_SetReload(uint16_t Reload)	// 函数定义，参数为 16 位无符号数，实际只用到低十二位
{
  /* Check the parameters */	// 注释提醒：先检查重装值是否超出十二位范围再写寄存器
  assert_param(IS_IWDG_RELOAD(Reload));	// 参数合法性检查，超过 0x0FFF 时给出断言错误提示
  IWDG->RLR = Reload;	// 把重装值写入重装寄存器 RLR，计数器减到零后用它重新装载
}

/**  【译】函数注释开始，下面说明喂狗函数的作用与调用时机
  * @brief  Reloads IWDG counter with value defined in the reload register  【译】函数简介：把重装寄存器中的值重新装入递减计数器
  *   (write access to IWDG_PR and IWDG_RLR registers disabled).  【译】说明调用后写访问被自动关闭，需重新开启才能改分频与重装值
  * @param  None  【译】入口参数说明：本函数没有参数，直接调用即可
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不产生结果
  */
void IWDG_ReloadCounter(void)	// 函数定义，无参数无返回值，俗称喂狗或踢狗，需定期调用
{
  IWDG->KR = KR_KEY_Reload;	// 向密钥寄存器 KR 写入 0xAAAA，硬件随即重装计数器，避免复位
}

/**  【译】函数注释开始，下面说明启动函数的用法与后果
  * @brief  Enables IWDG (write access to IWDG_PR and IWDG_RLR registers disabled).  【译】函数简介：启动独立看门狗，启动后不能再用软件关闭
  * @param  None  【译】说明启动同时会关闭写访问，之后修改分频要先重新打开
  * @retval None  【译】入口参数说明：本函数没有参数，直接调用即可
  */	// 返回值说明：本函数没有返回值，调用后不产生结果
void IWDG_Enable(void)	// 函数定义，无参数无返回值，调用一次即启动看门狗
{
  IWDG->KR = KR_KEY_Enable;	// 向密钥寄存器 KR 写入 0xCCCC，硬件开始递减计数，停喂就复位
}

/**  【译】函数注释开始，下面说明标志查询函数的用法
  * @brief  Checks whether the specified IWDG flag is set or not.  【译】函数简介：检查指定标志位是否已被硬件置位
  * @param  IWDG_FLAG: specifies the flag to check.  【译】入口参数 IWDG_FLAG 指定要查询的标志位，即状态寄存器某一位
  *   This parameter can be one of the following values:  【译】参数只能取下面两个常量之一，分别对应两个更新标志
  *     @arg IWDG_FLAG_PVU: Prescaler Value Update on going  【译】取值一：预分频值更新进行中标志，为一时表示还在同步
  *     @arg IWDG_FLAG_RVU: Reload Value Update on going  【译】取值二：重装值更新进行中标志，为一时表示还在同步
  * @retval The new state of IWDG_FLAG (SET or RESET).  【译】返回值说明：返回标志的新状态，为 SET 或 RESET
  */
FlagStatus IWDG_GetFlagStatus(uint16_t IWDG_FLAG)	// 函数定义，参数为 16 位标志掩码，返回枚举类型的状态量
{
  FlagStatus bitstatus = RESET;	// 定义局部变量并先赋值为 RESET，避免未初始化就返回
  /* Check the parameters */	// 注释提醒：查询前先确认传入的标志掩码是合法的
  assert_param(IS_IWDG_FLAG(IWDG_FLAG));	// 参数合法性检查，掩码只能是预分频或重装值更新标志
  if ((IWDG->SR & IWDG_FLAG) != (uint32_t)RESET)	// 读状态寄存器 SR 与掩码相与，结果非零即说明该标志已置位
  {
    bitstatus = SET;	// 标志确实已置位，把局部变量记成 SET 后返回
  }
  else	// 否则走另一分支，说明该标志当前尚未置位
  {
    bitstatus = RESET;	// 标志尚未置位，把局部变量记为 RESET 表示无效
  }
  /* Return the flag status */	// 注释提醒：把最终的判断结果返回给调用者
  return bitstatus;	// 返回标志状态，SET 表示置位，RESET 表示未置位
}

/**  【译】私有函数分组的结束注释开始，下面紧跟结束标记
  * @}  【译】分组结束配对标记，私有函数分组到此关闭
  */

/**  【译】上一层文档分组的结束注释开始，下面紧跟结束标记
  * @}  【译】结束配对标记，关闭独立看门狗文档分组
  */

/**  【译】最外层驱动分组的结束注释开始，下面紧跟结束标记
  * @}  【译】结束配对标记，关闭标准外设驱动总分组
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾的版权声明标记，表示本文件内容到此结束
