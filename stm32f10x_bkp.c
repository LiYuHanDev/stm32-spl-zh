/**  【译】文件头说明注释块开始，后面依次列出文件名、作者、版本与日期
  ******************************************************************************  【译】装饰用的星号分隔线，只起排版作用，不参与程序编译
  * @file    stm32f10x_bkp.c  【译】@file 标签：本文件名为 stm32f10x_bkp.c，即 BKP 备份寄存器驱动源文件
  * @author  MCD Application Team  【译】@author 标签：作者为 MCD 应用团队，也就是 ST 官方固件库编写组
  * @version V3.5.0  【译】@version 标签：版本号为 V3.5.0，即标准外设库第三点五版
  * @date    11-March-2011  【译】@date 标签：表示发布或最后修改日期，本文件为 2011 年 3 月 11 日
  * @brief   This file provides all the BKP firmware functions.  【译】@brief 标签：本文件提供操作 BKP 备份寄存器所需的全部函数
  ******************************************************************************  【译】文件头信息与正文之间的星号分隔线，仅用于排版美化
  * @attention  【译】@attention 标签：注意事项，下面跟随法律免责条款段落
  *  【译】注释块内的空星号行，用于分隔排版，没有实际代码含义
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */	// 文件头注释块到此结束，成对的注释符号保证语法正确

/* Includes ------------------------------------------------------------------*/	// 包含文件分组标题，下面列出本文件所依赖的头文件
#include "stm32f10x_bkp.h"	// 引用 BKP 头文件，其中定义了备份寄存器结构与相关宏
#include "stm32f10x_rcc.h"	// 引用 RCC 头文件，因为备份域复位要用复位与时钟控制函数

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标签，把本文件归入 STM32F10x 标准外设驱动大类
  * @{  【译】左花括号标签，表示该文档分组的内容从这一行开始
  */	// 该一级文档分组的注释块结束，后面开始 BKP 模块分组

/** @defgroup BKP  【译】@defgroup 标签：定义一个名为 BKP 的驱动模块文档分组
  * @brief BKP driver modules  【译】@brief 标签：说明本分组就是 BKP 备份寄存器驱动模块
  * @{  【译】左花括号标签，表示 BKP 驱动模块分组内容开始
  */	// BKP 驱动模块分组的说明注释到此结束，下面开始下一个分组

/** @defgroup BKP_Private_TypesDefinitions  【译】@defgroup 标签：定义私有类型定义分组，本文件实际没有私有类型
  * @{  【译】左花括号标签，私有类型分组内容开始
  */	// 私有类型分组注释块结束，本文件没有自定义类型

/**  【译】私有类型分组结尾的空注释开头，与其后的结束符配对
  * @}  【译】右花括号标签，表示该文档分组到此闭合
  */	// 空分组的注释块结束，下面进入私有宏定义分组

/** @defgroup BKP_Private_Defines  【译】@defgroup 标签：定义私有宏分组，存放寄存器位地址常量
  * @{  【译】左花括号标签，私有宏定义分组内容开始
  */	// 私有宏分组注释块结束，下面开始写宏定义

/* ------------ BKP registers bit address in the alias region --------------- */	// 分隔说明行，提示下面定义 BKP 寄存器在别名区的位地址
#define BKP_OFFSET        (BKP_BASE - PERIPH_BASE)	// 用 #define 计算 BKP 外设相对外设基址的偏移量，供算别名地址使用

/* --- CR Register ----*/	// 分隔说明行，提示下面是控制寄存器 CR 的相关定义

/* Alias word address of TPAL bit */	// 说明行：下面给出 TPAL 位在别名区的字地址计算宏
#define CR_OFFSET         (BKP_OFFSET + 0x30)	// 用 #define 定义 CR 寄存器的偏移地址，等于 BKP 偏移加 0x30
#define TPAL_BitNumber    0x01	// 用 #define 定义 TPAL 位在控制寄存器中的位编号为第 1 位
#define CR_TPAL_BB        (PERIPH_BB_BASE + (CR_OFFSET * 32) + (TPAL_BitNumber * 4))	// 用 #define 计算 TPAL 位的别名地址，算法是别名区基址加偏移乘三十二再加位号乘四

/* Alias word address of TPE bit */	// 说明行：下面给出 TPE 位在别名区的字地址计算宏
#define TPE_BitNumber     0x00	// 用 #define 定义 TPE 位在控制寄存器中的位编号为第 0 位
#define CR_TPE_BB         (PERIPH_BB_BASE + (CR_OFFSET * 32) + (TPE_BitNumber * 4))	// 用 #define 计算 TPE 位的别名地址，用别名区基址加偏移换算得到

/* --- CSR Register ---*/	// 分隔说明行，提示下面是状态寄存器 CSR 的相关定义

/* Alias word address of TPIE bit */	// 说明行：下面给出 TPIE 位在别名区的字地址计算宏
#define CSR_OFFSET        (BKP_OFFSET + 0x34)	// 用 #define 定义 CSR 寄存器的偏移地址，等于 BKP 偏移加 0x34
#define TPIE_BitNumber    0x02	// 用 #define 定义 TPIE 位在状态寄存器中的位编号为第 2 位
#define CSR_TPIE_BB       (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TPIE_BitNumber * 4))	// 用 #define 计算 TPIE 位的别名地址，便于按位直接读写该位

/* Alias word address of TIF bit */	// 说明行：下面给出 TIF 位在别名区的字地址计算宏
#define TIF_BitNumber     0x09	// 用 #define 定义 TIF 位在状态寄存器中的位编号为第 9 位
#define CSR_TIF_BB        (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TIF_BitNumber * 4))	// 用 #define 计算 TIF 位的别名地址，用于读取篡改中断标志

/* Alias word address of TEF bit */	// 说明行：下面给出 TEF 位在别名区的字地址计算宏
#define TEF_BitNumber     0x08	// 用 #define 定义 TEF 位在状态寄存器中的位编号为第 8 位
#define CSR_TEF_BB        (PERIPH_BB_BASE + (CSR_OFFSET * 32) + (TEF_BitNumber * 4))	// 用 #define 计算 TEF 位的别名地址，用于读取篡改事件标志

/* ---------------------- BKP registers bit mask ------------------------ */	// 分隔说明行，提示下面定义 BKP 寄存器读改写时使用的位掩码

/* RTCCR register bit mask */	// 说明行：下面两个宏是 RTC 时钟控制寄存器要用的位掩码
#define RTCCR_CAL_MASK    ((uint16_t)0xFF80)	// 用 #define 定义校准值掩码，保留高九位并清除低七位校准位域
#define RTCCR_MASK        ((uint16_t)0xFC7F)	// 用 #define 定义输出源掩码，用于清除 CCO 与 ASOE、ASOS 所占的位域

/**  【译】位掩码分组结尾的空注释开始，与下一行的结束符配对
  * @}  【译】右花括号标签，表示私有宏定义分组到此闭合
  */	// 私有宏分组注释块结束，后面是私有宏函数分组


/** @defgroup BKP_Private_Macros  【译】@defgroup 标签：定义私有宏函数分组，本文件暂无此类函数
  * @{  【译】左花括号标签，私有宏函数分组内容开始
  */	// 私有宏函数分组注释块结束，下面进入下一个分组

/**  【译】私有宏函数分组结尾空注释的开始，用于保持文档结构统一
  * @}  【译】右花括号标签，闭合私有宏函数这一文档分组
  */	// 空分组注释结束，下面进入私有变量分组

/** @defgroup BKP_Private_Variables  【译】@defgroup 标签：定义私有变量分组，本文件没有私有全局变量
  * @{  【译】左花括号标签，私有变量分组内容开始
  */	// 私有变量分组注释块结束，本文件不定义全局变量

/**  【译】私有变量分组结尾的空注释开始，仅为文档结构完整而保留
  * @}  【译】右花括号标签，闭合私有变量这一文档分组
  */	// 空分组注释结束，下面进入私有函数声明分组

/** @defgroup BKP_Private_FunctionPrototypes  【译】@defgroup 标签：定义私有函数声明分组，本文件无内部函数
  * @{  【译】左花括号标签，私有函数声明分组内容开始
  */	// 私有函数声明分组注释块结束，本文件没有内部函数

/**  【译】私有函数声明分组结尾空注释的开始，保持与其他分组一致
  * @}  【译】右花括号标签，闭合私有函数声明这一文档分组
  */	// 空分组注释结束，下面进入真正的私有函数实现分组

/** @defgroup BKP_Private_Functions  【译】@defgroup 标签：定义私有函数分组，存放本文件各函数的实现
  * @{  【译】左花括号标签，私有函数实现分组内容开始
  */	// 私有函数分组注释块结束，下面开始逐个函数编写

/**  【译】函数说明注释块开始，介绍反初始化函数的功能与参数
  * @brief  Deinitializes the BKP peripheral registers to their default reset values.  【译】@brief 标签：把 BKP 备份寄存器恢复为复位后的默认值
  * @param  None  【译】@param 标签：无参数，本函数不需要任何输入参数
  * @retval None  【译】@retval 标签：无返回值，函数只做寄存器复位
  */	// 函数说明注释块结束，紧接着就是函数的定义部分
void BKP_DeInit(void)	// 定义反初始化函数，用于把备份寄存器恢复默认状态
{	// 函数体左花括号，表示函数实现从这里开始
  RCC_BackupResetCmd(ENABLE);	// 使能备份域复位命令，先让整个备份域进入复位状态
  RCC_BackupResetCmd(DISABLE);	// 撤销备份域复位，寄存器复位后停在默认值上
}	// 函数体右花括号，反初始化函数实现到此结束

/**  【译】函数说明注释块开始，介绍篡改引脚有效电平配置函数
  * @brief  Configures the Tamper Pin active level.  【译】@brief 标签：配置篡改引脚 Tamper 的有效电平是高还是低
  * @param  BKP_TamperPinLevel: specifies the Tamper Pin active level.  【译】@param 标签：BKP_TamperPinLevel 参数指定篡改引脚的有效电平
  *   This parameter can be one of the following values:  【译】说明该参数只能从下面列出的取值中选择一个
  *     @arg BKP_TamperPinLevel_High: Tamper pin active on high level  【译】@arg 标签：该取值代表高电平有效，即引脚出现高电平时触发篡改
  *     @arg BKP_TamperPinLevel_Low: Tamper pin active on low level  【译】@arg 标签：该取值代表低电平有效，即引脚被拉低时判定为篡改
  * @retval None  【译】@retval 标签：无返回值，本函数不返回任何结果
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_TamperPinLevelConfig(uint16_t BKP_TamperPinLevel)	// 定义篡改引脚电平配置函数，参数为选定的有效电平
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  /* Check the parameters */	// 参数合法性检查，确认传入的电平值在允许范围内
  assert_param(IS_BKP_TAMPER_PIN_LEVEL(BKP_TamperPinLevel));	// 调用参数合法性检查宏，断言参数只能是高或低两种取值
  *(__IO uint32_t *) CR_TPAL_BB = BKP_TamperPinLevel;	// 通过别名地址直接写 TPAL 位，一步完成该位的清零或置位
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍篡改引脚使能函数
  * @brief  Enables or disables the Tamper Pin activation.  【译】@brief 标签：使能或关闭篡改引脚的检测功能
  * @param  NewState: new state of the Tamper Pin activation.  【译】@param 标签：NewState 参数指定篡改引脚功能的新状态值
  *   This parameter can be: ENABLE or DISABLE.  【译】说明该参数只能取使能或关闭两个值之一
  * @retval None  【译】@retval 标签：无返回值，调用后不需要检查结果
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_TamperPinCmd(FunctionalState NewState)	// 定义篡改引脚使能函数，参数是功能状态枚举值
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  /* Check the parameters */	// 参数合法性检查，确认状态值只能是使能或关闭
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查宏，断言状态参数合法
  *(__IO uint32_t *) CR_TPE_BB = (uint32_t)NewState;	// 通过别名地址写 TPE 位，按新状态打开或关闭篡改检测
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍篡改引脚中断使能函数
  * @brief  Enables or disables the Tamper Pin Interrupt.  【译】@brief 标签：使能或关闭篡改引脚产生的中断
  * @param  NewState: new state of the Tamper Pin Interrupt.  【译】@param 标签：NewState 参数指定篡改中断的新状态值
  *   This parameter can be: ENABLE or DISABLE.  【译】说明该参数只能取使能或关闭两个值之一
  * @retval None  【译】@retval 标签：无返回值，本函数只改寄存器位
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_ITConfig(FunctionalState NewState)	// 定义篡改引脚中断配置函数，参数为中断状态
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  /* Check the parameters */	// 参数合法性检查，确认中断状态参数取值合法
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查宏，断言状态参数只能是使能或关闭
  *(__IO uint32_t *) CSR_TPIE_BB = (uint32_t)NewState;	// 通过别名地址写 TPIE 位，控制篡改中断的打开与关闭
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍 RTC 输出源选择函数
  * @brief  Select the RTC output source to output on the Tamper pin.  【译】@brief 标签：选择让哪一路 RTC 信号从篡改引脚输出
  * @param  BKP_RTCOutputSource: specifies the RTC output source.  【译】@param 标签：BKP_RTCOutputSource 参数指定从篡改引脚输出的信号来源
  *   This parameter can be one of the following values:  【译】说明该参数只能从下面列出的四种取值中选择一个
  *     @arg BKP_RTCOutputSource_None: no RTC output on the Tamper pin.  【译】@arg 标签：参数取该值时表示篡改引脚不输出任何信号
  *     @arg BKP_RTCOutputSource_CalibClock: output the RTC clock with frequency  【译】@arg 标签：该取值表示在引脚上输出六十四分频的 RTC 时钟
  *                                          divided by 64 on the Tamper pin.  【译】接着上一行说明，分频后的时钟常用于校准外部计时器
  *     @arg BKP_RTCOutputSource_Alarm: output the RTC Alarm pulse signal on  【译】@arg 标签：该取值表示在引脚上输出 RTC 闹钟脉冲信号
  *                                     the Tamper pin.  【译】接着上一行说明，闹钟脉冲会出现在篡改引脚上
  *     @arg BKP_RTCOutputSource_Second: output the RTC Second pulse signal on  【译】@arg 标签：该取值表示在引脚上输出 RTC 秒脉冲信号
  *                                      the Tamper pin.  【译】接着上一行说明，秒脉冲每秒出现一次，便于示波器观测
  * @retval None  【译】@retval 标签：无返回值，配置结果直接写入寄存器
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_RTCOutputConfig(uint16_t BKP_RTCOutputSource)	// 定义 RTC 输出配置函数，参数为选定的输出源
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  uint16_t tmpreg = 0;	// 定义临时变量并清零，用来暂存寄存器当前内容
  /* Check the parameters */	// 参数合法性检查，确认输出源取值在允许范围内
  assert_param(IS_BKP_RTC_OUTPUT_SOURCE(BKP_RTCOutputSource));	// 调用参数合法性检查宏，断言输出源参数合法
  tmpreg = BKP->RTCCR;	// 先读出 RTC 时钟控制寄存器的当前值到临时变量
  /* Clear CCO, ASOE and ASOS bits */	// 说明注释：准备清除输出源相关的 CCO 与 ASOE、ASOS 三个位域
  tmpreg &= RTCCR_MASK;	// 用掩码与运算清零上述位域，其他位保持不变
  
  /* Set CCO, ASOE and ASOS bits according to BKP_RTCOutputSource value */	// 说明注释：按传入的输出源取值设置对应的位
  tmpreg |= BKP_RTCOutputSource;	// 把输出源取值按位或进临时变量，写入目标位域
  /* Store the new value */	// 说明注释：准备把修改后的新值写回寄存器
  BKP->RTCCR = tmpreg;	// 把修改后的临时变量写回 RTC 时钟控制寄存器生效
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍 RTC 时钟校准值设置函数
  * @brief  Sets RTC Clock Calibration value.  【译】@brief 标签：设置 RTC 实时时钟走时快慢的校准值
  * @param  CalibrationValue: specifies the RTC Clock Calibration value.  【译】@param 标签：CalibrationValue 参数指定要写入寄存器的校准数值
  *   This parameter must be a number between 0 and 0x7F.  【译】说明校准值必须落在 0 到 0x7F 这个范围内
  * @retval None  【译】@retval 标签：无返回值，校准值写入后立即生效
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_SetRTCCalibrationValue(uint8_t CalibrationValue)	// 定义校准值设置函数，参数为八位无符号校准值
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  uint16_t tmpreg = 0;	// 定义临时变量并清零，用于暂存寄存器内容
  /* Check the parameters */	// 参数合法性检查，确认校准值没有超出七位范围
  assert_param(IS_BKP_CALIBRATION_VALUE(CalibrationValue));	// 调用参数合法性检查宏，断言校准值参数合法
  tmpreg = BKP->RTCCR;	// 先读出 RTC 时钟控制寄存器中的当前值备用
  /* Clear CAL[6:0] bits */	// 说明注释：准备清除低七位的校准位域
  tmpreg &= RTCCR_CAL_MASK;	// 用掩码清零校准位，保留高九位原有配置
  /* Set CAL[6:0] bits according to CalibrationValue value */	// 说明注释：按校准值参数设置对应的位
  tmpreg |= CalibrationValue;	// 把校准值按位或进临时变量，写入校准位域
  /* Store the new value */	// 说明注释：准备把修改后的新值写回寄存器
  BKP->RTCCR = tmpreg;	// 写回 RTC 时钟控制寄存器，使校准值立即生效
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍备份寄存器写数据函数
  * @brief  Writes user data to the specified Data Backup Register.  【译】@brief 标签：把用户数据写入指定的数据备份寄存器
  * @param  BKP_DR: specifies the Data Backup Register.  【译】@param 标签：BKP_DR 参数指定要写入的数据备份寄存器编号
  *   This parameter can be BKP_DRx where x:[1, 42]  【译】说明编号取值可以是 BKP_DRx，其中 x 的范围是一到四十二
  * @param  Data: data to write  【译】@param 标签：Data 参数是要写入备份寄存器的数据内容
  * @retval None  【译】@retval 标签：无返回值，数据直接写入备份寄存器
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_WriteBackupRegister(uint16_t BKP_DR, uint16_t Data)	// 定义写备份寄存器函数，参数为寄存器编号和数据
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  __IO uint32_t tmp = 0;	// 定义临时变量并清零，用来计算目标寄存器地址

  /* Check the parameters */	// 参数合法性检查，确认寄存器编号在允许范围内
  assert_param(IS_BKP_DR(BKP_DR));	// 调用参数合法性检查宏，断言寄存器编号合法

  tmp = (uint32_t)BKP_BASE;	// 把 BKP 外设基址取出并保存到临时变量中
  tmp += BKP_DR;	// 加上寄存器相对偏移，得到目标寄存器的实际地址

  *(__IO uint32_t *) tmp = Data;	// 按计算出的地址转成指针并写入数据，完成一次写操作
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍备份寄存器读数据函数
  * @brief  Reads data from the specified Data Backup Register.  【译】@brief 标签：从指定的数据备份寄存器中读出数据
  * @param  BKP_DR: specifies the Data Backup Register.  【译】@param 标签：BKP_DR 参数指定要读取的数据备份寄存器编号
  *   This parameter can be BKP_DRx where x:[1, 42]  【译】说明编号取值可以是 BKP_DRx，其中 x 的范围是一到四十二
  * @retval The content of the specified Data Backup Register  【译】@retval 标签：返回指定数据备份寄存器中保存的内容
  */	// 函数说明注释块结束，下面紧接着函数定义
uint16_t BKP_ReadBackupRegister(uint16_t BKP_DR)	// 定义读备份寄存器函数，返回值为十六位无符号数
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  __IO uint32_t tmp = 0;	// 定义临时变量并清零，用于计算寄存器地址

  /* Check the parameters */	// 参数合法性检查，确认寄存器编号没有越界
  assert_param(IS_BKP_DR(BKP_DR));	// 调用参数合法性检查宏，断言寄存器编号合法

  tmp = (uint32_t)BKP_BASE;	// 取出 BKP 外设基址，作为地址计算的起点
  tmp += BKP_DR;	// 加上寄存器偏移量，得到要读取的寄存器地址

  return (*(__IO uint16_t *) tmp);	// 按十六位宽度读取该地址内容并作为函数返回值返回
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍篡改事件标志查询函数
  * @brief  Checks whether the Tamper Pin Event flag is set or not.  【译】@brief 标签：检查篡改引脚事件标志是否被置位
  * @param  None  【译】@param 标签：无参数，本函数不需要任何输入
  * @retval The new state of the Tamper Pin Event flag (SET or RESET).  【译】@retval 标签：返回标志的新状态，即置位或复位
  */	// 函数说明注释块结束，下面紧接着函数定义
FlagStatus BKP_GetFlagStatus(void)	// 定义查询篡改事件标志函数，返回标志状态枚举值
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  return (FlagStatus)(*(__IO uint32_t *) CSR_TEF_BB);	// 直接读别名地址得到 TEF 位的值，强转为标志状态返回
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍清除篡改事件标志函数
  * @brief  Clears Tamper Pin Event pending flag.  【译】@brief 标签：清除篡改引脚事件的挂起标志
  * @param  None  【译】@param 标签：无参数，本函数不需要任何输入
  * @retval None  【译】@retval 标签：无返回值，标志由硬件自动清除
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_ClearFlag(void)	// 定义清除篡改事件标志函数，无参数无返回值
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  /* Set CTE bit to clear Tamper Pin Event flag */	// 说明注释：通过置位 CTE 位来清除事件标志
  BKP->CSR |= BKP_CSR_CTE;	// 对状态寄存器按位或上清除位，硬件随即清掉事件标志
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍篡改中断状态查询函数
  * @brief  Checks whether the Tamper Pin Interrupt has occurred or not.  【译】@brief 标签：检查篡改引脚中断是否已经发生
  * @param  None  【译】@param 标签：无参数，本函数不需要任何输入
  * @retval The new state of the Tamper Pin Interrupt (SET or RESET).  【译】@retval 标签：返回中断的新状态，即置位或复位
  */	// 函数说明注释块结束，下面紧接着函数定义
ITStatus BKP_GetITStatus(void)	// 定义查询篡改中断状态函数，返回中断状态枚举
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  return (ITStatus)(*(__IO uint32_t *) CSR_TIF_BB);	// 直接读别名地址得到 TIF 位的值，强转为中断状态返回
}	// 函数体右花括号，本函数实现到此结束

/**  【译】函数说明注释块开始，介绍清除篡改中断挂起位函数
  * @brief  Clears Tamper Pin Interrupt pending bit.  【译】@brief 标签：清除篡改引脚中断所对应的挂起位
  * @param  None  【译】@param 标签：无参数，本函数不需要任何输入
  * @retval None  【译】@retval 标签：无返回值，挂起位由硬件自动清除
  */	// 函数说明注释块结束，下面紧接着函数定义
void BKP_ClearITPendingBit(void)	// 定义清除中断挂起位函数，无参数无返回值
{	// 函数体左花括号开始，函数的具体实现写在下面几行
  /* Set CTI bit to clear Tamper Pin Interrupt pending bit */	// 说明注释：通过置位 CTI 位来清除中断挂起位
  BKP->CSR |= BKP_CSR_CTI;	// 对状态寄存器按位或上清除位，中断挂起标志随之清除
}	// 函数体右花括号，本函数实现到此结束

/**  【译】私有函数分组结尾空注释的开始，表示全部函数已写完
  * @}  【译】右花括号标签，闭合私有函数这一文档分组
  */	// 空注释块结束，准备闭合上一级文档分组

/**  【译】上一级分组的结尾空注释开始，逐层收尾文档结构
  * @}  【译】右花括号标签，闭合 BKP 驱动模块这一分组
  */	// 该层注释块结束，下面再闭合最外层分组

/**  【译】最外层分组的结尾空注释开始，文档结构到这里收尾
  * @}  【译】右花括号标签，闭合 STM32F10x 标准外设驱动大类
  */	// 最外层注释块结束，文件的注释结构全部闭合

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，同时再次声明 ST 公司 2011 年版权
