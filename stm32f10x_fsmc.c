/**
  ******************************************************************************
  * @file    stm32f10x_fsmc.c  【译】文件名标签，说明本文件是 FSMC 外设驱动源码。
  * @author  MCD Application Team  【译】作者标签，本文件由 ST 微控制器应用团队编写维护。
  * @version V3.5.0  【译】版本标签，本驱动属于标准外设库三点五版。
  * @date    11-March-2011  【译】日期标签，说明本文件发布于 2011 年 3 月 11 日。
  * @brief   This file provides all the FSMC firmware functions.  【译】简介标签，本文件提供 FSMC 全部固件库函数。
  ******************************************************************************
  * @attention  【译】注意事项标签，下面跟的是版权与免责条款。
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

/* Includes ------------------------------------------------------------------*/	// 包含头文件说明分隔行，下面是要引用的头文件。
#include "stm32f10x_fsmc.h"	// 引入 FSMC 头文件，取得寄存器结构与函数声明。
#include "stm32f10x_rcc.h"	// 引入 RCC 头文件，因为启用 FSMC 时钟时要调用它。

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标签，把本文件归入标准外设驱动组。
  * @{
  */

/** @defgroup FSMC  【译】定义 FSMC 文档分组，把本模块说明集中在一起。
  * @brief FSMC driver modules  【译】分组简介标签，说明本组是 FSMC 驱动模块。
  * @{
  */ 

/** @defgroup FSMC_Private_TypesDefinitions  【译】私有类型定义分组，本文件中此处没有自定义类型。
  * @{
  */ 
/**
  * @}
  */

/** @defgroup FSMC_Private_Defines  【译】私有宏定义分组，下面是与寄存器有关的位掩码。
  * @{
  */

/* --------------------- FSMC registers bit mask ---------------------------- */	// 寄存器位掩码说明分隔行，下面逐个定义掩码常量。

/* FSMC BCRx Mask */	// BCRx 是存储区控制寄存器，本组是针对它的置位掩码。
#define BCR_MBKEN_Set                       ((uint32_t)0x00000001)	// 存储器使能位置一掩码，写一后才允许访问该存储区。
#define BCR_MBKEN_Reset                     ((uint32_t)0x000FFFFE)	// 清零存储器使能位的掩码，按位与运算后该位变零。
#define BCR_FACCEN_Set                      ((uint32_t)0x00000040)	// 闪存访问使能位置一掩码，只有接 NOR 闪存需要打开。

/* FSMC PCRx Mask */	// PCRx 是 NAND 与 PC 卡控制寄存器，本组是它的掩码。
#define PCR_PBKEN_Set                       ((uint32_t)0x00000004)	// NAND 存储区使能位置一掩码，写一后才可正常访问。
#define PCR_PBKEN_Reset                     ((uint32_t)0x000FFFFB)	// 清零 NAND 使能位的掩码，常用于关闭该存储区。
#define PCR_ECCEN_Set                       ((uint32_t)0x00000040)	// ECC 校验使能位置一掩码，开启后硬件自动算校验码。
#define PCR_ECCEN_Reset                     ((uint32_t)0x000FFFBF)	// 关闭 ECC 校验用的清零掩码，同时保留其他配置位。
#define PCR_MemoryType_NAND                 ((uint32_t)0x00000008)	// 存储器类型选 NAND 的位值，写进控制寄存器才生效。
/**
  * @}
  */

/** @defgroup FSMC_Private_Macros  【译】私有宏函数分组，本文件中该分组内容为空。
  * @{
  */

/**
  * @}
  */

/** @defgroup FSMC_Private_Variables  【译】私有变量分组，本驱动不需要额外的全局变量。
  * @{
  */

/**
  * @}
  */

/** @defgroup FSMC_Private_FunctionPrototypes  【译】私有函数声明分组，本文件没有内部函数原型。
  * @{
  */

/**
  * @}
  */

/** @defgroup FSMC_Private_Functions  【译】私有函数分组，下面开始是各函数的实现代码。
  * @{
  */

/**
  * @brief  Deinitializes the FSMC NOR/SRAM Banks registers to their default  【译】函数简介：把 NOR 与 SRAM 存储区寄存器恢复为复位默认值。
  *         reset values.  【译】续上一行，强调恢复的是芯片复位后的默认值。
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数说明：FSMC_Bank 指定要操作的存储区编号。
  *   This parameter can be one of the following values:  【译】该参数只能取下面列出的四个存储区之一。
  *     @arg FSMC_Bank1_NORSRAM1: FSMC Bank1 NOR/SRAM1  【译】可选值一：存储区一的第一组 NOR 与 SRAM 子区。
  *     @arg FSMC_Bank1_NORSRAM2: FSMC Bank1 NOR/SRAM2  【译】可选值二：存储区一的第二组 NOR 与 SRAM 子区。
  *     @arg FSMC_Bank1_NORSRAM3: FSMC Bank1 NOR/SRAM3  【译】可选值三：存储区一的第三组 NOR 与 SRAM 子区。
  *     @arg FSMC_Bank1_NORSRAM4: FSMC Bank1 NOR/SRAM4  【译】可选值四：存储区一的第四组 NOR 与 SRAM 子区。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_NORSRAMDeInit(uint32_t FSMC_Bank)	// 函数定义：按存储区号反初始化 NOR 与 SRAM 寄存器。
{
  /* Check the parameter */	// 先检查传入的存储区编号是否在允许范围内。
  assert_param(IS_FSMC_NORSRAM_BANK(FSMC_Bank));	// 参数合法性检查，取值不合法时由断言宏报错提示。
  
  /* FSMC_Bank1_NORSRAM1 */	// 注释标出下面分支处理的是存储区一的子区一。
  if(FSMC_Bank == FSMC_Bank1_NORSRAM1)	// 如果选的是第一个子区，就使用单独的一套复位值。
  {
    FSMC_Bank1->BTCR[FSMC_Bank] = 0x000030DB;	// 写控制寄存器复位值，该值与子区一的特性相匹配。
  }
  /* FSMC_Bank1_NORSRAM2,  FSMC_Bank1_NORSRAM3 or FSMC_Bank1_NORSRAM4 */	// 下面这个分支覆盖子区二、子区三、子区四三种情况。
  else	// 其余三个子区统一使用另一套复位值。
  {   
    FSMC_Bank1->BTCR[FSMC_Bank] = 0x000030D2;	// 子区二三四的控制寄存器复位值，与子区一略有不同。
  }
  FSMC_Bank1->BTCR[FSMC_Bank + 1] = 0x0FFFFFFF;	// 紧随其后的时序寄存器全部写一，即最慢的默认时序。
  FSMC_Bank1E->BWTR[FSMC_Bank] = 0x0FFFFFFF;	// 写时序寄存器也全部写一，扩展模式默认处于关闭状态。
}

/**
  * @brief  Deinitializes the FSMC NAND Banks registers to their default reset values.  【译】函数简介：把 NAND 存储区寄存器恢复成复位默认值。
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数说明：FSMC_Bank 指定要操作的 NAND 存储区编号。
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个 NAND 存储区之一。
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】可选值一：第二存储区，用来接 NAND 闪存器件。
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】可选值二：第三存储区，同样用来接 NAND 闪存器件。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_NANDDeInit(uint32_t FSMC_Bank)	// 函数定义：按存储区号反初始化 NAND 相关寄存器。
{
  /* Check the parameter */	// 先确认传入的存储区号属于 NAND 可用的范围。
  assert_param(IS_FSMC_NAND_BANK(FSMC_Bank));	// 参数合法性检查，只允许第二或第三存储区。
  
  if(FSMC_Bank == FSMC_Bank2_NAND)	// 如果选的是第二存储区，就配置第二组寄存器。
  {
    /* Set the FSMC_Bank2 registers to their reset values */	// 把第二存储区的四个寄存器依次写回它们的复位值。
    FSMC_Bank2->PCR2 = 0x00000018;	// 控制寄存器复位值，默认位宽与等待特性由此确定。
    FSMC_Bank2->SR2 = 0x00000040;	// 状态寄存器复位值，写它可清除原有的中断标志位。
    FSMC_Bank2->PMEM2 = 0xFCFCFCFC;	// 公共存储区时序寄存器复位值，每个字节都是最大延时。
    FSMC_Bank2->PATT2 = 0xFCFCFCFC;	// 属性存储区时序寄存器复位值，同样取最大的延时。
  }
  /* FSMC_Bank3_NAND */	// 注释标出下面分支处理的是第三存储区。
  else	// 否则就是第三存储区，改配第三组寄存器。
  {
    /* Set the FSMC_Bank3 registers to their reset values */	// 把第三存储区的四个寄存器依次写回默认值。
    FSMC_Bank3->PCR3 = 0x00000018;	// 控制寄存器复位值，含义与第二存储区完全一致。
    FSMC_Bank3->SR3 = 0x00000040;	// 状态寄存器复位值，用于清掉第三区的中断标志位。
    FSMC_Bank3->PMEM3 = 0xFCFCFCFC;	// 公共存储区时序寄存器写默认值，即最慢的那套时序。
    FSMC_Bank3->PATT3 = 0xFCFCFCFC;	// 属性存储区时序寄存器写默认值，复位时取最慢延时。
  }  
}

/**
  * @brief  Deinitializes the FSMC PCCARD Bank registers to their default reset values.  【译】函数简介：把 PC 卡存储区寄存器恢复为复位默认值。
  * @param  None  【译】参数说明：本函数不需要传入任何参数。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_PCCARDDeInit(void)	// 函数定义：反初始化第四存储区，也就是 PC 卡接口。
{
  /* Set the FSMC_Bank4 registers to their reset values */	// 把第四存储区的五个寄存器依次写回它们的复位值。
  FSMC_Bank4->PCR4 = 0x00000018;	// 控制寄存器复位值，位宽固定十六位且默认不开 ECC。
  FSMC_Bank4->SR4 = 0x00000000;	// 状态寄存器全部清零，同时清除所有已置位的标志。
  FSMC_Bank4->PMEM4 = 0xFCFCFCFC;	// 公共存储区时序寄存器复位值，每一段延时都取最大。
  FSMC_Bank4->PATT4 = 0xFCFCFCFC;	// 属性存储区时序寄存器复位值，同样都取最大延时。
  FSMC_Bank4->PIO4 = 0xFCFCFCFC;	// 输入输出空间时序寄存器复位值，三段延时都取最大。
}

/**
  * @brief  Initializes the FSMC NOR/SRAM Banks according to the specified  【译】函数简介：按传入结构体参数初始化 NOR 与 SRAM 存储区。
  *         parameters in the FSMC_NORSRAMInitStruct.  【译】续上一行，配置依据是结构体里的各个成员。
  * @param  FSMC_NORSRAMInitStruct : pointer to a FSMC_NORSRAMInitTypeDef  【译】参数说明：指向初始化结构体的指针，成员给出配置。
  *         structure that contains the configuration information for  【译】该结构体含有本存储区所需的全部配置信息。
  *        the FSMC NOR/SRAM specified Banks.  【译】也就是选定的 NOR 或 SRAM 存储区的各项参数。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_NORSRAMInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct)	// 函数定义：把结构体里的配置逐项写进存储区寄存器。
{ 
  /* Check the parameters */	// 下面连续检查结构体每个成员的取值是否合法。
  assert_param(IS_FSMC_NORSRAM_BANK(FSMC_NORSRAMInitStruct->FSMC_Bank));	// 检查存储区编号，只能是存储区一的四个子区之一。
  assert_param(IS_FSMC_MUX(FSMC_NORSRAMInitStruct->FSMC_DataAddressMux));	// 检查数据地址复用位，决定地址线与数据线是否共用。
  assert_param(IS_FSMC_MEMORY(FSMC_NORSRAMInitStruct->FSMC_MemoryType));	// 检查存储器类型，只能是 SRAM、NOR 闪存或 PSRAM 之一。
  assert_param(IS_FSMC_MEMORY_WIDTH(FSMC_NORSRAMInitStruct->FSMC_MemoryDataWidth));	// 检查存储器数据位宽，只允许八位或十六位。
  assert_param(IS_FSMC_BURSTMODE(FSMC_NORSRAMInitStruct->FSMC_BurstAccessMode));	// 检查突发访问模式，只有同步器件才允许使能。
  assert_param(IS_FSMC_ASYNWAIT(FSMC_NORSRAMInitStruct->FSMC_AsynchronousWait));	// 检查异步等待使能位，异步访问的器件才需要它。
  assert_param(IS_FSMC_WAIT_POLARITY(FSMC_NORSRAMInitStruct->FSMC_WaitSignalPolarity));	// 检查等待信号极性，决定低电平还是高电平有效。
  assert_param(IS_FSMC_WRAP_MODE(FSMC_NORSRAMInitStruct->FSMC_WrapMode));	// 检查回卷模式，只有同步突发访问时才可能用到。
  assert_param(IS_FSMC_WAIT_SIGNAL_ACTIVE(FSMC_NORSRAMInitStruct->FSMC_WaitSignalActive));	// 检查等待信号生效时刻，在等待状态之前还是之后。
  assert_param(IS_FSMC_WRITE_OPERATION(FSMC_NORSRAMInitStruct->FSMC_WriteOperation));	// 检查写操作使能位，禁止写可以保护存储器内容。
  assert_param(IS_FSMC_WAITE_SIGNAL(FSMC_NORSRAMInitStruct->FSMC_WaitSignal));	// 检查等待信号总使能位，决定是否理会外部等待脚。
  assert_param(IS_FSMC_EXTENDED_MODE(FSMC_NORSRAMInitStruct->FSMC_ExtendedMode));	// 检查扩展模式，读写分开配置时序时必须打开它。
  assert_param(IS_FSMC_WRITE_BURST(FSMC_NORSRAMInitStruct->FSMC_WriteBurst));	// 检查写突发使能位，只有同步写才允许连续突发。
  assert_param(IS_FSMC_ADDRESS_SETUP_TIME(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AddressSetupTime));	// 检查读时序的地址建立时间，数值越大地址越稳。
  assert_param(IS_FSMC_ADDRESS_HOLD_TIME(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AddressHoldTime));	// 检查读时序的地址保持时间，保证地址多保持几拍。
  assert_param(IS_FSMC_DATASETUP_TIME(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_DataSetupTime));	// 检查读时序的数据建立时间，它决定数据有效窗口。
  assert_param(IS_FSMC_TURNAROUND_TIME(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_BusTurnAroundDuration));	// 检查总线翻转时间，读写切换之间插入的空闲周期。
  assert_param(IS_FSMC_CLK_DIV(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_CLKDivision));	// 检查同步时钟分频系数，只有同步访问时才起作用。
  assert_param(IS_FSMC_DATA_LATENCY(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_DataLatency));	// 检查数据延迟周期，同步访问时用来等待数据返回。
  assert_param(IS_FSMC_ACCESS_MODE(FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AccessMode));	// 检查访问模式，分为模式 A 到模式 D 四种时序类型。
  
  /* Bank1 NOR/SRAM control register configuration */	// 配置存储区一的控制寄存器，把各个字段拼成一个整数。
  FSMC_Bank1->BTCR[FSMC_NORSRAMInitStruct->FSMC_Bank] =	// 按结构体里的存储区号选中对应控制寄存器再赋值。
            (uint32_t)FSMC_NORSRAMInitStruct->FSMC_DataAddressMux |	// 先放数据地址复用位，决定地址与数据是否共用引脚。
            FSMC_NORSRAMInitStruct->FSMC_MemoryType |	// 再放存储器类型位，告知控制器接的是哪一种器件。
            FSMC_NORSRAMInitStruct->FSMC_MemoryDataWidth |	// 再放数据位宽位，决定一次读写八位还是十六位。
            FSMC_NORSRAMInitStruct->FSMC_BurstAccessMode |	// 再放突发访问模式位，只有同步器件才可以置位。
            FSMC_NORSRAMInitStruct->FSMC_AsynchronousWait |	// 再放异步等待使能位，异步访问时才会采样等待脚。
            FSMC_NORSRAMInitStruct->FSMC_WaitSignalPolarity |	// 再放等待信号极性位，设定等待脚的有效电平。
            FSMC_NORSRAMInitStruct->FSMC_WrapMode |	// 再放回卷模式位，同步突发时决定地址是否回卷。
            FSMC_NORSRAMInitStruct->FSMC_WaitSignalActive |	// 再放等待信号生效位置，选择从第几拍开始等待。
            FSMC_NORSRAMInitStruct->FSMC_WriteOperation |	// 再放写操作使能位，禁止后外部器件只可读不可写。
            FSMC_NORSRAMInitStruct->FSMC_WaitSignal |	// 再放等待信号总使能位，决定整体是否使用等待功能。
            FSMC_NORSRAMInitStruct->FSMC_ExtendedMode |	// 再放扩展模式位，关闭时读写共用同一套时序。
            FSMC_NORSRAMInitStruct->FSMC_WriteBurst;	// 最后放写突发使能位，同步写才允许连续突发传输。

  if(FSMC_NORSRAMInitStruct->FSMC_MemoryType == FSMC_MemoryType_NOR)	// 如果外部器件是 NOR 闪存，还需额外打开访问使能。
  {
    FSMC_Bank1->BTCR[FSMC_NORSRAMInitStruct->FSMC_Bank] |= (uint32_t)BCR_FACCEN_Set;	// 用或运算单独置位闪存访问使能，不影响其他配置。
  }
  
  /* Bank1 NOR/SRAM timing register configuration */	// 接下来配置紧跟在控制寄存器后面的读时序寄存器。
  FSMC_Bank1->BTCR[FSMC_NORSRAMInitStruct->FSMC_Bank+1] =	// 控制寄存器后一个位置就是时序寄存器，按位拼装。
            (uint32_t)FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AddressSetupTime |	// 地址建立时间放在最低四位，单位是时钟周期。
            (FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AddressHoldTime << 4) |	// 地址保持时间左移四位，与上者拼成第一段时序。
            (FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_DataSetupTime << 8) |	// 数据建立时间左移八位，决定数据要维持多久。
            (FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_BusTurnAroundDuration << 16) |	// 总线翻转时间左移十六位，用于读写切换时缓冲。
            (FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_CLKDivision << 20) |	// 时钟分频系数左移二十位，只有同步访问时才生效。
            (FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_DataLatency << 24) |	// 数据延迟周期左移二十四位，同步访问采样时使用。
             FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AccessMode;	// 最后放访问模式，决定地址与数据信号的时序类型。
            
    
  /* Bank1 NOR/SRAM timing register for write configuration, if extended mode is used */	// 若打开了扩展模式，还要单独配置写时序寄存器。
  if(FSMC_NORSRAMInitStruct->FSMC_ExtendedMode == FSMC_ExtendedMode_Enable)	// 只有扩展模式使能时才进入下面的写时序配置。
  {
    assert_param(IS_FSMC_ADDRESS_SETUP_TIME(FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AddressSetupTime));	// 检查写时序的地址建立时间是否在允许范围内。
    assert_param(IS_FSMC_ADDRESS_HOLD_TIME(FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AddressHoldTime));	// 检查写时序的地址保持时间是否在允许范围内。
    assert_param(IS_FSMC_DATASETUP_TIME(FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_DataSetupTime));	// 检查写时序的数据建立时间是否在允许范围内。
    assert_param(IS_FSMC_CLK_DIV(FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_CLKDivision));	// 检查写时序的时钟分频系数是否合法。
    assert_param(IS_FSMC_DATA_LATENCY(FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_DataLatency));	// 检查写时序的数据延迟周期是否合法。
    assert_param(IS_FSMC_ACCESS_MODE(FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AccessMode));	// 检查写时序的访问模式是否属于四种之一。
    FSMC_Bank1E->BWTR[FSMC_NORSRAMInitStruct->FSMC_Bank] =	// 把写时序写进扩展区寄存器，同样选中该存储区号。
              (uint32_t)FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AddressSetupTime |	// 写时序的地址建立时间放最低四位，单位是周期。
              (FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AddressHoldTime << 4 )|	// 写时序的地址保持时间左移四位后加入。
              (FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_DataSetupTime << 8) |	// 写时序的数据建立时间左移八位后加入。
              (FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_CLKDivision << 20) |	// 写时序的时钟分频系数左移二十位后加入。
              (FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_DataLatency << 24) |	// 写时序的数据延迟周期左移二十四位后加入。
               FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AccessMode;	// 最后加入写访问模式位，写时序至此拼装完成。
  }
  else	// 没有打开扩展模式时，写时序寄存器不做特殊设置。
  {
    FSMC_Bank1E->BWTR[FSMC_NORSRAMInitStruct->FSMC_Bank] = 0x0FFFFFFF;	// 写时序寄存器全部写一，表示使用最慢的默认时序。
  }
}

/**
  * @brief  Initializes the FSMC NAND Banks according to the specified  【译】函数简介：按结构体参数初始化 NAND 存储区寄存器。
  *         parameters in the FSMC_NANDInitStruct.  【译】续上一行，配置依据是 NAND 初始化结构体。
  * @param  FSMC_NANDInitStruct : pointer to a FSMC_NANDInitTypeDef  【译】参数说明：指向 NAND 初始化结构体的指针。
  *         structure that contains the configuration information for the FSMC  【译】结构体里含有 NAND 存储区需要的各项配置信息。
  *         NAND specified Banks.  【译】也就是该结构体里选定的 NAND 存储区的具体参数。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_NANDInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct)	// 函数定义：先算出各寄存器值，再按存储区号写入。
{
  uint32_t tmppcr = 0x00000000, tmppmem = 0x00000000, tmppatt = 0x00000000;	// 定义三个临时变量，分别存放控制与两组时序的值。
    
  /* Check the parameters */	// 逐项检查结构体成员，避免把非法配置写进寄存器。
  assert_param( IS_FSMC_NAND_BANK(FSMC_NANDInitStruct->FSMC_Bank));	// 检查 NAND 存储区号，只能是第二或第三存储区。
  assert_param( IS_FSMC_WAIT_FEATURE(FSMC_NANDInitStruct->FSMC_Waitfeature));	// 检查等待特性使能位，是否使用器件的就绪信号。
  assert_param( IS_FSMC_MEMORY_WIDTH(FSMC_NANDInitStruct->FSMC_MemoryDataWidth));	// 检查数据位宽，NAND 器件一般用八位或十六位。
  assert_param( IS_FSMC_ECC_STATE(FSMC_NANDInitStruct->FSMC_ECC));	// 检查 ECC 校验状态，决定是否开启硬件校验功能。
  assert_param( IS_FSMC_ECCPAGE_SIZE(FSMC_NANDInitStruct->FSMC_ECCPageSize));	// 检查 ECC 页大小，必须与所接闪存的页容量一致。
  assert_param( IS_FSMC_TCLR_TIME(FSMC_NANDInitStruct->FSMC_TCLRSetupTime));	// 检查命令锁存建立时间，即拉低命令脚前的等待。
  assert_param( IS_FSMC_TAR_TIME(FSMC_NANDInitStruct->FSMC_TARSetupTime));	// 检查地址锁存建立时间，即发地址之前的等待。
  assert_param(IS_FSMC_SETUP_TIME(FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_SetupTime));	// 检查公共存储区的建立时间是否在允许范围。
  assert_param(IS_FSMC_WAIT_TIME(FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_WaitSetupTime));	// 检查公共存储区的等待时间是否在允许范围。
  assert_param(IS_FSMC_HOLD_TIME(FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HoldSetupTime));	// 检查公共存储区的保持时间是否在允许范围。
  assert_param(IS_FSMC_HIZ_TIME(FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HiZSetupTime));	// 检查公共存储区的高阻时间，即释放总线前的延时。
  assert_param(IS_FSMC_SETUP_TIME(FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_SetupTime));	// 检查属性存储区的建立时间是否在允许范围。
  assert_param(IS_FSMC_WAIT_TIME(FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_WaitSetupTime));	// 检查属性存储区的等待时间是否在允许范围。
  assert_param(IS_FSMC_HOLD_TIME(FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HoldSetupTime));	// 检查属性存储区的保持时间是否在允许范围。
  assert_param(IS_FSMC_HIZ_TIME(FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HiZSetupTime));	// 检查属性存储区的高阻时间是否在允许范围。
  
  /* Set the tmppcr value according to FSMC_NANDInitStruct parameters */	// 按参数拼出控制寄存器的临时值，稍后再统一写入。
  tmppcr = (uint32_t)FSMC_NANDInitStruct->FSMC_Waitfeature |	// 先放等待特性位与 NAND 类型位，进入 NAND 工作模式。
            PCR_MemoryType_NAND |	// 或上 NAND 类型位，明确告诉控制器这是 NAND 器件。
            FSMC_NANDInitStruct->FSMC_MemoryDataWidth |	// 或上数据位宽位，与外部闪存的引脚宽度相对应。
            FSMC_NANDInitStruct->FSMC_ECC |	// 或上 ECC 使能位，开启后硬件自动产生校验码。
            FSMC_NANDInitStruct->FSMC_ECCPageSize |	// 或上 ECC 页大小位，决定一次校验覆盖多少字节。
            (FSMC_NANDInitStruct->FSMC_TCLRSetupTime << 9 )|	// 命令锁存建立时间左移九位，放到寄存器对应位置。
            (FSMC_NANDInitStruct->FSMC_TARSetupTime << 13);	// 地址锁存建立时间左移十三位，控制值至此拼装完成。
            
  /* Set tmppmem value according to FSMC_CommonSpaceTimingStructure parameters */	// 按公共存储区时序结构体拼出时序寄存器的临时值。
  tmppmem = (uint32_t)FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_SetupTime |	// 公共存储区建立时间放最低八位，稍后写入寄存器。
            (FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_WaitSetupTime << 8) |	// 公共存储区等待时间左移八位，占据第二字节。
            (FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HoldSetupTime << 16)|	// 公共存储区保持时间左移十六位，占据第三字节。
            (FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HiZSetupTime << 24);	// 公共存储区高阻时间左移二十四位，占据最高字节。
            
  /* Set tmppatt value according to FSMC_AttributeSpaceTimingStructure parameters */	// 按属性存储区时序结构体拼出另一个时序临时值。
  tmppatt = (uint32_t)FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_SetupTime |	// 属性存储区建立时间放最低八位，稍后写入寄存器。
            (FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_WaitSetupTime << 8) |	// 属性存储区等待时间左移八位，占据第二字节。
            (FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HoldSetupTime << 16)|	// 属性存储区保持时间左移十六位，占据第三字节。
            (FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HiZSetupTime << 24);	// 属性存储区高阻时间左移二十四位，拼装结束。
  
  if(FSMC_NANDInitStruct->FSMC_Bank == FSMC_Bank2_NAND)	// 若目标是第二存储区，就把三个值写进第二组寄存器。
  {
    /* FSMC_Bank2_NAND registers configuration */	// 第二存储区寄存器配置，三个寄存器各接收一个值。
    FSMC_Bank2->PCR2 = tmppcr;	// 写第二区控制寄存器，写入前面拼好的控制值。
    FSMC_Bank2->PMEM2 = tmppmem;	// 写第二区公共存储区时序寄存器，写入拼接值。
    FSMC_Bank2->PATT2 = tmppatt;	// 写第二区属性存储区时序寄存器，写入拼接值。
  }
  else	// 否则目标就是第三存储区，改配第三组寄存器。
  {
    /* FSMC_Bank3_NAND registers configuration */	// 第三存储区寄存器配置，写法与第二存储区一致。
    FSMC_Bank3->PCR3 = tmppcr;	// 写第三区控制寄存器，参数仍是同一个控制值。
    FSMC_Bank3->PMEM3 = tmppmem;	// 写第三区公共存储区时序寄存器，写入拼接值。
    FSMC_Bank3->PATT3 = tmppatt;	// 写第三区属性存储区时序寄存器，写入拼接值。
  }
}

/**
  * @brief  Initializes the FSMC PCCARD Bank according to the specified  【译】函数简介：按结构体参数初始化 PC 卡存储区寄存器。
  *         parameters in the FSMC_PCCARDInitStruct.  【译】续上一行，配置依据是 PC 卡初始化结构体。
  * @param  FSMC_PCCARDInitStruct : pointer to a FSMC_PCCARDInitTypeDef  【译】参数说明：指向 PC 卡初始化结构体的指针。
  *         structure that contains the configuration information for the FSMC  【译】结构体里含有该存储区所需的全部配置信息。
  *         PCCARD Bank.  【译】也就是第四存储区即 PC 卡接口的各项参数。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_PCCARDInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct)	// 函数定义：检查参数后把配置写入第四存储区寄存器。
{
  /* Check the parameters */	// 依次检查 PC 卡结构体每个成员的取值是否合法。
  assert_param(IS_FSMC_WAIT_FEATURE(FSMC_PCCARDInitStruct->FSMC_Waitfeature));	// 检查等待特性使能位，PC 卡一般都需要使用等待。
  assert_param(IS_FSMC_TCLR_TIME(FSMC_PCCARDInitStruct->FSMC_TCLRSetupTime));	// 检查命令锁存建立时间是否在允许范围内。
  assert_param(IS_FSMC_TAR_TIME(FSMC_PCCARDInitStruct->FSMC_TARSetupTime));	// 检查地址锁存建立时间是否在允许范围内。
 
  assert_param(IS_FSMC_SETUP_TIME(FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_SetupTime));	// 检查公共存储区建立时间是否在允许范围。
  assert_param(IS_FSMC_WAIT_TIME(FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_WaitSetupTime));	// 检查公共存储区等待时间是否在允许范围。
  assert_param(IS_FSMC_HOLD_TIME(FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HoldSetupTime));	// 检查公共存储区保持时间是否在允许范围。
  assert_param(IS_FSMC_HIZ_TIME(FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HiZSetupTime));	// 检查公共存储区高阻时间是否在允许范围。
  
  assert_param(IS_FSMC_SETUP_TIME(FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_SetupTime));	// 检查属性存储区建立时间是否在允许范围。
  assert_param(IS_FSMC_WAIT_TIME(FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_WaitSetupTime));	// 检查属性存储区等待时间是否在允许范围。
  assert_param(IS_FSMC_HOLD_TIME(FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HoldSetupTime));	// 检查属性存储区保持时间是否在允许范围。
  assert_param(IS_FSMC_HIZ_TIME(FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HiZSetupTime));	// 检查属性存储区高阻时间是否在允许范围。
  assert_param(IS_FSMC_SETUP_TIME(FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_SetupTime));	// 检查输入输出空间的建立时间是否在允许范围。
  assert_param(IS_FSMC_WAIT_TIME(FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_WaitSetupTime));	// 检查输入输出空间的等待时间是否在允许范围。
  assert_param(IS_FSMC_HOLD_TIME(FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_HoldSetupTime));	// 检查输入输出空间的保持时间是否在允许范围。
  assert_param(IS_FSMC_HIZ_TIME(FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_HiZSetupTime));	// 检查输入输出空间的高阻时间是否在允许范围。
  
  /* Set the PCR4 register value according to FSMC_PCCARDInitStruct parameters */	// 按结构体拼出第四存储区控制寄存器并直接写入。
  FSMC_Bank4->PCR4 = (uint32_t)FSMC_PCCARDInitStruct->FSMC_Waitfeature |	// 先放等待特性位，再补上位宽与两个锁存时间。
                     FSMC_MemoryDataWidth_16b |	// 或上十六位位宽，PC 卡接口固定按十六位访问。
                     (FSMC_PCCARDInitStruct->FSMC_TCLRSetupTime << 9) |	// 命令锁存建立时间左移九位后放入寄存器。
                     (FSMC_PCCARDInitStruct->FSMC_TARSetupTime << 13);	// 地址锁存建立时间左移十三位，控制值拼装完成。
            
  /* Set PMEM4 register value according to FSMC_CommonSpaceTimingStructure parameters */	// 配置公共存储区时序寄存器，四个时间各占一个字节。
  FSMC_Bank4->PMEM4 = (uint32_t)FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_SetupTime |	// 公共存储区建立时间放最低八位，单位是周期。
                      (FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_WaitSetupTime << 8) |	// 公共存储区等待时间左移八位后加入寄存器。
                      (FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HoldSetupTime << 16)|	// 公共存储区保持时间左移十六位后加入寄存器。
                      (FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HiZSetupTime << 24);	// 公共存储区高阻时间左移二十四位，占据最高字节。
            
  /* Set PATT4 register value according to FSMC_AttributeSpaceTimingStructure parameters */	// 配置属性存储区时序寄存器，各段延时分字节放置。
  FSMC_Bank4->PATT4 = (uint32_t)FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_SetupTime |	// 属性存储区建立时间放最低八位，单位是周期。
                      (FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_WaitSetupTime << 8) |	// 属性存储区等待时间左移八位后加入寄存器。
                      (FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HoldSetupTime << 16)|	// 属性存储区保持时间左移十六位后加入寄存器。
                      (FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HiZSetupTime << 24);	// 属性存储区高阻时间左移二十四位，寄存器写满。
            
  /* Set PIO4 register value according to FSMC_IOSpaceTimingStructure parameters */	// 配置输入输出空间时序寄存器，用于访问卡内寄存器。
  FSMC_Bank4->PIO4 = (uint32_t)FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_SetupTime |	// 输入输出空间建立时间放最低八位，单位是周期。
                     (FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_WaitSetupTime << 8) |	// 输入输出空间等待时间左移八位后加入寄存器。
                     (FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_HoldSetupTime << 16)|	// 输入输出空间保持时间左移十六位后加入寄存器。
                     (FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_HiZSetupTime << 24);	// 输入输出空间高阻时间左移二十四位，配置全部完成。
}

/**
  * @brief  Fills each FSMC_NORSRAMInitStruct member with its default value.  【译】函数简介：把结构体各成员填成默认值，方便随后修改。
  * @param  FSMC_NORSRAMInitStruct: pointer to a FSMC_NORSRAMInitTypeDef  【译】参数说明：指向待初始化结构体的指针。
  *         structure which will be initialized.  【译】也就是那个即将被填入默认值的结构体。
  * @retval None  【译】返回值说明：本函数执行完不返回任何结果。
  */
void FSMC_NORSRAMStructInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct)	// 函数定义：给结构体各成员赋默认值，避免用到随机值。
{  
  /* Reset NOR/SRAM Init structure parameters values */	// 下面逐项赋默认值，先选存储区再配模式与时序。
  FSMC_NORSRAMInitStruct->FSMC_Bank = FSMC_Bank1_NORSRAM1;	// 默认选中存储区一的第一个子区，通常先用它。
  FSMC_NORSRAMInitStruct->FSMC_DataAddressMux = FSMC_DataAddressMux_Enable;	// 默认使能数据地址复用，即地址与数据共用引脚。
  FSMC_NORSRAMInitStruct->FSMC_MemoryType = FSMC_MemoryType_SRAM;	// 默认存储器类型为 SRAM，最常用且时序最简单。
  FSMC_NORSRAMInitStruct->FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_8b;	// 默认数据位宽为八位，接宽存储器时要自己改。
  FSMC_NORSRAMInitStruct->FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;	// 默认关闭突发访问，异步访问时不需要突发传输。
  FSMC_NORSRAMInitStruct->FSMC_AsynchronousWait = FSMC_AsynchronousWait_Disable;	// 默认关闭异步等待，用到等待脚时要改成使能。
  FSMC_NORSRAMInitStruct->FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;	// 默认等待信号为低电平有效，高有效时要改。
  FSMC_NORSRAMInitStruct->FSMC_WrapMode = FSMC_WrapMode_Disable;	// 默认关闭回卷模式，只有同步突发才用得到它。
  FSMC_NORSRAMInitStruct->FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;	// 默认等待信号在插入等待状态之前生效。
  FSMC_NORSRAMInitStruct->FSMC_WriteOperation = FSMC_WriteOperation_Enable;	// 默认允许写操作，需要只读保护时改为禁止写。
  FSMC_NORSRAMInitStruct->FSMC_WaitSignal = FSMC_WaitSignal_Enable;	// 默认打开等待信号总使能，即允许使用外部等待脚。
  FSMC_NORSRAMInitStruct->FSMC_ExtendedMode = FSMC_ExtendedMode_Disable;	// 默认关闭扩展模式，读写共用同一套时序参数。
  FSMC_NORSRAMInitStruct->FSMC_WriteBurst = FSMC_WriteBurst_Disable;	// 默认关闭写突发，只有同步写时才需要打开。
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AddressSetupTime = 0xF;	// 默认读时序的地址建立时间取最大值十五。
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AddressHoldTime = 0xF;	// 默认读时序的地址保持时间取最大值十五。
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_DataSetupTime = 0xFF;	// 默认读时序的数据建立时间取最大值二百五十五。
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_BusTurnAroundDuration = 0xF;	// 默认总线翻转时间取最大十五，读写切换最慢。
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_CLKDivision = 0xF;	// 默认时钟分频系数取最大十五，只在同步访问时有用。
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_DataLatency = 0xF;	// 设置读写共用时序里的数据等待周期为最大值十五，复位取最大可兼容慢速器件
  FSMC_NORSRAMInitStruct->FSMC_ReadWriteTimingStruct->FSMC_AccessMode = FSMC_AccessMode_A;	// 把读写访问模式设为模式甲，模式甲用于异步访问且时序最容易配置
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AddressSetupTime = 0xF;	// 设置写时序的地址建立时间为十五个时钟，时间越长地址信号越稳定
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AddressHoldTime = 0xF;	// 设置写时序的地址保持时间为十五个时钟，保证数据出现前地址仍有效
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_DataSetupTime = 0xFF;	// 设置写时序的数据建立时间为二百五十五个时钟，这是结构体允许的最大值
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_BusTurnAroundDuration = 0xF;	// 设置写时序的总线周转时间为十五个时钟，读写方向切换时留出空闲
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_CLKDivision = 0xF;	// 设置写时序的时钟分频为十五，分频值越大输出的时钟频率越低
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_DataLatency = 0xF;	// 设置写时序的数据等待周期为十五，等待周期用于同步存储器读取数据
  FSMC_NORSRAMInitStruct->FSMC_WriteTimingStruct->FSMC_AccessMode = FSMC_AccessMode_A;	// 把写访问模式也设为模式甲，与读模式保持一致便于统一管理
}

/**  【译】函数文档注释块开始，下面逐行说明该函数的功能、参数与返回值
  * @brief  Fills each FSMC_NANDInitStruct member with its default value.  【译】简要说明用默认值填充 NAND 初始化结构体的每个成员，用户只需改需要的项
  * @param  FSMC_NANDInitStruct: pointer to a FSMC_NANDInitTypeDef  【译】参数是 NAND 初始化结构体指针，函数会按成员逐个写入默认值
  *         structure which will be initialized.  【译】该结构体将被本函数初始化为默认配置，调用前不需要手工清零
  * @retval None  【译】返回值说明此项无返回值，函数只修改传入结构体指向的内容
  */	// 函数文档注释块到此结束，下一行开始真正的函数定义
void FSMC_NANDStructInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct)	// 定义 NAND 初始化结构体填充函数，参数为待填充的结构体指针
{ 
  /* Reset NAND Init structure parameters values */	// 注释说明下面开始把 NAND 初始化结构体的各个成员复位为默认值
  FSMC_NANDInitStruct->FSMC_Bank = FSMC_Bank2_NAND;	// 默认选择存储器块二，NAND 一般接在块二或块三的接口上
  FSMC_NANDInitStruct->FSMC_Waitfeature = FSMC_Waitfeature_Disable;	// 默认关闭等待特性，只有需要硬件插入等待的器件才打开它
  FSMC_NANDInitStruct->FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_8b;	// 默认存储器数据宽度为八位，常见小容量 NAND 芯片都是八位接口
  FSMC_NANDInitStruct->FSMC_ECC = FSMC_ECC_Disable;	// 默认关闭硬件 ECC 校验，需要时再单独打开并设置页大小
  FSMC_NANDInitStruct->FSMC_ECCPageSize = FSMC_ECCPageSize_256Bytes;	// 默认 ECC 页大小为二百五十六字节，与常用小页 NAND 芯片匹配
  FSMC_NANDInitStruct->FSMC_TCLRSetupTime = 0x0;	// 默认命令锁存建立时间为零，表示命令锁存信号不需要额外延时
  FSMC_NANDInitStruct->FSMC_TARSetupTime = 0x0;	// 默认地址锁存建立时间为零，表示地址锁存信号不需要额外延时
  FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_SetupTime = 0xFC;	// 默认公共空间的建立时间为最大值，复位取最大可兼容慢速器件
  FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_WaitSetupTime = 0xFC;	// 默认公共空间的等待建立时间为最大值，等待时间给足更安全
  FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HoldSetupTime = 0xFC;	// 默认公共空间的保持建立时间为最大值，保证数据保持足够久
  FSMC_NANDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HiZSetupTime = 0xFC;	// 默认公共空间的高阻建立时间为最大值，释放总线前留足时间
  FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_SetupTime = 0xFC;	// 默认属性空间的建立时间为最大值，与公共空间保持同样的取值
  FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_WaitSetupTime = 0xFC;	// 默认属性空间的等待建立时间为最大值，方便后续按需减小
  FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HoldSetupTime = 0xFC;	// 默认属性空间的保持建立时间为最大值，保证写入的数据稳定
  FSMC_NANDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HiZSetupTime = 0xFC;	// 默认属性空间的高阻建立时间为最大值，避免多个器件争用总线
}

/**  【译】函数文档注释块开始，下面说明 PC 卡初始化结构体的填充函数
  * @brief  Fills each FSMC_PCCARDInitStruct member with its default value.  【译】简要说明用默认值填充 PC 卡初始化结构体的所有成员，供用户按需修改
  * @param  FSMC_PCCARDInitStruct: pointer to a FSMC_PCCARDInitTypeDef  【译】参数是 PC 卡初始化结构体指针，函数会把默认值逐项写进去
  *         structure which will be initialized.  【译】该结构体由本函数填充默认值，调用时把它的地址传进来即可
  * @retval None  【译】返回值说明此项无返回值，仅修改传入结构体里的内容
  */	// 函数文档注释块到此结束，下一行是函数定义
void FSMC_PCCARDStructInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct)	// 定义 PC 卡初始化结构体填充函数，参数为待填充的结构体指针
{
  /* Reset PCCARD Init structure parameters values */	// 注释说明下面开始把 PC 卡初始化结构体的各成员复位为默认值
  FSMC_PCCARDInitStruct->FSMC_Waitfeature = FSMC_Waitfeature_Disable;	// 默认关闭等待特性，PC 卡需要硬件等待时才打开该功能
  FSMC_PCCARDInitStruct->FSMC_TCLRSetupTime = 0x0;	// 默认命令锁存建立时间为零，表示不需要额外的延时
  FSMC_PCCARDInitStruct->FSMC_TARSetupTime = 0x0;	// 默认地址锁存建立时间为零，表示不需要额外的延时
  FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_SetupTime = 0xFC;	// 默认公共空间的建立时间为最大值，复位时取最大最保险
  FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_WaitSetupTime = 0xFC;	// 默认公共空间的等待建立时间为最大值，等待给足便于兼容慢速卡
  FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HoldSetupTime = 0xFC;	// 默认公共空间的保持建立时间为最大值，保证数据保持稳定
  FSMC_PCCARDInitStruct->FSMC_CommonSpaceTimingStruct->FSMC_HiZSetupTime = 0xFC;	// 默认公共空间的高阻建立时间为最大值，释放总线更安全
  FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_SetupTime = 0xFC;	// 默认属性空间的建立时间为最大值，与公共空间的取值一致
  FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_WaitSetupTime = 0xFC;	// 默认属性空间的等待建立时间为最大值，方便后续调小
  FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HoldSetupTime = 0xFC;	// 默认属性空间的保持建立时间为最大值，保证数据可靠保持
  FSMC_PCCARDInitStruct->FSMC_AttributeSpaceTimingStruct->FSMC_HiZSetupTime = 0xFC;	// 默认属性空间的高阻建立时间为最大值，避免总线发生冲突
  FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_SetupTime = 0xFC;	// 默认输入输出空间的建立时间为最大值，PC 卡的输入输出访问也用最大延时
  FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_WaitSetupTime = 0xFC;	// 默认输入输出空间的等待建立时间为最大值，慢速卡也能正常读写
  FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_HoldSetupTime = 0xFC;	// 默认输入输出空间的保持建立时间为最大值，保证数据不丢失
  FSMC_PCCARDInitStruct->FSMC_IOSpaceTimingStruct->FSMC_HiZSetupTime = 0xFC;	// 默认输入输出空间的高阻建立时间为最大值，释放总线更保险
}

/**  【译】函数文档注释块开始，下面说明 NOR 或 SRAM 存储器块的使能函数
  * @brief  Enables or disables the specified NOR/SRAM Memory Bank.  【译】简要说明使能或关闭指定的 NOR 或 SRAM 存储器块，一次操作一个块
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是存储器块编号，只能是块一的四个 NOR 或 SRAM 子块之一
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，块一被分成四个独立的 NOR 或 SRAM 子块
  *     @arg FSMC_Bank1_NORSRAM1: FSMC Bank1 NOR/SRAM1  【译】取值一表示块一的 NOR 或 SRAM 子块一，它使用第一路片选信号
  *     @arg FSMC_Bank1_NORSRAM2: FSMC Bank1 NOR/SRAM2  【译】取值二表示块一的 NOR 或 SRAM 子块二，它使用第二路片选信号
  *     @arg FSMC_Bank1_NORSRAM3: FSMC Bank1 NOR/SRAM3  【译】取值三表示块一的 NOR 或 SRAM 子块三，它使用第三路片选信号
  *     @arg FSMC_Bank1_NORSRAM4: FSMC Bank1 NOR/SRAM4  【译】取值四表示块一的 NOR 或 SRAM 子块四，它使用第四路片选信号
  * @param  NewState: new state of the FSMC_Bank. This parameter can be: ENABLE or DISABLE.  【译】参数是新状态，使能选 ENABLE，关闭选 DISABLE，不能填其他值
  * @retval None  【译】返回值说明此项无返回值，只修改寄存器里的块使能位
  */	// 函数文档注释块到此结束，下面开始函数定义
void FSMC_NORSRAMCmd(uint32_t FSMC_Bank, FunctionalState NewState)	// 定义 NOR 或 SRAM 存储器块的使能函数，参数为块编号与新状态
{
  assert_param(IS_FSMC_NORSRAM_BANK(FSMC_Bank));	// 参数合法性检查，确认传入的块编号属于块一的四个子块
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认新状态只能是使能或关闭两种取值
  
  if (NewState != DISABLE)	// 判断新状态是否为非关闭，是则进入使能分支
  {
    /* Enable the selected NOR/SRAM Bank by setting the PBKEN bit in the BCRx register */	// 注释说明下面通过置位控制寄存器里的块使能位来打开该块
    FSMC_Bank1->BTCR[FSMC_Bank] |= BCR_MBKEN_Set;	// 向块一的控制寄存器数组对应元素写置位值，打开所选子块
  }
  else	// 否则说明要关闭，进入关闭分支把所选子块关掉
  {
    /* Disable the selected NOR/SRAM Bank by clearing the PBKEN bit in the BCRx register */	// 注释说明下面通过清零控制寄存器里的块使能位来关闭该块
    FSMC_Bank1->BTCR[FSMC_Bank] &= BCR_MBKEN_Reset;	// 用与运算清掉块使能位，其他配置位保持不变
  }
}

/**  【译】函数文档注释块开始，下面说明 NAND 存储器块的使能函数
  * @brief  Enables or disables the specified NAND Memory Bank.  【译】简要说明使能或关闭指定的 NAND 存储器块，块二块三各接一片 NAND
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是存储器块编号，只能是块二或块三的 NAND 块
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，NAND 只能接在块二和块三上
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，它使用第二路片选信号
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，它使用第三路片选信号
  * @param  NewState: new state of the FSMC_Bank. This parameter can be: ENABLE or DISABLE.  【译】参数是新状态，使能选 ENABLE，关闭选 DISABLE，不能填其他值
  * @retval None  【译】返回值说明此项无返回值，只修改对应寄存器里的块使能位
  */	// 函数文档注释块到此结束，下面开始函数定义
void FSMC_NANDCmd(uint32_t FSMC_Bank, FunctionalState NewState)	// 定义 NAND 存储器块的使能函数，参数为块编号与新状态
{
  assert_param(IS_FSMC_NAND_BANK(FSMC_Bank));	// 参数合法性检查，确认块编号只能是块二或块三
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认新状态只取使能或关闭
  
  if (NewState != DISABLE)	// 判断新状态是否为非关闭，是则进入使能流程
  {
    /* Enable the selected NAND Bank by setting the PBKEN bit in the PCRx register */	// 注释说明下面通过置位保护寄存器里的块使能位打开 NAND
    if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，块二和块三使用的是两个不同的寄存器
    {
      FSMC_Bank2->PCR2 |= PCR_PBKEN_Set;	// 块二对应自己的保护寄存器，置位块使能位即可打开
    }
    else	// 否则说明选的是块三，转到块三的分支处理
    {
      FSMC_Bank3->PCR3 |= PCR_PBKEN_Set;	// 块三对应自己的保护寄存器，置位块使能位即可打开
    }
  }
  else	// 否则说明要关闭，进入关闭流程把所选 NAND 块关掉
  {
    /* Disable the selected NAND Bank by clearing the PBKEN bit in the PCRx register */	// 注释说明下面通过清零保护寄存器里的块使能位关闭 NAND
    if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，由此决定操作哪一个保护寄存器
    {
      FSMC_Bank2->PCR2 &= PCR_PBKEN_Reset;	// 清掉块二保护寄存器里的块使能位，关闭块二
    }
    else	// 否则说明选的是块三，操作块三的保护寄存器
    {
      FSMC_Bank3->PCR3 &= PCR_PBKEN_Reset;	// 清掉块三保护寄存器里的块使能位，关闭块三
    }
  }
}

/**  【译】函数文档注释块开始，下面说明 PC 卡存储器块的使能函数
  * @brief  Enables or disables the PCCARD Memory Bank.  【译】简要说明使能或关闭 PC 卡存储器块，PC 卡固定占用块四
  * @param  NewState: new state of the PCCARD Memory Bank.  【译】参数是新状态，只能是使能或关闭两种取值之一
  *   This parameter can be: ENABLE or DISABLE.  【译】本参数可选取值为 ENABLE 表示使能，DISABLE 表示关闭
  * @retval None  【译】返回值说明此项无返回值，只修改块四寄存器里的使能位
  */	// 函数文档注释块到此结束，下面是函数定义
void FSMC_PCCARDCmd(FunctionalState NewState)	// 定义 PC 卡存储器块的使能函数，只有一个新状态参数
{
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认新状态只能是使能或关闭
  
  if (NewState != DISABLE)	// 判断新状态是否为非关闭，是则执行使能操作
  {
    /* Enable the PCCARD Bank by setting the PBKEN bit in the PCR4 register */	// 注释说明下面通过置位块四保护寄存器里的使能位打开 PC 卡
    FSMC_Bank4->PCR4 |= PCR_PBKEN_Set;	// 向块四保护寄存器写入置位值，打开 PC 卡存储器块
  }
  else	// 否则说明要关闭，进入关闭流程关闭 PC 卡存储器块
  {
    /* Disable the PCCARD Bank by clearing the PBKEN bit in the PCR4 register */	// 注释说明下面通过清零保护寄存器里的使能位关闭 PC 卡
    FSMC_Bank4->PCR4 &= PCR_PBKEN_Reset;	// 用与运算清掉块四保护寄存器里的使能位，其他位不变
  }
}

/**  【译】函数文档注释块开始，下面说明 NAND 硬件 ECC 功能的使能函数
  * @brief  Enables or disables the FSMC NAND ECC feature.  【译】简要说明使能或关闭 NAND 的硬件 ECC 校验功能，用于检测数据错误
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是 NAND 存储器块编号，只能是块二或块三
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，NAND 只可能接在块二或块三上
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，它使用第二路片选信号
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，它使用第三路片选信号
  * @param  NewState: new state of the FSMC NAND ECC feature.  【译】参数是 ECC 功能的新状态，取使能或关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】本参数可选取值为 ENABLE 表示打开校验，DISABLE 表示关闭
  * @retval None  【译】返回值说明此项无返回值，只修改保护寄存器里的 ECC 使能位
  */	// 函数文档注释块到此结束，下面是函数定义
void FSMC_NANDECCCmd(uint32_t FSMC_Bank, FunctionalState NewState)	// 定义 NAND 的 ECC 使能函数，参数为块编号与新状态
{
  assert_param(IS_FSMC_NAND_BANK(FSMC_Bank));	// 参数合法性检查，确认块编号只能是块二或块三
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认新状态只取使能或关闭
  
  if (NewState != DISABLE)	// 判断新状态是否为非关闭，是则打开 ECC 校验
  {
    /* Enable the selected NAND Bank ECC function by setting the ECCEN bit in the PCRx register */	// 注释说明下面通过置位保护寄存器里的 ECC 使能位打开校验
    if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，块二和块三的寄存器地址不同
    {
      FSMC_Bank2->PCR2 |= PCR_ECCEN_Set;	// 块二保护寄存器置位 ECC 使能位，打开块二的硬件校验
    }
    else	// 否则说明选的是块三，转到块三的分支处理
    {
      FSMC_Bank3->PCR3 |= PCR_ECCEN_Set;	// 块三保护寄存器置位 ECC 使能位，打开块三的硬件校验
    }
  }
  else	// 否则说明要关闭，进入关闭流程把 ECC 校验关掉
  {
    /* Disable the selected NAND Bank ECC function by clearing the ECCEN bit in the PCRx register */	// 注释说明下面通过清零保护寄存器里的 ECC 使能位关闭校验
    if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，由此决定操作哪一个寄存器
    {
      FSMC_Bank2->PCR2 &= PCR_ECCEN_Reset;	// 清掉块二保护寄存器里的 ECC 使能位，关闭校验
    }
    else	// 否则说明选的是块三，操作块三的保护寄存器
    {
      FSMC_Bank3->PCR3 &= PCR_ECCEN_Reset;	// 清掉块三保护寄存器里的 ECC 使能位，关闭校验
    }
  }
}

/**  【译】函数文档注释块开始，下面说明读取 ECC 结果寄存器值的函数
  * @brief  Returns the error correction code register value.  【译】简要说明读取硬件 ECC 校验计算出的错误纠正码寄存器值
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是要读取的 NAND 存储器块编号，只能是块二或块三
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，两个块各有自己的 ECC 结果寄存器
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，读它的结果寄存器
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，读它的结果寄存器
  * @retval The Error Correction Code (ECC) value.  【译】返回值说明返回 ECC 错误纠正码的数值，可交给上层软件纠错使用
  */	// 函数文档注释块到此结束，下面是函数定义
uint32_t FSMC_GetECC(uint32_t FSMC_Bank)	// 定义读取 ECC 值的函数，参数为块编号，返回值为 ECC 计算结果
{
  uint32_t eccval = 0x00000000;	// 先定义变量存放结果并清零，避免未初始化就被使用
  
  if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，块二和块三的结果寄存器地址不同
  {
    /* Get the ECCR2 register value */	// 注释说明下面读取块二的 ECC 结果寄存器
    eccval = FSMC_Bank2->ECCR2;	// 把块二 ECC 结果寄存器的内容读入变量保存起来
  }
  else	// 否则说明是块三，转到块三的处理分支
  {
    /* Get the ECCR3 register value */	// 注释说明下面读取块三的 ECC 结果寄存器
    eccval = FSMC_Bank3->ECCR3;	// 把块三 ECC 结果寄存器的内容读入变量保存起来
  }
  /* Return the error correction code value */	// 注释说明下面把读到并保存的 ECC 值返回给调用者
  return(eccval);	// 返回 ECC 计算结果，调用者可据此判断数据是否出错
}

/**  【译】函数文档注释块开始，下面说明 FSMC 中断的使能与关闭函数
  * @brief  Enables or disables the specified FSMC interrupts.  【译】简要说明使能或关闭指定存储器块的 FSMC 中断，中断源可按位组合
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是存储器块编号，块二块三为 NAND，块四为 PC 卡
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，中断状态寄存器是按块分开的
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，使用它的中断状态寄存器
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，使用它的中断状态寄存器
  *     @arg FSMC_Bank4_PCCARD: FSMC Bank4 PCCARD  【译】取值三表示块四的 PC 卡存储器，使用它的中断状态寄存器
  * @param  FSMC_IT: specifies the FSMC interrupt sources to be enabled or disabled.  【译】参数是要打开或关闭的中断源，多个中断源可按位或组合
  *   This parameter can be any combination of the following values:  【译】本参数可取下面各项的任意组合，写在一起表示同时操作
  *     @arg FSMC_IT_RisingEdge: Rising edge detection interrupt.  【译】取值表示上升沿检测中断，检测到信号上升沿时触发
  *     @arg FSMC_IT_Level: Level edge detection interrupt.  【译】取值表示电平检测中断，检测到约定电平有效时触发
  *     @arg FSMC_IT_FallingEdge: Falling edge detection interrupt.  【译】取值表示下降沿检测中断，检测到信号下降沿时触发
  * @param  NewState: new state of the specified FSMC interrupts.  【译】参数是中断的新状态，只能是使能或关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】本参数可选取值为 ENABLE 表示打开，DISABLE 表示关闭
  * @retval None  【译】返回值说明此项无返回值，只修改中断状态寄存器里的使能位
  */	// 函数文档注释块到此结束，下面是函数定义
void FSMC_ITConfig(uint32_t FSMC_Bank, uint32_t FSMC_IT, FunctionalState NewState)	// 定义 FSMC 中断配置函数，参数为块编号、中断源与新状态
{
  assert_param(IS_FSMC_IT_BANK(FSMC_Bank));	// 参数合法性检查，确认块编号只能是块二、块三或块四
  assert_param(IS_FSMC_IT(FSMC_IT));	// 参数合法性检查，确认中断源取自允许的那几个位
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 参数合法性检查，确认新状态只取使能或关闭
  
  if (NewState != DISABLE)	// 判断新状态是否为非关闭，是则进入打开中断流程
  {
    /* Enable the selected FSMC_Bank2 interrupts */	// 注释说明下面开始打开块二对应的中断使能位
    if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，三个块各有自己的中断状态寄存器
    {
      FSMC_Bank2->SR2 |= FSMC_IT;	// 向块二中断状态寄存器写入中断源掩码，对应位置位
    }
    /* Enable the selected FSMC_Bank3 interrupts */	// 否则再判断是否为块三，若不是则只剩块四
    else if (FSMC_Bank == FSMC_Bank3_NAND)	// 再次判断是否为块三，块三走自己的打开分支
    {
      FSMC_Bank3->SR3 |= FSMC_IT;	// 向块三中断状态寄存器写入中断源掩码，对应位置位
    }
    /* Enable the selected FSMC_Bank4 interrupts */	// 注释说明下面开始打开块四对应的中断使能位
    else	// 剩下的情况就是块四，PC 卡用的就是块四
    {
      FSMC_Bank4->SR4 |= FSMC_IT;	// 向块四中断状态寄存器写入中断源掩码，对应位置位
    }
  }
  else	// 否则说明要关闭中断，进入关闭分支处理
  {
    /* Disable the selected FSMC_Bank2 interrupts */	// 注释说明下面开始关闭块二的中断使能位
    if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，由此决定操作哪一个中断寄存器
    {
      
      FSMC_Bank2->SR2 &= (uint32_t)~FSMC_IT;	// 按位取反后再与运算，清掉中断源对应的位以关闭该中断
    }
    /* Disable the selected FSMC_Bank3 interrupts */	// 否则说明选的是块三，转到关闭块三中断的分支
    else if (FSMC_Bank == FSMC_Bank3_NAND)	// 再次判断是否为块三，块三走自己的关闭分支
    {
      FSMC_Bank3->SR3 &= (uint32_t)~FSMC_IT;	// 取反后与运算清掉块三里对应的中断位，关闭该中断
    }
    /* Disable the selected FSMC_Bank4 interrupts */	// 否则说明选的是块四，转到关闭块四中断的分支
    else	// 剩下的情况就是块四，关闭块四的中断
    {
      FSMC_Bank4->SR4 &= (uint32_t)~FSMC_IT;	// 取反后与运算清掉块四里对应的中断位，关闭该中断
    }
  }
}

/**  【译】函数文档注释块开始，下面说明查询 FSMC 标志位的函数
  * @brief  Checks whether the specified FSMC flag is set or not.  【译】简要说明查询指定存储器块的某个标志位当前是置位还是清零
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是存储器块编号，块二块三为 NAND，块四为 PC 卡
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，状态寄存器也是按块分开的
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，查询它的状态寄存器
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，查询它的状态寄存器
  *     @arg FSMC_Bank4_PCCARD: FSMC Bank4 PCCARD  【译】取值三表示块四的 PC 卡存储器，查询它的状态寄存器
  * @param  FSMC_FLAG: specifies the flag to check.  【译】参数是要查询的标志位，一次只能查一个标志
  *   This parameter can be one of the following values:  【译】本参数可取下面各项之一，分别对应不同的标志位
  *     @arg FSMC_FLAG_RisingEdge: Rising egde detection Flag.  【译】取值表示上升沿检测标志，说明检测到过信号上升沿
  *     @arg FSMC_FLAG_Level: Level detection Flag.  【译】取值表示电平检测标志，说明当前检测到有效电平
  *     @arg FSMC_FLAG_FallingEdge: Falling egde detection Flag.  【译】取值表示下降沿检测标志，说明检测到过信号下降沿
  *     @arg FSMC_FLAG_FEMPT: Fifo empty Flag.  【译】取值表示先进先出缓冲区空标志，说明缓冲区里没有数据
  * @retval The new state of FSMC_FLAG (SET or RESET).  【译】返回值说明返回标志的新状态，置位返回 SET，清零返回 RESET
  */	// 函数文档注释块到此结束，下面是函数定义
FlagStatus FSMC_GetFlagStatus(uint32_t FSMC_Bank, uint32_t FSMC_FLAG)	// 定义标志查询函数，参数为块编号与标志位，返回置位或清零
{
  FlagStatus bitstatus = RESET;	// 先假设标志没有置位，把结果变量的初值设为清零
  uint32_t tmpsr = 0x00000000;	// 再定义一个变量存放读到的状态寄存器内容，初值清零
  
  /* Check the parameters */	// 注释说明下面开始进行参数合法性检查
  assert_param(IS_FSMC_GETFLAG_BANK(FSMC_Bank));	// 参数合法性检查，确认块编号只能是块二、块三或块四
  assert_param(IS_FSMC_GET_FLAG(FSMC_FLAG));	// 参数合法性检查，确认要查询的标志位在允许范围内
  
  if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，把块二的状态寄存器内容读进临时变量
  {
    tmpsr = FSMC_Bank2->SR2;	// 读块二的状态寄存器到临时变量，后面统一按位判断
  }  
  else if(FSMC_Bank == FSMC_Bank3_NAND)	// 否则判断是否为块三，读块三的状态寄存器
  {
    tmpsr = FSMC_Bank3->SR3;	// 读块三的状态寄存器到临时变量，后面统一按位判断
  }
  /* FSMC_Bank4_PCCARD*/	// 注释说明剩下的情况是块四的 PC 卡设备
  else	// 否则只能是块四，读块四的状态寄存器
  {
    tmpsr = FSMC_Bank4->SR4;	// 读块四的状态寄存器到临时变量，后面统一按位判断
  } 
  
  /* Get the flag status */	// 注释说明下面根据读到的寄存器值判断标志是否置位
  if ((tmpsr & FSMC_FLAG) != (uint16_t)RESET )	// 临时变量与标志掩码做与运算，结果非零说明标志已置位
  {
    bitstatus = SET;	// 与运算结果非零，把返回值设为置位
  }
  else	// 否则说明与运算结果为零，标志没有置位
  {
    bitstatus = RESET;	// 把返回值设为清零，表示标志当前没有生效
  }
  /* Return the flag status */	// 注释说明下面把判断结果返回给调用者
  return bitstatus;	// 返回标志状态给调用者，置位回 SET，清零回 RESET
}

/**  【译】函数文档注释块开始，下面说明清除 FSMC 标志位的函数
  * @brief  Clears the FSMC's pending flags.  【译】简要说明清除指定存储器块的待处理标志，一次可清多个标志
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是存储器块编号，块二块三为 NAND，块四为 PC 卡
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，标志位同样按块分别存放
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，清除它的标志
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，清除它的标志
  *     @arg FSMC_Bank4_PCCARD: FSMC Bank4 PCCARD  【译】取值三表示块四的 PC 卡存储器，清除它的标志
  * @param  FSMC_FLAG: specifies the flag to clear.  【译】参数是要清除的标志位，多个标志可按位或组合在一起
  *   This parameter can be any combination of the following values:  【译】本参数可取下面各项的任意组合，一次清除多个标志
  *     @arg FSMC_FLAG_RisingEdge: Rising egde detection Flag.  【译】取值表示上升沿检测标志，写零清除它表示该沿已处理
  *     @arg FSMC_FLAG_Level: Level detection Flag.  【译】取值表示电平检测标志，写零清除它表示该电平已处理
  *     @arg FSMC_FLAG_FallingEdge: Falling egde detection Flag.  【译】取值表示下降沿检测标志，写零清除它表示该沿已处理
  * @retval None  【译】返回值说明此项无返回值，只修改状态寄存器里的标志位
  */	// 函数文档注释块到此结束，下面是函数定义
void FSMC_ClearFlag(uint32_t FSMC_Bank, uint32_t FSMC_FLAG)	// 定义标志清除函数，参数为块编号与要清除的标志位
{
 /* Check the parameters */	// 注释说明下面开始进行参数合法性检查
  assert_param(IS_FSMC_GETFLAG_BANK(FSMC_Bank));	// 参数合法性检查，确认块编号只能是块二、块三或块四
  assert_param(IS_FSMC_CLEAR_FLAG(FSMC_FLAG)) ;	// 参数合法性检查，确认要清掉的标志位在允许范围内
    
  if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，清掉块二状态寄存器里对应的位
  {
    FSMC_Bank2->SR2 &= ~FSMC_FLAG;	// 按位取反后与运算，把标志位清零，其他位保持原状
  }  
  else if(FSMC_Bank == FSMC_Bank3_NAND)	// 否则判断是否为块三，清掉块三里对应的标志位
  {
    FSMC_Bank3->SR3 &= ~FSMC_FLAG;	// 按位取反后与运算，把块三里的标志位清零
  }
  /* FSMC_Bank4_PCCARD*/	// 注释说明剩下的情况是块四的 PC 卡设备
  else	// 否则只能是块四，清掉块四里对应的标志位
  {
    FSMC_Bank4->SR4 &= ~FSMC_FLAG;	// 按位取反后与运算，把块四里的标志位清零
  }
}

/**  【译】函数文档注释块开始，下面说明查询中断是否发生的函数
  * @brief  Checks whether the specified FSMC interrupt has occurred or not.  【译】简要说明查询指定存储器块的某个中断源当前是否已经触发
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数是存储器块编号，块二块三为 NAND，块四为 PC 卡
  *   This parameter can be one of the following values:  【译】本参数可用取值如下，中断状态寄存器按块分开
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一表示块二的 NAND 存储器，查询它的中断状态
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二表示块三的 NAND 存储器，查询它的中断状态
  *     @arg FSMC_Bank4_PCCARD: FSMC Bank4 PCCARD  【译】取值三表示块四的 PC 卡存储器，查询它的中断状态
  * @param  FSMC_IT: specifies the FSMC interrupt source to check.  【译】参数是要查询的中断源，一次只能查一个中断
  *   This parameter can be one of the following values:  【译】本参数可取下面各项之一，分别对应不同的中断源
  *     @arg FSMC_IT_RisingEdge: Rising edge detection interrupt.  【译】取值表示上升沿检测中断，检查它是否已经触发
  *     @arg FSMC_IT_Level: Level edge detection interrupt.  【译】取值表示电平检测中断，检查它是否已经触发
  *     @arg FSMC_IT_FallingEdge: Falling edge detection interrupt.  【译】取值表示下降沿检测中断，检查它是否已经触发
  * @retval The new state of FSMC_IT (SET or RESET).  【译】返回值说明返回中断的新状态，已触发回 SET，未触发回 RESET
  */	// 函数文档注释块到此结束，下面是函数定义
ITStatus FSMC_GetITStatus(uint32_t FSMC_Bank, uint32_t FSMC_IT)	// 定义中断状态查询函数，参数为块编号与中断源，返回是否触发
{
  ITStatus bitstatus = RESET;	// 先假设中断没有触发，把结果变量的初值设为清零
  uint32_t tmpsr = 0x0, itstatus = 0x0, itenable = 0x0;	// 再定义三个变量，分别存放状态寄存器值、中断状态与使能状态
  
  /* Check the parameters */	// 注释说明下面开始进行参数合法性检查
  assert_param(IS_FSMC_IT_BANK(FSMC_Bank));	// 参数合法性检查，确认块编号只能是块二、块三或块四
  assert_param(IS_FSMC_GET_IT(FSMC_IT));	// 参数合法性检查，确认要查询的中断源在允许范围内
  
  if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断是否为块二，把块二的状态寄存器内容读进临时变量
  {
    tmpsr = FSMC_Bank2->SR2;	// 读块二的状态寄存器到临时变量，供后面判断使用
  }  
  else if(FSMC_Bank == FSMC_Bank3_NAND)	// 否则判断是否为块三，读块三的状态寄存器
  {
    tmpsr = FSMC_Bank3->SR3;	// 读块三的状态寄存器到临时变量，供后面判断使用
  }
  /* FSMC_Bank4_PCCARD*/	// 注释说明剩下的情况是块四的 PC 卡设备
  else	// 否则说明是块四，转到块四的处理分支
  {
    tmpsr = FSMC_Bank4->SR4;	// 读取第 4 存储区状态寄存器的值，先暂存到临时变量里备用。
  } 
  
  itstatus = tmpsr & FSMC_IT;	// 把状态寄存器与中断标志掩码按位与，取出该中断的状态位。
  
  itenable = tmpsr & (FSMC_IT >> 3);	// 把掩码右移三位后再按位与，取出该中断对应的使能位。
  if ((itstatus != (uint32_t)RESET)  && (itenable != (uint32_t)RESET))	// 只有状态位和使能位都不为零时，才说明中断真正发生了。
  {
    bitstatus = SET;	// 两个条件同时成立，就把函数返回值置为置位状态。
  }
  else	// 否则说明状态位或使能位至少有一个为零，中断并未成立。
  {
    bitstatus = RESET;	// 把返回值设为复位状态，表示该中断当前没有发生。
  }
  return bitstatus;	// 返回检测结果，供上层程序判断是否需要进入中断处理。
}

/**  【译】函数说明注释块的起始行，下面逐行介绍功能参数和返回值。
  * @brief  Clears the FSMC's interrupt pending bits.  【译】函数功能：清除 FSMC 灵活静态存储器控制器的中断挂起位。
  * @param  FSMC_Bank: specifies the FSMC Bank to be used  【译】参数 FSMC_Bank 指定本次要操作的是哪一个 FSMC 存储区。
  *   This parameter can be one of the following values:  【译】该参数只能从下面列出的三个取值中挑选一个来使用。
  *     @arg FSMC_Bank2_NAND: FSMC Bank2 NAND  【译】取值一：第 2 存储区，此时该区被配置为 NAND 闪存控制器。
  *     @arg FSMC_Bank3_NAND: FSMC Bank3 NAND  【译】取值二：第 3 存储区，同样被配置为 NAND 闪存控制器。
  *     @arg FSMC_Bank4_PCCARD: FSMC Bank4 PCCARD  【译】取值三：第 4 存储区，此时该区被配置为 PC 卡接口控制器。
  * @param  FSMC_IT: specifies the interrupt pending bit to clear.  【译】参数 FSMC_IT 指定本次要清除哪一个中断挂起标志位。
  *   This parameter can be any combination of the following values:  【译】该参数可以是下列三个取值的任意按位或组合，即可同时清多位。
  *     @arg FSMC_IT_RisingEdge: Rising edge detection interrupt.  【译】取值一：上升沿检测中断，引脚出现上升沿时置位。
  *     @arg FSMC_IT_Level: Level edge detection interrupt.  【译】取值二：电平检测中断，信号电平满足条件时触发。
  *     @arg FSMC_IT_FallingEdge: Falling edge detection interrupt.  【译】取值三：下降沿检测中断，引脚出现下降沿时置位。
  * @retval None  【译】返回值：无，本函数只清除标志，不返回任何数值。
  */	// 函数说明注释到此结束，紧接着的一行才是真正的函数定义。
void FSMC_ClearITPendingBit(uint32_t FSMC_Bank, uint32_t FSMC_IT)	// 定义清除中断挂起位的函数，接收存储区号和中断标志两个参数。
{
  /* Check the parameters */	// 参数合法性检查提示行，提醒下面先校验参数再写寄存器。
  assert_param(IS_FSMC_IT_BANK(FSMC_Bank));	// 调用参数合法性检查宏，确认存储区号只能是第 2、3、4 区。
  assert_param(IS_FSMC_IT(FSMC_IT));	// 调用参数合法性检查宏，确认中断标志位落在允许的取值范围内。
    
  if(FSMC_Bank == FSMC_Bank2_NAND)	// 判断用户是否选择第 2 存储区，是则去改第 2 区的状态寄存器。
  {
    FSMC_Bank2->SR2 &= ~(FSMC_IT >> 3);	// 把中断掩码右移三位取反后按位与，用写零的方式清挂起位。
  }  
  else if(FSMC_Bank == FSMC_Bank3_NAND)	// 否则若用户选择第 3 存储区，就转去清除第 3 区的中断标志。
  {
    FSMC_Bank3->SR3 &= ~(FSMC_IT >> 3);	// 对第 3 区状态寄存器做同样的取反按位与，把挂起位清掉。
  }
  /* FSMC_Bank4_PCCARD*/	// 该行注释说明前面条件都不满足时，剩下的就是第 4 区 PC 卡模式。
  else	// 剩余情况统一按第 4 存储区处理，因为本参数只有三种合法取值。
  {
    FSMC_Bank4->SR4 &= ~(FSMC_IT >> 3);	// 清除第 4 区对应的中断挂起位，写法与前两个存储区完全一致。
  }
}

/**  【译】分组注释块的开始行，用来标记一组中断相关函数到此结束。
  * @}  【译】该标记表示上面这组函数在自动生成的文档中归为同一分组。
  */	// 这一层分组注释结束，下面还有两层更大的分组结束标记。

/**  【译】又一个分组结束注释块的开始行，用于关闭再上一层的分组。
  * @}  【译】关闭上一层分组，对应文件前面为这组函数打开的分组标记。
  */	// 该层分组注释到此结束，文件的结构层次再向上退一层。

/**  【译】最外层分组结束注释块的开始行，为整个函数列表做收尾。
  * @}  【译】关闭最外层分组，至此全部函数的说明分组都结束了。
  */	// 最外层分组注释结束，下面只剩下文件末尾的版权说明行。

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件尾部的版权与结束标记行，表示本文件内容到此处为止。
