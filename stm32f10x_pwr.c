/**  【译】文件注释块的起始标记，下面依次说明文件名、作者、版本与用途
  ******************************************************************************
  * @file    stm32f10x_pwr.c  【译】文件名称：电源控制模块的驱动源文件，本文件实现 PWR 全部函数
  * @author  MCD Application Team  【译】作者：MCD 应用团队，即 ST 公司负责编写标准外设库的软件团队
  * @version V3.5.0  【译】版本号：V3.5.0，这是 STM32F10x 标准外设库的第三个大版本第五次修订
  * @date    11-March-2011  【译】发布日期：2011 年 3 月 11 日，本库是当年发布的稳定正式版本
  * @brief   This file provides all the PWR firmware functions.  【译】内容简介：本文件提供电源控制 PWR 的全部固件函数，供用户直接调用
  ******************************************************************************
  * @attention  【译】注意事项：紧接着的是一段法律免责声明，与程序逻辑完全没有关系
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

/* Includes ------------------------------------------------------------------*/	// 头文件包含区的标题注释，表示下面开始引入本模块要用的头文件
#include "stm32f10x_pwr.h"	// 包含 PWR 模块自己的头文件，里面有寄存器结构体、宏与函数声明
#include "stm32f10x_rcc.h"	// 包含 RCC 头文件，因为本文件要用复位与时钟控制的外设复位函数

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把本文件归入标准外设驱动这个大分组，便于生成帮助文档的目录
  * @{
  */

/** @defgroup PWR  【译】定义 PWR 分组，表示从这里开始都是电源控制模块的代码与说明
  * @brief PWR driver modules  【译】分组说明：PWR 驱动模块，也就是电源控制外设的驱动程序代码
  * @{
  */ 

/** @defgroup PWR_Private_TypesDefinitions  【译】私有类型定义分组：本模块内部使用的类型，本文件实际没有定义类型
  * @{
  */

/**
  * @}
  */

/** @defgroup PWR_Private_Defines  【译】私有宏定义分组：下面定义的宏只在本文件内部使用，不对外开放
  * @{
  */

/* --------- PWR registers bit address in the alias region ---------- */	// 下面给出 PWR 寄存器在位带别名区中的字地址，用来单独读写某一位
#define PWR_OFFSET               (PWR_BASE - PERIPH_BASE)	// 算出 PWR 外设相对外设基地址的偏移量，后面所有寄存器地址靠它推算

/* --- CR Register ---*/	// 以下是控制寄存器 CR 相关的宏，CR 负责低功耗模式与电压检测设置

/* Alias word address of DBP bit */	// 下面求 DBP 位的别名区字地址，用于单独把该位置一或清零
#define CR_OFFSET                (PWR_OFFSET + 0x00)	// CR 寄存器偏移：在 PWR 偏移基础上加 0x00，因为 CR 位于寄存器组第一个
#define DBP_BitNumber            0x08	// DBP 位在控制寄存器中的位序号为第八位，也就是十六进制的 0x08
#define CR_DBP_BB                (PERIPH_BB_BASE + (CR_OFFSET * 32) + (DBP_BitNumber * 4))	// 算出 DBP 位对应的别名区地址，往该地址写值即可单独修改这一位

/* Alias word address of PVDE bit */	// 下面求 PVDE 位的别名区字地址，同样用于单独操作这一位
#define PVDE_BitNumber           0x04	// PVDE 位序号为第四位，把它置一就打开可编程电压检测器
#define CR_PVDE_BB               (PERIPH_BB_BASE + (CR_OFFSET * 32) + (PVDE_BitNumber * 4))	// 算出 PVDE 位的别名区地址，写一次即可置位或清零该位

/* --- CSR Register ---*/	// 以下是控制状态寄存器 CSR 相关的宏，CSR 记录唤醒与待机标志

/* Alias word address of EWUP bit */	// 下面求 EWUP 位的别名区字地址，用于单独修改唤醒引脚使能位
#define CSR_OFFSET               (PWR_OFFSET + 0x04)	// CSR 寄存器偏移为 PWR 偏移加 0x04，因为它在 CR 之后相隔四个字节
#define EWUP_BitNumber           0x08	// EWUP 位序号为第八位，置一时把 PA0 引脚当作唤醒引脚使用
#define CSR_EWUP_BB              (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (EWUP_BitNumber * 4))	// 算出 EWUP 位的别名区地址，写该地址可单独控制唤醒引脚使能

/* ------------------ PWR registers bit mask ------------------------ */	// 下面是 PWR 寄存器的位掩码，用于先清零某些位再写入新的值

/* CR register bit mask */	// 控制寄存器 CR 的位掩码宏，用来保留其他位、只清掉要改的位
#define CR_DS_MASK               ((uint32_t)0xFFFFFFFC)	// 掩码把最低两位清零，即清掉 PDDS 与 LPDS，用于重新选择低功耗模式
#define CR_PLS_MASK              ((uint32_t)0xFFFFFF1F)	// 掩码把第五到第七位清零，即清掉 PLS 电压检测阈值选择位


/**
  * @}
  */

/** @defgroup PWR_Private_Macros  【译】私有宏分组：本文件没有定义函数式宏，所以这个分组下面是空的
  * @{
  */

/**
  * @}
  */

/** @defgroup PWR_Private_Variables  【译】私有变量分组：本文件不需要静态变量，所以这个分组下面是空的
  * @{
  */

/**
  * @}
  */

/** @defgroup PWR_Private_FunctionPrototypes  【译】私有函数原型分组：本文件函数全部对外开放，所以这里是空的
  * @{
  */

/**
  * @}
  */

/** @defgroup PWR_Private_Functions  【译】私有函数分组：下面开始写电源控制模块各个函数的具体实现
  * @{
  */

/**
  * @brief  Deinitializes the PWR peripheral registers to their default reset values.  【译】函数说明：把 PWR 外设的寄存器恢复为复位后的默认值，即反初始化
  * @param  None  【译】参数：无，本函数不需要调用者传入任何参数
  * @retval None  【译】返回值：无，函数执行完不返回任何结果
  */
void PWR_DeInit(void)	// 函数 PWR_DeInit，无参数无返回值，调用后 PWR 寄存器回到默认状态
{
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_PWR, ENABLE);	// 先对 APB1 总线上的 PWR 外设施加复位，使它的寄存器全部回到默认值
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_PWR, DISABLE);	// 再撤销复位让 PWR 外设恢复正常，一开一关两步合起来就完成反初始化
}

/**  【译】函数说明：打开或关闭对实时时钟 RTC 与备份寄存器 BKP 的访问权限
  * @brief  Enables or disables access to the RTC and backup registers.
  * @param  NewState: new state of the access to the RTC and backup registers.  【译】参数 NewState 表示新的访问状态，决定允许还是禁止访问备份区域
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 打开访问或 DISABLE 关闭访问这两种值
  * @retval None  【译】返回值：无，本函数执行后不返回任何结果
  */
void PWR_BackupAccessCmd(FunctionalState NewState)	// 函数 PWR_BackupAccessCmd 开关备份区访问，入口参数是使能状态
{
  /* Check the parameters */	// 下面做参数合法性检查，确认传入的是使能状态类型而不会乱填
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用宏检查参数是否属于使能状态类型，不合法时由参数合法性检查报错
  *(__IO uint32_t *) CR_DBP_BB = (uint32_t)NewState;	// 向 DBP 位的别名地址写使能值，置一即允许访问 RTC 与备份寄存器
}

/**  【译】函数说明：打开或关闭可编程电压检测器 PVD，它用于监视供电电压
  * @brief  Enables or disables the Power Voltage Detector(PVD).
  * @param  NewState: new state of the PVD.  【译】参数 NewState 表示电压检测器的新状态，即打开还是关闭该检测器
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 打开检测或 DISABLE 关闭检测这两种值
  * @retval None  【译】返回值：无，本函数执行后不返回任何结果
  */
void PWR_PVDCmd(FunctionalState NewState)	// 函数 PWR_PVDCmd 用来开关电压检测器，入口参数是使能状态
{
  /* Check the parameters */	// 下面检查参数是否合法，防止传入使能与禁止以外的其他数值
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用参数合法性检查确认 NewState 是使能状态类型，否则给出提示
  *(__IO uint32_t *) CR_PVDE_BB = (uint32_t)NewState;	// 向 PVDE 位的别名地址写值，置一即启动电压检测器开始监视电源
}

/**  【译】函数说明：设置电压检测器 PVD 的检测门限电压，低于门限就报警
  * @brief  Configures the voltage threshold detected by the Power Voltage Detector(PVD).  【译】参数 PWR_PVDLevel 指定检测门限，取值决定在哪个电压上触发报警
  * @param  PWR_PVDLevel: specifies the PVD detection level  【译】该参数只能取下面列出的八个门限值之一，分别对应不同检测电压
  *   This parameter can be one of the following values:
  *     @arg PWR_PVDLevel_2V2: PVD detection level set to 2.2V  【译】可选值 PWR_PVDLevel_2V2 表示门限设为 2.2 伏，电压低于它就报警
  *     @arg PWR_PVDLevel_2V3: PVD detection level set to 2.3V  【译】可选值 PWR_PVDLevel_2V3 表示门限设为 2.3 伏，用于更早发现掉电
  *     @arg PWR_PVDLevel_2V4: PVD detection level set to 2.4V  【译】可选值 PWR_PVDLevel_2V4 表示门限设为 2.4 伏，属常用低压检测档
  *     @arg PWR_PVDLevel_2V5: PVD detection level set to 2.5V  【译】可选值 PWR_PVDLevel_2V5 表示门限设为 2.5 伏，适合三伏系统预警
  *     @arg PWR_PVDLevel_2V6: PVD detection level set to 2.6V  【译】可选值 PWR_PVDLevel_2V6 表示门限设为 2.6 伏，留出更多余量给程序
  *     @arg PWR_PVDLevel_2V7: PVD detection level set to 2.7V  【译】可选值 PWR_PVDLevel_2V7 表示门限设为 2.7 伏，提前提醒电源不足
  *     @arg PWR_PVDLevel_2V8: PVD detection level set to 2.8V  【译】可选值 PWR_PVDLevel_2V8 表示门限设为 2.8 伏，用于电源裕量小的场合
  *     @arg PWR_PVDLevel_2V9: PVD detection level set to 2.9V  【译】可选值 PWR_PVDLevel_2V9 表示门限设为 2.9 伏，是最高的检测门限
  * @retval None  【译】返回值：无，本函数执行后不返回任何结果
  */
void PWR_PVDLevelConfig(uint32_t PWR_PVDLevel)	// 函数 PWR_PVDLevelConfig 设置电压检测门限，入口参数是门限档位
{
  uint32_t tmpreg = 0;	// 定义临时变量 tmpreg 并清零，用来先暂存寄存器值再修改某几位
  /* Check the parameters */	// 下面检查门限参数是否属于允许的八个取值之一
  assert_param(IS_PWR_PVD_LEVEL(PWR_PVDLevel));	// 用参数合法性检查确认门限值合法，非法值会被检查宏当场拦截
  tmpreg = PWR->CR;	// 先读出控制寄存器 CR 的当前值，避免改动其他位的原有配置
  /* Clear PLS[7:5] bits */	// 注释说明：下面要把 PLS 这三个位也就是第七到第五位清零
  tmpreg &= CR_PLS_MASK;	// 用掩码清零 PLS 位，为写入新的门限选择编码腾出位置
  /* Set PLS[7:5] bits according to PWR_PVDLevel value */	// 注释说明：接着按参数值把 PLS 三个位设成对应的编码
  tmpreg |= PWR_PVDLevel;	// 把门限值按位或进临时变量，新的门限编码就写进了 PLS 位
  /* Store the new value */	// 注释说明：最后把改好的值写回寄存器，配置才真正生效
  PWR->CR = tmpreg;	// 把临时变量写回控制寄存器 CR，完成门限电压的最终配置
}

/**  【译】函数说明：打开或关闭唤醒引脚功能，该引脚可把芯片从待机中唤醒
  * @brief  Enables or disables the WakeUp Pin functionality.
  * @param  NewState: new state of the WakeUp Pin functionality.  【译】参数 NewState 表示唤醒引脚功能的新状态，即是否启用这个引脚
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 启用或 DISABLE 禁用这两种值
  * @retval None  【译】返回值：无，本函数执行后不返回任何结果
  */
void PWR_WakeUpPinCmd(FunctionalState NewState)	// 函数 PWR_WakeUpPinCmd 用来开关唤醒引脚，入口参数是使能状态
{
  /* Check the parameters */	// 下面做参数合法性检查，确认传入的是使能或禁止状态
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用参数合法性检查确认 NewState 合法，防止误传其他数值造成误动作
  *(__IO uint32_t *) CSR_EWUP_BB = (uint32_t)NewState;	// 向 EWUP 位别名地址写值，置一即把 PA0 引脚设置为唤醒引脚
}

/**  【译】函数说明：让芯片进入停止模式，此时主时钟停振、功耗非常低
  * @brief  Enters STOP mode.
  * @param  PWR_Regulator: specifies the regulator state in STOP mode.  【译】参数 PWR_Regulator 指定停止模式下内部调压器的状态
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一，分别对应调压器正常与低功耗
  *     @arg PWR_Regulator_ON: STOP mode with regulator ON  【译】可选值 PWR_Regulator_ON 表示停止时调压器保持开启，唤醒更快
  *     @arg PWR_Regulator_LowPower: STOP mode with regulator in low power mode  【译】可选值 PWR_Regulator_LowPower 表示调压器低功耗运行，省电但唤醒慢
  * @param  PWR_STOPEntry: specifies if STOP mode in entered with WFI or WFE instruction.  【译】参数 PWR_STOPEntry 指定用哪条指令进入停止模式，即等待中断还是事件
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一，它决定进入停止模式所用的指令
  *     @arg PWR_STOPEntry_WFI: enter STOP mode with WFI instruction  【译】可选值 PWR_STOPEntry_WFI 表示用等待中断指令进入停止模式
  *     @arg PWR_STOPEntry_WFE: enter STOP mode with WFE instruction  【译】可选值 PWR_STOPEntry_WFE 表示用等待事件指令进入停止模式
  * @retval None  【译】返回值：无，本函数执行后不返回任何结果
  */
void PWR_EnterSTOPMode(uint32_t PWR_Regulator, uint8_t PWR_STOPEntry)	// 函数 PWR_EnterSTOPMode 进入停止模式，两参数是调压器状态与进入指令
{
  uint32_t tmpreg = 0;	// 定义临时变量并清零，用来读取并修改控制寄存器的内容
  /* Check the parameters */
  assert_param(IS_PWR_REGULATOR(PWR_Regulator));	// 下面检查调压器参数是否属于允许的两个取值之一
  assert_param(IS_PWR_STOP_ENTRY(PWR_STOPEntry));	// 再检查进入方式参数是否为等待中断或等待事件这两种之一
  
  /* Select the regulator state in STOP mode ---------------------------------*/	// 注释说明：下面开始设置停止模式下的调压器状态
  tmpreg = PWR->CR;	// 先读出控制寄存器 CR 的当前值，保留其他位的原有配置
  /* Clear PDDS and LPDS bits */	// 注释说明：先清掉 PDDS 与 LPDS 两位，确定进入停止而不是待机
  tmpreg &= CR_DS_MASK;	// 用掩码清零最低两位即 PDDS 与 LPDS，为写入新值腾出位置
  /* Set LPDS bit according to PWR_Regulator value */	// 注释说明：按参数值设置 LPDS 位，决定调压器是否进入低功耗
  tmpreg |= PWR_Regulator;	// 把调压器参数或进临时变量，LPDS 位就按调用者的要求配置好
  /* Store the new value */	// 注释说明：把改好的值写回寄存器，低功耗配置才真正生效
  PWR->CR = tmpreg;	// 写回控制寄存器 CR，停止模式下的调压器状态设置完成
  /* Set SLEEPDEEP bit of Cortex System Control Register */	// 注释说明：接着置位内核系统控制寄存器的深度睡眠标志位
  SCB->SCR |= SCB_SCR_SLEEPDEEP;	// 置位该标志让内核休眠时进入深度睡眠，也就是进入停止模式
  
  /* Select STOP mode entry --------------------------------------------------*/	// 下面根据参数选择进入停止模式的指令，两种方式最终效果相近
  if(PWR_STOPEntry == PWR_STOPEntry_WFI)	// 判断参数是否为等待中断方式，是则执行下面的等待中断指令
  {   
    /* Request Wait For Interrupt */	// 注释说明：下面执行等待中断指令，芯片停在此处直到中断到来
    __WFI();	// 执行等待中断指令进入停止模式，被中断唤醒后从这一句后面继续
  }
  else	// 否则说明参数是等待事件方式，于是走下面等待事件的分支
  {
    /* Request Wait For Event */	// 注释说明：下面执行等待事件指令，等事件到来后再往下走
    __WFE();	// 执行等待事件指令进入停止模式，事件寄存器置位即可把芯片唤醒
  }
  
  /* Reset SLEEPDEEP bit of Cortex System Control Register */	// 注释说明：醒来后要清掉深度睡眠标志位，恢复内核原来的睡眠设置
  SCB->SCR &= (uint32_t)~((uint32_t)SCB_SCR_SLEEPDEEP);	// 清零深度睡眠标志位，避免下一次普通休眠也误入停止模式
}

/**
  * @brief  Enters STANDBY mode.  【译】函数说明：让芯片进入待机模式，这是功耗最低几乎全部断电的模式
  * @param  None  【译】参数：无，进入待机模式不需要任何参数
  * @retval None  【译】返回值：无，本函数执行后不返回任何结果
  */
void PWR_EnterSTANDBYMode(void)	// 函数 PWR_EnterSTANDBYMode 无参数，调用后芯片直接进入待机模式
{
  /* Clear Wake-up flag */	// 注释说明：先清掉唤醒标志，保证之后判断的唤醒来源是新的
  PWR->CR |= PWR_CR_CWUF;	// 置位清零唤醒标志位，这样唤醒发生后才能看到新的唤醒事件
  /* Select STANDBY mode */	// 注释说明：下面置位 PDDS 位，选择进入待机而不是停止模式
  PWR->CR |= PWR_CR_PDDS;	// 置位 PDDS 位，告诉电源控制要进入深度掉电的待机模式
  /* Set SLEEPDEEP bit of Cortex System Control Register */	// 注释说明：同样要置位内核的深度睡眠位，芯片才会真正深度休眠
  SCB->SCR |= SCB_SCR_SLEEPDEEP;	// 置位深度睡眠标志位，内核休眠时就按待机模式来处理
/* This option is used to ensure that store operations are completed */	// 注释说明：这段用于保证之前的写操作全部完成，防止配置未生效就休眠
#if defined ( __CC_ARM   )	// 条件编译：只有当编译器是 ARM 公司的编译器时才编译下面这一句
  __force_stores();	// 强制把挂起的写操作立即写下去，确保寄存器配置真正生效
#endif	// 条件编译结束，换用其他编译器时这一句被跳过
  /* Request Wait For Interrupt */	// 注释说明：下面执行等待中断指令，芯片随即进入待机模式
  __WFI();	// 执行等待中断指令进入待机，唤醒后相当于复位，程序从头开始运行
}

/**  【译】函数说明：检查指定的电源控制标志位是否置位，即事件有没有发生
  * @brief  Checks whether the specified PWR flag is set or not.
  * @param  PWR_FLAG: specifies the flag to check.  【译】参数 PWR_FLAG 指定要查询的标志位，用宏来选择具体哪一位
  *   This parameter can be one of the following values:  【译】该参数只能取下面三个标志之一，分别对应唤醒、待机与电压检测
  *     @arg PWR_FLAG_WU: Wake Up flag  【译】可选值 PWR_FLAG_WU 表示唤醒标志，用于判断芯片是否被唤醒过
  *     @arg PWR_FLAG_SB: StandBy flag  【译】可选值 PWR_FLAG_SB 表示待机标志，用于判断上次是否从待机唤醒
  *     @arg PWR_FLAG_PVDO: PVD Output  【译】可选值 PWR_FLAG_PVDO 表示电压检测输出标志，反映电压是否偏低
  * @retval The new state of PWR_FLAG (SET or RESET).  【译】返回值：该标志的新状态，置位时返回 SET，复位时返回 RESET
  */
FlagStatus PWR_GetFlagStatus(uint32_t PWR_FLAG)	// 函数 PWR_GetFlagStatus 查询标志状态，返回置位或复位两种结果
{
  FlagStatus bitstatus = RESET;	// 定义标志状态变量并先设为复位，作为没有置位时的默认返回值
  /* Check the parameters */	// 下面做参数合法性检查，确认传入的是允许查询的标志位
  assert_param(IS_PWR_GET_FLAG(PWR_FLAG));	// 用参数合法性检查确认标志参数合法，防止一次同时查询多个位
  
  if ((PWR->CSR & PWR_FLAG) != (uint32_t)RESET)	// 读控制状态寄存器并与标志掩码相与，结果非零就说明该标志已置位
  {
    bitstatus = SET;	// 标志位确实被置一，把状态变量改成置位，准备作为结果返回
  }
  else	// 否则说明对应标志位为零，表示该事件目前还没有发生
  {
    bitstatus = RESET;	// 标志位为零，状态变量保持复位值，表示事件尚未发生
  }
  /* Return the flag status */	// 注释说明：下面把查询得到的结果返回给调用者
  return bitstatus;	// 返回标志状态，调用者用条件判断就能知道事件是否已经发生
}

/**
  * @brief  Clears the PWR's pending flags.  【译】函数说明：清除电源控制中已挂起的标志位，为下一次判断做准备
  * @param  PWR_FLAG: specifies the flag to clear.  【译】参数 PWR_FLAG 指定要清除的标志位，用宏来选择具体哪一位
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个标志之一，即唤醒标志或待机标志
  *     @arg PWR_FLAG_WU: Wake Up flag  【译】可选值 PWR_FLAG_WU 表示清除唤醒标志，清掉后不再提示曾被唤醒
  *     @arg PWR_FLAG_SB: StandBy flag  【译】可选值 PWR_FLAG_SB 表示清除待机标志，为下次待机唤醒判断做准备
  * @retval None  【译】返回值：无，本函数只清标志，不返回任何结果
  */
void PWR_ClearFlag(uint32_t PWR_FLAG)	// 函数 PWR_ClearFlag 清除指定标志，入口参数是要清除的标志掩码
{
  /* Check the parameters */	// 下面检查参数，确认只清除允许处理的那两个标志
  assert_param(IS_PWR_CLEAR_FLAG(PWR_FLAG));	// 用参数合法性检查确认标志合法，避免误清其他状态位
         
  PWR->CR |=  PWR_FLAG << 2;	// 把标志掩码左移两位写入 CR，对应清标志位，写一即清除该标志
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

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束，这里是 ST 公司的版权声明，表示本文件到此为止
