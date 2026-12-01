/**  【译】文档注释开始，下面的信息供 Doxygen 生成说明文档使用
  ******************************************************************************  【译】注释装饰分隔线，只为排版整齐，没有程序含义
  * @file    stm32f10x_dac.c  【译】本文件名 stm32f10x_dac.c，即 DAC 数模转换器的标准库驱动文件
  * @author  MCD Application Team  【译】作者为 MCD 应用团队，即意法半导体官方固件库开发小组
  * @version V3.5.0  【译】版本号 V3.5.0，是本系列标准外设库的最后一个发布版本
  * @date    11-March-2011  【译】发布日期 2011 年 3 月 11 日，属于较早期的官方库
  * @brief   This file provides all the DAC firmware functions.  【译】文件简介：本文件提供 DAC 数模转换器的全部固件库函数
  ******************************************************************************  【译】注释装饰分隔线，用于划分简介与注意事项两段内容
  * @attention  【译】注意事项段落开始，下面是要提醒使用者特别留意的内容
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
  */	// 该段版权注释到此结束，下面是普通的代码区域

/* Includes ------------------------------------------------------------------*/	// 头文件包含区域开始，标明接下来要引入依赖的头文件
#include "stm32f10x_dac.h"	// 包含 DAC 数模转换器驱动的头文件，里面有寄存器定义与函数声明
#include "stm32f10x_rcc.h"	// 包含 RCC 复位与时钟控制头文件，因为复位 DAC 要用它提供的函数

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把下面代码加入 STM32F10x 标准外设驱动这个文档分组
  * @{  【译】文档分组开始标记，表示该分组的成员从这里起算
  */	// 结束上面这个分组说明的注释块，后面开始写实体代码

/** @defgroup DAC  【译】文档命令 defgroup 声明一个名为 DAC 的分组，便于分类查阅
  * @brief DAC driver modules  【译】分组简介：本分组收纳 DAC 数模转换器驱动模块的全部内容
  * @{  【译】分组开始标记，表示 DAC 分组的内容从下一行起算
  */	// 结束分组说明的注释块，后续开始具体代码

/** @defgroup DAC_Private_TypesDefinitions  【译】声明私有类型定义分组，本文件里该分组实际是空的
  * @{  【译】私有类型定义分组开始标记，内容在后面
  */	// 结束该分组的文档说明，下面才是真正的分组内容

/**  【译】本文件没有私有的类型定义，这里只保留一个空的说明块
  * @}  【译】关闭私有类型定义分组，成员到此为止
  */	// 结束这个空说明块的注释，随后进入私有宏定义部分

/** @defgroup DAC_Private_Defines  【译】声明私有宏定义分组，下面定义的常量只在本文件内部使用
  * @{  【译】私有宏定义分组开始标记，紧跟其后是常量定义
  */	// 结束该分组的文档说明，准备写具体的宏常量

/* CR register Mask */	// 控制寄存器 CR 的位屏蔽码，注释说明它用于清理相关位
#define CR_CLEAR_MASK              ((uint32_t)0x00000FFE)	// CR 寄存器清零掩码，用于清除缓冲、触发、波形和幅度等配置位

/* DAC Dual Channels SWTRIG masks */	// 双通道软件触发相关掩码，注释说明下面两个宏的用途
#define DUAL_SWTRIG_SET            ((uint32_t)0x00000003)	// 双通道软件触发置位掩码，最低两位同时置一以触发两个通道
#define DUAL_SWTRIG_RESET          ((uint32_t)0xFFFFFFFC)	// 双通道软件触发清零掩码，最低两位为低、其余位全为高

/* DHR registers offsets */	// 数据保持寄存器 DHR 相对基地址的偏移量，供指针运算使用
#define DHR12R1_OFFSET             ((uint32_t)0x00000008)	// 通道一十二位右对齐保持寄存器的偏移量，值为八
#define DHR12R2_OFFSET             ((uint32_t)0x00000014)	// 通道二十二位右对齐保持寄存器的偏移量，值为十六进制的十四
#define DHR12RD_OFFSET             ((uint32_t)0x00000020)	// 双通道十二位右对齐保持寄存器的偏移量，用于一次写两路

/* DOR register offset */	// 数据输出寄存器 DOR 的偏移量，读它可得到当前输出数字量
#define DOR_OFFSET                 ((uint32_t)0x0000002C)	// 输出寄存器偏移量是十六进制的二 C，换算成十进制是四十四
/**  【译】私有宏定义分组结束，后面不再有本文件的内部宏
  * @}  【译】私有宏定义分组关闭标记，成员到此为止
  */	// 结束该分组说明的注释块，后面换到下一个分组

/** @defgroup DAC_Private_Macros  【译】声明私有宏函数分组，本文件没有用到带参数的宏
  * @{  【译】私有宏函数分组开始标记，紧跟其后是具体内容
  */	// 结束该分组的文档说明，准备写宏函数内容

/**  【译】本文件没有私有宏函数，这里只放一个空的说明块占位
  * @}  【译】关闭私有宏函数分组，本分组的成员个数为零个
  */	// 结束这个空说明块，接着转向静态变量部分

/** @defgroup DAC_Private_Variables  【译】声明私有变量分组，存放只在本文件可见的静态变量
  * @{  【译】私有变量分组开始标记，下面列出变量定义
  */	// 结束该分组的文档说明，可以写变量了

/**  【译】本文件没有需要保存的私有变量，这里留空不写
  * @}  【译】关闭私有变量分组，该分组的成员到此为止
  */	// 结束该分组注释块，接下来是函数原型分组

/** @defgroup DAC_Private_FunctionPrototypes  【译】声明私有函数原型分组，用于提前声明本文件的内部函数
  * @{  【译】私有函数原型分组开始标记，紧跟其后是声明
  */	// 结束该分组的文档说明，准备写函数原型

/**  【译】本文件没有需要提前声明的私有函数，因此这里留空
  * @}  【译】关闭私有函数原型分组，该分组成员为空
  */	// 结束这个空说明块，下面进入真正的函数实现

/** @defgroup DAC_Private_Functions  【译】声明私有函数分组，本文件全部函数实现都写在这里
  * @{  【译】私有函数分组开始标记，下面开始逐个实现函数
  */	// 结束该分组的文档说明，第一个函数紧随其后

/**  【译】第一个函数的文档注释开始，讲的是 DAC 反初始化
  * @brief  Deinitializes the DAC peripheral registers to their default reset values.  【译】函数简介：把 DAC 数模转换器的寄存器恢复成复位默认值
  * @param  None  【译】参数说明：本函数不需要任何参数，直接调用即可
  * @retval None  【译】返回值说明：本函数没有返回值，只做寄存器复位
  */	// 结束该函数的文档注释块，下面是函数定义本体
void DAC_DeInit(void)	// 函数定义：DAC 反初始化，参数表为空表示不接收输入
{
  /* Enable DAC reset state */	// 打开 DAC 的复位状态，让外设回到上电时的初始配置
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_DAC, ENABLE);	// 调用 RCC 的 APB1 外设复位函数，第二参数表示进入复位
  /* Release DAC from reset state */	// 释放复位状态，让 DAC 退出复位并可以接受后续配置
  RCC_APB1PeriphResetCmd(RCC_APB1Periph_DAC, DISABLE);	// 再次调用同一函数，第二参数改为禁止即撤销复位
}

/**  【译】第二个函数的文档注释开始，讲的是 DAC 初始化
  * @brief  Initializes the DAC peripheral according to the specified  【译】函数简介：按照结构体里的参数配置指定的 DAC 通道
  *         parameters in the DAC_InitStruct.  【译】接着上一行，说明配置参数都来自 DAC 初始化结构体
  * @param  DAC_Channel: the selected DAC channel.  【译】参数一：要选择的 DAC 通道，只能是通道一或通道二
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面逐条列出允许的取值
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】可选值一：选择 DAC 数模转换器的通道一
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】可选值二：选择 DAC 数模转换器的通道二
  * @param  DAC_InitStruct: pointer to a DAC_InitTypeDef structure that  【译】参数二：指向初始化结构体的指针，里面装该通道的配置
  *        contains the configuration information for the specified DAC channel.  【译】补齐上一行，说明结构体里存放的是指定通道的配置信息
  * @retval None  【译】返回值说明：本函数执行完不返回任何数值
  */	// 结束该函数的文档注释，下面是初始化函数本体
void DAC_Init(uint32_t DAC_Channel, DAC_InitTypeDef* DAC_InitStruct)	// 函数定义：DAC 初始化，接收通道号与结构体指针两个参数
{
  uint32_t tmpreg1 = 0, tmpreg2 = 0;	// 定义两个三十二位临时变量并存零，稍后用来拼装寄存器值
  /* Check the DAC parameters */	// 开始检查传入的参数是否合法，不合法会被断言拦下
  assert_param(IS_DAC_TRIGGER(DAC_InitStruct->DAC_Trigger));	// 检查触发源是否属于允许的枚举值，防止写入非法触发选择
  assert_param(IS_DAC_GENERATE_WAVE(DAC_InitStruct->DAC_WaveGeneration));	// 检查波形发生方式是否合法，只能是禁止、噪声或三角波
  assert_param(IS_DAC_LFSR_UNMASK_TRIANGLE_AMPLITUDE(DAC_InitStruct->DAC_LFSRUnmask_TriangleAmplitude));	// 检查噪声掩码与三角波幅度参数是否在允许范围内
  assert_param(IS_DAC_OUTPUT_BUFFER_STATE(DAC_InitStruct->DAC_OutputBuffer));	// 检查输出缓冲状态是否合法，只能是使能或禁止两种
/*---------------------------- DAC CR Configuration --------------------------*/	// 下面是配置控制寄存器 CR 的代码区域分隔注释
  /* Get the DAC CR value */	// 先读出控制寄存器当前值，避免后面改动把别的位冲掉
  tmpreg1 = DAC->CR;	// 把寄存器内容读入临时变量一，作为后续修改的基础
  /* Clear BOFFx, TENx, TSELx, WAVEx and MAMPx bits */	// 清除本通道的缓冲、触发、波形和幅度等配置位，其他位保留
  tmpreg1 &= ~(CR_CLEAR_MASK << DAC_Channel);	// 按通道号左移掩码后再取反相与，正好只清对应通道的位
  /* Configure for the selected DAC channel: buffer output, trigger, wave generation,  【译】注释说明接下来的配置内容：缓冲、触发、波形和幅度
     mask/amplitude for wave generation */	// 接着上一行，说明这些配置分别对应结构体里的哪个成员
  /* Set TSELx and TENx bits according to DAC_Trigger value */	// 根据触发源的取值，设置触发选择位与触发使能位
  /* Set WAVEx bits according to DAC_WaveGeneration value */	// 根据波形发生方式的取值，设置波形选择位
  /* Set MAMPx bits according to DAC_LFSRUnmask_TriangleAmplitude value */	// 根据噪声掩码或三角波幅度的取值，设置幅度位
  /* Set BOFFx bit according to DAC_OutputBuffer value */	// 根据输出缓冲的取值，设置对应的缓冲开关位
  tmpreg2 = (DAC_InitStruct->DAC_Trigger | DAC_InitStruct->DAC_WaveGeneration |	// 把四个配置项按位或成一个整体，一次写入临时变量二
             DAC_InitStruct->DAC_LFSRUnmask_TriangleAmplitude | DAC_InitStruct->DAC_OutputBuffer);	// 接着上一行，把结构体里的四项配置合并成待写入的数值
  /* Calculate CR register value depending on DAC_Channel */	// 按通道号把配置值左移，移到该通道对应的位段上
  tmpreg1 |= tmpreg2 << DAC_Channel;	// 把移位后的配置值与临时变量一相或，得到最终寄存器值
  /* Write to DAC CR */	// 最后一步，把算好的值写回控制寄存器 CR 生效
  DAC->CR = tmpreg1;	// 写入控制寄存器，配置从这一刻起真正生效
}

/**  【译】第三个函数的文档注释开始，讲的是结构体初始化
  * @brief  Fills each DAC_InitStruct member with its default value.  【译】函数简介：给初始化结构体的每个成员填上复位默认值
  * @param  DAC_InitStruct : pointer to a DAC_InitTypeDef structure which will  【译】参数：指向待初始化结构体的指针，调用前要先定义好
  *         be initialized.  【译】补齐上一行，说明这个结构体会被本函数写满默认值
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是结构体初始化函数本体
void DAC_StructInit(DAC_InitTypeDef* DAC_InitStruct)	// 函数定义：DAC 结构体初始化，传入结构体指针即可
{
/*--------------- Reset DAC init structure parameters values -----------------*/	// 下面的代码把四个结构体成员逐个恢复成默认值
  /* Initialize the DAC_Trigger member */	// 第一项：初始化触发源成员，先填上默认值
  DAC_InitStruct->DAC_Trigger = DAC_Trigger_None;	// 默认不选任何触发源，相当于关闭外部与软件触发
  /* Initialize the DAC_WaveGeneration member */	// 第二项：初始化波形发生方式成员，先写默认值
  DAC_InitStruct->DAC_WaveGeneration = DAC_WaveGeneration_None;	// 默认不产生任何波形，即普通数模转换模式
  /* Initialize the DAC_LFSRUnmask_TriangleAmplitude member */	// 第三项：初始化噪声掩码与三角波幅度成员，写默认值
  DAC_InitStruct->DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bit0;	// 默认掩码取位零，对应噪声最小或三角波幅度最小
  /* Initialize the DAC_OutputBuffer member */	// 第四项：初始化输出缓冲成员，写上默认取值
  DAC_InitStruct->DAC_OutputBuffer = DAC_OutputBuffer_Enable;	// 默认使能输出缓冲，可增强驱动能力但输出范围略缩小
}

/**  【译】第四个函数的文档注释开始，讲的是通道使能控制
  * @brief  Enables or disables the specified DAC channel.  【译】函数简介：打开或者关闭指定的 DAC 通道输出
  * @param  DAC_Channel: the selected DAC channel.  【译】参数一：要操作的 DAC 通道，可选通道一或者通道二
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面逐条列出允许的通道编号
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】可选值一：选择 DAC 数模转换器的通道一
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】可选值二：选择 DAC 数模转换器的通道二
  * @param  NewState: new state of the DAC channel.  【译】参数二：通道的新状态，只有使能和禁止两种选择
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能或禁止，其他值会被断言检查拦下
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是通道使能函数本体
void DAC_Cmd(uint32_t DAC_Channel, FunctionalState NewState)	// 函数定义：DAC 通道使能控制，参数为通道号与新状态
{
  /* Check the parameters */	// 开始检查参数，先确认通道号合法再确认状态合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号只能是通道一或通道二，防止移位越界
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态只能是使能或禁止，避免写入无意义的值
  if (NewState != DISABLE)	// 判断新状态是否不等于禁止，也就是要使能的情况
  {
    /* Enable the selected DAC channel */	// 进入使能分支，下面把该通道的使能位置一
    DAC->CR |= (DAC_CR_EN1 << DAC_Channel);	// 把通道一的使能位按通道号左移，再或进寄存器完成置位
  }
  else	// 否则说明状态为禁止，转到关闭通道的分支
  {
    /* Disable the selected DAC channel */	// 进入禁止分支，下面把该通道的使能位清零
    DAC->CR &= ~(DAC_CR_EN1 << DAC_Channel);	// 先左移定位到本通道的使能位，取反后相与即清零该位
  }
}
#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 条件编译：只有小容量、中容量和大容量超值型才编译下面代码
/**  【译】第五个函数的文档注释开始，讲的是中断使能控制
  * @brief  Enables or disables the specified DAC interrupts.  【译】函数简介：打开或者关闭指定 DAC 通道的中断
  * @param  DAC_Channel: the selected DAC channel.  【译】参数一：要操作的 DAC 通道，可选通道一或者通道二
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出允许的通道
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】可选值一：选择 DAC 数模转换器的通道一
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】可选值二：选择 DAC 数模转换器的通道二
  * @param  DAC_IT: specifies the DAC interrupt sources to be enabled or disabled.  【译】参数二：要打开或关闭的中断源，用位掩码表示
  *   This parameter can be the following values:  【译】说明该参数的可选值，下面只列出一种中断
  *     @arg DAC_IT_DMAUDR: DMA underrun interrupt mask  【译】可选值：DMA 下溢中断，即直接存储器访问没跟上数据流
  * @param  NewState: new state of the specified DAC interrupts.  【译】参数三：中断的新状态，只有使能和禁止两个取值
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能或禁止，否则断言检查会报错
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是中断使能函数本体
void DAC_ITConfig(uint32_t DAC_Channel, uint32_t DAC_IT, FunctionalState NewState)	// 函数定义：DAC 中断使能控制，参数为通道、中断源和状态
{
  /* Check the parameters */	// 开始检查三个参数，逐个确认合法后再改寄存器
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，只允许通道一或通道二
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态是否合法，只允许使能或者禁止
  assert_param(IS_DAC_IT(DAC_IT));	// 检查中断源掩码是否合法，只允许 DMA 下溢中断这一种

  if (NewState != DISABLE)	// 判断新状态不是禁止，也就是要打开中断
  {
    /* Enable the selected DAC interrupts */	// 进入打开中断的分支，下面给中断使能位置一
    DAC->CR |=  (DAC_IT << DAC_Channel);	// 把中断掩码按通道号左移后或进寄存器，打开对应通道中断
  }
  else	// 否则说明新状态为禁止，转到关闭中断的分支
  {
    /* Disable the selected DAC interrupts */	// 进入关闭中断的分支，下面把中断使能位清零
    DAC->CR &= (~(uint32_t)(DAC_IT << DAC_Channel));	// 左移定位后取反相与清零，先转无符号数避免符号扩展
  }
}
#endif	// 条件编译结束，上面的中断函数只在超值型芯片上有效

/**  【译】第六个函数的文档注释开始，讲的是 DMA 请求使能
  * @brief  Enables or disables the specified DAC channel DMA request.  【译】函数简介：打开或关闭指定通道的 DMA 请求
  * @param  DAC_Channel: the selected DAC channel.  【译】参数一：要操作的 DAC 通道，可选通道一或者通道二
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出允许的通道编号
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】可选值一：选择 DAC 数模转换器的通道一
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】可选值二：选择 DAC 数模转换器的通道二
  * @param  NewState: new state of the selected DAC channel DMA request.  【译】参数二：DMA 请求的新状态，只有使能和禁止两种
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能或禁止，其他值会被断言拦下
  * @retval None  【译】返回值说明：本函数执行完不返回任何数值
  */	// 结束该函数的文档注释，下面是 DMA 使能函数本体
void DAC_DMACmd(uint32_t DAC_Channel, FunctionalState NewState)	// 函数定义：DAC 的 DMA 请求使能，参数是通道号和新状态
{
  /* Check the parameters */	// 开始检查参数，先看通道号再看新状态
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，只能是通道一或者通道二
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态是否合法，只能是使能或者禁止
  if (NewState != DISABLE)	// 判断新状态不是禁止，即要打开 DMA 请求
  {
    /* Enable the selected DAC channel DMA request */	// 进入打开分支，下面给本通道的 DMA 请求使能位置一
    DAC->CR |= (DAC_CR_DMAEN1 << DAC_Channel);	// 把通道一的 DMA 使能位按通道号左移，再或进寄存器
  }
  else	// 否则状态为禁止，转到关闭 DMA 请求的分支
  {
    /* Disable the selected DAC channel DMA request */	// 进入关闭分支，下面把本通道的 DMA 请求位清零
    DAC->CR &= ~(DAC_CR_DMAEN1 << DAC_Channel);	// 左移定位到本通道的 DMA 位，取反相与后即完成清零
  }
}

/**  【译】第七个函数的文档注释开始，讲的是软件触发使能
  * @brief  Enables or disables the selected DAC channel software trigger.  【译】函数简介：打开或者关闭指定通道的软件触发
  * @param  DAC_Channel: the selected DAC channel.  【译】参数一：要操作的 DAC 通道，可选通道一或者通道二
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出允许的通道编号
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】可选值一：选择 DAC 数模转换器的通道一
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】可选值二：选择 DAC 数模转换器的通道二
  * @param  NewState: new state of the selected DAC channel software trigger.  【译】参数二：软件触发的新状态，只有使能和禁止两种
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能或禁止，否则断言检查会报错
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是软件触发函数本体
void DAC_SoftwareTriggerCmd(uint32_t DAC_Channel, FunctionalState NewState)	// 函数定义：DAC 软件触发控制，参数为通道号与新状态
{
  /* Check the parameters */	// 开始检查参数，确认通道号与新状态都合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，只允许通道一或通道二
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态是否合法，只允许使能或者禁止
  if (NewState != DISABLE)	// 判断新状态不是禁止，即要打开软件触发
  {
    /* Enable software trigger for the selected DAC channel */	// 进入打开分支，下面给本通道的软件触发位置一
    DAC->SWTRIGR |= (uint32_t)DAC_SWTRIGR_SWTRIG1 << (DAC_Channel >> 4);	// 通道号右移四位再左移，因为触发位按通道序号排列
  }
  else	// 否则状态为禁止，转到关闭软件触发的分支
  {
    /* Disable software trigger for the selected DAC channel */	// 进入关闭分支，下面把本通道的软件触发位清零
    DAC->SWTRIGR &= ~((uint32_t)DAC_SWTRIGR_SWTRIG1 << (DAC_Channel >> 4));	// 同样先把通道号右移四位，再取反相与完成清零
  }
}

/**  【译】第八个函数的文档注释开始，讲的是双通道软件触发
  * @brief  Enables or disables simultaneously the two DAC channels software  【译】函数简介：同时打开或关闭两个通道的软件触发
  *   triggers.  【译】补齐上一行，说明本函数一次操作两个通道
  * @param  NewState: new state of the DAC channels software triggers.  【译】参数：两个通道软件触发的新状态，只有使能和禁止
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能或禁止，其他值会被断言拦下
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是双通道触发函数本体
void DAC_DualSoftwareTriggerCmd(FunctionalState NewState)	// 函数定义：双通道软件触发控制，只需传入一个新状态
{
  /* Check the parameters */	// 开始检查参数，只有状态一个参数需要确认
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态是否合法，只能是使能或者禁止
  if (NewState != DISABLE)	// 判断新状态不是禁止，即要同时打开两路触发
  {
    /* Enable software trigger for both DAC channels */	// 进入打开分支，下面同时置位两个通道的触发位
    DAC->SWTRIGR |= DUAL_SWTRIG_SET ;	// 用双通道置位掩码或进寄存器，最低两位一起置一
  }
  else	// 否则状态为禁止，转到同时关闭两路触发的分支
  {
    /* Disable software trigger for both DAC channels */	// 进入关闭分支，下面同时清零两个通道的触发位
    DAC->SWTRIGR &= DUAL_SWTRIG_RESET;	// 用双通道清零掩码相与，最低两位清掉其余位保留
  }
}

/**  【译】第九个函数的文档注释开始，讲的是波形发生控制
  * @brief  Enables or disables the selected DAC channel wave generation.  【译】函数简介：打开或关闭指定通道的噪声波或三角波输出
  * @param  DAC_Channel: the selected DAC channel.  【译】参数一：要操作的 DAC 通道，可选通道一或者通道二
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出允许的通道编号
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】可选值一：选择 DAC 数模转换器的通道一
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】可选值二：选择 DAC 数模转换器的通道二
  * @param  DAC_Wave: Specifies the wave type to enable or disable.  【译】参数二：要打开或关闭的波形类型，用位掩码表示
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出两种波形
  *     @arg DAC_Wave_Noise: noise wave generation  【译】可选值一：噪声波，由线性反馈移位寄存器生成随机序列
  *     @arg DAC_Wave_Triangle: triangle wave generation  【译】可选值二：三角波，由计数器上下计数生成斜坡波形
  * @param  NewState: new state of the selected DAC channel wave generation.  【译】参数三：波形发生的新状态，只有使能和禁止两种
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能或禁止，否则断言检查会报错
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是波形控制函数本体
void DAC_WaveGenerationCmd(uint32_t DAC_Channel, uint32_t DAC_Wave, FunctionalState NewState)	// 函数定义：DAC 波形发生控制，参数为通道、波形和状态
{
  /* Check the parameters */	// 开始检查参数，三个参数都要逐个确认
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，只允许通道一或通道二
  assert_param(IS_DAC_WAVE(DAC_Wave));	// 检查波形掩码是否合法，只允许噪声或三角波
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查新状态是否合法，只允许使能或者禁止
  if (NewState != DISABLE)	// 判断新状态不是禁止，即要打开波形发生功能
  {
    /* Enable the selected wave generation for the selected DAC channel */	// 进入打开分支，下面给本通道的波形选择位置一
    DAC->CR |= DAC_Wave << DAC_Channel;	// 把波形掩码按通道号左移，再或进寄存器完成置位
  }
  else	// 否则状态为禁止，转到关闭波形发生的分支
  {
    /* Disable the selected wave generation for the selected DAC channel */	// 进入关闭分支，下面把本通道的波形选择位清零
    DAC->CR &= ~(DAC_Wave << DAC_Channel);	// 波形掩码按通道号左移后取反相与，即清除该位
  }
}

/**  【译】第十个函数的文档注释开始，讲的是通道一数据写入
  * @brief  Set the specified data holding register value for DAC channel1.  【译】函数简介：给通道一的数据保持寄存器写入待转换数值
  * @param  DAC_Align: Specifies the data alignment for DAC channel1.  【译】参数一：通道一的数据对齐方式，决定数据摆放位置
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出三种对齐方式
  *     @arg DAC_Align_8b_R: 8bit right data alignment selected  【译】可选值一：八位数据右对齐，只用低八位有效数据
  *     @arg DAC_Align_12b_L: 12bit left data alignment selected  【译】可选值二：十二位数据左对齐，低四位补零凑满十六位
  *     @arg DAC_Align_12b_R: 12bit right data alignment selected  【译】可选值三：十二位数据右对齐，低十二位放数据
  * @param  Data : Data to be loaded in the selected data holding register.  【译】参数二：要写进保持寄存器的数据，即待转换的数值
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是通道一写数据函数本体
void DAC_SetChannel1Data(uint32_t DAC_Align, uint16_t Data)	// 函数定义：写通道一数据，参数为对齐方式和数据值
{  
  __IO uint32_t tmp = 0;	// 定义一个三十二位的临时地址变量并清零，用来算寄存器地址
  
  /* Check the parameters */	// 开始检查参数，对齐方式和数据都要合法
  assert_param(IS_DAC_ALIGN(DAC_Align));	// 检查对齐方式是否属于允许的三种取值之一
  assert_param(IS_DAC_DATA(Data));	// 检查数据是否超出十二位范围，超了会丢高位
  
  tmp = (uint32_t)DAC_BASE;	// 先取 DAC 外设的基地址，作为计算寄存器地址的起点
  tmp += DHR12R1_OFFSET + DAC_Align;	// 基地址加上通道一保持寄存器偏移，再加对齐方式偏移

  /* Set the DAC channel1 selected data holding register */	// 把算好的地址强转成寄存器指针，向其中写入数据
  *(__IO uint32_t *) tmp = Data;	// 用指针解引用写寄存器，数据进入保持寄存器等待触发
}

/**  【译】第十一个函数的文档注释开始，讲的是通道二数据写入
  * @brief  Set the specified data holding register value for DAC channel2.  【译】函数简介：给通道二的数据保持寄存器写入待转换数值
  * @param  DAC_Align: Specifies the data alignment for DAC channel2.  【译】参数一：通道二的数据对齐方式，决定数据摆放位置
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出三种对齐方式
  *     @arg DAC_Align_8b_R: 8bit right data alignment selected  【译】可选值一：八位数据右对齐，只用低八位有效数据
  *     @arg DAC_Align_12b_L: 12bit left data alignment selected  【译】可选值二：十二位数据左对齐，低四位补零凑满十六位
  *     @arg DAC_Align_12b_R: 12bit right data alignment selected  【译】可选值三：十二位数据右对齐，低十二位放数据
  * @param  Data : Data to be loaded in the selected data holding register.  【译】参数二：要写进保持寄存器的数据，即待转换的数值
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是通道二写数据函数本体
void DAC_SetChannel2Data(uint32_t DAC_Align, uint16_t Data)	// 函数定义：写通道二数据，参数为对齐方式和数据值
{
  __IO uint32_t tmp = 0;	// 同样定义一个三十二位临时变量并清零，用来拼寄存器地址

  /* Check the parameters */	// 开始检查参数，对齐方式和数据都要合法
  assert_param(IS_DAC_ALIGN(DAC_Align));	// 检查对齐方式是否属于允许的三种取值之一
  assert_param(IS_DAC_DATA(Data));	// 检查数据是否超出十二位范围，超了高位会被截掉
  
  tmp = (uint32_t)DAC_BASE;	// 先取 DAC 外设基地址，作为地址计算的起点
  tmp += DHR12R2_OFFSET + DAC_Align;	// 加上通道二保持寄存器偏移，再加对齐方式带来的偏移

  /* Set the DAC channel2 selected data holding register */	// 把算好的地址转成寄存器指针并写入数据
  *(__IO uint32_t *)tmp = Data;	// 指针解引用写寄存器，写完等触发信号到来就转换
}

/**  【译】第十二个函数的文档注释开始，讲的是双通道数据写入
  * @brief  Set the specified data holding register value for dual channel  【译】函数简介：一次给两个通道的数据保持寄存器写数值
  *   DAC.  【译】补齐上一行，说明本函数适用于两路同时输出的场合
  * @param  DAC_Align: Specifies the data alignment for dual channel DAC.  【译】参数一：双通道的数据对齐方式，决定数据摆放位置
  *   This parameter can be one of the following values:  【译】说明该参数的可选值，下面列出三种对齐方式
  *     @arg DAC_Align_8b_R: 8bit right data alignment selected  【译】可选值一：八位数据右对齐，只用低八位有效数据
  *     @arg DAC_Align_12b_L: 12bit left data alignment selected  【译】可选值二：十二位数据左对齐，低四位补零凑满十六位
  *     @arg DAC_Align_12b_R: 12bit right data alignment selected  【译】可选值三：十二位数据右对齐，低十二位放数据
  * @param  Data2: Data for DAC Channel2 to be loaded in the selected data  【译】参数二：通道二的数据，会被放进高十六位那半边
  *   holding register.  【译】补齐上一行，说明通道二数据写入对应的保持寄存器
  * @param  Data1: Data for DAC Channel1 to be loaded in the selected data  【译】参数三：通道一的数据，会被放进低十六位那半边
  *   holding register.  【译】补齐上一行，说明通道一数据写入对应的保持寄存器
  * @retval None  【译】返回值说明：本函数不返回任何数值
  */	// 结束该函数的文档注释，下面是双通道写数据函数本体
void DAC_SetDualChannelData(uint32_t DAC_Align, uint16_t Data2, uint16_t Data1)	// 函数定义：双通道写数据，参数为对齐方式和两个数据
{
  uint32_t data = 0, tmp = 0;	// 定义两个三十二位变量，一个拼数据一个算地址，都清零
  
  /* Check the parameters */	// 开始检查参数，对齐方式和两个数据都要合法
  assert_param(IS_DAC_ALIGN(DAC_Align));	// 检查对齐方式参数是否合法，防止传入非法值导致寄存器错位
  assert_param(IS_DAC_DATA(Data1));	// 检查通道1的数据是否在12位范围内，防止写入溢出值
  assert_param(IS_DAC_DATA(Data2));	// 检查通道2的数据是否在12位范围内，防止写入溢出值
  
  /* Calculate and set dual DAC data holding register value */	// 说明下面要计算并填入双通道数据保持寄存器的数值
  if (DAC_Align == DAC_Align_8b_R)	// 判断是否选择8位右对齐，该模式每个通道只占一个字节
  {
    data = ((uint32_t)Data2 << 8) | Data1;	// 把通道2数据左移8位，再与通道1数据按位或拼成32位数
  }
  else	// 若不是8位对齐，则转入12位对齐的拼接分支
  {
    data = ((uint32_t)Data2 << 16) | Data1;	// 12位模式下把通道2数据左移16位，与通道1合成32位值
  }
  
  tmp = (uint32_t)DAC_BASE;	// 取出DAC数模转换器的寄存器基地址，作为后续偏移的起点
  tmp += DHR12RD_OFFSET + DAC_Align;	// 基地址加上双通道保持寄存器偏移与对齐值，得到目标地址

  /* Set the dual DAC selected data holding register */	// 说明下面把拼好的数据写入所选的双通道数据保持寄存器
  *(__IO uint32_t *)tmp = data;	// 向该地址写入32位数据，两个通道的输出同时更新
}

/**  【译】这是函数说明文档注释的开始，下面逐项介绍用途与参数
  * @brief  Returns the last data output value of the selected DAC channel.  【译】简述：读取所选DAC通道最近一次的数据输出值
  * @param  DAC_Channel: the selected DAC channel.  【译】参数DAC_Channel用来指定要读取哪一路DAC通道，取值见下面两项
  *   This parameter can be one of the following values:  【译】该通道参数只能取下面列出的两个值之一
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】取值一：DAC_Channel_1 表示通道1，即第一路数模输出
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】取值二：DAC_Channel_2 表示通道2，即第二路数模输出
  * @retval The selected DAC channel data output value.  【译】返回值：所选DAC通道数据输出寄存器的当前数值
  */	// 文档注释到此结束，下面开始写函数的定义
uint16_t DAC_GetDataOutputValue(uint32_t DAC_Channel)	// 函数定义：传入通道号，返回16位的输出数据值
{
  __IO uint32_t tmp = 0;	// 定义可读写的32位临时变量并清零，用来存放寄存器地址
  
  /* Check the parameters */	// 说明下面开始检查传入的参数是否合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 用参数检查宏确认通道号合法，非法时在调试中断言报错
  
  tmp = (uint32_t) DAC_BASE ;	// 取DAC外设基地址并转成32位整数，作为寻址的起点
  tmp += DOR_OFFSET + ((uint32_t)DAC_Channel >> 2);	// 基地址加输出寄存器偏移，再用通道号右移两位区分通道
  
  /* Returns the DAC channel data output register value */	// 说明下面读出该通道数据输出寄存器的值并返回
  return (uint16_t) (*(__IO uint32_t*) tmp);	// 从该地址取32位数据，截短成16位后返回给调用者
}

#if defined (STM32F10X_LD_VL) || defined (STM32F10X_MD_VL) || defined (STM32F10X_HD_VL)	// 条件编译：仅小容量、中容量及带VL的型号才编译下面代码
/**  【译】这是函数说明文档注释的开始，下面介绍标志查询函数
  * @brief  Checks whether the specified DAC flag is set or not.  【译】简述：检查指定的DAC标志位当前是否被置位
  * @param  DAC_Channel: thee selected DAC channel.  【译】参数DAC_Channel用来指定要检查哪一路DAC通道，取值见下面两项
  *   This parameter can be one of the following values:  【译】该通道参数只能取下面列出的两个值之一
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】取值一：DAC_Channel_1 表示通道1，也就是第一路数模输出
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】取值二：DAC_Channel_2 表示通道2，也就是第二路数模输出
  * @param  DAC_FLAG: specifies the flag to check.  【译】参数说明：DAC_FLAG 用来指定要检查哪一个标志位
  *   This parameter can be only of the following value:  【译】该标志参数只有下面列出的一个取值可选
  *     @arg DAC_FLAG_DMAUDR: DMA underrun flag  【译】取值只有一个：DMA欠载标志DAC_FLAG_DMAUDR，表示DMA供数不及时
  * @retval The new state of DAC_FLAG (SET or RESET).  【译】返回值：标志的新状态，已置位返回SET，否则返回RESET
  */	// 文档注释到此结束，下面开始写标志查询函数的定义
FlagStatus DAC_GetFlagStatus(uint32_t DAC_Channel, uint32_t DAC_FLAG)	// 函数定义：传入通道号与标志位，返回置位或复位状态
{
  FlagStatus bitstatus = RESET;	// 先把状态变量设为复位，稍后按实际读取结果改写
  /* Check the parameters */	// 说明下面检查两个入口参数是否合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，避免访问不存在的通道位
  assert_param(IS_DAC_FLAG(DAC_FLAG));	// 检查标志位宏是否在允许的取值范围内

  /* Check the status of the specified DAC flag */	// 说明下面读取状态寄存器判断该标志是否置位
  if ((DAC->SR & (DAC_FLAG << DAC_Channel)) != (uint8_t)RESET)	// 把标志位按通道左移后与状态寄存器相与，非零即已置位
  {
    /* DAC_FLAG is set */	// 说明条件成立表示该标志确实已经置位
    bitstatus = SET;	// 把结果变量改为置位状态，表示标志为真
  }
  else	// 否则说明标志没有置位，进入另一个处理分支
  {
    /* DAC_FLAG is reset */	// 说明条件不成立表示该标志处于复位状态
    bitstatus = RESET;	// 把结果变量保持为复位状态，表示标志为假
  }
  /* Return the DAC_FLAG status */	// 说明下面把最终判断结果返回给调用者使用
  return  bitstatus;	// 返回标志状态，调用者按SET或RESET判断结果
}

/**  【译】这是函数说明文档注释的开始，下面介绍标志清除函数
  * @brief  Clears the DAC channelx's pending flags.  【译】简述：清除指定DAC通道已经挂起的标志位，供下次重新判断
  * @param  DAC_Channel: the selected DAC channel.  【译】参数DAC_Channel用来指定要操作哪一路DAC通道，取值见下面两项
  *   This parameter can be one of the following values:  【译】该通道参数只能取下面列出的两个值之一
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】取值一：DAC_Channel_1 表示通道1，即第一路数模输出口
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】取值二：DAC_Channel_2 表示通道2，即第二路数模输出口
  * @param  DAC_FLAG: specifies the flag to clear.  【译】参数说明：DAC_FLAG 指定要清除哪一个标志位
  *   This parameter can be of the following value:  【译】该标志参数可取下面列出的一种取值
  *     @arg DAC_FLAG_DMAUDR: DMA underrun flag  【译】取值只有一个：DMA欠载标志DAC_FLAG_DMAUDR，清除后要重新供数
  * @retval None  【译】返回值：无，本函数只修改寄存器不返回结果
  */	// 文档注释到此结束，下面开始写标志清除函数的定义
void DAC_ClearFlag(uint32_t DAC_Channel, uint32_t DAC_FLAG)	// 函数定义：按通道号与标志位清除对应的挂起标志
{
  /* Check the parameters */	// 说明下面检查两个入口参数是否合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，防止移位时越出对应位
  assert_param(IS_DAC_FLAG(DAC_FLAG));	// 检查标志位宏是否在允许的取值范围内

  /* Clear the selected DAC flags */	// 说明下面向状态寄存器写1来清除所选挂起标志
  DAC->SR = (DAC_FLAG << DAC_Channel);	// 把标志位移到对应通道位后写入状态寄存器完成清除
}

/**  【译】这是函数说明文档注释的开始，下面介绍中断查询函数
  * @brief  Checks whether the specified DAC interrupt has occurred or not.  【译】简述：检查指定的DAC中断是否已经发生
  * @param  DAC_Channel: the selected DAC channel.  【译】参数DAC_Channel用来指定要查询哪一路DAC通道，取值见下面两项
  *   This parameter can be one of the following values:  【译】该通道参数只能取下面列出的两个值之一
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】取值一：DAC_Channel_1 表示通道1，也就是第一路数模输出
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】取值二：DAC_Channel_2 表示通道2，也就是第二路数模输出
  * @param  DAC_IT: specifies the DAC interrupt source to check.  【译】参数DAC_IT用来指定要查询哪一种中断来源，取值见下面一项
  *   This parameter can be the following values:  【译】该中断参数可取下面列出的一种取值
  *     @arg DAC_IT_DMAUDR: DMA underrun interrupt mask  【译】取值只有一个：DMA欠载中断DAC_IT_DMAUDR，供数不及时时触发
  * @retval The new state of DAC_IT (SET or RESET).  【译】返回值：中断状态，已发生且已使能返回SET否则返回RESET
  */	// 文档注释到此结束，下面开始写中断查询函数的定义
ITStatus DAC_GetITStatus(uint32_t DAC_Channel, uint32_t DAC_IT)	// 函数定义：同时检查中断标志与使能位，判断是否发生
{
  ITStatus bitstatus = RESET;	// 先把中断状态变量设为复位，随后按判断结果改写
  uint32_t enablestatus = 0;	// 定义变量存放中断使能位的状态，并初始化为零
  
  /* Check the parameters */	// 说明下面检查两个入口参数是否合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，避免读错寄存器里的位
  assert_param(IS_DAC_IT(DAC_IT));	// 检查中断来源宏是否在允许的取值范围内

  /* Get the DAC_IT enable bit status */	// 说明下面先读出控制寄存器中对应中断的使能位
  enablestatus = (DAC->CR & (DAC_IT << DAC_Channel)) ;	// 把中断位按通道左移后与控制寄存器相与，得到使能状态
  
  /* Check the status of the specified DAC interrupt */	// 说明标志位与使能位同时成立才算中断发生
  if (((DAC->SR & (DAC_IT << DAC_Channel)) != (uint32_t)RESET) && enablestatus)	// 状态寄存器标志非零且使能位也非零时该条件成立
  {
    /* DAC_IT is set */	// 说明条件成立表示该中断确实被触发
    bitstatus = SET;	// 把返回值设为置位，表示中断已经发生
  }
  else	// 否则说明中断没发生，或者该中断没有使能
  {
    /* DAC_IT is reset */	// 说明条件不成立表示该中断尚未发生
    bitstatus = RESET;	// 保持复位状态，表示没有待处理的中断
  }
  /* Return the DAC_IT status */	// 说明下面把中断判断结果返回给调用者
  return  bitstatus;	// 返回中断状态，上层据此决定是否进入处理流程
}

/**  【译】这是函数说明文档注释的开始，下面介绍挂起位清除函数
  * @brief  Clears the DAC channelx's interrupt pending bits.  【译】简述：清除指定DAC通道的中断挂起位，避免反复进入中断
  * @param  DAC_Channel: the selected DAC channel.  【译】参数DAC_Channel用来指定要清除哪一路DAC通道，取值见下面两项
  *   This parameter can be one of the following values:  【译】该通道参数只能取下面列出的两个值之一
  *     @arg DAC_Channel_1: DAC Channel1 selected  【译】取值一：DAC_Channel_1 表示通道1，即第一路数模输出口
  *     @arg DAC_Channel_2: DAC Channel2 selected  【译】取值二：DAC_Channel_2 表示通道2，即第二路数模输出口
  * @param  DAC_IT: specifies the DAC interrupt pending bit to clear.  【译】参数说明：DAC_IT 指定要清除的中断挂起位
  *   This parameter can be the following values:  【译】该中断参数可取下面列出的一种取值
  *     @arg DAC_IT_DMAUDR: DMA underrun interrupt mask  【译】取值只有一个：DMA欠载中断DAC_IT_DMAUDR，清除后可以再触发
  * @retval None  【译】返回值：无，本函数只清挂起位不返回结果
  */	// 文档注释到此结束，下面开始写挂起位清除函数的定义
void DAC_ClearITPendingBit(uint32_t DAC_Channel, uint32_t DAC_IT)	// 函数定义：按通道号与中断位清除对应的中断挂起标志
{
  /* Check the parameters */	// 说明下面检查两个入口参数是否合法
  assert_param(IS_DAC_CHANNEL(DAC_Channel));	// 检查通道号是否合法，确保移位结果落在对应位
  assert_param(IS_DAC_IT(DAC_IT));	// 检查中断来源宏是否在允许的取值范围内

  /* Clear the selected DAC interrupt pending bits */	// 说明下面向状态寄存器写1清除该中断挂起位
  DAC->SR = (DAC_IT << DAC_Channel);	// 把中断位移到对应通道位后写回状态寄存器完成清除
}
#endif	// 条件编译结束，与前面的型号判断配对，其余型号不编译

/**  【译】这是分组说明注释的开始，下面一行用于关闭分组
  * @}  【译】关闭一个文档分组标记，说明本组函数到此结束
  */	// 该分组注释结束，本组内容已全部介绍完毕

/**  【译】这是分组说明注释的开始，再关闭上一层分组
  * @}  【译】再关闭一个文档分组标记，逐层退出函数分组
  */	// 该分组注释结束，上一层分组内容到此为止

/**  【译】这是分组说明注释的开始，关闭最外层分组
  * @}  【译】关闭最外层的文档分组标记，整个DAC驱动说明结束
  */	// 外层分组注释结束，驱动文件主体内容介绍完毕

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权与文件结束标记，说明本文件的内容到此结束
