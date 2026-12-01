/**  【译】Doxygen 注释块开始，用来让工具自动生成函数说明文档
  ******************************************************************************  【译】装饰分隔线，只起美化注释版面的作用，没有代码含义
  * @file    stm32f10x_dma.c  【译】文件标识行：说明本文件的文件名是 stm32f10x_dma.c，便于查找
  * @author  MCD Application Team  【译】作者行：本驱动由 ST 微电子公司 MCD 应用团队编写
  * @version V3.5.0  【译】版本行：本标准外设库的版本号为第三点五版
  * @date    11-March-2011  【译】日期行：说明这个版本的具体发布日期是 2011 年 3 月 11 日
  * @brief   This file provides all the DMA firmware functions.  【译】摘要行：本文件提供全部 DMA 直接存储器访问的固件函数
  ******************************************************************************  【译】装饰分隔线，表示文件头部的基本信息到此结束
  * @attention  【译】注意事项行：下面开始是使用本固件前需要了解的提示
  *  【译】空注释行，只有一个星号，用来把上下两个注释段落分开
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>  【译】版权行：2011 年 ST 微电子公司保留全部版权
  ******************************************************************************  【译】装饰分隔线，标志整个文件头注释块到此结束
  */	// 文件头注释块在此闭合，后面的内容才是真正的代码

/* Includes ------------------------------------------------------------------*/	// 注释分段：以下开始包含本模块需要的头文件
#include "stm32f10x_dma.h"	// 包含 DMA 驱动自己的头文件，取得通道结构体与全部宏定义
#include "stm32f10x_rcc.h"	// 包含 RCC 复位与时钟控制头文件，用于打开 DMA 的时钟

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始：把本文件归入 STM32F10x 标准外设驱动分组
  * @{  【译】分组左花括号，表示标准外设驱动分组的内容从此开始
  */	// 分组注释块闭合标记，分组内容紧接着开始

/** @defgroup DMA  【译】定义文档分组 DMA，专门描述直接存储器访问驱动模块
  * @brief DMA driver modules  【译】分组摘要：本分组是 DMA 直接存储器访问的驱动模块
  * @{  【译】分组左花括号，DMA 驱动模块的内容从此开始
  */	// 该分组注释块闭合，下面进入具体内容

/** @defgroup DMA_Private_TypesDefinitions  【译】定义私有类型分组，存放只在本文件内部使用的类型定义
  * @{  【译】私有类型分组左花括号，表示分组内容从此开始
  */	// 私有类型分组的注释块在此闭合，该分组没有实际内容
/**  【译】新的注释块开始，因为本文件没有需要定义的私有类型
  * @}  【译】分组右花括号，关闭私有类型定义分组
  */	// 这个空注释块在此闭合，表示该分组确实为空

/** @defgroup DMA_Private_Defines  【译】定义私有宏分组，存放只在本文件内部使用的宏常量
  * @{  【译】私有宏分组左花括号，表示分组内容从此开始
  */	// 私有宏分组的注释块在此闭合，下面开始写具体宏定义


/* DMA1 Channelx interrupt pending bit masks */	// 注释说明：下面定义 DMA1 各通道中断挂起标志的掩码
#define DMA1_Channel1_IT_Mask    ((uint32_t)(DMA_ISR_GIF1 | DMA_ISR_TCIF1 | DMA_ISR_HTIF1 | DMA_ISR_TEIF1))	// DMA1 通道 1 的中断掩码：全局、传输完成、半传输、传输错误四标志
#define DMA1_Channel2_IT_Mask    ((uint32_t)(DMA_ISR_GIF2 | DMA_ISR_TCIF2 | DMA_ISR_HTIF2 | DMA_ISR_TEIF2))	// DMA1 通道 2 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA1_Channel3_IT_Mask    ((uint32_t)(DMA_ISR_GIF3 | DMA_ISR_TCIF3 | DMA_ISR_HTIF3 | DMA_ISR_TEIF3))	// DMA1 通道 3 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA1_Channel4_IT_Mask    ((uint32_t)(DMA_ISR_GIF4 | DMA_ISR_TCIF4 | DMA_ISR_HTIF4 | DMA_ISR_TEIF4))	// DMA1 通道 4 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA1_Channel5_IT_Mask    ((uint32_t)(DMA_ISR_GIF5 | DMA_ISR_TCIF5 | DMA_ISR_HTIF5 | DMA_ISR_TEIF5))	// DMA1 通道 5 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA1_Channel6_IT_Mask    ((uint32_t)(DMA_ISR_GIF6 | DMA_ISR_TCIF6 | DMA_ISR_HTIF6 | DMA_ISR_TEIF6))	// DMA1 通道 6 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA1_Channel7_IT_Mask    ((uint32_t)(DMA_ISR_GIF7 | DMA_ISR_TCIF7 | DMA_ISR_HTIF7 | DMA_ISR_TEIF7))	// DMA1 通道 7 的中断掩码：把该通道四个中断标志位组合在一起

/* DMA2 Channelx interrupt pending bit masks */	// 注释说明：下面定义 DMA2 各通道中断挂起标志的掩码
#define DMA2_Channel1_IT_Mask    ((uint32_t)(DMA_ISR_GIF1 | DMA_ISR_TCIF1 | DMA_ISR_HTIF1 | DMA_ISR_TEIF1))	// DMA2 通道 1 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA2_Channel2_IT_Mask    ((uint32_t)(DMA_ISR_GIF2 | DMA_ISR_TCIF2 | DMA_ISR_HTIF2 | DMA_ISR_TEIF2))	// DMA2 通道 2 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA2_Channel3_IT_Mask    ((uint32_t)(DMA_ISR_GIF3 | DMA_ISR_TCIF3 | DMA_ISR_HTIF3 | DMA_ISR_TEIF3))	// DMA2 通道 3 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA2_Channel4_IT_Mask    ((uint32_t)(DMA_ISR_GIF4 | DMA_ISR_TCIF4 | DMA_ISR_HTIF4 | DMA_ISR_TEIF4))	// DMA2 通道 4 的中断掩码：把该通道四个中断标志位组合在一起
#define DMA2_Channel5_IT_Mask    ((uint32_t)(DMA_ISR_GIF5 | DMA_ISR_TCIF5 | DMA_ISR_HTIF5 | DMA_ISR_TEIF5))	// DMA2 通道 5 的中断掩码：把该通道四个中断标志位组合在一起

/* DMA2 FLAG mask */	// 注释说明：下面定义用来区分 DMA1 与 DMA2 的标志掩码
#define FLAG_Mask                ((uint32_t)0x10000000)	// 标志掩码：最高位为一时表示属于 DMA2，为零时属于 DMA1

/* DMA registers Masks */	// 注释说明：下面定义 DMA 通道控制寄存器要用的清除掩码
#define CCR_CLEAR_Mask           ((uint32_t)0xFFFF800F)	// 寄存器清除掩码：只清方向、模式、增量、数据宽度、优先级等配置位

/**  【译】新注释块开始，用来收尾私有宏定义分组
  * @}  【译】分组右花括号，关闭私有宏定义分组
  */	// 私有宏定义分组的注释块在此闭合，该段结束

/** @defgroup DMA_Private_Macros  【译】定义私有宏函数分组，本文件没有私有宏函数所以内容为空
  * @{  【译】私有宏函数分组左花括号，表示分组内容从此开始
  */	// 私有宏函数分组的注释块在此闭合，该段结束

/**  【译】新注释块开始，标注这个私有宏函数分组中没有任何定义
  * @}  【译】分组右花括号，关闭私有宏函数分组
  */	// 这个空注释块在此闭合，说明该分组确认为空

/** @defgroup DMA_Private_Variables  【译】定义私有变量分组，存放只在本文件内部使用的全局变量
  * @{  【译】私有变量分组左花括号，表示分组内容从此开始
  */	// 私有变量分组的注释块在此闭合，该段结束

/**  【译】新注释块开始，标注本文件没有需要定义的私有全局变量
  * @}  【译】分组右花括号，关闭私有变量分组，该分组内容为空
  */	// 这个空注释块在此闭合，说明该分组确认为空

/** @defgroup DMA_Private_FunctionPrototypes  【译】定义私有函数原型分组，用来声明本文件内部的静态函数
  * @{  【译】私有函数原型分组左花括号，表示分组内容从此开始
  */	// 私有函数原型分组的注释块在此闭合，该段结束

/**  【译】新注释块开始，标注本文件没有需要声明的私有函数原型
  * @}  【译】分组右花括号，关闭私有函数原型分组
  */	// 这个空注释块在此闭合，说明该分组确认为空

/** @defgroup DMA_Private_Functions  【译】定义私有函数分组，下面存放本文件对外提供函数的实现
  * @{  【译】私有函数分组左花括号，表示该分组内容从此开始
  */	// 私有函数分组的注释块在此闭合，下面开始函数实现

/**  【译】函数 DMA_DeInit 的说明注释块开始，下面逐行翻译各标签
  * @brief  Deinitializes the DMAy Channelx registers to their default reset  【译】函数摘要：把指定的 DMAy 通道 x 寄存器恢复为复位默认值
  *         values.  【译】承接上一行：也就是恢复到芯片刚复位时的数值，配置全部丢失
  * @param  DMAy_Channelx: where y can be 1 or 2 to select the DMA and  【译】参数 DMAy_Channelx：y 取 1 或 2，用来选择是哪一路 DMA，也就是 DMA1 或 DMA2
  *   x can be 1 to 7 for DMA1 and 1 to 5 for DMA2 to select the DMA Channel.  【译】承接上一行：x 在 DMA1 取 1 到 7，在 DMA2 取 1 到 5，即通道号
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不需要接收结果
  */	// 函数说明注释块到此结束，下面开始写函数本体
void DMA_DeInit(DMA_Channel_TypeDef* DMAy_Channelx)	// 函数定义：复位指定通道，参数是该通道寄存器结构体的基地址指针
{
  /* Check the parameters */	// 参数合法性检查：先确认传入的通道指针在允许范围内
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));	// 调用 assert_param 检查通道宏是否属于全部 DMA 通道之一
  
  /* Disable the selected DMAy Channelx */	// 第一步先关闭该通道，避免在改配置的过程中误触发一次传输
  DMAy_Channelx->CCR &= (uint16_t)(~DMA_CCR1_EN);	// 把控制寄存器的使能位按位清零，其他配置位暂时保持不变
  
  /* Reset DMAy Channelx control register */	// 接下来复位控制寄存器，把通道的各项配置恢复成默认状态
  DMAy_Channelx->CCR  = 0;	// 直接写零，使能位、方向位、优先级位等全部回到复位值
  
  /* Reset DMAy Channelx remaining bytes register */	// 复位剩余数据量寄存器，把还没搬运的数据个数清零
  DMAy_Channelx->CNDTR = 0;	// 写入零表示当前没有待搬数据，通道即使使能也不会搬运
  
  /* Reset DMAy Channelx peripheral address register */	// 复位外设地址寄存器，清除外设端的起始地址
  DMAy_Channelx->CPAR  = 0;	// 写入零，防止残留的旧地址在下次使能时被当作搬运目标
  
  /* Reset DMAy Channelx memory address register */	// 复位存储器地址寄存器，清除存储器端的起始地址
  DMAy_Channelx->CMAR = 0;	// 写入零，防止残留的旧地址在下次使能时被当作搬运目标
  
  if (DMAy_Channelx == DMA1_Channel1)	// 判断传入的是不是 DMA1 通道 1，以便清除它对应的中断标志
  {
    /* Reset interrupt pending bits for DMA1 Channel1 */	// 清除 DMA1 通道 1 的挂起标志，防止复位后残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel1_IT_Mask;	// 向中断标志清除寄存器写入对应掩码，把四个挂起标志一次清掉
  }
  else if (DMAy_Channelx == DMA1_Channel2)	// 否则若为 DMA1 通道 2，就转到通道 2 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA1 Channel2 */	// 清除 DMA1 通道 2 的挂起标志，防止残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel2_IT_Mask;	// 向中断标志清除寄存器写入通道 2 掩码，一次清掉四个标志
  }
  else if (DMAy_Channelx == DMA1_Channel3)	// 否则若为 DMA1 通道 3，就转到通道 3 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA1 Channel3 */	// 清除 DMA1 通道 3 的挂起标志，防止残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel3_IT_Mask;	// 向中断标志清除寄存器写入通道 3 掩码，一次清掉四个标志
  }
  else if (DMAy_Channelx == DMA1_Channel4)	// 否则若为 DMA1 通道 4，就转到通道 4 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA1 Channel4 */	// 清除 DMA1 通道 4 的挂起标志，防止残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel4_IT_Mask;	// 向中断标志清除寄存器写入通道 4 掩码，一次清掉四个标志
  }
  else if (DMAy_Channelx == DMA1_Channel5)	// 否则若为 DMA1 通道 5，就转到通道 5 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA1 Channel5 */	// 清除 DMA1 通道 5 的挂起标志，防止残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel5_IT_Mask;	// 向中断标志清除寄存器写入通道 5 掩码，一次清掉四个标志
  }
  else if (DMAy_Channelx == DMA1_Channel6)	// 否则若为 DMA1 通道 6，就转到通道 6 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA1 Channel6 */	// 清除 DMA1 通道 6 的挂起标志，防止残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel6_IT_Mask;	// 向中断标志清除寄存器写入通道 6 掩码，一次清掉四个标志
  }
  else if (DMAy_Channelx == DMA1_Channel7)	// 否则若为 DMA1 通道 7，就转到通道 7 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA1 Channel7 */	// 清除 DMA1 通道 7 的挂起标志，防止残留标志误触发中断
    DMA1->IFCR |= DMA1_Channel7_IT_Mask;	// 向中断标志清除寄存器写入通道 7 掩码，一次清掉四个标志
  }
  else if (DMAy_Channelx == DMA2_Channel1)	// 否则若为 DMA2 通道 1，就转到 DMA2 通道 1 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA2 Channel1 */	// 清除 DMA2 通道 1 的挂起标志，防止残留标志误触发中断
    DMA2->IFCR |= DMA2_Channel1_IT_Mask;	// 向 DMA2 的中断标志清除寄存器写入通道 1 掩码，清掉四个标志
  }
  else if (DMAy_Channelx == DMA2_Channel2)	// 否则若为 DMA2 通道 2，就转到 DMA2 通道 2 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA2 Channel2 */	// 清除 DMA2 通道 2 的挂起标志，防止残留标志误触发中断
    DMA2->IFCR |= DMA2_Channel2_IT_Mask;	// 向 DMA2 的中断标志清除寄存器写入通道 2 掩码，清掉四个标志
  }
  else if (DMAy_Channelx == DMA2_Channel3)	// 否则若为 DMA2 通道 3，就转到 DMA2 通道 3 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA2 Channel3 */	// 清除 DMA2 通道 3 的挂起标志，防止残留标志误触发中断
    DMA2->IFCR |= DMA2_Channel3_IT_Mask;	// 向 DMA2 的中断标志清除寄存器写入通道 3 掩码，清掉四个标志
  }
  else if (DMAy_Channelx == DMA2_Channel4)	// 否则若为 DMA2 通道 4，就转到 DMA2 通道 4 的标志清除分支
  {
    /* Reset interrupt pending bits for DMA2 Channel4 */	// 清除 DMA2 通道 4 的挂起标志，防止残留标志误触发中断
    DMA2->IFCR |= DMA2_Channel4_IT_Mask;	// 向 DMA2 的中断标志清除寄存器写入通道 4 掩码，清掉四个标志
  }
  else	// 最后的否则分支：排除前面情况后，只剩 DMA2 通道 5 一种可能
  { 
    if (DMAy_Channelx == DMA2_Channel5)	// 再判断一次是不是 DMA2 通道 5，是则执行它自己的标志清除
    {
      /* Reset interrupt pending bits for DMA2 Channel5 */	// 清除 DMA2 通道 5 的挂起标志，防止残留标志误触发中断
      DMA2->IFCR |= DMA2_Channel5_IT_Mask;	// 向 DMA2 的中断标志清除寄存器写入通道 5 掩码，清掉四个标志
    }
  }
}

/**  【译】函数 DMA_Init 的说明注释块开始，下面逐行翻译各标签
  * @brief  Initializes the DMAy Channelx according to the specified  【译】函数摘要：按照初始化结构体中的参数配置指定的 DMAy 通道 x
  *         parameters in the DMA_InitStruct.  【译】承接上一行：所有配置项都来自调用者事先填好的初始化结构体
  * @param  DMAy_Channelx: where y can be 1 or 2 to select the DMA and  【译】参数 DMAy_Channelx：y 取 1 或 2，用来选择是哪一路 DMA，也就是 DMA1 或 DMA2
  *   x can be 1 to 7 for DMA1 and 1 to 5 for DMA2 to select the DMA Channel.  【译】承接上一行：x 在 DMA1 取 1 到 7，在 DMA2 取 1 到 5，即通道号
  * @param  DMA_InitStruct: pointer to a DMA_InitTypeDef structure that  【译】参数 DMA_InitStruct：指向初始化结构体的指针，里面装着配置信息
  *         contains the configuration information for the specified DMA Channel.  【译】承接上一行：该结构体保存指定 DMA 通道的全部配置参数
  * @retval None  【译】返回值说明：本函数没有返回值，配置完成后通道即可使用
  */	// 函数说明注释块到此结束，下面开始写函数定义
void DMA_Init(DMA_Channel_TypeDef* DMAy_Channelx, DMA_InitTypeDef* DMA_InitStruct)	// 函数定义：初始化通道，参数为通道指针与初始化结构体指针
{
  uint32_t tmpreg = 0;	// 定义三十二位临时变量并清零，用来读改写控制寄存器，避免影响别的位

  /* Check the parameters */	// 参数合法性检查：下面逐项确认结构体成员与通道指针是否合法
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));	// 检查通道指针是否属于允许的 DMA1 或 DMA2 全部通道
  assert_param(IS_DMA_DIR(DMA_InitStruct->DMA_DIR));	// 检查数据方向：只能是外设作源或存储器作源这两种之一
  assert_param(IS_DMA_BUFFER_SIZE(DMA_InitStruct->DMA_BufferSize));	// 检查传输数据量：必须是一到六五五三五之间的整数
  assert_param(IS_DMA_PERIPHERAL_INC_STATE(DMA_InitStruct->DMA_PeripheralInc));	// 检查外设地址是否自增：只能取使能或禁止两种值
  assert_param(IS_DMA_MEMORY_INC_STATE(DMA_InitStruct->DMA_MemoryInc));	// 检查存储器地址是否自增：只能取使能或禁止两种值
  assert_param(IS_DMA_PERIPHERAL_DATA_SIZE(DMA_InitStruct->DMA_PeripheralDataSize));	// 检查外设数据宽度：只能是八位、十六位或三十二位之一
  assert_param(IS_DMA_MEMORY_DATA_SIZE(DMA_InitStruct->DMA_MemoryDataSize));	// 检查存储器数据宽度：只能是八位、十六位或三十二位之一
  assert_param(IS_DMA_MODE(DMA_InitStruct->DMA_Mode));	// 检查工作模式：只能是一次性正常模式或循环模式
  assert_param(IS_DMA_PRIORITY(DMA_InitStruct->DMA_Priority));	// 检查通道优先级：只能取低、中、高、最高四档之一
  assert_param(IS_DMA_M2M_STATE(DMA_InitStruct->DMA_M2M));	// 检查存储器到存储器模式开关：只能取使能或禁止

/*--------------------------- DMAy Channelx CCR Configuration -----------------*/	// 分段注释：下面开始配置通道控制寄存器的各个功能位
  /* Get the DMAy_Channelx CCR value */	// 先读出控制寄存器当前值到临时变量，保留无需修改的位
  tmpreg = DMAy_Channelx->CCR;	// 读取当前控制寄存器值存入临时变量，为读改写做准备
  /* Clear MEM2MEM, PL, MSIZE, PSIZE, MINC, PINC, CIRC and DIR bits */	// 注释提示：用掩码清掉存储器到存储器、优先级、数据宽度、增量、循环与方向位
  tmpreg &= CCR_CLEAR_Mask;	// 按位与上清除掩码，只清掉准备重配的位，其余位保持原状
  /* Configure DMAy Channelx: data transfer, data size, priority level and mode */	// 注释提示：下面统一配置传输方向、数据宽度、优先级和工作模式
  /* Set DIR bit according to DMA_DIR value */	// 按结构体的方向值设置方向位：为零表示外设为源，为一表示存储器为源
  /* Set CIRC bit according to DMA_Mode value */	// 按结构体的模式值设置循环位：循环模式下搬完会自动重装数量
  /* Set PINC bit according to DMA_PeripheralInc value */	// 按外设地址增量值设置增量位：外设寄存器地址固定时通常禁止自增
  /* Set MINC bit according to DMA_MemoryInc value */	// 按存储器地址增量值设置增量位：连续数组传输时必须使能自增
  /* Set PSIZE bits according to DMA_PeripheralDataSize value */	// 按外设数据宽度值设置宽度位，决定每次从外设搬运几个字节
  /* Set MSIZE bits according to DMA_MemoryDataSize value */	// 按存储器数据宽度值设置宽度位，两端宽度最好保持一致
  /* Set PL bits according to DMA_Priority value */	// 按优先级值设置优先级位，多个通道同时请求时高优先级先响应
  /* Set the MEM2MEM bit according to DMA_M2M value */	// 按存储器到存储器开关设置对应位，该模式常用于内存块拷贝
  tmpreg |= DMA_InitStruct->DMA_DIR | DMA_InitStruct->DMA_Mode |	// 把方向、模式等配置值按位或进临时变量，拼出新的控制字
            DMA_InitStruct->DMA_PeripheralInc | DMA_InitStruct->DMA_MemoryInc |	// 继续或入外设与存储器的地址自增配置位
            DMA_InitStruct->DMA_PeripheralDataSize | DMA_InitStruct->DMA_MemoryDataSize |	// 继续或入外设与存储器的数据宽度配置位
            DMA_InitStruct->DMA_Priority | DMA_InitStruct->DMA_M2M;	// 最后或入优先级与存储器到存储器模式位，控制字拼接完成

  /* Write to DMAy Channelx CCR */	// 把拼好的新控制字整体写回寄存器，通道配置正式生效
  DMAy_Channelx->CCR = tmpreg;	// 一次写入全部配置位，避免逐位修改时被中断打断产生中间状态

/*--------------------------- DMAy Channelx CNDTR Configuration ---------------*/	// 分段注释：下面配置数据传输数量寄存器
  /* Write to DMAy Channelx CNDTR */	// 把要搬运的数据单元个数写入数量寄存器，传输时该值逐次递减
  DMAy_Channelx->CNDTR = DMA_InitStruct->DMA_BufferSize;	// 写入缓冲区大小，DMA 每搬完一个数据单元就自动把这个数减一

/*--------------------------- DMAy Channelx CPAR Configuration ----------------*/	// 分段注释：下面配置外设地址寄存器
  /* Write to DMAy Channelx CPAR */	// 写入外设端的起始地址，一般取外设数据寄存器的地址
  DMAy_Channelx->CPAR = DMA_InitStruct->DMA_PeripheralBaseAddr;	// 把结构体里的外设基地址写进该寄存器，作为搬运的一端

/*--------------------------- DMAy Channelx CMAR Configuration ----------------*/	// 分段注释：下面配置存储器地址寄存器
  /* Write to DMAy Channelx CMAR */	// 写入存储器端的起始地址，通常是数组或变量的首地址
  DMAy_Channelx->CMAR = DMA_InitStruct->DMA_MemoryBaseAddr;	// 把结构体里的存储器基地址写进该寄存器，作为搬运的另一端
}

/**  【译】函数 DMA_StructInit 的说明注释块开始，下面逐行翻译各标签
  * @brief  Fills each DMA_InitStruct member with its default value.  【译】函数摘要：给初始化结构体的每一个成员填入默认值
  * @param  DMA_InitStruct : pointer to a DMA_InitTypeDef structure which will  【译】参数 DMA_InitStruct：指向即将被初始化的结构体的指针
  *         be initialized.  【译】承接上一行：这个结构体就是即将被填入默认值的对象
  * @retval None  【译】返回值说明：本函数没有返回值，调用后结构体即可直接使用
  */	// 函数说明注释块到此结束，下面开始写函数定义
void DMA_StructInit(DMA_InitTypeDef* DMA_InitStruct)	// 函数定义：先赋默认值再让用户逐项修改，是标准库推荐的写法
{
/*-------------- Reset DMA init structure parameters values ------------------*/	// 分段注释：下面把初始化结构体的各个成员恢复成默认值
  /* Initialize the DMA_PeripheralBaseAddr member */	// 初始化外设基地址成员为零，表示还没有指定具体外设
  DMA_InitStruct->DMA_PeripheralBaseAddr = 0;	// 外设地址先清零，真正使用前再填入外设数据寄存器的地址
  /* Initialize the DMA_MemoryBaseAddr member */	// 初始化存储器基地址成员为零，表示还没有指定内存缓冲区
  DMA_InitStruct->DMA_MemoryBaseAddr = 0;	// 内存地址先清零，真正使用前再填入数组或变量的实际地址
  /* Initialize the DMA_DIR member */	// 初始化数据方向成员为默认值：以外设作为数据源
  DMA_InitStruct->DMA_DIR = DMA_DIR_PeripheralSRC;	// 默认方向设为外设作源，即从外设搬到存储器，例如串口接收
  /* Initialize the DMA_BufferSize member */	// 初始化传输数据量成员为零，实际使用时应填一以上的数
  DMA_InitStruct->DMA_BufferSize = 0;	// 数据量暂设为零，用户调用后必须改成真正的传输个数
  /* Initialize the DMA_PeripheralInc member */	// 初始化外设地址自增成员为禁止自增，因为外设寄存器地址通常固定
  DMA_InitStruct->DMA_PeripheralInc = DMA_PeripheralInc_Disable;	// 默认禁止外设地址自增，适合反复读写同一个外设数据寄存器
  /* Initialize the DMA_MemoryInc member */	// 初始化存储器地址自增成员为禁止自增
  DMA_InitStruct->DMA_MemoryInc = DMA_MemoryInc_Disable;	// 默认禁止内存地址自增，只搬单个变量时地址保持不变
  /* Initialize the DMA_PeripheralDataSize member */	// 初始化外设数据宽度成员为八位，表示一次搬运一个字节
  DMA_InitStruct->DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;	// 默认一次搬一个字节，与多数八位外设寄存器相符
  /* Initialize the DMA_MemoryDataSize member */	// 初始化存储器数据宽度成员为八位
  DMA_InitStruct->DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;	// 默认同为八位，两端宽度一致才不会丢数据或错位
  /* Initialize the DMA_Mode member */	// 初始化工作模式成员为正常模式，也就是搬完就停不循环
  DMA_InitStruct->DMA_Mode = DMA_Mode_Normal;	// 默认正常模式，搬完指定数量就停止，不会自动重装再搬
  /* Initialize the DMA_Priority member */	// 初始化通道优先级成员为低优先级
  DMA_InitStruct->DMA_Priority = DMA_Priority_Low;	// 默认低优先级，多个通道争用总线时它最后被响应
  /* Initialize the DMA_M2M member */	// 初始化存储器到存储器模式成员为禁止
  DMA_InitStruct->DMA_M2M = DMA_M2M_Disable;	// 默认禁止内存到内存搬运，此时通道要由外设请求来触发
}

/**  【译】函数 DMA_Cmd 的说明注释块开始，下面逐行翻译各标签
  * @brief  Enables or disables the specified DMAy Channelx.  【译】函数摘要：使能或禁止指定的 DMAy 通道 x，即打开或关闭该通道
  * @param  DMAy_Channelx: where y can be 1 or 2 to select the DMA and  【译】参数 DMAy_Channelx：y 取 1 或 2，用来选择是哪一路 DMA，也就是 DMA1 或 DMA2
  *   x can be 1 to 7 for DMA1 and 1 to 5 for DMA2 to select the DMA Channel.  【译】承接上一行：x 在 DMA1 取 1 到 7，在 DMA2 取 1 到 5，即通道号
  * @param  NewState: new state of the DMAy Channelx.  【译】参数 NewState：通道的新状态，也就是要使能还是要禁止
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 表示使能，或 DISABLE 表示禁止
  * @retval None  【译】返回值说明：本函数没有返回值，开关动作执行完即可
  */	// 函数说明注释块到此结束，下面开始写函数本体
void DMA_Cmd(DMA_Channel_TypeDef* DMAy_Channelx, FunctionalState NewState)	// 函数定义：开关通道，参数为通道指针与功能状态枚举值
{
  /* Check the parameters */	// 参数合法性检查：确认通道指针与状态值都在允许范围
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));	// 检查通道指针是否是合法的 DMA1 或 DMA2 通道
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态值只能是 ENABLE 或 DISABLE，防止误传其他数值

  if (NewState != DISABLE)	// 判断状态不是禁止，也就是调用者要求使能这个通道
  {
    /* Enable the selected DMAy Channelx */	// 使能所选通道：把控制寄存器里的通道使能位置一
    DMAy_Channelx->CCR |= DMA_CCR1_EN;	// 按位置一置使能位，不影响其他配置位，通道随即开始搬运
  }
  else	// 否则说明调用者要求禁止这个通道
  {
    /* Disable the selected DMAy Channelx */	// 禁止所选通道：把控制寄存器里的通道使能位清零
    DMAy_Channelx->CCR &= (uint16_t)(~DMA_CCR1_EN);	// 按位与取反的方式清掉使能位，通道停止但配置保持不变
  }
}

/**  【译】函数 DMA_ITConfig 的说明注释块开始，下面逐行翻译各标签
  * @brief  Enables or disables the specified DMAy Channelx interrupts.  【译】函数摘要：使能或禁止指定 DMAy 通道 x 的中断
  * @param  DMAy_Channelx: where y can be 1 or 2 to select the DMA and  【译】参数 DMAy_Channelx：y 取 1 或 2，用来选择是哪一路 DMA，也就是 DMA1 或 DMA2
  *   x can be 1 to 7 for DMA1 and 1 to 5 for DMA2 to select the DMA Channel.  【译】承接上一行：x 在 DMA1 取 1 到 7，在 DMA2 取 1 到 5，即通道号
  * @param  DMA_IT: specifies the DMA interrupts sources to be enabled  【译】参数 DMA_IT：指定要使能或禁止的中断来源
  *   or disabled.  【译】承接上一行：即上一条说明中所指的那个中断来源参数
  *   This parameter can be any combination of the following values:  【译】该参数可取下面几个值的任意组合，多个中断可以叠加使用
  *     @arg DMA_IT_TC:  Transfer complete interrupt mask  【译】取值 DMA_IT_TC：传输完成中断掩码，数据全部搬完时触发
  *     @arg DMA_IT_HT:  Half transfer interrupt mask  【译】取值 DMA_IT_HT：半传输中断掩码，搬完一半数据时触发
  *     @arg DMA_IT_TE:  Transfer error interrupt mask  【译】取值 DMA_IT_TE：传输错误中断掩码，总线传输出错时触发
  * @param  NewState: new state of the specified DMA interrupts.  【译】参数 NewState：指定这些中断的新状态，使能还是禁止
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 表示打开，或 DISABLE 表示关闭
  * @retval None  【译】返回值说明：本函数没有返回值，中断配置立即生效
  */	// 函数说明注释块到此结束，下面开始写函数定义
void DMA_ITConfig(DMA_Channel_TypeDef* DMAy_Channelx, uint32_t DMA_IT, FunctionalState NewState)	// 函数定义：配置通道中断，参数为通道指针、中断源与状态
{
  /* Check the parameters */	// 参数合法性检查：逐个确认通道指针、中断源与状态值
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));	// 检查传入的通道指针是否属于合法的 DMA 通道
  assert_param(IS_DMA_CONFIG_IT(DMA_IT));	// 检查中断源是否只由传输完成、半传输、传输错误三种掩码组成
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态值只能取 ENABLE 或 DISABLE，不允许其他值
  if (NewState != DISABLE)	// 判断状态不是禁止，也就是调用者要求打开这些中断
  {
    /* Enable the selected DMA interrupts */	// 打开所选中断：把对应的中断使能位写进控制寄存器
    DMAy_Channelx->CCR |= DMA_IT;	// 按位或入中断掩码，可一次打开多个中断，其他位不受影响
  }
  else	// 否则说明调用者要求关闭这些中断
  {
    /* Disable the selected DMA interrupts */	// 关闭所选中断：把对应的中断使能位从控制寄存器中清除
    DMAy_Channelx->CCR &= ~DMA_IT;	// 按位与上掩码的反码，只清指定中断位，其余中断保持原样
  }
}

/**  【译】函数 DMA_SetCurrDataCounter 的说明注释块开始，下面逐行翻译各标签
  * @brief  Sets the number of data units in the current DMAy Channelx transfer.  【译】函数摘要：设置当前 DMAy 通道 x 本次传输的数据单元个数
  * @param  DMAy_Channelx: where y can be 1 or 2 to select the DMA and  【译】参数 DMAy_Channelx：y 取 1 或 2，用来选择是哪一路 DMA，也就是 DMA1 或 DMA2
  *         x can be 1 to 7 for DMA1 and 1 to 5 for DMA2 to select the DMA Channel.  【译】承接上一行：x 在 DMA1 取 1 到 7，在 DMA2 取 1 到 5，即通道号
  * @param  DataNumber: The number of data units in the current DMAy Channelx  【译】参数 DataNumber：本次传输要搬运的数据单元个数，十六位数值
  *         transfer.  【译】承接上一行：也就是本次传输的数据单元总数，每搬一个减一
  * @note   This function can only be used when the DMAy_Channelx is disabled.  【译】注意：只能在通道处于禁止状态时调用，否则数值可能写不进去
  * @retval None.  【译】返回值说明：本函数没有返回值，写入数量后即可使能通道
  */	// 函数说明注释块到此结束，下面开始写函数定义
void DMA_SetCurrDataCounter(DMA_Channel_TypeDef* DMAy_Channelx, uint16_t DataNumber)	// 函数定义：修改剩余数据量，参数为通道指针与新的数量
{
  /* Check the parameters */	// 参数合法性检查：先确认传入的通道指针在允许范围内
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));	// 检查传入的通道指针是否属于合法的 DMA 通道
  
/*--------------------------- DMAy Channelx CNDTR Configuration ---------------*/	// 分段注释：下面写数据传输数量寄存器
  /* Write to DMAy Channelx CNDTR */	// 把新的数据单元个数直接写入数量寄存器，覆盖原来的值
  DMAy_Channelx->CNDTR = DataNumber;	// 写入后通道一旦使能就按这个数量搬运，注意必须先关闭通道
}

/**  【译】函数 DMA_GetCurrDataCounter 的说明注释块开始，下面逐行翻译各标签
  * @brief  Returns the number of remaining data units in the current  【译】函数摘要：读取当前 DMAy 通道 x 传输中剩余的数据单元个数
  *         DMAy Channelx transfer.  【译】承接上一行：返回值就是还没有搬运完的数据单元数量
  * @param  DMAy_Channelx: where y can be 1 or 2 to select the DMA and  【译】参数 DMAy_Channelx：y 取 1 或 2，用来选择是哪一路 DMA，也就是 DMA1 或 DMA2
  *   x can be 1 to 7 for DMA1 and 1 to 5 for DMA2 to select the DMA Channel.  【译】承接上一行：x 在 DMA1 取 1 到 7，在 DMA2 取 1 到 5，即通道号
  * @retval The number of remaining data units in the current DMAy Channelx  【译】返回值：当前 DMAy 通道 x 传输中剩余的数据单元个数
  *         transfer.  【译】承接上一行：即还没搬完的个数，可用总量减它得到已搬数量
  */	// 函数说明注释块到此结束，下面开始写函数定义
uint16_t DMA_GetCurrDataCounter(DMA_Channel_TypeDef* DMAy_Channelx)	// 函数定义：返回十六位剩余数据量，参数为通道指针
{
  /* Check the parameters */	// 参数合法性检查：先确认传入的通道指针在允许范围内
  assert_param(IS_DMA_ALL_PERIPH(DMAy_Channelx));	// 检查传入的通道指针是否属于合法的 DMA 通道
  /* Return the number of remaining data units for DMAy Channelx */	// 读取数量寄存器并强制转换为十六位，再作为函数结果返回
  return ((uint16_t)(DMAy_Channelx->CNDTR));	// 该寄存器随传输逐步递减，所以读到的就是剩余待搬个数
}

/**  【译】函数 DMA_GetFlagStatus 的说明注释块开始，下面逐行翻译各标签
  * @brief  Checks whether the specified DMAy Channelx flag is set or not.  【译】函数摘要：检查指定的 DMAy 通道 x 标志位有没有被置位
  * @param  DMAy_FLAG: specifies the flag to check.  【译】参数 DMAy_FLAG：指定要查询的那一个标志位，只能填一个值
  *   This parameter can be one of the following values:  【译】该参数只能取下面列出的标志值之一，不能随意组合
  *     @arg DMA1_FLAG_GL1: DMA1 Channel1 global flag.  【译】取值 DMA1_FLAG_GL1：表示 DMA1 通道 1 的全局标志，由另外三个标志汇总而成
  *     @arg DMA1_FLAG_TC1: DMA1 Channel1 transfer complete flag.  【译】取值 DMA1_FLAG_TC1：表示 DMA1 通道 1 的传输完成标志，数据全部搬完时置位
  *     @arg DMA1_FLAG_HT1: DMA1 Channel1 half transfer flag.  【译】取值 DMA1_FLAG_HT1：表示 DMA1 通道 1 的半传输标志，搬完一半时置位
  *     @arg DMA1_FLAG_TE1: DMA1 Channel1 transfer error flag.  【译】取值 DMA1_FLAG_TE1：表示 DMA1 通道 1 的传输错误标志，总线出错时置位
  *     @arg DMA1_FLAG_GL2: DMA1 Channel2 global flag.  【译】取值 DMA1_FLAG_GL2：表示 DMA1 通道 2 的全局标志，由另外三个标志汇总
  *     @arg DMA1_FLAG_TC2: DMA1 Channel2 transfer complete flag.  【译】取值 DMA1_FLAG_TC2：表示 DMA1 通道 2 的传输完成标志，搬完时置位
  *     @arg DMA1_FLAG_HT2: DMA1 Channel2 half transfer flag.  【译】取值 DMA1_FLAG_HT2：表示 DMA1 通道 2 的半传输标志，搬完一半时置位
  *     @arg DMA1_FLAG_TE2: DMA1 Channel2 transfer error flag.  【译】取值 DMA1_FLAG_TE2：表示 DMA1 通道 2 的传输错误标志，出错时置位
  *     @arg DMA1_FLAG_GL3: DMA1 Channel3 global flag.  【译】取值 DMA1_FLAG_GL3：表示 DMA1 通道 3 的全局标志，由另外三个标志汇总
  *     @arg DMA1_FLAG_TC3: DMA1 Channel3 transfer complete flag.  【译】取值 DMA1_FLAG_TC3：表示 DMA1 通道 3 的传输完成标志，搬完时置位
  *     @arg DMA1_FLAG_HT3: DMA1 Channel3 half transfer flag.  【译】取值 DMA1_FLAG_HT3：表示 DMA1 通道 3 的半传输标志，搬完一半时置位
  *     @arg DMA1_FLAG_TE3: DMA1 Channel3 transfer error flag.  【译】取值 DMA1_FLAG_TE3：表示 DMA1 通道 3 的传输错误标志，出错时置位
  *     @arg DMA1_FLAG_GL4: DMA1 Channel4 global flag.  【译】取值 DMA1_FLAG_GL4：表示 DMA1 通道 4 的全局标志，由另外三个标志汇总
  *     @arg DMA1_FLAG_TC4: DMA1 Channel4 transfer complete flag.  【译】取值 DMA1_FLAG_TC4：表示 DMA1 通道 4 的传输完成标志，搬完时置位
  *     @arg DMA1_FLAG_HT4: DMA1 Channel4 half transfer flag.  【译】取值 DMA1_FLAG_HT4：表示 DMA1 通道 4 的半传输标志，搬完一半时置位
  *     @arg DMA1_FLAG_TE4: DMA1 Channel4 transfer error flag.  【译】取值 DMA1_FLAG_TE4：表示 DMA1 通道 4 的传输错误标志，出错时置位
  *     @arg DMA1_FLAG_GL5: DMA1 Channel5 global flag.  【译】取值 DMA1_FLAG_GL5：表示 DMA1 通道 5 的全局标志，由另外三个标志汇总
  *     @arg DMA1_FLAG_TC5: DMA1 Channel5 transfer complete flag.  【译】取值 DMA1_FLAG_TC5：表示 DMA1 通道 5 的传输完成标志，搬完时置位
  *     @arg DMA1_FLAG_HT5: DMA1 Channel5 half transfer flag.  【译】参数取值 DMA1 通道 5 半传输标志，数据传到一半时由硬件置位
  *     @arg DMA1_FLAG_TE5: DMA1 Channel5 transfer error flag.  【译】参数取值 DMA1 通道 5 传输错误标志，访问出错时由硬件置位
  *     @arg DMA1_FLAG_GL6: DMA1 Channel6 global flag.  【译】参数取值 DMA1 通道 6 全局标志，是三种子标志的逻辑综合
  *     @arg DMA1_FLAG_TC6: DMA1 Channel6 transfer complete flag.  【译】参数取值 DMA1 通道 6 传输完成标志，计数减到零时置位
  *     @arg DMA1_FLAG_HT6: DMA1 Channel6 half transfer flag.  【译】参数取值 DMA1 通道 6 半传输标志，剩余计数等于一半时置位
  *     @arg DMA1_FLAG_TE6: DMA1 Channel6 transfer error flag.  【译】参数取值 DMA1 通道 6 传输错误标志，总线异常时置位
  *     @arg DMA1_FLAG_GL7: DMA1 Channel7 global flag.  【译】参数取值 DMA1 通道 7 全局标志，包含完成、过半、错误三种情况
  *     @arg DMA1_FLAG_TC7: DMA1 Channel7 transfer complete flag.  【译】参数取值 DMA1 通道 7 传输完成标志，整批数据传输结束置位
  *     @arg DMA1_FLAG_HT7: DMA1 Channel7 half transfer flag.  【译】参数取值 DMA1 通道 7 半传输标志，传输进度过半时置位
  *     @arg DMA1_FLAG_TE7: DMA1 Channel7 transfer error flag.  【译】参数取值 DMA1 通道 7 传输错误标志，搬运过程出错时置位
  *     @arg DMA2_FLAG_GL1: DMA2 Channel1 global flag.  【译】参数取值 DMA2 通道 1 全局标志，是其余三种标志的综合
  *     @arg DMA2_FLAG_TC1: DMA2 Channel1 transfer complete flag.  【译】参数取值 DMA2 通道 1 传输完成标志，数据搬完时置位
  *     @arg DMA2_FLAG_HT1: DMA2 Channel1 half transfer flag.  【译】参数取值 DMA2 通道 1 半传输标志，数据搬一半时置位
  *     @arg DMA2_FLAG_TE1: DMA2 Channel1 transfer error flag.  【译】参数取值 DMA2 通道 1 传输错误标志，搬运动作出错时置位
  *     @arg DMA2_FLAG_GL2: DMA2 Channel2 global flag.  【译】参数取值 DMA2 通道 2 全局标志，汇总本通道的三类事件
  *     @arg DMA2_FLAG_TC2: DMA2 Channel2 transfer complete flag.  【译】参数取值 DMA2 通道 2 传输完成标志，搬运计数归零时置位
  *     @arg DMA2_FLAG_HT2: DMA2 Channel2 half transfer flag.  【译】参数取值 DMA2 通道 2 半传输标志，搬运过半时由硬件置位
  *     @arg DMA2_FLAG_TE2: DMA2 Channel2 transfer error flag.  【译】参数取值 DMA2 通道 2 传输错误标志，总线访问失败时置位
  *     @arg DMA2_FLAG_GL3: DMA2 Channel3 global flag.  【译】参数取值 DMA2 通道 3 全局标志，是三类子标志的逻辑或
  *     @arg DMA2_FLAG_TC3: DMA2 Channel3 transfer complete flag.  【译】参数取值 DMA2 通道 3 传输完成标志，搬运完成时置位一次
  *     @arg DMA2_FLAG_HT3: DMA2 Channel3 half transfer flag.  【译】参数取值 DMA2 通道 3 半传输标志，搬运进度到一半时置位
  *     @arg DMA2_FLAG_TE3: DMA2 Channel3 transfer error flag.  【译】参数取值 DMA2 通道 3 传输错误标志，搬运过程出错时置位
  *     @arg DMA2_FLAG_GL4: DMA2 Channel4 global flag.  【译】参数取值 DMA2 通道 4 全局标志，汇总完成、过半、错误事件
  *     @arg DMA2_FLAG_TC4: DMA2 Channel4 transfer complete flag.  【译】参数取值 DMA2 通道 4 传输完成标志，一批数据搬完时置位
  *     @arg DMA2_FLAG_HT4: DMA2 Channel4 half transfer flag.  【译】参数取值 DMA2 通道 4 半传输标志，数据搬一半时置位
  *     @arg DMA2_FLAG_TE4: DMA2 Channel4 transfer error flag.  【译】参数取值 DMA2 通道 4 传输错误标志，搬运异常时置位
  *     @arg DMA2_FLAG_GL5: DMA2 Channel5 global flag.  【译】参数取值 DMA2 通道 5 全局标志，表示本通道有事件发生
  *     @arg DMA2_FLAG_TC5: DMA2 Channel5 transfer complete flag.  【译】参数取值 DMA2 通道 5 传输完成标志，搬运结束时置位
  *     @arg DMA2_FLAG_HT5: DMA2 Channel5 half transfer flag.  【译】参数取值 DMA2 通道 5 半传输标志，搬运到中点时置位
  *     @arg DMA2_FLAG_TE5: DMA2 Channel5 transfer error flag.  【译】参数取值 DMA2 通道 5 传输错误标志，搬运失败时置位
  * @retval The new state of DMAy_FLAG (SET or RESET).  【译】@retval 返回该标志的新状态，已置位得 SET，未置位得 RESET
  */
FlagStatus DMA_GetFlagStatus(uint32_t DMAy_FLAG)	// 函数声明：查询指定 DMA 标志的状态，传入标志宏，返回 SET 或 RESET
{
  FlagStatus bitstatus = RESET;	// 定义结果变量并先赋为 RESET，表示默认认为标志未置位
  uint32_t tmpreg = 0;	// 定义临时变量存放寄存器读回值，先清零以免用到脏数据
  
  /* Check the parameters */	// 以下先检查传入的标志参数是否属于允许的取值集合
  assert_param(IS_DMA_GET_FLAG(DMAy_FLAG));	// 调用参数合法性检查，参数非法时由断言宏报错提示

  /* Calculate the used DMAy */	// 先判断标志属于 DMA1 还是 DMA2，才能读对应的状态寄存器
  if ((DMAy_FLAG & FLAG_Mask) != (uint32_t)RESET)	// 用掩码取出标志中的控制器编号位，非零说明它属于 DMA2
  {
    /* Get DMA2 ISR register value */	// 读取 DMA2 的中断状态寄存器，得到全部标志位的当前值
    tmpreg = DMA2->ISR ;	// 把 DMA2 中断状态寄存器的内容暂存到临时变量中
  }
  else	// 否则说明该标志由 DMA1 控制器管理，应改读 DMA1 的寄存器
  {
    /* Get DMA1 ISR register value */	// 读取 DMA1 的中断状态寄存器，得到全部标志位的当前值
    tmpreg = DMA1->ISR ;	// 把 DMA1 中断状态寄存器的内容暂存到临时变量中
  }

  /* Check the status of the specified DMAy flag */	// 用按位与运算检查目标标志位在寄存器里是否被置起
  if ((tmpreg & DMAy_FLAG) != (uint32_t)RESET)	// 两者相与非零说明这一位为高，即该标志当前处于置位状态
  {
    /* DMAy_FLAG is set */	// 该标志已置位，下面把结果变量改成 SET
    bitstatus = SET;	// 把状态记为 SET，表示该标志确实被硬件置起
  }
  else	// 否则说明该标志当前没有被硬件置起，不必作出反应
  {
    /* DMAy_FLAG is reset */	// 该标志未置位，下面把结果变量设回 RESET
    bitstatus = RESET;	// 把状态记为 RESET，表示该标志当前为低电平状态
  }
  
  /* Return the DMAy_FLAG status */	// 把查到的标志状态返回给调用者使用
  return  bitstatus;	// 返回 SET 或 RESET，调用者据此判断事件是否发生
}

/**
  * @brief  Clears the DMAy Channelx's pending flags.  【译】@brief 清除指定 DMA 通道中已经置起的挂起标志位
  * @param  DMAy_FLAG: specifies the flag to clear.  【译】@param DMAy_FLAG 指定要清除哪一个或哪几个标志位
  *   This parameter can be any combination (for the same DMA) of the following values:  【译】该参数可取下面列出的任意组合，但必须属于同一个 DMA 控制器
  *     @arg DMA1_FLAG_GL1: DMA1 Channel1 global flag.  【译】参数取值 DMA1 通道 1 全局标志，可与其他位一起写一清除
  *     @arg DMA1_FLAG_TC1: DMA1 Channel1 transfer complete flag.  【译】参数取值 DMA1 通道 1 传输完成标志，清除后不影响其他位
  *     @arg DMA1_FLAG_HT1: DMA1 Channel1 half transfer flag.  【译】参数取值 DMA1 通道 1 半传输标志，清除后计数从头继续
  *     @arg DMA1_FLAG_TE1: DMA1 Channel1 transfer error flag.  【译】参数取值 DMA1 通道 1 传输错误标志，清除前应先查错误原因
  *     @arg DMA1_FLAG_GL2: DMA1 Channel2 global flag.  【译】参数取值 DMA1 通道 2 全局标志，一次写清本通道多个事件
  *     @arg DMA1_FLAG_TC2: DMA1 Channel2 transfer complete flag.  【译】参数取值 DMA1 通道 2 传输完成标志，写一清零而写零无影响
  *     @arg DMA1_FLAG_HT2: DMA1 Channel2 half transfer flag.  【译】参数取值 DMA1 通道 2 半传输标志，仅在过半中断开启时才有意义
  *     @arg DMA1_FLAG_TE2: DMA1 Channel2 transfer error flag.  【译】参数取值 DMA1 通道 2 传输错误标志，硬件置位后必须手工清除
  *     @arg DMA1_FLAG_GL3: DMA1 Channel3 global flag.  【译】参数取值 DMA1 通道 3 全局标志，用于清掉本通道全部事件
  *     @arg DMA1_FLAG_TC3: DMA1 Channel3 transfer complete flag.  【译】参数取值 DMA1 通道 3 传输完成标志，常用于启动下一轮搬运
  *     @arg DMA1_FLAG_HT3: DMA1 Channel3 half transfer flag.  【译】参数取值 DMA1 通道 3 半传输标志，配合双缓冲方式使用
  *     @arg DMA1_FLAG_TE3: DMA1 Channel3 transfer error flag.  【译】参数取值 DMA1 通道 3 传输错误标志，出错时该位会一直保持
  *     @arg DMA1_FLAG_GL4: DMA1 Channel4 global flag.  【译】参数取值 DMA1 通道 4 全局标志，可与其他通道的位同时写入
  *     @arg DMA1_FLAG_TC4: DMA1 Channel4 transfer complete flag.  【译】参数取值 DMA1 通道 4 传输完成标志，清除后可再次产生中断
  *     @arg DMA1_FLAG_HT4: DMA1 Channel4 half transfer flag.  【译】参数取值 DMA1 通道 4 半传输标志，数据过半时硬件置位
  *     @arg DMA1_FLAG_TE4: DMA1 Channel4 transfer error flag.  【译】参数取值 DMA1 通道 4 传输错误标志，用于定位总线访问故障
  *     @arg DMA1_FLAG_GL5: DMA1 Channel5 global flag.  【译】参数取值 DMA1 通道 5 全局标志，只清本通道的事件标志
  *     @arg DMA1_FLAG_TC5: DMA1 Channel5 transfer complete flag.  【译】参数取值 DMA1 通道 5 传输完成标志，适合循环搬运时清理
  *     @arg DMA1_FLAG_HT5: DMA1 Channel5 half transfer flag.  【译】参数取值 DMA1 通道 5 半传输标志，常用于刷新一半缓冲区
  *     @arg DMA1_FLAG_TE5: DMA1 Channel5 transfer error flag.  【译】参数取值 DMA1 通道 5 传输错误标志，清位不等于问题已解决
  *     @arg DMA1_FLAG_GL6: DMA1 Channel6 global flag.  【译】参数取值 DMA1 通道 6 全局标志，一次清掉本通道三类事件
  *     @arg DMA1_FLAG_TC6: DMA1 Channel6 transfer complete flag.  【译】参数取值 DMA1 通道 6 传输完成标志，写一即清并自动归零
  *     @arg DMA1_FLAG_HT6: DMA1 Channel6 half transfer flag.  【译】参数取值 DMA1 通道 6 半传输标志，清掉后才可再次触发
  *     @arg DMA1_FLAG_TE6: DMA1 Channel6 transfer error flag.  【译】参数取值 DMA1 通道 6 传输错误标志，清掉后应重新配置外设
  *     @arg DMA1_FLAG_GL7: DMA1 Channel7 global flag.  【译】参数取值 DMA1 通道 7 全局标志，汇总本通道三个子标志
  *     @arg DMA1_FLAG_TC7: DMA1 Channel7 transfer complete flag.  【译】参数取值 DMA1 通道 7 传输完成标志，搬运结束时置位等待清除
  *     @arg DMA1_FLAG_HT7: DMA1 Channel7 half transfer flag.  【译】参数取值 DMA1 通道 7 半传输标志，多用于串口等流式数据
  *     @arg DMA1_FLAG_TE7: DMA1 Channel7 transfer error flag.  【译】参数取值 DMA1 通道 7 传输错误标志，常因地址或时序不合法
  *     @arg DMA2_FLAG_GL1: DMA2 Channel1 global flag.  【译】参数取值 DMA2 通道 1 全局标志，仅在互联型芯片上存在
  *     @arg DMA2_FLAG_TC1: DMA2 Channel1 transfer complete flag.  【译】参数取值 DMA2 通道 1 传输完成标志，清除后才能响应下一次
  *     @arg DMA2_FLAG_HT1: DMA2 Channel1 half transfer flag.  【译】参数取值 DMA2 通道 1 半传输标志，配合一半数据量时使用
  *     @arg DMA2_FLAG_TE1: DMA2 Channel1 transfer error flag.  【译】参数取值 DMA2 通道 1 传输错误标志，用于中断中快速复位
  *     @arg DMA2_FLAG_GL2: DMA2 Channel2 global flag.  【译】参数取值 DMA2 通道 2 全局标志，写一同时清掉多类事件
  *     @arg DMA2_FLAG_TC2: DMA2 Channel2 transfer complete flag.  【译】参数取值 DMA2 通道 2 传输完成标志，常见于存储器之间互传
  *     @arg DMA2_FLAG_HT2: DMA2 Channel2 half transfer flag.  【译】参数取值 DMA2 通道 2 半传输标志，可按半量分块处理数据
  *     @arg DMA2_FLAG_TE2: DMA2 Channel2 transfer error flag.  【译】参数取值 DMA2 通道 2 传输错误标志，清位后需重新启动搬运
  *     @arg DMA2_FLAG_GL3: DMA2 Channel3 global flag.  【译】参数取值 DMA2 通道 3 全局标志，可与其他位合在一起写
  *     @arg DMA2_FLAG_TC3: DMA2 Channel3 transfer complete flag.  【译】参数取值 DMA2 通道 3 传输完成标志，一次写清非常高效
  *     @arg DMA2_FLAG_HT3: DMA2 Channel3 half transfer flag.  【译】参数取值 DMA2 通道 3 半传输标志，仅在本通道内组合有效
  *     @arg DMA2_FLAG_TE3: DMA2 Channel3 transfer error flag.  【译】参数取值 DMA2 通道 3 传输错误标志，用于排除搬运失败
  *     @arg DMA2_FLAG_GL4: DMA2 Channel4 global flag.  【译】参数取值 DMA2 通道 4 全局标志，与其他位组合须同属 DMA2
  *     @arg DMA2_FLAG_TC4: DMA2 Channel4 transfer complete flag.  【译】参数取值 DMA2 通道 4 传输完成标志，清除动作不会影响计数
  *     @arg DMA2_FLAG_HT4: DMA2 Channel4 half transfer flag.  【译】参数取值 DMA2 通道 4 半传输标志，清零后可重新计一半
  *     @arg DMA2_FLAG_TE4: DMA2 Channel4 transfer error flag.  【译】参数取值 DMA2 通道 4 传输错误标志，便于错误恢复后重试
  *     @arg DMA2_FLAG_GL5: DMA2 Channel5 global flag.  【译】参数取值 DMA2 通道 5 全局标志，清除本通道所有挂起位
  *     @arg DMA2_FLAG_TC5: DMA2 Channel5 transfer complete flag.  【译】参数取值 DMA2 通道 5 传输完成标志，写一时该位立即归零
  *     @arg DMA2_FLAG_HT5: DMA2 Channel5 half transfer flag.  【译】参数取值 DMA2 通道 5 半传输标志，与完成标志配合分段
  *     @arg DMA2_FLAG_TE5: DMA2 Channel5 transfer error flag.  【译】参数取值 DMA2 通道 5 传输错误标志，是最后一种可清除的值
  * @retval None  【译】@retval 无返回值，本函数只做一次寄存器写入动作
  */
void DMA_ClearFlag(uint32_t DMAy_FLAG)	// 函数声明：清除指定标志位，传入标志宏，函数无返回值
{
  /* Check the parameters */	// 先检查要清除的标志参数是否在允许范围内
  assert_param(IS_DMA_CLEAR_FLAG(DMAy_FLAG));	// 调用参数合法性检查，非法组合会被断言拦下

  /* Calculate the used DMAy */	// 判断该标志属于 DMA1 还是 DMA2，再写对应的清除寄存器
  if ((DMAy_FLAG & FLAG_Mask) != (uint32_t)RESET)	// 掩码判断非零，说明待清标志位于 DMA2 控制器
  {
    /* Clear the selected DMAy flags */	// 向 DMA2 的中断标志清除寄存器写入这些位
    DMA2->IFCR = DMAy_FLAG;	// 对应位写一即清标志，写零的位保持原状不受影响
  }
  else	// 否则待清标志位于 DMA1，应向 DMA1 的清除寄存器写入
  {
    /* Clear the selected DMAy flags */	// 向 DMA1 的中断标志清除寄存器写入这些位
    DMA1->IFCR = DMAy_FLAG;	// 写一清除对应标志，其他通道的位保持不动
  }
}

/**
  * @brief  Checks whether the specified DMAy Channelx interrupt has occurred or not.  【译】@brief 查询指定 DMA 通道的中断是否已经发生
  * @param  DMAy_IT: specifies the DMAy interrupt source to check.  【译】@param DMAy_IT 指定要查询的中断源，只能选择一个
  *   This parameter can be one of the following values:  【译】该参数只能取下面列表中的一个值，不可随意组合
  *     @arg DMA1_IT_GL1: DMA1 Channel1 global interrupt.  【译】参数取值 DMA1 通道 1 全局中断，任一子中断都会触发它
  *     @arg DMA1_IT_TC1: DMA1 Channel1 transfer complete interrupt.  【译】参数取值 DMA1 通道 1 传输完成中断，搬运完毕时产生
  *     @arg DMA1_IT_HT1: DMA1 Channel1 half transfer interrupt.  【译】参数取值 DMA1 通道 1 半传输中断，数据过半时产生
  *     @arg DMA1_IT_TE1: DMA1 Channel1 transfer error interrupt.  【译】参数取值 DMA1 通道 1 传输错误中断，搬运出错时产生
  *     @arg DMA1_IT_GL2: DMA1 Channel2 global interrupt.  【译】参数取值 DMA1 通道 2 全局中断，用于统一判断有无事件
  *     @arg DMA1_IT_TC2: DMA1 Channel2 transfer complete interrupt.  【译】参数取值 DMA1 通道 2 传输完成中断，常用于切换缓冲区
  *     @arg DMA1_IT_HT2: DMA1 Channel2 half transfer interrupt.  【译】参数取值 DMA1 通道 2 半传输中断，适合流式数据处理
  *     @arg DMA1_IT_TE2: DMA1 Channel2 transfer error interrupt.  【译】参数取值 DMA1 通道 2 传输错误中断，用于异常处理分支
  *     @arg DMA1_IT_GL3: DMA1 Channel3 global interrupt.  【译】参数取值 DMA1 通道 3 全局中断，包含本通道全部中断源
  *     @arg DMA1_IT_TC3: DMA1 Channel3 transfer complete interrupt.  【译】参数取值 DMA1 通道 3 传输完成中断，标志一次搬运结束
  *     @arg DMA1_IT_HT3: DMA1 Channel3 half transfer interrupt.  【译】参数取值 DMA1 通道 3 半传输中断，进度一半时提醒处理
  *     @arg DMA1_IT_TE3: DMA1 Channel3 transfer error interrupt.  【译】参数取值 DMA1 通道 3 传输错误中断，提示总线访问失败
  *     @arg DMA1_IT_GL4: DMA1 Channel4 global interrupt.  【译】参数取值 DMA1 通道 4 全局中断，本通道任一事件都会置位
  *     @arg DMA1_IT_TC4: DMA1 Channel4 transfer complete interrupt.  【译】参数取值 DMA1 通道 4 传输完成中断，数据全部搬完时产生
  *     @arg DMA1_IT_HT4: DMA1 Channel4 half transfer interrupt.  【译】参数取值 DMA1 通道 4 半传输中断，可用于双缓冲切换
  *     @arg DMA1_IT_TE4: DMA1 Channel4 transfer error interrupt.  【译】参数取值 DMA1 通道 4 传输错误中断，常见于地址越界
  *     @arg DMA1_IT_GL5: DMA1 Channel5 global interrupt.  【译】参数取值 DMA1 通道 5 全局中断，查询本通道是否有事件
  *     @arg DMA1_IT_TC5: DMA1 Channel5 transfer complete interrupt.  【译】参数取值 DMA1 通道 5 传输完成中断，用于结束本次搬运
  *     @arg DMA1_IT_HT5: DMA1 Channel5 half transfer interrupt.  【译】参数取值 DMA1 通道 5 半传输中断，用于提前处理前半数据
  *     @arg DMA1_IT_TE5: DMA1 Channel5 transfer error interrupt.  【译】参数取值 DMA1 通道 5 传输错误中断，需在中断中及时清理
  *     @arg DMA1_IT_GL6: DMA1 Channel6 global interrupt.  【译】参数取值 DMA1 通道 6 全局中断，可一次判断所有子中断
  *     @arg DMA1_IT_TC6: DMA1 Channel6 transfer complete interrupt.  【译】参数取值 DMA1 通道 6 传输完成中断，计数归零时触发
  *     @arg DMA1_IT_HT6: DMA1 Channel6 half transfer interrupt.  【译】参数取值 DMA1 通道 6 半传输中断，计数过半时触发
  *     @arg DMA1_IT_TE6: DMA1 Channel6 transfer error interrupt.  【译】参数取值 DMA1 通道 6 传输错误中断，仅出错时才置起
  *     @arg DMA1_IT_GL7: DMA1 Channel7 global interrupt.  【译】参数取值 DMA1 通道 7 全局中断，涵盖三类子中断请求
  *     @arg DMA1_IT_TC7: DMA1 Channel7 transfer complete interrupt.  【译】参数取值 DMA1 通道 7 传输完成中断，常用于串口发送
  *     @arg DMA1_IT_HT7: DMA1 Channel7 half transfer interrupt.  【译】参数取值 DMA1 通道 7 半传输中断，常用于串口接收
  *     @arg DMA1_IT_TE7: DMA1 Channel7 transfer error interrupt.  【译】参数取值 DMA1 通道 7 传输错误中断，说明搬运被终止
  *     @arg DMA2_IT_GL1: DMA2 Channel1 global interrupt.  【译】参数取值 DMA2 通道 1 全局中断，仅互联型芯片具备
  *     @arg DMA2_IT_TC1: DMA2 Channel1 transfer complete interrupt.  【译】参数取值 DMA2 通道 1 传输完成中断，搬运结束时产生
  *     @arg DMA2_IT_HT1: DMA2 Channel1 half transfer interrupt.  【译】参数取值 DMA2 通道 1 半传输中断，进度过半时产生
  *     @arg DMA2_IT_TE1: DMA2 Channel1 transfer error interrupt.  【译】参数取值 DMA2 通道 1 传输错误中断，总线错误时产生
  *     @arg DMA2_IT_GL2: DMA2 Channel2 global interrupt.  【译】参数取值 DMA2 通道 2 全局中断，用于判定本通道有无中断
  *     @arg DMA2_IT_TC2: DMA2 Channel2 transfer complete interrupt.  【译】参数取值 DMA2 通道 2 传输完成中断，存储器互传时常用
  *     @arg DMA2_IT_HT2: DMA2 Channel2 half transfer interrupt.  【译】参数取值 DMA2 通道 2 半传输中断，可分两段处理数据
  *     @arg DMA2_IT_TE2: DMA2 Channel2 transfer error interrupt.  【译】参数取值 DMA2 通道 2 传输错误中断，表示搬运未能完成
  *     @arg DMA2_IT_GL3: DMA2 Channel3 global interrupt.  【译】参数取值 DMA2 通道 3 全局中断，包含完成、过半、错误三类
  *     @arg DMA2_IT_TC3: DMA2 Channel3 transfer complete interrupt.  【译】参数取值 DMA2 通道 3 传输完成中断，整批数据搬完时产生
  *     @arg DMA2_IT_HT3: DMA2 Channel3 half transfer interrupt.  【译】参数取值 DMA2 通道 3 半传输中断，数据搬一半时产生
  *     @arg DMA2_IT_TE3: DMA2 Channel3 transfer error interrupt.  【译】参数取值 DMA2 通道 3 传输错误中断，搬运异常时产生
  *     @arg DMA2_IT_GL4: DMA2 Channel4 global interrupt.  【译】参数取值 DMA2 通道 4 全局中断，查它可省去逐个判断
  *     @arg DMA2_IT_TC4: DMA2 Channel4 transfer complete interrupt.  【译】参数取值 DMA2 通道 4 传输完成中断，用于收尾与通知
  *     @arg DMA2_IT_HT4: DMA2 Channel4 half transfer interrupt.  【译】参数取值 DMA2 通道 4 半传输中断，用于分块刷新缓存
  *     @arg DMA2_IT_TE4: DMA2 Channel4 transfer error interrupt.  【译】参数取值 DMA2 通道 4 传输错误中断，提示硬件访问异常
  *     @arg DMA2_IT_GL5: DMA2 Channel5 global interrupt.  【译】参数取值 DMA2 通道 5 全局中断，是本通道事件的总入口
  *     @arg DMA2_IT_TC5: DMA2 Channel5 transfer complete interrupt.  【译】参数取值 DMA2 通道 5 传输完成中断，搬运成功时产生
  *     @arg DMA2_IT_HT5: DMA2 Channel5 half transfer interrupt.  【译】参数取值 DMA2 通道 5 半传输中断，搬运一半时产生
  *     @arg DMA2_IT_TE5: DMA2 Channel5 transfer error interrupt.  【译】参数取值 DMA2 通道 5 传输错误中断，搬运失败时产生
  * @retval The new state of DMAy_IT (SET or RESET).  【译】@retval 返回中断状态，已发生返回 SET，未发生返回 RESET
  */
ITStatus DMA_GetITStatus(uint32_t DMAy_IT)	// 函数声明：查询指定中断是否发生，传入中断宏，返回 SET 或 RESET
{
  ITStatus bitstatus = RESET;	// 定义结果变量并先默认 RESET，表示默认中断未发生
  uint32_t tmpreg = 0;	// 定义临时变量存放状态寄存器读回值，先清零更安全

  /* Check the parameters */	// 先检查传入的中断参数是否属于允许的取值
  assert_param(IS_DMA_GET_IT(DMAy_IT));	// 调用参数合法性检查，参数越界时断言会报错

  /* Calculate the used DMA */	// 先判断中断源属于 DMA1 还是 DMA2，再读对应寄存器
  if ((DMAy_IT & FLAG_Mask) != (uint32_t)RESET)	// 掩码判断非零，说明该中断源来自 DMA2 控制器
  {
    /* Get DMA2 ISR register value */	// 读取 DMA2 的中断状态寄存器，取得全部中断标志
    tmpreg = DMA2->ISR;	// 把 DMA2 中断状态寄存器内容暂存起来供后面判断
  }
  else	// 否则该中断源来自 DMA1 控制器，应改读 DMA1 的寄存器
  {
    /* Get DMA1 ISR register value */	// 读取 DMA1 的中断状态寄存器，取得全部中断标志
    tmpreg = DMA1->ISR;	// 把 DMA1 中断状态寄存器内容暂存起来供后面判断
  }

  /* Check the status of the specified DMAy interrupt */	// 用按位与运算检查目标中断位在寄存器中是否被置起
  if ((tmpreg & DMAy_IT) != (uint32_t)RESET)	// 两者相与非零说明该位为高，即中断确实已经发生
  {
    /* DMAy_IT is set */	// 中断已经发生，下面把结果变量设为 SET 表示条件成立
    bitstatus = SET;	// 把状态记为 SET，表示这次中断是真实发生的
  }
  else	// 否则说明该中断尚未发生，结果变量保持为 RESET
  {
    /* DMAy_IT is reset */	// 中断尚未发生，把结果变量设回 RESET 表示未触发
    bitstatus = RESET;	// 把状态记为 RESET，表示查询的中断未发生
  }
  /* Return the DMA_IT status */	// 把查到的中断状态返回给中断服务程序使用
  return  bitstatus;	// 返回 SET 或 RESET，供调用者决定是否处理数据
}

/**
  * @brief  Clears the DMAy Channelx's interrupt pending bits.  【译】@brief 清除指定 DMA 通道内已经挂起的中断标志位
  * @param  DMAy_IT: specifies the DMAy interrupt pending bit to clear.  【译】@param DMAy_IT 指定要清除哪一个中断源的中断挂起位
  *   This parameter can be any combination (for the same DMA) of the following values:  【译】该参数可取下面列出的任意组合，但须属于同一个 DMA 控制器
  *     @arg DMA1_IT_GL1: DMA1 Channel1 global interrupt.  【译】参数取值 DMA1 通道 1 全局中断挂起位，写一即可清除
  *     @arg DMA1_IT_TC1: DMA1 Channel1 transfer complete interrupt.  【译】参数取值 DMA1 通道 1 传输完成中断挂起位，清了才不重复进入
  *     @arg DMA1_IT_HT1: DMA1 Channel1 half transfer interrupt.  【译】参数取值 DMA1 通道 1 半传输中断挂起位，写一就清
  *     @arg DMA1_IT_TE1: DMA1 Channel1 transfer error interrupt.  【译】参数取值 DMA1 通道 1 传输错误中断挂起位，应优先清除
  *     @arg DMA1_IT_GL2: DMA1 Channel2 global interrupt.  【译】参数取值 DMA1 通道 2 全局中断挂起位，可与其他位合并
  *     @arg DMA1_IT_TC2: DMA1 Channel2 transfer complete interrupt.  【译】参数取值 DMA1 通道 2 传输完成中断挂起位，处理完再清
  *     @arg DMA1_IT_HT2: DMA1 Channel2 half transfer interrupt.  【译】参数取值 DMA1 通道 2 半传输中断挂起位，处理完再清除
  *     @arg DMA1_IT_TE2: DMA1 Channel2 transfer error interrupt.  【译】参数取值 DMA1 通道 2 传输错误中断挂起位，须尽快清除
  *     @arg DMA1_IT_GL3: DMA1 Channel3 global interrupt.  【译】参数取值 DMA1 通道 3 全局中断挂起位，一次清掉多个请求
  *     @arg DMA1_IT_TC3: DMA1 Channel3 transfer complete interrupt.  【译】参数取值 DMA1 通道 3 传输完成中断挂起位，用于结束处理
  *     @arg DMA1_IT_HT3: DMA1 Channel3 half transfer interrupt.  【译】参数取值 DMA1 通道 3 半传输中断挂起位，用于分段处理
  *     @arg DMA1_IT_TE3: DMA1 Channel3 transfer error interrupt.  【译】参数取值 DMA1 通道 3 传输错误中断挂起位，避免反复进入
  *     @arg DMA1_IT_GL4: DMA1 Channel4 global interrupt.  【译】参数取值 DMA1 通道 4 全局中断挂起位，仅本通道内可组合
  *     @arg DMA1_IT_TC4: DMA1 Channel4 transfer complete interrupt.  【译】参数取值 DMA1 通道 4 传输完成中断挂起位，清后可重新开始
  *     @arg DMA1_IT_HT4: DMA1 Channel4 half transfer interrupt.  【译】参数取值 DMA1 通道 4 半传输中断挂起位，清后可再次触发
  *     @arg DMA1_IT_TE4: DMA1 Channel4 transfer error interrupt.  【译】参数取值 DMA1 通道 4 传输错误中断挂起位，清前先查原因
  *     @arg DMA1_IT_GL5: DMA1 Channel5 global interrupt.  【译】参数取值 DMA1 通道 5 全局中断挂起位，一次写一即可
  *     @arg DMA1_IT_TC5: DMA1 Channel5 transfer complete interrupt.  【译】参数取值 DMA1 通道 5 传输完成中断挂起位，写完即清零
  *     @arg DMA1_IT_HT5: DMA1 Channel5 half transfer interrupt.  【译】参数取值 DMA1 通道 5 半传输中断挂起位，用于半程处理
  *     @arg DMA1_IT_TE5: DMA1 Channel5 transfer error interrupt.  【译】参数取值 DMA1 通道 5 传输错误中断挂起位，防止进死循环
  *     @arg DMA1_IT_GL6: DMA1 Channel6 global interrupt.  【译】参数取值 DMA1 通道 6 全局中断挂起位，适合临时屏蔽事件
  *     @arg DMA1_IT_TC6: DMA1 Channel6 transfer complete interrupt.  【译】参数取值 DMA1 通道 6 传输完成中断挂起位，搬运完再清理
  *     @arg DMA1_IT_HT6: DMA1 Channel6 half transfer interrupt.  【译】参数取值 DMA1 通道 6 半传输中断挂起位，便于分块搬运
  *     @arg DMA1_IT_TE6: DMA1 Channel6 transfer error interrupt.  【译】参数取值 DMA1 通道 6 传输错误中断挂起位，出错时必须清
  *     @arg DMA1_IT_GL7: DMA1 Channel7 global interrupt.  【译】参数取值 DMA1 通道 7 全局中断挂起位，含三类子挂起位
  *     @arg DMA1_IT_TC7: DMA1 Channel7 transfer complete interrupt.  【译】参数取值 DMA1 通道 7 传输完成中断挂起位，串口收发常用
  *     @arg DMA1_IT_HT7: DMA1 Channel7 half transfer interrupt.  【译】参数取值 DMA1 通道 7 半传输中断挂起位，串口接收常用
  *     @arg DMA1_IT_TE7: DMA1 Channel7 transfer error interrupt.  【译】参数取值 DMA1 通道 7 传输错误中断挂起位，说明传输被终止
  *     @arg DMA2_IT_GL1: DMA2 Channel1 global interrupt.  【译】参数取值 DMA2 通道 1 全局中断挂起位，互联型芯片才有
  *     @arg DMA2_IT_TC1: DMA2 Channel1 transfer complete interrupt.  【译】参数取值 DMA2 通道 1 传输完成中断挂起位，写一就清
  *     @arg DMA2_IT_HT1: DMA2 Channel1 half transfer interrupt.  【译】参数取值 DMA2 通道 1 半传输中断挂起位，处理完再清除
  *     @arg DMA2_IT_TE1: DMA2 Channel1 transfer error interrupt.  【译】参数取值 DMA2 通道 1 传输错误中断挂起位，先清再重试
  *     @arg DMA2_IT_GL2: DMA2 Channel2 global interrupt.  【译】参数取值 DMA2 通道 2 全局中断挂起位，与完成位可合并
  *     @arg DMA2_IT_TC2: DMA2 Channel2 transfer complete interrupt.  【译】参数取值 DMA2 通道 2 传输完成中断挂起位，清掉才可退出
  *     @arg DMA2_IT_HT2: DMA2 Channel2 half transfer interrupt.  【译】参数取值 DMA2 通道 2 半传输中断挂起位，分两段处理
  *     @arg DMA2_IT_TE2: DMA2 Channel2 transfer error interrupt.  【译】参数取值 DMA2 通道 2 传输错误中断挂起位，防止程序卡死
  *     @arg DMA2_IT_GL3: DMA2 Channel3 global interrupt.  【译】参数取值 DMA2 通道 3 全局中断挂起位，可与其他位同写
  *     @arg DMA2_IT_TC3: DMA2 Channel3 transfer complete interrupt.  【译】参数取值 DMA2 通道 3 传输完成中断挂起位，用于通知上层
  *     @arg DMA2_IT_HT3: DMA2 Channel3 half transfer interrupt.  【译】参数取值 DMA2 通道 3 半传输中断挂起位，用于提前处理
  *     @arg DMA2_IT_TE3: DMA2 Channel3 transfer error interrupt.  【译】参数取值 DMA2 通道 3 传输错误中断挂起位，用于错误恢复
  *     @arg DMA2_IT_GL4: DMA2 Channel4 global interrupt.  【译】参数取值 DMA2 通道 4 全局中断挂起位，清理本通道全部
  *     @arg DMA2_IT_TC4: DMA2 Channel4 transfer complete interrupt.  【译】参数取值 DMA2 通道 4 传输完成中断挂起位，清位不影响计数
  *     @arg DMA2_IT_HT4: DMA2 Channel4 half transfer interrupt.  【译】参数取值 DMA2 通道 4 半传输中断挂起位，便于均衡负载
  *     @arg DMA2_IT_TE4: DMA2 Channel4 transfer error interrupt.  【译】参数取值 DMA2 通道 4 传输错误中断挂起位，清后查配置
  *     @arg DMA2_IT_GL5: DMA2 Channel5 global interrupt.  【译】参数取值 DMA2 通道 5 全局中断挂起位，作为总清除入口
  *     @arg DMA2_IT_TC5: DMA2 Channel5 transfer complete interrupt.  【译】参数取值 DMA2 通道 5 传输完成中断挂起位，写一即清
  *     @arg DMA2_IT_HT5: DMA2 Channel5 half transfer interrupt.  【译】参数取值 DMA2 通道 5 半传输中断挂起位，搬运一半时置起
  *     @arg DMA2_IT_TE5: DMA2 Channel5 transfer error interrupt.  【译】参数取值 DMA2 通道 5 传输错误中断挂起位，搬运失败时置起
  * @retval None  【译】@retval 无返回值，仅通过写寄存器清除挂起位
  */
void DMA_ClearITPendingBit(uint32_t DMAy_IT)	// 函数声明：清除中断挂起位，传入中断宏，函数无返回值
{
  /* Check the parameters */	// 先检查要清除的中断参数是否合法
  assert_param(IS_DMA_CLEAR_IT(DMAy_IT));	// 调用参数合法性检查，避免传入不支持的位置

  /* Calculate the used DMAy */	// 判断该中断挂起位属于 DMA1 还是 DMA2 控制器
  if ((DMAy_IT & FLAG_Mask) != (uint32_t)RESET)	// 掩码判断非零，说明挂起位在 DMA2 控制器中
  {
    /* Clear the selected DMAy interrupt pending bits */	// 向 DMA2 的中断标志清除寄存器写入这些位
    DMA2->IFCR = DMAy_IT;	// 写一清除对应挂起位，防止同一中断被反复响应
  }
  else	// 否则挂起位位于 DMA1 控制器，应写 DMA1 的清除寄存器
  {
    /* Clear the selected DMAy interrupt pending bits */	// 向 DMA1 的中断标志清除寄存器写入这些位
    DMA1->IFCR = DMAy_IT;	// 写一清除对应挂起位，为下一次中断请求做好准备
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

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，版权归意法半导体公司所有，本文件到此结束
