/**  【译】文件头说明注释块开始，下面依次给出文件信息与法律声明
  ******************************************************************************  【译】注释框顶部的装饰性分隔线，只起排版美化作用不参与编译
  * @file    stm32f10x_adc.c  【译】文件名称：本文件是模数转换器 ADC 的标准库驱动源文件
  * @author  MCD Application Team  【译】作者：MCD 应用团队，即 ST 公司的微控制器应用开发部门
  * @version V3.5.0  【译】版本号：V3.5.0，标准外设库第三点五版，属较常见的稳定版本
  * @date    11-March-2011  【译】日期：二零一一年三月十一日，即本版驱动的发布日
  * @brief   This file provides all the ADC firmware functions.  【译】简述：本文件提供 ADC 模数转换器的全部固件功能函数
  ******************************************************************************  【译】注释框的装饰性分隔线，用于把文件信息与注意段落分开
  * @attention  【译】注意事项标记，下面一段是给使用者的法律与版权提醒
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
  */	// 文件头说明注释块到此结束，下面是包含头文件与真正的代码

/* Includes ------------------------------------------------------------------*/	// 包含头文件区段的标记注释，下面开始引入本文件需要的外部声明
#include "stm32f10x_adc.h"	// 引入 ADC 自己的头文件，里面有寄存器结构体、宏与全部函数声明
#include "stm32f10x_rcc.h"	// 引入 RCC 头文件，因为开关 ADC 时钟和复位 ADC 都要调用 RCC 函数

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把本文件归入标准外设驱动库这一大分组，便于生成文档时归类
  * @{  【译】用左花括号标记该分组的定义内容从此处开始，供文档工具识别
  */	// 分组注释块结束，下面是该分组的具体内容

/** @defgroup ADC  【译】定义 ADC 驱动模块分组，并给出该分组的名称 ADC
  * @brief ADC driver modules  【译】简述：本分组是 ADC 模数转换器的驱动模块集合
  * @{  【译】用左花括号标记本分组的内容从此处开始
  */	// 分组注释块结束，下面进入该分组的正文

/** @defgroup ADC_Private_TypesDefinitions  【译】私有类型定义分组开始，本文件没有自定义的私有类型
  * @{  【译】用左花括号标记该分组内容从此处开始
  */	// 分组注释块结束，该组为空所以中间没有内容

/**  【译】私有类型定义分组的说明注释块开始，其内容为空
  * @}  【译】右花括号表示该分组到此处结束，本组没有实际内容
  */	// 分组注释块结束，继续往下看下一个分组

/** @defgroup ADC_Private_Defines  【译】私有宏定义分组开始，下面全是供库内部使用的位掩码宏
  * @{  【译】用左花括号标记私有宏定义分组内容从此处开始
  */	// 分组注释块结束，下面开始逐个定义位掩码宏

/* ADC DISCNUM mask */	// ADC 规则通道间断模式计数位的屏蔽宏说明，下面紧跟它的取值
#define CR1_DISCNUM_Reset           ((uint32_t)0xFFFF1FFF)	// 清除控制寄存器一中间断计数位的掩码，与运算后这三位归零其余不变

/* ADC DISCEN mask */	// ADC 规则通道间断模式使能位的屏蔽宏说明
#define CR1_DISCEN_Set              ((uint32_t)0x00000800)	// 把控制寄存器一第十一位置一，用于打开规则通道的间断转换模式
#define CR1_DISCEN_Reset            ((uint32_t)0xFFFFF7FF)	// 把控制寄存器一第十一位清零的掩码，与运算后关闭间断转换模式

/* ADC JAUTO mask */	// ADC 注入组自动转换位的屏蔽宏说明，注入组可跟随规则组自动转换
#define CR1_JAUTO_Set               ((uint32_t)0x00000400)	// 把控制寄存器一第十位置一，让注入组在规则组结束后自动接着转换
#define CR1_JAUTO_Reset             ((uint32_t)0xFFFFFBFF)	// 把控制寄存器一第十位清零的掩码，取消注入组自动转换功能

/* ADC JDISCEN mask */	// ADC 注入通道间断模式使能位的屏蔽宏说明
#define CR1_JDISCEN_Set             ((uint32_t)0x00001000)	// 把控制寄存器一第十二位置一，开启注入组的间断转换模式
#define CR1_JDISCEN_Reset           ((uint32_t)0xFFFFEFFF)	// 把控制寄存器一第十二位清零的掩码，关闭注入组间断模式

/* ADC AWDCH mask */	// ADC 模拟看门狗通道选择位的屏蔽宏说明
#define CR1_AWDCH_Reset             ((uint32_t)0xFFFFFFE0)	// 清除控制寄存器一低五位即看门狗通道号的掩码，用于改选监控通道

/* ADC Analog watchdog enable mode mask */	// ADC 模拟看门狗工作模式的屏蔽宏说明
#define CR1_AWDMode_Reset           ((uint32_t)0xFF3FFDFF)	// 清除看门狗单通道与多通道模式相关位的掩码，改写前先归零

/* CR1 register Mask */	// 控制寄存器一的保留位掩码，写新配置前用它把要改的位全部清零
#define CR1_CLEAR_Mask              ((uint32_t)0xFFF0FEFF)	// 保留无关位并清掉扫描位与双模式位等可写位的掩码，供初始化使用

/* ADC ADON mask */	// ADC 转换使能位的屏蔽宏说明，这一位就是常说的开关位
#define CR2_ADON_Set                ((uint32_t)0x00000001)	// 把控制寄存器二第零位置一，给使能位写一以唤醒并启动模数转换器
#define CR2_ADON_Reset              ((uint32_t)0xFFFFFFFE)	// 把控制寄存器二第零位清零的掩码，关闭模数转换器使其进入掉电状态

/* ADC DMA mask */	// ADC 直接存储器访问请求使能位的屏蔽宏说明，写一即发出搬运请求
#define CR2_DMA_Set                 ((uint32_t)0x00000100)	// 把控制寄存器二第八位置一，允许转换完成后向直接存储器访问发请求
#define CR2_DMA_Reset               ((uint32_t)0xFFFFFEFF)	// 把控制寄存器二第八位清零的掩码，关闭模数转换器的搬运请求

/* ADC RSTCAL mask */	// ADC 校准寄存器复位位的屏蔽宏说明，写一即命令硬件开始清零
#define CR2_RSTCAL_Set              ((uint32_t)0x00000008)	// 把控制寄存器二第三位置一，命令模数转换器开始复位校准寄存器

/* ADC CAL mask */	// ADC 校准启动位的屏蔽宏说明，写一后由硬件自动完成校准
#define CR2_CAL_Set                 ((uint32_t)0x00000004)	// 把控制寄存器二第二位置一，命令模数转换器开始执行校准

/* ADC SWSTART mask */	// ADC 规则组软件启动转换位的屏蔽宏说明
#define CR2_SWSTART_Set             ((uint32_t)0x00400000)	// 把控制寄存器二第二十二位置一，用软件触发规则组开始一次转换

/* ADC EXTTRIG mask */	// ADC 规则组外部触发使能位的屏蔽宏说明
#define CR2_EXTTRIG_Set             ((uint32_t)0x00100000)	// 把控制寄存器二第二十位置一，允许用外部事件触发规则组转换
#define CR2_EXTTRIG_Reset           ((uint32_t)0xFFEFFFFF)	// 把控制寄存器二第二十位清零的掩码，禁止外部触发规则组

/* ADC Software start mask */	// 软件启动规则组转换的组合掩码说明，需两位同时操作
#define CR2_EXTTRIG_SWSTART_Set     ((uint32_t)0x00500000)	// 同时置外部触发使能与软件启动位，实现一次软件触发的规则转换
#define CR2_EXTTRIG_SWSTART_Reset   ((uint32_t)0xFFAFFFFF)	// 同时清零第二十与第二十二位的掩码，撤销规则组软件启动配置

/* ADC JEXTSEL mask */	// ADC 注入组外部触发源选择位的屏蔽宏说明
#define CR2_JEXTSEL_Reset           ((uint32_t)0xFFFF8FFF)	// 清除控制寄存器二第十二到十四位即注入组触发源的掩码，便于重选

/* ADC JEXTTRIG mask */	// ADC 注入组外部触发使能位的屏蔽宏说明
#define CR2_JEXTTRIG_Set            ((uint32_t)0x00008000)	// 把控制寄存器二第十五位置一，允许外部事件触发注入组转换
#define CR2_JEXTTRIG_Reset          ((uint32_t)0xFFFF7FFF)	// 把控制寄存器二第十五位清零的掩码，禁止外部触发注入组

/* ADC JSWSTART mask */	// ADC 注入组软件启动转换位的屏蔽宏说明
#define CR2_JSWSTART_Set            ((uint32_t)0x00200000)	// 把控制寄存器二第二十一位置一，用软件触发注入组开始一次转换

/* ADC injected software start mask */	// 注入组软件启动的组合掩码说明，外部触发位与启动位要一起写
#define CR2_JEXTTRIG_JSWSTART_Set   ((uint32_t)0x00208000)	// 同时置注入组外部触发使能与软件启动位，实现注入组软件启动
#define CR2_JEXTTRIG_JSWSTART_Reset ((uint32_t)0xFFDF7FFF)	// 同时清零第十五与第二十一位的掩码，撤销注入组软件启动配置

/* ADC TSPD mask */	// ADC 内部温度传感器与参考电压使能位的屏蔽宏说明
#define CR2_TSVREFE_Set             ((uint32_t)0x00800000)	// 把控制寄存器二第二十三位置一，给温度传感器和内部参考电压供电
#define CR2_TSVREFE_Reset           ((uint32_t)0xFF7FFFFF)	// 把控制寄存器二第二十三位清零的掩码，关闭温度传感器与参考电压

/* CR2 register Mask */	// 控制寄存器二的保留位掩码，改写前先清掉连续转换对齐与触发源等位
#define CR2_CLEAR_Mask              ((uint32_t)0xFFF1F7FD)	// 保留无关位并清掉连续转换位、对齐位与触发源字段的掩码

/* ADC SQx mask */	// ADC 规则组通道号字段的屏蔽宏说明，每个通道号占五位
#define SQR3_SQ_Set                 ((uint32_t)0x0000001F)	// 规则序列寄存器三里通道号字段占低五位的取值掩码
#define SQR2_SQ_Set                 ((uint32_t)0x0000001F)	// 规则序列寄存器二里每个通道号字段占低五位的取值掩码
#define SQR1_SQ_Set                 ((uint32_t)0x0000001F)	// 规则序列寄存器一里四个通道号字段各占低五位的取值掩码

/* SQR1 register Mask */	// 规则序列寄存器一中序列长度字段的掩码说明
#define SQR1_CLEAR_Mask             ((uint32_t)0xFF0FFFFF)	// 清除序列寄存器一第二十到二十三位即长度字段的掩码，重写前先归零

/* ADC JSQx mask */	// ADC 注入组通道号字段的屏蔽宏说明，每个通道号占低五位
#define JSQR_JSQ_Set                ((uint32_t)0x0000001F)	// 注入序列寄存器里每个通道号字段占低五位的取值掩码

/* ADC JL mask */	// ADC 注入组序列长度字段的屏蔽宏说明
#define JSQR_JL_Set                 ((uint32_t)0x00300000)	// 取出注入序列寄存器第二十与二十一位即注入序列长度的掩码
#define JSQR_JL_Reset               ((uint32_t)0xFFCFFFFF)	// 清除注入序列寄存器第二十与二十一位的掩码，用于改写注入长度

/* ADC SMPx mask */	// ADC 采样时间字段的屏蔽宏说明，每个通道占三位
#define SMPR1_SMP_Set               ((uint32_t)0x00000007)	// 采样时间寄存器一里每个通道的采样周期字段占低三位
#define SMPR2_SMP_Set               ((uint32_t)0x00000007)	// 采样时间寄存器二里每个通道的采样周期字段占低三位

/* ADC JDRx registers offset */	// ADC 注入组数据寄存器相对基准地址的偏移量说明
#define JDR_Offset                  ((uint8_t)0x28)	// 注入数据寄存器组相对基准地址偏移四十字节，读取注入结果时要加上

/* ADC1 DR register base address */	// ADC1 数据寄存器绝对地址的定义说明，供直接读取转换结果使用
#define DR_ADDRESS                  ((uint32_t)0x4001244C)	// 一号模数转换器数据寄存器的物理地址，转换结果可直接从这里搬走

/**  【译】私有宏定义分组到此收尾，下面关闭该分组的注释块
  * @}  【译】右花括号表示私有宏定义分组到此处结束
  */	// 分组注释块结束，所有位掩码宏定义完毕

/** @defgroup ADC_Private_Macros  【译】私有宏函数分组开始，本文件没有定义私有宏函数
  * @{  【译】用左花括号标记该分组内容从此处开始
  */	// 分组注释块结束，该组为空所以没有内容

/**  【译】私有宏函数分组到此结束，下面关闭该分组的注释块
  * @}  【译】右花括号表示私有宏函数分组到此处结束
  */	// 分组注释块结束，所有宏说明到此为止

/** @defgroup ADC_Private_Variables  【译】私有变量分组开始，本文件没有定义任何私有变量
  * @{  【译】用左花括号标记私有变量分组内容从此处开始
  */	// 分组注释块结束，该组为空所以直接跳过

/**  【译】私有变量分组的结束注释块开始，下面给该组收尾
  * @}  【译】右花括号表示私有变量分组到此处结束
  */	// 分组注释块结束，往下是私有函数声明分组

/** @defgroup ADC_Private_FunctionPrototypes  【译】私有函数声明分组开始，本文件没有额外的内部函数声明
  * @{  【译】用左花括号标记私有函数声明分组内容从此处开始
  */	// 分组注释块结束，该组为空没有具体内容

/**  【译】私有函数声明分组的结束注释块开始
  * @}  【译】右花括号表示私有函数声明分组到此处结束
  */	// 分组注释块结束，下面进入函数实现部分

/** @defgroup ADC_Private_Functions  【译】私有函数分组开始，下面全是实际被调用的函数实现
  * @{  【译】用左花括号标记私有函数分组内容从此处开始
  */	// 分组注释块结束，第一个函数的说明注释随后开始

/**  【译】函数说明注释开始，下面依次是功能、参数与返回值三段
  * @brief  Deinitializes the ADCx peripheral registers to their default reset values.  【译】功能：把模数转换器的寄存器恢复成复位后的默认值即反初始化
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数：ADCx 取 1、2 或 3，用来选择第一二三号模数转换器
  * @retval None  【译】返回值：没有返回值，调用成功只体现为寄存器被恢复
  */	// 函数说明注释结束，下面是真正的函数定义
void ADC_DeInit(ADC_TypeDef* ADCx)	// 反初始化函数定义，形参是要复位的模数转换器寄存器结构体指针
{
  /* Check the parameters */	// 进入函数先检查参数是否合法，防止传入非法外设指针
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 断言外设只能是三个模数转换器之一，不合法就停在断言里
  
  if (ADCx == ADC1)	// 判断用户传进来的是不是一号模数转换器
  {
    /* Enable ADC1 reset state */	// 先拉低复位控制中一号转换器的复位位，让它进入复位状态
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1, ENABLE);	// 给一号转换器加上 APB2 总线的复位信号，寄存器被强行清成默认值
    /* Release ADC1 from reset state */	// 再撤销复位信号，让一号转换器离开复位状态准备重新配置
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1, DISABLE);	// 撤销一号转换器的复位请求，此时寄存器保持刚复位后的默认值
  }
  else if (ADCx == ADC2)	// 否则判断传进来的是不是二号模数转换器
  {
    /* Enable ADC2 reset state */	// 先拉低复位控制中二号转换器的复位位，让它进入复位状态
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC2, ENABLE);	// 给二号转换器加上 APB2 总线的复位信号，清空它的寄存器配置
    /* Release ADC2 from reset state */	// 撤销二号转换器的复位请求，让二号转换器回到可配置状态
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC2, DISABLE);	// 撤销复位信号，二号转换器的反初始化完成
  }
  else	// 既不是一号也不是二号时，剩下的情况按三号处理
  {
    if (ADCx == ADC3)	// 再确认确实是三号模数转换器，避免误传其他外设名
    {
      /* Enable ADC3 reset state */	// 先拉低复位控制中三号转换器的复位位，让它进入复位状态
      RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC3, ENABLE);	// 给三号转换器加上 APB2 总线的复位信号，清空它的寄存器配置
      /* Release ADC3 from reset state */	// 撤销三号转换器的复位请求，让三号转换器恢复默认状态
      RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC3, DISABLE);	// 撤销复位信号，三号转换器的反初始化到此完成
    }
  }
}

/**  【译】函数说明注释开始，下面给出初始化函数的功能与参数
  * @brief  Initializes the ADCx peripheral according to the specified parameters  【译】功能：按照结构体里指定的参数初始化被选中的模数转换器
  *         in the ADC_InitStruct.  【译】这些参数全部来自用户填好的初始化结构体，函数负责写进寄存器
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数：ADCx 取 1、2 或 3，用于选定要初始化的模数转换器
  * @param  ADC_InitStruct: pointer to an ADC_InitTypeDef structure that contains  【译】参数：指向初始化结构体的指针，里面存放该外设的全部配置信息
  *         the configuration information for the specified ADC peripheral.  【译】结构体里的配置决定工作模式、触发源、数据对齐与通道数量
  * @retval None  【译】返回值：无返回值，配置结果直接体现在寄存器中
  */	// 函数说明注释结束，下面是初始化函数定义
void ADC_Init(ADC_TypeDef* ADCx, ADC_InitTypeDef* ADC_InitStruct)	// 初始化函数定义，两个形参分别选外设和提供配置结构体
{
  uint32_t tmpreg1 = 0;	// 定义三十二位临时变量存放读出的寄存器值，先清零保证初值确定
  uint8_t tmpreg2 = 0;	// 定义八位临时变量存放序列长度，位宽小便于配合移位操作
  /* Check the parameters */	// 逐项检查结构体成员的取值，防止配错模式或通道个数
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查外设指针只能是三个模数转换器之一
  assert_param(IS_ADC_MODE(ADC_InitStruct->ADC_Mode));	// 检查工作模式取值属于库中定义的那几种双转换器模式
  assert_param(IS_FUNCTIONAL_STATE(ADC_InitStruct->ADC_ScanConvMode));	// 检查扫描模式只能取使能或禁止两种状态
  assert_param(IS_FUNCTIONAL_STATE(ADC_InitStruct->ADC_ContinuousConvMode));	// 检查连续转换模式也只能取使能或禁止两种状态
  assert_param(IS_ADC_EXT_TRIG(ADC_InitStruct->ADC_ExternalTrigConv));	// 检查外部触发源取值落在允许的触发事件范围内
  assert_param(IS_ADC_DATA_ALIGN(ADC_InitStruct->ADC_DataAlign));	// 检查数据对齐方式只能取左对齐或右对齐
  assert_param(IS_ADC_REGULAR_LENGTH(ADC_InitStruct->ADC_NbrOfChannel));	// 检查规则通道个数在一到十六之间，否则序列长度写不进寄存器

  /*---------------------------- ADCx CR1 Configuration -----------------*/	// 以下开始配置控制寄存器一，思路是先读出原值再按位改写
  /* Get the ADCx CR1 value */	// 先把控制寄存器一的当前值读进临时变量，避免破坏其他位
  tmpreg1 = ADCx->CR1;	// 读出控制寄存器一的现有配置，后续在此基础上修改
  /* Clear DUALMOD and SCAN bits */	// 用掩码把双转换器模式位和扫描模式位先清零，便于重新赋值
  tmpreg1 &= CR1_CLEAR_Mask;	// 与运算只保留无关位，把要改的模式位与扫描位清成零
  /* Configure ADCx: Dual mode and scan conversion mode */	// 接着设置双转换器工作模式与扫描转换模式
  /* Set DUALMOD bits according to ADC_Mode value */	// 按结构体中的模式值写模式多位字段，决定两个转换器如何配合
  /* Set SCAN bit according to ADC_ScanConvMode value */	// 按扫描模式取值写扫描位，使能后规则组会依次转换多个通道
  tmpreg1 |= (uint32_t)(ADC_InitStruct->ADC_Mode | ((uint32_t)ADC_InitStruct->ADC_ScanConvMode << 8));	// 把模式值与扫描位左移八位后的结果并入，模式占低位扫描占第八位
  /* Write to ADCx CR1 */	// 把拼好的临时值写回控制寄存器一，配置立即生效
  ADCx->CR1 = tmpreg1;	// 写回寄存器完成控制寄存器一的配置

  /*---------------------------- ADCx CR2 Configuration -----------------*/	// 以下开始配置控制寄存器二，涉及触发源、对齐方式与连续转换
  /* Get the ADCx CR2 value */	// 先把控制寄存器二的当前值读出，保留其他不相关位的设置
  tmpreg1 = ADCx->CR2;	// 读出控制寄存器二的原值到临时变量
  /* Clear CONT, ALIGN and EXTSEL bits */	// 用掩码清掉连续转换位、数据对齐位和外部触发选择字段
  tmpreg1 &= CR2_CLEAR_Mask;	// 与运算后这三处字段归零，准备写入新的触发与对齐配置
  /* Configure ADCx: external trigger event and continuous conversion mode */	// 接下来配置外部触发事件和连续转换模式
  /* Set ALIGN bit according to ADC_DataAlign value */	// 按数据对齐参数写对齐位，决定结果在十六位寄存器中靠左还是靠右
  /* Set EXTSEL bits according to ADC_ExternalTrigConv value */	// 按触发源参数写触发选择字段，选定由哪个事件启动规则组
  /* Set CONT bit according to ADC_ContinuousConvMode value */	// 按连续转换参数写连续位，使能后一次启动就不断循环转换
  tmpreg1 |= (uint32_t)(ADC_InitStruct->ADC_DataAlign | ADC_InitStruct->ADC_ExternalTrigConv |	// 把对齐方式和触发源直接并入，两者在寄存器中位于不同位段
            ((uint32_t)ADC_InitStruct->ADC_ContinuousConvMode << 1));	// 再把连续转换状态左移一位并入，正好落在连续位所在的第二位
  /* Write to ADCx CR2 */	// 把拼好的值写回控制寄存器二，触发与连续转换设置生效
  ADCx->CR2 = tmpreg1;	// 写回寄存器完成控制寄存器二的配置

  /*---------------------------- ADCx SQR1 Configuration -----------------*/	// 以下配置规则序列寄存器一，主要设置规则组要转换的通道个数
  /* Get the ADCx SQR1 value */	// 读出序列寄存器一的原值，保留已经排好的通道号
  tmpreg1 = ADCx->SQR1;	// 把序列寄存器一的内容读进临时变量
  /* Clear L bits */	// 用掩码清掉序列长度字段，长度要重新写入
  tmpreg1 &= SQR1_CLEAR_Mask;	// 与运算把第二十到二十三位的长度字段清零，为新长度腾出位置
  /* Configure ADCx: regular channel sequence length */	// 接着设置规则组一次要转换多少个通道，也就是序列长度
  /* Set L bits according to ADC_NbrOfChannel value */	// 按通道个数写长度字段，注意寄存器里存的是个数减一
  tmpreg2 |= (uint8_t) (ADC_InitStruct->ADC_NbrOfChannel - (uint8_t)1);	// 把通道数减一后存入八位变量，因为长度字段从零开始计数
  tmpreg1 |= (uint32_t)tmpreg2 << 20;	// 把长度值左移二十位，落到序列长度字段所在的位置
  /* Write to ADCx SQR1 */	// 把拼好的值写回序列寄存器一，规则组长度确定
  ADCx->SQR1 = tmpreg1;	// 写回序列寄存器一，规则组的通道个数到此配置完成
}

/**  【译】函数说明注释开始，介绍结构体默认值填充函数
  * @brief  Fills each ADC_InitStruct member with its default value.  【译】功能：把初始化结构体的每个成员填成默认值，用户只改需要的项
  * @param  ADC_InitStruct : pointer to an ADC_InitTypeDef structure which will be initialized.  【译】参数：指向待初始化结构体的指针，函数会往它的成员里写默认值
  * @retval None  【译】返回值：无返回值，只修改传入的结构体内容
  */	// 函数说明注释结束，下面是函数定义
void ADC_StructInit(ADC_InitTypeDef* ADC_InitStruct)	// 默认值填充函数，只传结构体指针，完全不碰任何寄存器
{
  /* Reset ADC init structure parameters values */	// 先把结构体各成员恢复成库中约定的默认配置
  /* Initialize the ADC_Mode member */	// 初始化工作模式成员，默认用独立模式只用一个转换器
  ADC_InitStruct->ADC_Mode = ADC_Mode_Independent;	// 默认取独立模式，两个转换器各自独立工作互不干扰
  /* initialize the ADC_ScanConvMode member */	// 初始化扫描转换模式成员，该成员决定是否连续转换多个通道
  ADC_InitStruct->ADC_ScanConvMode = DISABLE;	// 默认禁止扫描，一次触发只转换序列里的第一个通道
  /* Initialize the ADC_ContinuousConvMode member */	// 初始化连续转换模式成员，该成员决定一次启动后是否反复转换
  ADC_InitStruct->ADC_ContinuousConvMode = DISABLE;	// 默认禁止连续转换，转换一次就停下等待下次触发
  /* Initialize the ADC_ExternalTrigConv member */	// 初始化外部触发源成员，它决定用哪个事件来启动规则组转换
  ADC_InitStruct->ADC_ExternalTrigConv = ADC_ExternalTrigConv_T1_CC1;	// 默认用定时器一的捕获比较一事件作为规则组触发源
  /* Initialize the ADC_DataAlign member */	// 初始化数据对齐方式成员，它决定结果在寄存器里靠左还是靠右
  ADC_InitStruct->ADC_DataAlign = ADC_DataAlign_Right;	// 默认结果右对齐，十二位数据位于寄存器低十二位便于直接读取
  /* Initialize the ADC_NbrOfChannel member */	// 初始化规则通道个数成员，它决定一次扫描要转换几个通道
  ADC_InitStruct->ADC_NbrOfChannel = 1;	// 默认只转换一个通道，写入寄存器时长度字段为个数减一即零
}

/**  【译】函数说明注释开始，介绍转换器开关函数
  * @brief  Enables or disables the specified ADC peripheral.  【译】功能：打开或关闭指定的模数转换器，写的是转换使能位
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数：ADCx 取 1、2 或 3，用于选定要打开或关闭的外设
  * @param  NewState: new state of the ADCx peripheral.  【译】参数：新的状态，即要把该外设打开还是关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】这个参数只能取使能或禁止两个宏之一
  * @retval None  【译】返回值：无返回值，开关结果只体现在控制寄存器那一位
  */	// 函数说明注释结束，下面是开关函数定义
void ADC_Cmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 开关函数定义，两个形参分别是外设指针和目标状态
{
  /* Check the parameters */	// 先检查外设指针和目标状态的取值是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 断言外设只能是三个模数转换器之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 断言状态只能是使能或禁止，其他取值一律视为错误
  if (NewState != DISABLE)	// 状态不是禁止就说明要打开，进入使能分支
  {
    /* Set the ADON bit to wake up the ADC from power down mode */	// 置位使能位，把转换器从上电掉电状态唤醒并允许开始转换
    ADCx->CR2 |= CR2_ADON_Set;	// 用或运算只把第零位写一，不影响控制寄存器二的其他位
  }
  else	// 否则说明要关闭转换器，进入清除使能位的分支
  {
    /* Disable the selected ADC peripheral */	// 清除使能位让选中的转换器退出工作进入掉电状态
    ADCx->CR2 &= CR2_ADON_Reset;	// 与运算把第零位清零，其他位保持不变以保住已有配置
  }
}

/**  【译】函数说明注释开始，介绍 DMA 请求开关函数
  * @brief  Enables or disables the specified ADC DMA request.  【译】功能：打开或关闭模数转换器的搬运请求，让结果自动送走
  * @param  ADCx: where x can be 1 or 3 to select the ADC peripheral.  【译】参数：ADCx 只能取 1 或 3，因为二号转换器不支持搬运
  *   Note: ADC2 hasn't a DMA capability.  【译】注意：二号模数转换器没有直接存储器访问能力，不能发请求
  * @param  NewState: new state of the selected ADC DMA transfer.  【译】参数：搬运请求的新状态，即打开还是关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】这个参数只能取使能或禁止两个宏之一
  * @retval None  【译】返回值：无返回值，只改动控制寄存器里的搬运请求位
  */	// 函数说明注释结束，下面是搬运请求开关函数定义
void ADC_DMACmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 搬运请求开关函数定义，形参为外设指针和目标状态
{
  /* Check the parameters */	// 先做参数合法性检查，避免给二号转换器配搬运请求
  assert_param(IS_ADC_DMA_PERIPH(ADCx));	// 断言外设只允许一号或三号，二号不在此范围内
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 断言状态只能是使能或禁止，两个取值以外的值都不接受
  if (NewState != DISABLE)	// 目标状态不是禁止就进入使能分支
  {
    /* Enable the selected ADC DMA request */	// 置位控制寄存器二的搬运请求位，转换结束就发出请求
    ADCx->CR2 |= CR2_DMA_Set;	// 用或运算置第八位，不影响触发源等其他配置
  }
  else	// 否则进入关闭分支，把搬运请求位清零停止发请求
  {
    /* Disable the selected ADC DMA request */	// 清除搬运请求位停止发请求，转换结果不再自动送走
    ADCx->CR2 &= CR2_DMA_Reset;	// 与运算把第八位清零，其余位保持原样
  }
}

/**  【译】函数说明注释开始，介绍中断配置函数
  * @brief  Enables or disables the specified ADC interrupts.  【译】功能：打开或关闭模数转换器的中断源，可选转换结束或看门狗等
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数：ADCx 取 1、2 或 3，用于选定要配置中断的外设
  * @param  ADC_IT: specifies the ADC interrupt sources to be enabled or disabled.  【译】参数：指定要打开或关闭的中断源，可按位组合多个来源
  *   This parameter can be any combination of the following values:  【译】这个参数可以是下面几个取值按位或起来的任意组合
  *     @arg ADC_IT_EOC: End of conversion interrupt mask  【译】取值一：规则组转换结束中断的屏蔽位
  *     @arg ADC_IT_AWD: Analog watchdog interrupt mask  【译】取值二：模拟看门狗中断的屏蔽位，数值越界时产生中断
  *     @arg ADC_IT_JEOC: End of injected conversion interrupt mask  【译】取值三：注入组转换结束中断的屏蔽位
  * @param  NewState: new state of the specified ADC interrupts.  【译】参数：中断的新状态，即打开还是关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】这个参数只能取使能或禁止两个宏之一
  * @retval None  【译】返回值：无返回值，中断开关结果只写在寄存器位上
  */	// 函数说明注释结束，下面是中断配置函数定义
void ADC_ITConfig(ADC_TypeDef* ADCx, uint16_t ADC_IT, FunctionalState NewState)	// 中断配置函数定义，形参为外设指针、中断源掩码与目标状态
{
  uint8_t itmask = 0;	// 定义八位变量暂存中断源掩码，配合控制寄存器一的低八位
  /* Check the parameters */	// 先检查三个参数是否都在允许范围内
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 断言外设只能是三个模数转换器之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 断言状态只能是使能或禁止，否则写中断位没有任何意义
  assert_param(IS_ADC_IT(ADC_IT));	// 断言中断源掩码只由库中定义的那几位组成
  /* Get the ADC IT index */	// 把中断源掩码取出来备用，它本身就是寄存器里对应位的值
  itmask = (uint8_t)ADC_IT;	// 强转成八位，因为中断使能位都集中在寄存器一的低八位
  if (NewState != DISABLE)	// 状态不是禁止就进入打开中断的分支
  {
    /* Enable the selected ADC interrupts */	// 把选中的中断位写一，转换结束等事件就会触发中断
    ADCx->CR1 |= itmask;	// 用或运算置位，可同时打开多个中断源而不影响其他位
  }
  else	// 否则进入关闭中断的分支，准备把对应的中断位清零
  {
    /* Disable the selected ADC interrupts */	// 把选中的中断位清零，对应的中断就不会再产生
    ADCx->CR1 &= (~(uint32_t)itmask);	// 先取反再与运算，只清掉选中的那几位其他位保持不变
  }
}

/**  【译】函数说明注释开始，介绍校准寄存器复位函数
  * @brief  Resets the selected ADC calibration registers.  【译】功能：把选中的转换器校准寄存器复位，为重新校准做准备
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数：ADCx 取 1、2 或 3，用于选定要复位校准的外设
  * @retval None  【译】返回值：无返回值，只需发出复位命令
  */	// 函数说明注释结束，下面是函数定义
void ADC_ResetCalibration(ADC_TypeDef* ADCx)	// 校准寄存器复位函数定义，只传外设指针不需要其他参数
{
  /* Check the parameters */	// 先断言外设指针合法，防止对空指针写寄存器
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 断言外设只能是三个模数转换器之一
  /* Resets the selected ADC calibration registers */	// 置位复位校准位，硬件开始把校准寄存器清成初始值
  ADCx->CR2 |= CR2_RSTCAL_Set;	// 用或运算置第三位启动复位校准，之后要等硬件自动清零
}

/**  【译】函数说明注释开始，介绍读取校准复位状态的函数
  * @brief  Gets the selected ADC reset calibration registers status.  【译】功能：读取校准寄存器复位是否完成的状态标志
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数：ADCx 取 1、2 或 3，用于选定要查询校准状态的外设
  * @retval The new state of ADC reset calibration registers (SET or RESET).  【译】返回值：校准复位标志的状态，置位表示正在清零表示已完成
  */
FlagStatus ADC_GetResetCalibrationStatus(ADC_TypeDef* ADCx)	// 读取校准复位状态的函数定义，返回枚举类型的状态值
{
  FlagStatus bitstatus = RESET;	// 先定义状态变量并默认设为清零，避免未初始化就返回
  /* Check the parameters */	// 先检查外设指针是否合法，防止用空指针去读寄存器
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 断言外设只能是三个模数转换器之一
  /* Check the status of RSTCAL bit */	// 读控制寄存器二判断复位校准位当前是零还是一
  if ((ADCx->CR2 & CR2_RSTCAL_Set) != (uint32_t)RESET)	// 用掩码取出第三位，不为零说明硬件还没完成校准寄存器复位
  {
    /* RSTCAL bit is set */	// 这一位仍是置位状态，说明复位校准过程仍在进行中
    bitstatus = SET;	// 把局部状态变量赋为置位，表示被检查的标志位目前处于已置位状态
  }
  else	// 否则进入相反分支，说明被检查的标志位当前没有被置位
  {
    /* RSTCAL bit is reset */	// 原注释：复位校准标志位已被清零，表示校准动作还没有完成
    bitstatus = RESET;	// 把局部状态变量赋为复位，表示该标志位当前为清零状态
  }
  /* Return the RSTCAL bit status */	// 原注释：把刚才读到的复位校准标志位状态返回给调用者
  return  bitstatus;	// 返回状态变量，调用者据此判断校准是否已经结束
}

/**
  * @brief  Starts the selected ADC calibration process.  【译】@brief 启动所选 ADC 的校准过程，用来消除内部电容带来的固定误差
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3 分别代表三个模数转换器
  * @retval None  【译】@retval 无返回值，调用后不产生任何返回结果，只改动寄存器
  */
void ADC_StartCalibration(ADC_TypeDef* ADCx)	// 函数定义：启动校准，形参为 ADC 外设结构体指针，指向要操作的模数转换器
{
  /* Check the parameters */	// 原注释：下面开始检查传入参数的合法性，防止把错误数值写进寄存器
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用 assert_param 参数合法性检查，确认指针确实是 ADC1 至 ADC3 之一
  /* Enable the selected ADC calibration process */	// 原注释：使能所选 ADC 的校准过程，让芯片内部开始自校准
  ADCx->CR2 |= CR2_CAL_Set;	// 向控制寄存器二按位或上校准启动位，写一即开始校准，完成后硬件自动清零
}

/**
  * @brief  Gets the selected ADC calibration status.  【译】@brief 读取所选 ADC 的校准状态，判断校准动作是否仍在进行中
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 只能取 1、2 或 3，分别对应三路模数转换器
  * @retval The new state of ADC calibration (SET or RESET).  【译】@retval 返回校准标志的新状态，置位表示正在校准，复位表示已结束
  */
FlagStatus ADC_GetCalibrationStatus(ADC_TypeDef* ADCx)	// 函数定义：获取校准状态，形参为 ADC 结构体指针，返回标志状态枚举值
{
  FlagStatus bitstatus = RESET;	// 定义局部标志变量并先清零，避免读到未初始化的随机值造成误判
  /* Check the parameters */	// 原注释：检查传入的 ADC 指针是否属于合法外设，不合法则断言报错
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用 assert_param 参数合法性检查，确认形参是 ADC1 至 ADC3 中的某一个
  /* Check the status of CAL bit */	// 原注释：读取控制寄存器二里的校准位，查看校准是否还在进行
  if ((ADCx->CR2 & CR2_CAL_Set) != (uint32_t)RESET)	// 把寄存器与控制位做按位与，结果非零说明校准位仍为一，即正在校准
  {
    /* CAL bit is set: calibration on going */	// 原注释：校准位为一，说明芯片内部自校准正在进行，需要继续等待
    bitstatus = SET;	// 把状态变量置为置位，向调用者表示校准仍在进行中
  }
  else	// 否则进入另一分支，说明校准位当前为零，校准尚未开始
  {
    /* CAL bit is reset: end of calibration */	// 原注释：校准位被硬件清零，说明内部自校准已经完成可以正常转换
    bitstatus = RESET;	// 把状态变量置为复位，表示校准已经结束，可以开始采样
  }
  /* Return the CAL bit status */	// 原注释：把校准位的最终状态返回给调用者使用
  return  bitstatus;	// 返回状态值，等于置位表示还在校准，等于复位表示已完成
}

/**
  * @brief  Enables or disables the selected ADC software start conversion .  【译】@brief 使能或禁止所选 ADC 由软件启动转换，即用写寄存器的方式触发采样
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别代表三个模数转换器
  * @param  NewState: new state of the selected ADC software start conversion.  【译】@param NewState 指定软件启动转换的新状态，只能填使能或禁止两种取值
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数可填使能表示开启，或填禁止表示关闭，其他取值都不合法
  * @retval None  【译】@retval 无返回值，函数只修改控制寄存器，不返回任何数据
  */
void ADC_SoftwareStartConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：软件启动转换开关，形参为 ADC 指针和功能状态，用于触发采样
{
  /* Check the parameters */	// 原注释：检查两个传入参数是否合法，防止把错误取值写进寄存器
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针指向 ADC1 至 ADC3 之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查，确认状态值只能是使能或禁止两个取值
  if (NewState != DISABLE)	// 判断新状态是否为禁止，不是禁止就按使能处理，进入置位分支
  {
    /* Enable the selected ADC conversion on external event and start the selected  【译】原注释上半句：使能所选 ADC 在外部事件下启动转换的能力
       ADC conversion */	// 原注释下半句：并立刻由软件启动一次转换，真正开始采样
    ADCx->CR2 |= CR2_EXTTRIG_SWSTART_Set;	// 同时置位外部触发使能位和软件启动位，写一后启动位由硬件自动清掉
  }
  else	// 否则表示要禁止，进入清零分支，撤销软件启动功能
  {
    /* Disable the selected ADC conversion on external event and stop the selected  【译】原注释上半句：禁止所选 ADC 在外部事件下启动转换的能力
       ADC conversion */	// 原注释下半句：并停止由软件发起的转换，关闭这条触发通道
    ADCx->CR2 &= CR2_EXTTRIG_SWSTART_Reset;	// 与上取反掩码，把外部触发位和软件启动位一起清零，取消软件触发
  }
}

/**
  * @brief  Gets the selected ADC Software start conversion Status.  【译】@brief 读取软件启动转换标志的状态，用于判断转换是否已被触发
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别对应三个模数转换器
  * @retval The new state of ADC software start conversion (SET or RESET).  【译】@retval 返回软件启动标志的新状态，置位表示已启动，复位表示未启动
  */
FlagStatus ADC_GetSoftwareStartConvStatus(ADC_TypeDef* ADCx)	// 函数定义：查询软件启动标志，形参为 ADC 指针，返回标志状态枚举值
{
  FlagStatus bitstatus = RESET;	// 定义局部状态变量并初始化为复位，保证未命中时也有确定返回值
  /* Check the parameters */	// 原注释：检查 ADC 指针参数是否合法，非法时由断言直接报错
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认指针属于 ADC1 至 ADC3 这三个外设
  /* Check the status of SWSTART bit */	// 原注释：检查软件启动位的状态，看它当前是否还保持为一
  if ((ADCx->CR2 & CR2_SWSTART_Set) != (uint32_t)RESET)	// 用按位与取出软件启动位，结果非零说明该位为一，转换已被触发
  {
    /* SWSTART bit is set */	// 原注释：软件启动位为一，说明软件触发已经发出，转换正在进行
    bitstatus = SET;	// 把状态变量置为置位，向调用者表示软件启动标志有效
  }
  else	// 否则进入另一分支，说明软件启动位当前为零，没有触发
  {
    /* SWSTART bit is reset */	// 原注释：软件启动位为零，说明没有软件触发或已被硬件自动清零
    bitstatus = RESET;	// 把状态变量置为复位，表示当前没有待处理的软件启动请求
  }
  /* Return the SWSTART bit status */	// 原注释：把软件启动位的查询结果返回给调用者使用
  return  bitstatus;	// 返回状态值，置位说明刚触发过转换，复位说明没有触发
}

/**
  * @brief  Configures the discontinuous mode for the selected ADC regular  【译】@brief 配置所选 ADC 规则组通道的间断模式，即把通道分组分次转换
  *         group channel.  【译】注释续行：说明该配置针对规则组通道，不针对注入组通道
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别代表三个模数转换器
  * @param  Number: specifies the discontinuous mode regular channel  【译】@param Number 指定间断模式下每次触发要转换的规则通道个数
  *         count value. This number must be between 1 and 8.  【译】该数值必须取一到八之间的整数，超出范围会被断言拦住
  * @retval None  【译】@retval 无返回值，函数只修改控制寄存器一，不返回数据
  */
void ADC_DiscModeChannelCountConfig(ADC_TypeDef* ADCx, uint8_t Number)	// 函数定义：配置间断模式每次转换的通道数，形参为 ADC 指针和通道个数
{
  uint32_t tmpreg1 = 0;	// 定义三十二位临时变量保存寄存器原值，先清零避免脏数据参与运算
  uint32_t tmpreg2 = 0;	// 再定义一个临时变量存放移位后的掩码，让读改写过程分步进行
  /* Check the parameters */	// 原注释：检查 ADC 指针与通道个数两个参数是否都合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针指向 ADC1 至 ADC3 之一
  assert_param(IS_ADC_REGULAR_DISC_NUMBER(Number));	// 调用参数合法性检查，确认通道个数落在一到八的合法区间内
  /* Get the old register value */	// 原注释：先读出控制寄存器一的当前值，准备做读改写操作
  tmpreg1 = ADCx->CR1;	// 把控制寄存器一的值读进临时变量，避免直接改寄存器丢失其他位
  /* Clear the old discontinuous mode channel count */	// 原注释：清除旧的间断模式通道数位，为新数值腾出位置
  tmpreg1 &= CR1_DISCNUM_Reset;	// 与上取反掩码，把描述通道数的那三位全部清零，其他配置位保持不变
  /* Set the discontinuous mode channel count */	// 原注释：写入新的间断模式通道数，按硬件规定要减一后再写
  tmpreg2 = Number - 1;	// 硬件寄存器里存的是个数减一，所以先做减一运算再移位
  tmpreg1 |= tmpreg2 << 13;	// 把减一后的值左移十三位对准通道数位段，再按位或进临时变量
  /* Store the new register value */	// 原注释：把拼好的临时值写回寄存器，配置才真正生效
  ADCx->CR1 = tmpreg1;	// 把临时变量整体写回控制寄存器一，完成通道数的配置
}

/**
  * @brief  Enables or disables the discontinuous mode on regular group  【译】@brief 使能或禁止指定 ADC 规则组的间断转换模式
  *         channel for the specified ADC  【译】注释续行：说明该开关只作用于规则组通道，与注入组无关
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别对应三个模数转换器
  * @param  NewState: new state of the selected ADC discontinuous mode  【译】@param NewState 指定规则组通道间断模式的新状态，用来开关该功能
  *         on regular group channel.  【译】该参数可填使能表示打开间断模式，填禁止表示关闭该模式
  *         This parameter can be: ENABLE or DISABLE.  【译】本参数只接受使能与禁止两个取值，其他取值会被断言拒绝
  * @retval None  【译】@retval 无返回值，函数只改动控制寄存器一的开关位
  */
void ADC_DiscModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：间断模式总开关，形参为 ADC 指针和功能状态，控制分组转换
{
  /* Check the parameters */	// 原注释：检查 ADC 指针与状态参数是否都通过了合法性要求
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针是三个模数转换器之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查，确认状态参数只能为使能或禁止
  if (NewState != DISABLE)	// 判断参数不是禁止，就走进使能分支，准备置位间断模式开关
  {
    /* Enable the selected ADC regular discontinuous mode */	// 原注释：使能所选 ADC 规则组的间断模式，让通道分组依次转换
    ADCx->CR1 |= CR1_DISCEN_Set;	// 向控制寄存器一按位或上间断模式使能位，写一即打开该功能
  }
  else	// 否则进入禁止分支，把间断模式开关清零，恢复正常连续转换
  {
    /* Disable the selected ADC regular discontinuous mode */	// 原注释：禁止所选 ADC 规则组的间断模式，关闭分组转换行为
    ADCx->CR1 &= CR1_DISCEN_Reset;	// 与上取反掩码，只把间断模式使能位清零，其他配置位不受影响
  }
}

/**
  * @brief  Configures for the selected ADC regular channel its corresponding  【译】@brief 配置所选 ADC 规则通道在序列中的排序位置和采样时间
  *         rank in the sequencer and its sample time.  【译】注释续行：一句话概括本函数同时设置排序号与采样周期两个属性
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别代表三个模数转换器
  * @param  ADC_Channel: the ADC channel to configure.  【译】@param ADC_Channel 指定要配置的 ADC 通道编号，即接在哪个引脚上采样
  *   This parameter can be one of the following values:  【译】该参数只能从下面列出的通道编号里挑一个，不能填其他数值
  *     @arg ADC_Channel_0: ADC Channel0 selected  【译】@arg 选择通道零，对应 ADC 第零路模拟输入引脚，用于采样该路电压
  *     @arg ADC_Channel_1: ADC Channel1 selected  【译】@arg 选择通道一，对应 ADC 第一路模拟输入，采样前需把该引脚配成模拟输入
  *     @arg ADC_Channel_2: ADC Channel2 selected  【译】@arg 选择通道二，对应 ADC 第二路模拟输入，可接电位器等模拟信号源
  *     @arg ADC_Channel_3: ADC Channel3 selected  【译】@arg 选择通道三，对应 ADC 第三路模拟输入，内部会接到对应的外部引脚
  *     @arg ADC_Channel_4: ADC Channel4 selected  【译】@arg 选择通道四，对应 ADC 第四路模拟输入，常用来采集电池电压等信号
  *     @arg ADC_Channel_5: ADC Channel5 selected  【译】@arg 选择通道五，对应 ADC 第五路模拟输入，采集范围为零到参考电压
  *     @arg ADC_Channel_6: ADC Channel6 selected  【译】@arg 选择通道六，对应 ADC 第六路模拟输入，转换结果与输入电压成正比
  *     @arg ADC_Channel_7: ADC Channel7 selected  【译】@arg 选择通道七，对应 ADC 第七路模拟输入，配置时需保证引脚已设为模拟
  *     @arg ADC_Channel_8: ADC Channel8 selected  【译】@arg 选择通道八，对应 ADC 第八路模拟输入，编号虽高但仍用第二组采样寄存器
  *     @arg ADC_Channel_9: ADC Channel9 selected  【译】@arg 选择通道九，对应 ADC 第九路模拟输入，是第二组采样寄存器里的最后一路
  *     @arg ADC_Channel_10: ADC Channel10 selected  【译】@arg 选择通道十，对应 ADC 第十路模拟输入，改用第一组采样寄存器配置采样时间
  *     @arg ADC_Channel_11: ADC Channel11 selected  【译】@arg 选择通道十一，对应 ADC 第十一路模拟输入，采样时间位在第一组寄存器里
  *     @arg ADC_Channel_12: ADC Channel12 selected  【译】@arg 选择通道十二，对应 ADC 第十二路模拟输入，通常由内部温度传感器占用
  *     @arg ADC_Channel_13: ADC Channel13 selected  【译】@arg 选择通道十三，对应 ADC 第十三路模拟输入，多用于内部参考电压检测
  *     @arg ADC_Channel_14: ADC Channel14 selected  【译】@arg 选择通道十四，对应 ADC 第十四路模拟输入，这一路在芯片内部接参考源
  *     @arg ADC_Channel_15: ADC Channel15 selected  【译】@arg 选择通道十五，对应 ADC 第十五路模拟输入，可用于内部信号测量
  *     @arg ADC_Channel_16: ADC Channel16 selected  【译】@arg 选择通道十六，对应 ADC 第十六路模拟输入，通常接内部温度传感器
  *     @arg ADC_Channel_17: ADC Channel17 selected  【译】@arg 选择通道十七，对应 ADC 第十七路模拟输入，一般接内部参考电压源
  * @param  Rank: The rank in the regular group sequencer. This parameter must be between 1 to 16.  【译】@param Rank 指定该通道在规则组序列中的排序号，取值一到十六之间
  * @param  ADC_SampleTime: The sample time value to be set for the selected channel.  【译】@param ADC_SampleTime 指定该通道的采样时间，即采样开关闭合的时长
  *   This parameter can be one of the following values:  【译】该参数只能从下面列出的八个档位里选一个，档位越大越适合高阻信号
  *     @arg ADC_SampleTime_1Cycles5: Sample time equal to 1.5 cycles  【译】@arg 采样时间等于一点五个时钟周期，速度最快但只适合低阻信号源
  *     @arg ADC_SampleTime_7Cycles5: Sample time equal to 7.5 cycles  【译】@arg 采样时间等于七点五个时钟周期，适合输出阻抗中等的信号源
  *     @arg ADC_SampleTime_13Cycles5: Sample time equal to 13.5 cycles  【译】@arg 采样时间等于十三点五个周期，兼顾转换速度与采样精度
  *     @arg ADC_SampleTime_28Cycles5: Sample time equal to 28.5 cycles  【译】@arg 采样时间等于二十八点五个周期，适合阻抗稍高的模拟信号源
  *     @arg ADC_SampleTime_41Cycles5: Sample time equal to 41.5 cycles  【译】@arg 采样时间等于四十一点五个周期，采样更充分但转换耗时更长
  *     @arg ADC_SampleTime_55Cycles5: Sample time equal to 55.5 cycles  【译】@arg 采样时间等于五十五点五个周期，用于变化较慢或高阻抗的信号
  *     @arg ADC_SampleTime_71Cycles5: Sample time equal to 71.5 cycles  【译】@arg 采样时间等于七十一点五个周期，精度更高，适合弱信号采集
  *     @arg ADC_SampleTime_239Cycles5: Sample time equal to 239.5 cycles  【译】@arg 采样时间等于二百三十九点五个周期，最长档位，用于极高阻抗信号
  * @retval None  【译】@retval 无返回值，函数只改写采样时间寄存器与排序寄存器
  */
void ADC_RegularChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime)	// 函数定义：配置规则通道排序与采样时间，四个形参依次为外设、通道、序号、采样档
{
  uint32_t tmpreg1 = 0, tmpreg2 = 0;	// 定义两个三十二位临时变量，一个存寄存器原值，一个存算出的掩码
  /* Check the parameters */	// 原注释：依次检查四个传入参数是否都落在允许范围之内
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针是 ADC1 至 ADC3 之一
  assert_param(IS_ADC_CHANNEL(ADC_Channel));	// 调用参数合法性检查，确认通道编号在零到十七之间且真实存在
  assert_param(IS_ADC_REGULAR_RANK(Rank));	// 调用参数合法性检查，确认排序号落在一到十六的合法区间
  assert_param(IS_ADC_SAMPLE_TIME(ADC_SampleTime));	// 调用参数合法性检查，确认采样时间取值属于八个固定档位之一
  /* if ADC_Channel_10 ... ADC_Channel_17 is selected */	// 原注释：如果选中的是通道十到通道十七，就要改用另一组采样寄存器
  if (ADC_Channel > ADC_Channel_9)	// 通道号大于九说明属于高编号通道，采样时间位配置在第一组寄存器
  {
    /* Get the old register value */	// 原注释：先读出采样时间寄存器一的当前值，准备做读改写
    tmpreg1 = ADCx->SMPR1;	// 把采样时间寄存器一的值读入临时变量，保留其他通道的原有配置
    /* Calculate the mask to clear */	// 原注释：算出要清除的掩码，每个通道占三位，位置按通道号偏移
    tmpreg2 = SMPR1_SMP_Set << (3 * (ADC_Channel - 10));	// 每通道占三位，用通道号减十再乘三得到偏移，构造三位宽的掩码
    /* Clear the old channel sample time */	// 原注释：清除该通道原来的采样时间设置，避免新旧位相互叠加
    tmpreg1 &= ~tmpreg2;	// 把掩码取反后按位与，只清掉该通道的三位，其他位保持原状
    /* Calculate the mask to set */	// 原注释：算出要写入的掩码，把采样档位值移到位段上
    tmpreg2 = (uint32_t)ADC_SampleTime << (3 * (ADC_Channel - 10));	// 把采样时间档位值强制转换后左移到对应位段，形成待写入的数值
    /* Set the new channel sample time */	// 原注释：把新的采样时间写进该通道位段，采用按位或的方式合并
    tmpreg1 |= tmpreg2;	// 把新数值按位或进临时变量，该通道的三位被更新为新的档位
    /* Store the new register value */	// 原注释：把拼好的临时值写回采样时间寄存器一
    ADCx->SMPR1 = tmpreg1;	// 整体写回采样时间寄存器一，该通道的采样时间配置正式生效
  }
  else /* ADC_Channel include in ADC_Channel_[0..9] */	// 否则通道号在零到九之间，采样时间位配置在第二组寄存器里
  {
    /* Get the old register value */	// 原注释：读出采样时间寄存器二的当前值，准备修改低编号通道
    tmpreg1 = ADCx->SMPR2;	// 把采样时间寄存器二的值读入临时变量，保留其余通道的设置
    /* Calculate the mask to clear */	// 原注释：按通道号算出要清除的掩码，通道号直接乘三即可
    tmpreg2 = SMPR2_SMP_Set << (3 * ADC_Channel);	// 通道号从零开始，直接乘三得到位偏移，构造三位宽的掩码
    /* Clear the old channel sample time */	// 原注释：清除该通道原有的采样时间，防止新旧档位混在一起
    tmpreg1 &= ~tmpreg2;	// 用取反后的掩码按位与，清掉这三位而保留其他通道的配置
    /* Calculate the mask to set */	// 原注释：把新采样档位值移位到位段上，准备写入寄存器
    tmpreg2 = (uint32_t)ADC_SampleTime << (3 * ADC_Channel);	// 把采样时间档位左移到该通道对应的三位位置上
    /* Set the new channel sample time */	// 原注释：用按位或把新档位合并进临时变量
    tmpreg1 |= tmpreg2;	// 按位或写入新值，该通道的采样时间位段被更新
    /* Store the new register value */	// 原注释：把结果写回采样时间寄存器二，配置随即生效
    ADCx->SMPR2 = tmpreg1;	// 整体写回寄存器二，完成低编号通道采样时间的设置
  }
  /* For Rank 1 to 6 */	// 原注释：排序号一到六的通道，其编号位放在第三组排序寄存器里
  if (Rank < 7)	// 排序号小于七说明属于前六个位置，通道号要写进排序寄存器三
  {
    /* Get the old register value */	// 原注释：读出排序寄存器三的原值，准备修改其中的五位
    tmpreg1 = ADCx->SQR3;	// 把排序寄存器三读进临时变量，保留其他排序位置的通道号
    /* Calculate the mask to clear */	// 原注释：算出要清除的掩码，每个排序位置占五位
    tmpreg2 = SQR3_SQ_Set << (5 * (Rank - 1));	// 每个排序占五位，序号减一后乘五即得偏移量，构造五位掩码
    /* Clear the old SQx bits for the selected rank */	// 原注释：清除该排序位置上原来的通道号，为写入新通道腾位
    tmpreg1 &= ~tmpreg2;	// 把掩码取反后按位与，只清掉该排序对应的五位
    /* Calculate the mask to set */	// 原注释：把通道号移位到这个排序位置对应的五位段上
    tmpreg2 = (uint32_t)ADC_Channel << (5 * (Rank - 1));	// 通道号左移到目标位段，得到等待写入寄存器的数值
    /* Set the SQx bits for the selected rank */	// 原注释：把通道号按位或进临时变量，完成该排序的赋值
    tmpreg1 |= tmpreg2;	// 按位或合并，该排序位置现在记录的是新的通道号
    /* Store the new register value */	// 原注释：把拼好的值写回排序寄存器三
    ADCx->SQR3 = tmpreg1;	// 整体写回寄存器三，前六个排序位置的配置生效
  }
  /* For Rank 7 to 12 */	// 原注释：排序号七到十二的通道，其编号位写在第二组排序寄存器
  else if (Rank < 13)	// 排序号小于十三说明落在七到十二之间，改用排序寄存器二
  {
    /* Get the old register value */	// 原注释：读出排序寄存器二的原值，准备做读改写
    tmpreg1 = ADCx->SQR2;	// 把排序寄存器二的值读入临时变量，保留其他位置不变
    /* Calculate the mask to clear */	// 原注释：算出要清除的五位掩码，偏移按序号减七计算
    tmpreg2 = SQR2_SQ_Set << (5 * (Rank - 7));	// 序号减七再乘五得到本组内的位偏移，构造五位宽的掩码
    /* Clear the old SQx bits for the selected rank */	// 原注释：清除该排序位原来的通道号，避免新旧值叠加
    tmpreg1 &= ~tmpreg2;	// 取反后按位与，只清掉目标五位，其余排序保持原样
    /* Calculate the mask to set */	// 原注释：把新通道号左移到该排序对应的五位段上
    tmpreg2 = (uint32_t)ADC_Channel << (5 * (Rank - 7));	// 通道号移位后形成待写入数值，位段与本排序一一对应
    /* Set the SQx bits for the selected rank */	// 原注释：用按位或把通道号写进临时变量的对应位段
    tmpreg1 |= tmpreg2;	// 按位或合并后，该排序位置记录了新的通道编号
    /* Store the new register value */	// 原注释：把结果写回排序寄存器二，配置随即生效
    ADCx->SQR2 = tmpreg1;	// 整体写回寄存器二，完成中间六个排序位置的设置
  }
  /* For Rank 13 to 16 */	// 原注释：排序号十三到十六的通道，其编号位放在第一组排序寄存器
  else	// 剩下的情况就是十三到十六，走进最后一个分支来处理
  {
    /* Get the old register value */	// 原注释：读出排序寄存器一的原值，准备修改高序号位置
    tmpreg1 = ADCx->SQR1;	// 把排序寄存器一读入临时变量，保存其他位与序列长度的设置
    /* Calculate the mask to clear */	// 原注释：按序号减十三算出偏移，构造五位宽的清除掩码
    tmpreg2 = SQR1_SQ_Set << (5 * (Rank - 13));	// 序号减十三乘五得到组内偏移，得到该排序位置对应的掩码
    /* Clear the old SQx bits for the selected rank */	// 原注释：清除该排序位原有的通道号，为写入新值做准备
    tmpreg1 &= ~tmpreg2;	// 取反后按位与，只清除目标五位，序列长度等其他位不受影响
    /* Calculate the mask to set */	// 原注释：把通道号移位到该排序位置对应的位段上
    tmpreg2 = (uint32_t)ADC_Channel << (5 * (Rank - 13));	// 左移得到待写入数值，位段位置与本排序号一一对应
    /* Set the SQx bits for the selected rank */	// 原注释：把通道号按位或进临时变量，写入该排序位置
    tmpreg1 |= tmpreg2;	// 按位或合并，最后四个排序位置的通道号被更新
    /* Store the new register value */	// 原注释：把拼好的值写回排序寄存器一
    ADCx->SQR1 = tmpreg1;	// 整体写回寄存器一，高序号排序位置的配置生效
  }
}

/**
  * @brief  Enables or disables the ADCx conversion through external trigger.  【译】@brief 使能或禁止所选 ADC 通过外部触发信号来启动转换
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别代表三个模数转换器
  * @param  NewState: new state of the selected ADC external trigger start of conversion.  【译】@param NewState 指定外部触发启动转换功能的新状态，用来开关该功能
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能表示打开外部触发，或填禁止表示关闭外部触发
  * @retval None  【译】@retval 无返回值，函数只修改控制寄存器二里的触发使能位
  */
void ADC_ExternalTrigConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：外部触发转换开关，形参为 ADC 指针和功能状态
{
  /* Check the parameters */	// 原注释：检查指针与状态两个参数是否都合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针指向三个模数转换器之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查，确认状态参数只为使能或禁止
  if (NewState != DISABLE)	// 参数不是禁止就走进使能分支，准备置位外部触发使能位
  {
    /* Enable the selected ADC conversion on external event */	// 原注释：允许外部事件触发所选 ADC 开始转换
    ADCx->CR2 |= CR2_EXTTRIG_Set;	// 向控制寄存器二按位或上外部触发使能位，写一即允许外部信号启动
  }
  else	// 否则进入禁止分支，把外部触发使能位清零，只能用软件启动
  {
    /* Disable the selected ADC conversion on external event */	// 原注释：禁止外部事件触发所选 ADC 的转换动作
    ADCx->CR2 &= CR2_EXTTRIG_Reset;	// 与上取反掩码，只清外部触发使能位，其他控制位保持不变
  }
}

/**
  * @brief  Returns the last ADCx conversion result data for regular channel.  【译】@brief 返回所选 ADC 规则通道最近一次转换得到的数据结果
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别对应三个模数转换器
  * @retval The Data conversion value.  【译】@retval 返回转换结果数值，十二位精度时范围是零到四千零九十五
  */
uint16_t ADC_GetConversionValue(ADC_TypeDef* ADCx)	// 函数定义：读取规则通道转换结果，形参为 ADC 指针，返回十六位数据
{
  /* Check the parameters */	// 原注释：检查 ADC 指针参数是否合法，非法时由断言报错
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认指针是 ADC1 至 ADC3 之一
  /* Return the selected ADC conversion value */	// 原注释：读取数据寄存器里的转换结果并返回给调用者
  return (uint16_t) ADCx->DR;	// 把数据寄存器内容截断成十六位返回，只有低十二位是有效结果
}

/**
  * @brief  Returns the last ADC1 and ADC2 conversion result data in dual mode.  【译】@brief 在双重模式下返回 ADC1 与 ADC2 最近一次的联合转换结果
  * @retval The Data conversion value.  【译】@retval 返回三十二位数据，高低半字分别是两路 ADC 的转换结果
  */
uint32_t ADC_GetDualModeConversionValue(void)	// 函数定义：读取双重模式转换结果，没有形参，返回三十二位数据
{
  /* Return the dual mode conversion value */	// 原注释：从共用的数据寄存器地址读回双重模式的转换结果
  return (*(__IO uint32_t *) DR_ADDRESS);	// 把固定地址强制转换为易变三十二位指针再取值，读出两路合并数据
}

/**
  * @brief  Enables or disables the selected ADC automatic injected group  【译】@brief 使能或禁止规则组转换结束后自动启动注入组转换
  *         conversion after regular one.  【译】注释续行：该功能让注入组无需额外触发，跟随规则组自动执行
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别代表三个模数转换器
  * @param  NewState: new state of the selected ADC auto injected conversion  【译】@param NewState 指定规则组之后自动注入转换功能的新状态
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能填使能表示打开自动注入，或填禁止表示关闭
  * @retval None  【译】@retval 无返回值，函数只修改控制寄存器一的自动注入位
  */
void ADC_AutoInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：自动注入转换开关，形参为 ADC 指针和功能状态
{
  /* Check the parameters */	// 原注释：执行参数合法性检查，确认指针与状态都合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针属于三个模数转换器之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查，确认状态取值只能是使能或禁止
  if (NewState != DISABLE)	// 参数不是禁止就进入使能分支，准备置位自动注入使能位
  {
    /* Enable the selected ADC automatic injected group conversion */	// 原注释：使能规则组转换完成后自动接着转换注入组
    ADCx->CR1 |= CR1_JAUTO_Set;	// 向控制寄存器一按位或上自动注入使能位，写一即打开该功能
  }
  else	// 否则进入禁止分支，把自动注入位清零，注入组需另行触发
  {
    /* Disable the selected ADC automatic injected group conversion */	// 原注释：禁止规则组之后自动转换注入组的行为
    ADCx->CR1 &= CR1_JAUTO_Reset;	// 与上取反掩码，只把自动注入使能位清零，其他配置不变
  }
}

/**
  * @brief  Enables or disables the discontinuous mode for injected group  【译】@brief 使能或禁止指定 ADC 注入组通道的间断转换模式
  *         channel for the specified ADC  【译】注释续行：说明该开关只影响注入组，与规则组间断模式互相独立
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别对应三个模数转换器
  * @param  NewState: new state of the selected ADC discontinuous mode  【译】@param NewState 指定注入组间断模式的新状态，用来打开或关闭它
  *         on injected group channel.  【译】该参数可填使能表示允许注入组分组转换，填禁止表示连续转换
  *   This parameter can be: ENABLE or DISABLE.  【译】本参数只接受使能与禁止两个取值，其他数值会被断言拒绝
  * @retval None  【译】@retval 无返回值，函数只改动控制寄存器一的间断使能位
  */
void ADC_InjectedDiscModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：注入组间断模式开关，形参为 ADC 指针和功能状态
{
  /* Check the parameters */	// 原注释：检查 ADC 指针与状态参数是否都满足合法性要求
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 调用参数合法性检查，确认 ADC 指针指向合法外设
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 调用参数合法性检查，确认状态参数只为使能或禁止
  if (NewState != DISABLE)	// 参数不是禁止就走使能分支，准备置位注入组间断使能位
  {
    /* Enable the selected ADC injected discontinuous mode */	// 原注释：使能所选 ADC 注入组的间断模式，注入通道分组转换
    ADCx->CR1 |= CR1_JDISCEN_Set;	// 向控制寄存器一按位或上注入间断使能位，写一即打开该功能
  }
  else	// 否则进入禁止分支，把注入组间断使能位清零恢复连续转换
  {
    /* Disable the selected ADC injected discontinuous mode */	// 原注释：禁止所选 ADC 注入组的间断模式
    ADCx->CR1 &= CR1_JDISCEN_Reset;	// 与上取反掩码，只清注入间断使能位，规则组设置不受影响
  }
}

/**
  * @brief  Configures the ADCx external trigger for injected channels conversion.  【译】@brief 配置所选 ADC 注入通道转换所使用的外部触发源
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 选择 ADC 外设，x 取 1、2 或 3，分别代表三个模数转换器
  * @param  ADC_ExternalTrigInjecConv: specifies the ADC trigger to start injected conversion.  【译】@param ADC_ExternalTrigInjecConv 指定启动注入转换所用的触发源编号
  *   This parameter can be one of the following values:  【译】该参数只能从下面列出的触发源里挑一个，不同 ADC 支持的源并不相同
  *     @arg ADC_ExternalTrigInjecConv_T1_TRGO: Timer1 TRGO event selected (for ADC1, ADC2 and ADC3)  【译】@arg 选择定时器一的主输出触发事件，三个 ADC 都支持这个触发源
  *     @arg ADC_ExternalTrigInjecConv_T1_CC4: Timer1 capture compare4 selected (for ADC1, ADC2 and ADC3)  【译】@arg 选择定时器一的捕获比较四事件作为触发，三个 ADC 均可使用
  *     @arg ADC_ExternalTrigInjecConv_T2_TRGO: Timer2 TRGO event selected (for ADC1 and ADC2)  【译】@arg 选择定时器二的主输出触发事件，只有 ADC1 和 ADC2 支持
  *     @arg ADC_ExternalTrigInjecConv_T2_CC1: Timer2 capture compare1 selected (for ADC1 and ADC2)  【译】@arg 选择定时器二的捕获比较一事件作为触发，仅 ADC1 与 ADC2 可用
  *     @arg ADC_ExternalTrigInjecConv_T3_CC4: Timer3 capture compare4 selected (for ADC1 and ADC2)  【译】@arg 选择定时器三的捕获比较四事件作为触发，仅 ADC1 与 ADC2 可用
  *     @arg ADC_ExternalTrigInjecConv_T4_TRGO: Timer4 TRGO event selected (for ADC1 and ADC2)  【译】@arg 选择定时器四的主输出触发事件，仅 ADC1 与 ADC2 支持该源
  *     @arg ADC_ExternalTrigInjecConv_Ext_IT15_TIM8_CC4: External interrupt line 15 or Timer8  【译】@arg 选择外部中断线十五或定时器八的捕获比较四事件作为触发源
  *                                                       capture compare4 event selected (for ADC1 and ADC2)  【译】注释续行：该触发源仅在 ADC1 与 ADC2 上可用，ADC3 不支持
  *     @arg ADC_ExternalTrigInjecConv_T4_CC3: Timer4 capture compare3 selected (for ADC3 only)  【译】@arg 选择定时器四的捕获比较三事件作为触发，只有 ADC3 支持
  *     @arg ADC_ExternalTrigInjecConv_T8_CC2: Timer8 capture compare2 selected (for ADC3 only)  【译】@arg 选择定时器八的捕获比较二事件作为触发，只有 ADC3 能用
  *     @arg ADC_ExternalTrigInjecConv_T8_CC4: Timer8 capture compare4 selected (for ADC3 only)  【译】@arg 选择定时器八的捕获比较四事件作为触发，仅供 ADC3 使用
  *     @arg ADC_ExternalTrigInjecConv_T5_TRGO: Timer5 TRGO event selected (for ADC3 only)  【译】@arg 选择定时器五的主输出触发事件，该触发源专门供 ADC3 使用
  *     @arg ADC_ExternalTrigInjecConv_T5_CC4: Timer5 capture compare4 selected (for ADC3 only)  【译】@arg 选择定时器五的捕获比较四事件作为触发，仅 ADC3 可用
  *     @arg ADC_ExternalTrigInjecConv_None: Injected conversion started by software and not  【译】@arg 选择无外部触发，注入转换完全由软件写寄存器来启动
  *                                          by external trigger (for ADC1, ADC2 and ADC3)  【译】注释续行：该取值对 ADC1、ADC2 和 ADC3 三个外设都适用
  * @retval None  【译】@retval 无返回值，函数只改写控制寄存器二里的触发源选择位
  */
void ADC_ExternalTrigInjectedConvConfig(ADC_TypeDef* ADCx, uint32_t ADC_ExternalTrigInjecConv)	// 函数定义：配置注入组外部触发源，形参为 ADC 指针和触发源编号
{
  uint32_t tmpreg = 0;	// 定义32位临时变量并清零，用来暂存从寄存器读出的值再修改
  /* Check the parameters */	// 注释行，提示紧随其后的几行用于检查参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止把错误外设传进来
  assert_param(IS_ADC_EXT_INJEC_TRIG(ADC_ExternalTrigInjecConv));	// 检查注入组外部触发源的取值是否属于允许的触发事件集合
  /* Get the old register value */	// 注释行，提示下面一行要读取寄存器当前值
  tmpreg = ADCx->CR2;	// 先读出控制寄存器CR2的原值，避免直接赋值冲掉其他配置位
  /* Clear the old external event selection for injected group */	// 注释行，提示下面一行要清除注入组外部事件选择位
  tmpreg &= CR2_JEXTSEL_Reset;	// 用与运算把JEXTSEL位段清零，其余位保持不变
  /* Set the external event selection for injected group */	// 注释行，提示下面一行写入新的注入组触发源
  tmpreg |= ADC_ExternalTrigInjecConv;	// 用或运算把新触发源编码写进JEXTSEL位段，完成选择
  /* Store the new register value */	// 注释行，提示下面一行把修改结果写回寄存器
  ADCx->CR2 = tmpreg;	// 把改好的临时值整体写回CR2，注入组触发源设置生效
}

/**  【译】函数说明注释块开始，下面逐行翻译该函数的用途与参数
  * @brief  Enables or disables the ADCx injected channels conversion through  【译】@brief 翻译：使能或关闭注入组通道由外部触发来启动转换
  *         external trigger  【译】接上一行的说明：这个开关控制的是注入组的外部触发启动
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用来选择哪个 ADC 模数转换器
  * @param  NewState: new state of the selected ADC external trigger start of  【译】@param NewState 翻译：所选 ADC 外部触发启动注入转换的新状态
  *         injected conversion.  【译】接上一行：说明这个状态作用于注入组的转换启动控制
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，分别表示打开和关闭
  * @retval None  【译】@retval 翻译：没有返回值，函数只修改寄存器中的设置位
  */	// 函数说明注释块到此结束，下一行就是函数定义本体
void ADC_ExternalTrigInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：ADCx 选外设，NewState 选开或关，函数无返回值
{
  /* Check the parameters */	// 注释行，提示下面两行检查传入参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，避免访问不存在的寄存器
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查NewState只能是ENABLE或DISABLE这两种功能状态之一
  if (NewState != DISABLE)	// 判断调用者要求打开还是关闭，不等于DISABLE即表示打开
  {
    /* Enable the selected ADC external event selection for injected group */	// 注释行，说明下面一行要使能注入组的外部触发功能
    ADCx->CR2 |= CR2_JEXTTRIG_Set;	// 把CR2的JEXTTRIG位置一，允许外部事件触发注入组转换
  }
  else	// 否则进入关闭分支，说明调用者传入的是DISABLE
  {
    /* Disable the selected ADC external event selection for injected group */	// 注释行，说明下面一行要禁止注入组的外部触发功能
    ADCx->CR2 &= CR2_JEXTTRIG_Reset;	// 把CR2的JEXTTRIG位清零，外部事件不再触发注入组转换
  }
}

/**  【译】函数说明注释块开始，下面翻译软件启动注入转换的命令函数
  * @brief  Enables or disables the selected ADC start of the injected  【译】@brief 翻译：使能或关闭所选 ADC 中注入组通道的转换启动
  *         channels conversion.  【译】接上一行：这里说的是注入组通道转换的启动动作
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  NewState: new state of the selected ADC software start injected conversion.  【译】@param NewState 翻译：所选 ADC 软件启动注入转换的新状态
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，用来表示打开与关闭
  * @retval None  【译】@retval 翻译：没有返回值，函数只操作控制寄存器中的对应位
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_SoftwareStartInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState)	// 函数定义：ADCx 选外设，NewState 选开或关，无返回值
{
  /* Check the parameters */	// 注释行，提示接下来检查两个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，保证寄存器地址正确
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查NewState只能是ENABLE或DISABLE，避免把非法状态写进寄存器
  if (NewState != DISABLE)	// 判断是要启动注入转换还是停止，非DISABLE即启动
  {
    /* Enable the selected ADC conversion for injected group on external event and start the selected  【译】注释行：允许外部事件触发注入组，并启动注入转换
       ADC injected conversion */	// 接上一行：这两件事合起来由一个寄存器位完成
    ADCx->CR2 |= CR2_JEXTTRIG_JSWSTART_Set;	// 把JEXTTRIG与JSWSTART两位同时置一，立刻启动一次注入转换
  }
  else	// 否则进入停止分支，说明调用者要求停止注入转换
  {
    /* Disable the selected ADC conversion on external event for injected group and stop the selected  【译】注释行：关闭外部事件触发，并停止注入组转换
       ADC injected conversion */	// 接上一行：停止后需要重新触发才会再转换
    ADCx->CR2 &= CR2_JEXTTRIG_JSWSTART_Reset;	// 把JEXTTRIG与JSWSTART两位同时清零，停止注入组转换
  }
}

/**  【译】函数说明注释块开始，下面翻译查询软件启动注入转换状态的函数
  * @brief  Gets the selected ADC Software start injected conversion Status.  【译】@brief 翻译：获取所选 ADC 软件启动注入转换的状态标志
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @retval The new state of ADC software start injected conversion (SET or RESET).  【译】@retval 翻译：返回软件启动注入转换的新状态，SET 或 RESET
  */	// 函数说明注释块结束，下一行是函数定义
FlagStatus ADC_GetSoftwareStartInjectedConvCmdStatus(ADC_TypeDef* ADCx)	// 函数定义：只传外设指针，返回SET或RESET标志状态
{
  FlagStatus bitstatus = RESET;	// 先把返回值预设为RESET，后面按实际判断再改
  /* Check the parameters */	// 注释行，提示下面检查外设参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止把错误指针传进来
  /* Check the status of JSWSTART bit */	// 注释行，说明下面一行读取JSWSTART位判断状态
  if ((ADCx->CR2 & CR2_JSWSTART_Set) != (uint32_t)RESET)	// 用与运算取出JSWSTART位，非零说明该位处于置一状态
  {
    /* JSWSTART bit is set */	// 注释行，说明该位已置一因此应该返回SET
    bitstatus = SET;	// 把返回值改成SET，表示软件启动注入转换已置位
  }
  else	// 否则进入复位分支，说明该位没有置一
  {
    /* JSWSTART bit is reset */	// 注释行，说明该标志位此刻处于复位状态，没有置一
    bitstatus = RESET;	// 把返回值保持为RESET，表示该位没有置一
  }
  /* Return the JSWSTART bit status */	// 注释行，说明下面一行把结果返回给调用者
  return  bitstatus;	// 返回记录好的标志状态，SET表示已置位，RESET表示未置位
}

/**  【译】函数说明注释块开始，下面翻译注入通道配置函数
  * @brief  Configures for the selected ADC injected channel its corresponding  【译】@brief 翻译：为所选注入通道配置它在序列中的序号和采样时间
  *         rank in the sequencer and its sample time.  【译】接上一行：同时设置采样时间与注入序列里的位置
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  ADC_Channel: the ADC channel to configure.  【译】@param ADC_Channel 翻译：要配置采样时间与序号的那个 ADC 通道编号
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，即通道 0 到通道 17
  *     @arg ADC_Channel_0: ADC Channel0 selected  【译】@arg 翻译：选中 ADC 通道 0 作为注入组要采样的输入
  *     @arg ADC_Channel_1: ADC Channel1 selected  【译】@arg 翻译：选中 ADC 通道 1 作为注入组要采样的输入
  *     @arg ADC_Channel_2: ADC Channel2 selected  【译】@arg 翻译：选中 ADC 通道 2 作为注入组要采样的输入
  *     @arg ADC_Channel_3: ADC Channel3 selected  【译】@arg 翻译：选中 ADC 通道 3 作为注入组要采样的输入
  *     @arg ADC_Channel_4: ADC Channel4 selected  【译】@arg 翻译：选中 ADC 通道 4 作为注入组要采样的输入
  *     @arg ADC_Channel_5: ADC Channel5 selected  【译】@arg 翻译：选中 ADC 通道 5 作为注入组要采样的输入
  *     @arg ADC_Channel_6: ADC Channel6 selected  【译】@arg 翻译：选中 ADC 通道 6 作为注入组要采样的输入
  *     @arg ADC_Channel_7: ADC Channel7 selected  【译】@arg 翻译：选中 ADC 通道 7 作为注入组要采样的输入
  *     @arg ADC_Channel_8: ADC Channel8 selected  【译】@arg 翻译：选中 ADC 通道 8 作为注入组要采样的输入
  *     @arg ADC_Channel_9: ADC Channel9 selected  【译】@arg 翻译：选中 ADC 通道 9 作为注入组要采样的输入
  *     @arg ADC_Channel_10: ADC Channel10 selected  【译】@arg 翻译：选中 ADC 通道 10 作为注入组要采样的输入
  *     @arg ADC_Channel_11: ADC Channel11 selected  【译】@arg 翻译：选中 ADC 通道 11 作为注入组要采样的输入
  *     @arg ADC_Channel_12: ADC Channel12 selected  【译】@arg 翻译：选中 ADC 通道 12 作为注入组要采样的输入
  *     @arg ADC_Channel_13: ADC Channel13 selected  【译】@arg 翻译：选中 ADC 通道 13 作为注入组要采样的输入
  *     @arg ADC_Channel_14: ADC Channel14 selected  【译】@arg 翻译：选中 ADC 通道 14 作为注入组要采样的输入
  *     @arg ADC_Channel_15: ADC Channel15 selected  【译】@arg 翻译：选中 ADC 通道 15 作为注入组要采样的输入
  *     @arg ADC_Channel_16: ADC Channel16 selected  【译】@arg 翻译：选中 ADC 通道 16 作为注入组要采样的输入，内部温度传感器
  *     @arg ADC_Channel_17: ADC Channel17 selected  【译】@arg 翻译：选中 ADC 通道 17 作为注入组要采样的输入，内部参考电压
  * @param  Rank: The rank in the injected group sequencer. This parameter must be between 1 and 4.  【译】@param Rank 翻译：注入组序列中的序号，取值必须在 1 到 4 之间
  * @param  ADC_SampleTime: The sample time value to be set for the selected channel.  【译】@param ADC_SampleTime 翻译：为所选通道设置的采样时间值
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，数值越大采样越充分
  *     @arg ADC_SampleTime_1Cycles5: Sample time equal to 1.5 cycles  【译】@arg 翻译：采样时间等于 1.5 个 ADC 时钟周期，是最快的一档
  *     @arg ADC_SampleTime_7Cycles5: Sample time equal to 7.5 cycles  【译】@arg 翻译：采样时间等于 7.5 个 ADC 时钟周期，适合一般信号
  *     @arg ADC_SampleTime_13Cycles5: Sample time equal to 13.5 cycles  【译】@arg 翻译：采样时间等于 13.5 个 ADC 时钟周期，采样更充分
  *     @arg ADC_SampleTime_28Cycles5: Sample time equal to 28.5 cycles  【译】@arg 翻译：采样时间等于 28.5 个 ADC 时钟周期，适合较高阻抗
  *     @arg ADC_SampleTime_41Cycles5: Sample time equal to 41.5 cycles  【译】@arg 翻译：采样时间等于 41.5 个 ADC 时钟周期，抗干扰更好
  *     @arg ADC_SampleTime_55Cycles5: Sample time equal to 55.5 cycles  【译】@arg 翻译：采样时间等于 55.5 个 ADC 时钟周期，适合慢变信号
  *     @arg ADC_SampleTime_71Cycles5: Sample time equal to 71.5 cycles  【译】@arg 翻译：采样时间等于 71.5 个 ADC 时钟周期，采样非常充分
  *     @arg ADC_SampleTime_239Cycles5: Sample time equal to 239.5 cycles  【译】@arg 翻译：采样时间等于 239.5 个 ADC 时钟周期，是最慢的一档
  * @retval None  【译】@retval 翻译：没有返回值，函数只改写寄存器内容
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_InjectedChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime)	// 函数定义：传入外设、通道号、注入序号和采样时间四项
{
  uint32_t tmpreg1 = 0, tmpreg2 = 0, tmpreg3 = 0;	// 定义三个32位临时变量并清零，分别存放原值、掩码和新值
  /* Check the parameters */	// 注释行，提示接下来检查四个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止外设指针越界访问
  assert_param(IS_ADC_CHANNEL(ADC_Channel));	// 检查通道号是否在0到17的合法范围内
  assert_param(IS_ADC_INJECTED_RANK(Rank));	// 检查注入序号是否在1到4之间，超出就没有对应寄存器位
  assert_param(IS_ADC_SAMPLE_TIME(ADC_SampleTime));	// 检查采样时间编码是否为库中定义的八个档位之一
  /* if ADC_Channel_10 ... ADC_Channel_17 is selected */	// 注释行，说明下面按通道号是否大于9分两种寄存器处理
  if (ADC_Channel > ADC_Channel_9)	// 通道10到17的采样时间位在SMPR1里，所以先判断通道号
  {
    /* Get the old register value */
    tmpreg1 = ADCx->SMPR1;	// 读出采样时间寄存器SMPR1的原值，后面按位修改
    /* Calculate the mask to clear */
    tmpreg2 = SMPR1_SMP_Set << (3*(ADC_Channel - 10));	// 每个通道占3位，用通道号减10算出偏移，得到要清的掩码
    /* Clear the old channel sample time */
    tmpreg1 &= ~tmpreg2;	// 取反后与运算，只把该通道的3位采样时间清零
    /* Calculate the mask to set */
    tmpreg2 = (uint32_t)ADC_SampleTime << (3*(ADC_Channel - 10));	// 把采样时间编码左移到该通道对应的位段位置
    /* Set the new channel sample time */
    tmpreg1 |= tmpreg2;	// 用或运算把新采样时间写进去，其他通道保持不变
    /* Store the new register value */
    ADCx->SMPR1 = tmpreg1;	// 把改好的值写回SMPR1，通道10到17的采样时间生效
  }
  else /* ADC_Channel include in ADC_Channel_[0..9] */	// 否则说明是通道0到9，它们的采样时间位在SMPR2里
  {
    /* Get the old register value */
    tmpreg1 = ADCx->SMPR2;	// 读出采样时间寄存器SMPR2的原值，准备按位修改
    /* Calculate the mask to clear */
    tmpreg2 = SMPR2_SMP_Set << (3 * ADC_Channel);	// 通道0到9每个占3位，直接用通道号乘以3得到偏移
    /* Clear the old channel sample time */
    tmpreg1 &= ~tmpreg2;	// 取反后与运算，把该通道原来的3位采样时间清零
    /* Calculate the mask to set */
    tmpreg2 = (uint32_t)ADC_SampleTime << (3 * ADC_Channel);	// 把采样时间编码左移到该通道所在的位段位置
    /* Set the new channel sample time */
    tmpreg1 |= tmpreg2;	// 用或运算写入新的采样时间编码，其他通道不受影响
    /* Store the new register value */
    ADCx->SMPR2 = tmpreg1;	// 把改好的值写回SMPR2，通道0到9的采样时间生效
  }
  /* Rank configuration */	// 注释行，采样时间设置完了，下面配置注入序列的序号
  /* Get the old register value */	// 注释行，提示下面先读取注入序列寄存器原值
  tmpreg1 = ADCx->JSQR;	// 读出注入序列寄存器JSQR的原值，后面要改其中5位
  /* Get JL value: Number = JL+1 */	// 注释行，说明下面要取出JL字段，它记录序列长度减一
  tmpreg3 =  (tmpreg1 & JSQR_JL_Set)>> 20;	// 取出JL字段并右移20位，得到序列长度减一的值
  /* Calculate the mask to clear: ((Rank-1)+(4-JL-1)) */	// 注释行，说明下面算要清除的位掩码，序号从高位往低排
  tmpreg2 = JSQR_JSQ_Set << (5 * (uint8_t)((Rank + 3) - (tmpreg3 + 1)));	// 注入序列从高位开始排，用序号和长度算出该通道的位偏移
  /* Clear the old JSQx bits for the selected rank */
  tmpreg1 &= ~tmpreg2;	// 取反后与运算，把该序号对应的5位通道号清零
  /* Calculate the mask to set: ((Rank-1)+(4-JL-1)) */	// 注释行，说明下面算要写入的位掩码
  tmpreg2 = (uint32_t)ADC_Channel << (5 * (uint8_t)((Rank + 3) - (tmpreg3 + 1)));	// 把通道号左移到该序号的位段，准备写入
  /* Set the JSQx bits for the selected rank */
  tmpreg1 |= tmpreg2;	// 用或运算把通道号写进对应位段，完成该序号配置
  /* Store the new register value */
  ADCx->JSQR = tmpreg1;	// 把改好的值写回JSQR，注入通道的序号配置生效
}

/**  【译】函数说明注释块开始，下面翻译注入组序列长度配置函数
  * @brief  Configures the sequencer length for injected channels  【译】@brief 翻译：配置注入组的序列长度，即一次转换几个注入通道
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】接上一行：长度决定注入组会依次转换几个通道
  * @param  Length: The sequencer length.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  *   This parameter must be a number between 1 to 4.  【译】@param Length 翻译：注入组序列的长度值，表示一次转换几个通道
  * @retval None  【译】该参数必须是 1 到 4 之间的数字，不能超过四个注入通道
  */	// @retval 翻译：无返回值，只改注入序列寄存器
void ADC_InjectedSequencerLengthConfig(ADC_TypeDef* ADCx, uint8_t Length)	// 函数定义：传入外设指针和序列长度，无返回值
{
  uint32_t tmpreg1 = 0;	// 定义32位临时变量并清零，用来暂存寄存器原值
  uint32_t tmpreg2 = 0;	// 再定义一个临时变量，用来存放算好的长度编码
  /* Check the parameters */	// 注释行，提示下面检查两个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止访问到错误的外设
  assert_param(IS_ADC_INJECTED_LENGTH(Length));	// 检查序列长度是否在1到4之间，超出硬件不支持
  
  /* Get the old register value */	// 注释行，提示下面读取注入序列寄存器原值
  tmpreg1 = ADCx->JSQR;	// 读出JSQR寄存器原值，后面只改动其中的JL字段
  /* Clear the old injected sequnence lenght JL bits */	// 注释行，说明下面清除旧的序列长度位
  tmpreg1 &= JSQR_JL_Reset;	// 用与运算把JL位段清零，其他配置位保持不变
  /* Set the injected sequnence lenght JL bits */	// 注释行，说明下面写入新的序列长度
  tmpreg2 = Length - 1;	// 硬件中JL字段存的是长度减一，所以先减一
  tmpreg1 |= tmpreg2 << 20;	// 把长度编码左移20位，对齐到JL字段位置后写入
  /* Store the new register value */	// 注释行，提示下面把结果写回寄存器
  ADCx->JSQR = tmpreg1;	// 把改好的值写回JSQR，注入组序列长度生效
}

/**  【译】函数说明注释块开始，下面翻译注入通道偏移量设置函数
  * @brief  Set the injected channels conversion value offset  【译】@brief 翻译：设置注入通道转换结果要减去的偏移量
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  ADC_InjectedChannel: the ADC injected channel to set its offset.  【译】@param ADC_InjectedChannel 翻译：要给它设置偏移量的那个注入通道编号
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，即注入通道 1 到 4
  *     @arg ADC_InjectedChannel_1: Injected Channel1 selected  【译】@arg 翻译：选中注入通道 1 作为要设置偏移量的对象
  *     @arg ADC_InjectedChannel_2: Injected Channel2 selected  【译】@arg 翻译：选中注入通道 2 作为要设置偏移量的对象
  *     @arg ADC_InjectedChannel_3: Injected Channel3 selected  【译】@arg 翻译：选中注入通道 3 作为要设置偏移量的对象
  *     @arg ADC_InjectedChannel_4: Injected Channel4 selected  【译】@arg 翻译：选中注入通道 4 作为要设置偏移量的对象
  * @param  Offset: the offset value for the selected ADC injected channel  【译】@param Offset 翻译：为所选注入通道设置的偏移量数值
  *   This parameter must be a 12bit value.  【译】该参数必须是12位数值，因为转换结果也是12位
  * @retval None  【译】@retval 翻译：没有返回值，函数直接把数值写进目标寄存器
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_SetInjectedOffset(ADC_TypeDef* ADCx, uint8_t ADC_InjectedChannel, uint16_t Offset)	// 函数定义：传入外设、注入通道编号和12位偏移量
{
  __IO uint32_t tmp = 0;	// 定义32位临时变量，用来算目标寄存器的绝对地址
  
  /* Check the parameters */	// 注释行，提示下面检查三个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，保证算出的基地址正确
  assert_param(IS_ADC_INJECTED_CHANNEL(ADC_InjectedChannel));	// 检查注入通道编号是否在1到4之间，否则没有对应寄存器
  assert_param(IS_ADC_OFFSET(Offset));	// 检查偏移量是否超过12位能表示的范围
  
  tmp = (uint32_t)ADCx;	// 把外设基地址转成整数，作为地址计算的起点
  tmp += ADC_InjectedChannel;	// 加上通道偏移，得到该注入通道偏移寄存器的地址
  
  /* Set the selected injected channel data offset */	// 注释行，说明下面要往算出的地址写偏移量
  *(__IO uint32_t *) tmp = (uint32_t)Offset;	// 通过指针把偏移量写入该地址，注入通道偏移量生效
}

/**  【译】函数说明注释块开始，下面翻译读取注入通道结果的函数
  * @brief  Returns the ADC injected channel conversion result  【译】@brief 翻译：返回指定注入通道的转换结果数值
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  ADC_InjectedChannel: the converted ADC injected channel.  【译】@param ADC_InjectedChannel 翻译：要读取转换结果的那个注入通道编号
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，即注入通道 1 到 4
  *     @arg ADC_InjectedChannel_1: Injected Channel1 selected  【译】@arg 翻译：选中注入通道 1 作为要读取转换结果的对象
  *     @arg ADC_InjectedChannel_2: Injected Channel2 selected  【译】@arg 翻译：选中注入通道 2 作为要读取转换结果的对象
  *     @arg ADC_InjectedChannel_3: Injected Channel3 selected  【译】@arg 翻译：选中注入通道 3 作为要读取转换结果的对象
  *     @arg ADC_InjectedChannel_4: Injected Channel4 selected  【译】@arg 翻译：选中注入通道 4 作为要读取转换结果的对象
  * @retval The Data conversion value.  【译】@retval 翻译：返回该注入通道的数据转换结果，共12位
  */	// 函数说明注释块结束，下一行是函数定义
uint16_t ADC_GetInjectedConversionValue(ADC_TypeDef* ADCx, uint8_t ADC_InjectedChannel)	// 函数定义：传入外设和注入通道编号，返回16位转换结果
{
  __IO uint32_t tmp = 0;	// 定义32位临时变量，用来算数据寄存器的地址
  
  /* Check the parameters */	// 注释行，提示下面检查两个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，保证算出的基地址正确
  assert_param(IS_ADC_INJECTED_CHANNEL(ADC_InjectedChannel));	// 检查注入通道编号是否在1到4之间，否则没有对应寄存器

  tmp = (uint32_t)ADCx;	// 把外设基地址转成整数，作为地址计算的起点
  tmp += ADC_InjectedChannel + JDR_Offset;	// 加上数据寄存器偏移和通道偏移，得到结果寄存器地址
  
  /* Returns the selected injected channel conversion data value */	// 注释行，说明下面读取该地址并返回结果
  return (uint16_t) (*(__IO uint32_t*)  tmp);	// 通过指针读出数据并截成16位返回，转换结果是12位
}

/**  【译】函数说明注释块开始，下面翻译模拟看门狗开关函数
  * @brief  Enables or disables the analog watchdog on single/all regular  【译】@brief 翻译：使能或关闭单个或全部规则组与注入组的模拟看门狗
  *         or injected channels  【译】接上一行：可以只监视一个通道，也可以监视整组通道
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  ADC_AnalogWatchdog: the ADC analog watchdog configuration.  【译】@param ADC_AnalogWatchdog 翻译：模拟看门狗的配置模式，决定监视哪些通道
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，用来选择监视哪些通道
  *     @arg ADC_AnalogWatchdog_SingleRegEnable: Analog watchdog on a single regular channel  【译】@arg 翻译：模拟看门狗只监视一个规则组通道
  *     @arg ADC_AnalogWatchdog_SingleInjecEnable: Analog watchdog on a single injected channel  【译】@arg 翻译：模拟看门狗只监视一个注入组通道
  *     @arg ADC_AnalogWatchdog_SingleRegOrInjecEnable: Analog watchdog on a single regular or injected channel  【译】@arg 翻译：模拟看门狗监视一个规则组或注入组通道
  *     @arg ADC_AnalogWatchdog_AllRegEnable: Analog watchdog on  all regular channel  【译】@arg 翻译：模拟看门狗监视全部规则组通道
  *     @arg ADC_AnalogWatchdog_AllInjecEnable: Analog watchdog on  all injected channel  【译】@arg 翻译：模拟看门狗监视全部注入组通道
  *     @arg ADC_AnalogWatchdog_AllRegAllInjecEnable: Analog watchdog on all regular and injected channels  【译】@arg 翻译：模拟看门狗同时监视全部规则组与注入组通道
  *     @arg ADC_AnalogWatchdog_None: No channel guarded by the analog watchdog  【译】@arg 翻译：没有任何通道被模拟看门狗监视，等于关闭
  * @retval None  【译】@retval 翻译：没有返回值，函数只改写控制寄存器中的模式位
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_AnalogWatchdogCmd(ADC_TypeDef* ADCx, uint32_t ADC_AnalogWatchdog)	// 函数定义：传入外设指针和看门狗模式，无返回值
{
  uint32_t tmpreg = 0;	// 定义32位临时变量并清零，用来暂存控制寄存器原值
  /* Check the parameters */	// 注释行，提示下面检查两个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止把错误外设传进来
  assert_param(IS_ADC_ANALOG_WATCHDOG(ADC_AnalogWatchdog));	// 检查看门狗模式编码是否属于库中定义的七种之一
  /* Get the old register value */	// 注释行，提示下面读取控制寄存器原值
  tmpreg = ADCx->CR1;	// 读出CR1原值，后面只改与看门狗有关的三位
  /* Clear AWDEN, AWDENJ and AWDSGL bits */	// 注释行，说明下面清除三个看门狗使能位
  tmpreg &= CR1_AWDMode_Reset;	// 先用掩码把AWDEN与AWDENJ与AWDSGL三个使能位一起清零
  /* Set the analog watchdog enable mode */	// 注释行，说明下面写入新的看门狗模式
  tmpreg |= ADC_AnalogWatchdog;	// 用或运算写入模式编码，决定监视单通道还是整组
  /* Store the new register value */	// 注释行，提示下面把结果写回寄存器
  ADCx->CR1 = tmpreg;	// 把改好的值写回CR1，模拟看门狗设置生效
}

/**  【译】函数说明注释块开始，下面翻译看门狗阈值配置函数
  * @brief  Configures the high and low thresholds of the analog watchdog.  【译】@brief 翻译：配置模拟看门狗的高阈值和低阈值
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  HighThreshold: the ADC analog watchdog High threshold value.  【译】@param HighThreshold 翻译：模拟看门狗的高阈值，超过它就报警
  *   This parameter must be a 12bit value.  【译】该参数必须是12位数值，超过上阈值就会触发报警
  * @param  LowThreshold: the ADC analog watchdog Low threshold value.  【译】@param LowThreshold 翻译：模拟看门狗的低阈值，低于它也会报警
  *   This parameter must be a 12bit value.  【译】该参数也必须是12位数值，低于下阈值同样报警
  * @retval None  【译】@retval 翻译：无返回值，只写两个阈值寄存器
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_AnalogWatchdogThresholdsConfig(ADC_TypeDef* ADCx, uint16_t HighThreshold,	// 函数定义第一行：传入外设和两个阈值，参数分两行书写
                                        uint16_t LowThreshold)	// 函数定义的续行，写第二个阈值参数和右括号
{
  /* Check the parameters */	// 注释行，提示下面检查三个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止把错误外设传进来
  assert_param(IS_ADC_THRESHOLD(HighThreshold));	// 检查高阈值是否在12位允许的范围内
  assert_param(IS_ADC_THRESHOLD(LowThreshold));	// 检查低阈值是否在12位允许的范围内
  /* Set the ADCx high threshold */	// 注释行，说明下面一行把高阈值写进阈值寄存器
  ADCx->HTR = HighThreshold;	// 把高阈值直接写入HTR，比较由硬件自动完成
  /* Set the ADCx low threshold */	// 注释行，说明下面一行把低阈值写进阈值寄存器
  ADCx->LTR = LowThreshold;	// 把低阈值直接写入LTR，与高阈值一起构成报警区间
}

/**  【译】函数说明注释块开始，下面翻译看门狗监视单通道选择函数
  * @brief  Configures the analog watchdog guarded single channel  【译】@brief 翻译：配置模拟看门狗要监视的那一个通道
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  ADC_Channel: the ADC channel to configure for the analog watchdog.  【译】@param ADC_Channel 翻译：要交给模拟看门狗监视的那个 ADC 通道编号
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，即通道 0 到通道 17
  *     @arg ADC_Channel_0: ADC Channel0 selected  【译】@arg 翻译：选中 ADC 通道 0 作为看门狗要监视的输入
  *     @arg ADC_Channel_1: ADC Channel1 selected  【译】@arg 翻译：选中 ADC 通道 1 作为看门狗要监视的输入
  *     @arg ADC_Channel_2: ADC Channel2 selected  【译】@arg 翻译：选中 ADC 通道 2 作为看门狗要监视的输入
  *     @arg ADC_Channel_3: ADC Channel3 selected  【译】@arg 翻译：选中 ADC 通道 3 作为看门狗要监视的输入
  *     @arg ADC_Channel_4: ADC Channel4 selected  【译】@arg 翻译：选中 ADC 通道 4 作为看门狗要监视的输入
  *     @arg ADC_Channel_5: ADC Channel5 selected  【译】@arg 翻译：选中 ADC 通道 5 作为看门狗要监视的输入
  *     @arg ADC_Channel_6: ADC Channel6 selected  【译】@arg 翻译：选中 ADC 通道 6 作为看门狗要监视的输入
  *     @arg ADC_Channel_7: ADC Channel7 selected  【译】@arg 翻译：选中 ADC 通道 7 作为看门狗要监视的输入
  *     @arg ADC_Channel_8: ADC Channel8 selected  【译】@arg 翻译：选中 ADC 通道 8 作为看门狗要监视的输入
  *     @arg ADC_Channel_9: ADC Channel9 selected  【译】@arg 翻译：选中 ADC 通道 9 作为看门狗要监视的输入
  *     @arg ADC_Channel_10: ADC Channel10 selected  【译】@arg 翻译：选中 ADC 通道 10 作为看门狗要监视的输入
  *     @arg ADC_Channel_11: ADC Channel11 selected  【译】@arg 翻译：选中 ADC 通道 11 作为看门狗要监视的输入
  *     @arg ADC_Channel_12: ADC Channel12 selected  【译】@arg 翻译：选中 ADC 通道 12 作为看门狗要监视的输入
  *     @arg ADC_Channel_13: ADC Channel13 selected  【译】@arg 翻译：选中 ADC 通道 13 作为看门狗要监视的输入
  *     @arg ADC_Channel_14: ADC Channel14 selected  【译】@arg 翻译：选中 ADC 通道 14 作为看门狗要监视的输入
  *     @arg ADC_Channel_15: ADC Channel15 selected  【译】@arg 翻译：选中 ADC 通道 15 作为看门狗要监视的输入
  *     @arg ADC_Channel_16: ADC Channel16 selected  【译】@arg 翻译：选中 ADC 通道 16 作为看门狗要监视的输入，内部温度传感器
  *     @arg ADC_Channel_17: ADC Channel17 selected  【译】@arg 翻译：选中 ADC 通道 17 作为看门狗要监视的输入，内部参考电压
  * @retval None  【译】@retval 翻译：没有返回值，函数只修改控制寄存器中的通道选择位
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_AnalogWatchdogSingleChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel)	// 函数定义：传入外设指针和通道号，无返回值
{
  uint32_t tmpreg = 0;	// 定义32位临时变量并清零，用来暂存控制寄存器原值
  /* Check the parameters */	// 注释行，提示下面检查两个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止把错误外设传进来
  assert_param(IS_ADC_CHANNEL(ADC_Channel));	// 检查通道号是否在0到17的合法范围内
  /* Get the old register value */	// 注释行，提示下面读取控制寄存器原值
  tmpreg = ADCx->CR1;	// 读出CR1原值，准备修改其中的通道选择位
  /* Clear the Analog watchdog channel select bits */	// 注释行，说明下面清除看门狗通道选择位
  tmpreg &= CR1_AWDCH_Reset;	// 先用掩码把AWDCH位段清零，避免旧通道号残留下来
  /* Set the Analog watchdog channel */	// 注释行，说明下面写入要监视的通道号
  tmpreg |= ADC_Channel;	// 用或运算写入通道号，看门狗就监视这个通道
  /* Store the new register value */	// 注释行，提示下面把结果写回寄存器
  ADCx->CR1 = tmpreg;	// 把改好的值写回CR1，看门狗监视通道生效
}

/**  【译】函数说明注释块开始，下面翻译温度传感器与参考电压开关函数
  * @brief  Enables or disables the temperature sensor and Vrefint channel.  【译】@brief 翻译：使能或关闭内部温度传感器和参考电压通道
  * @param  NewState: new state of the temperature sensor.  【译】@param NewState 翻译：温度传感器和参考电压通道的新状态
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，用来表示打开与关闭
  * @retval None  【译】@retval 翻译：没有返回值，函数只修改控制寄存器中的开关位
  */	// 函数说明注释块结束，下一行是函数定义
void ADC_TempSensorVrefintCmd(FunctionalState NewState)	// 函数定义：只有一个状态参数，因为该功能只属于ADC1
{
  /* Check the parameters */	// 注释行，提示下面检查状态参数是否合法
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查NewState只能是ENABLE或DISABLE，避免把非法值写进寄存器
  if (NewState != DISABLE)	// 判断调用者要打开还是关闭，参数不是DISABLE就算打开
  {
    /* Enable the temperature sensor and Vrefint channel*/	// 注释行，说明下面打开温度传感器与参考电压通道
    ADC1->CR2 |= CR2_TSVREFE_Set;	// 把CR2的TSVREFE位置一，内部传感器通道才能被采样
  }
  else	// 否则进入关闭分支，说明调用者要求关闭
  {
    /* Disable the temperature sensor and Vrefint channel*/	// 注释行，说明下面关闭温度传感器与参考电压通道
    ADC1->CR2 &= CR2_TSVREFE_Reset;	// 把CR2的TSVREFE位清零，内部通道不再参与转换
  }
}

/**  【译】函数说明注释块开始，下面翻译ADC标志位查询函数
  * @brief  Checks whether the specified ADC flag is set or not.  【译】@brief 翻译：检查指定的 ADC 标志位是否已经置一
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】@param ADCx 翻译：x 取 1、2 或 3，用于选择哪一个 ADC 模数转换器外设
  * @param  ADC_FLAG: specifies the flag to check.  【译】@param ADC_FLAG 翻译：要检查的那个标志位编号，共五种可选
  *   This parameter can be one of the following values:  【译】该参数可以取下列值之一，共五种标志
  *     @arg ADC_FLAG_AWD: Analog watchdog flag  【译】@arg 翻译：模拟看门狗报警标志，可用它判断是否超阈值
  *     @arg ADC_FLAG_EOC: End of conversion flag  【译】@arg 翻译：规则组转换结束标志，置一说明可以读结果
  *     @arg ADC_FLAG_JEOC: End of injected group conversion flag  【译】@arg 翻译：注入组转换结束标志，置一说明注入结果就绪
  *     @arg ADC_FLAG_JSTRT: Start of injected group conversion flag  【译】@arg 翻译：注入组转换开始标志，置一说明注入组已启动
  *     @arg ADC_FLAG_STRT: Start of regular group conversion flag  【译】@arg 翻译：规则组转换开始标志，置一说明规则组已启动
  * @retval The new state of ADC_FLAG (SET or RESET).  【译】@retval 翻译：返回该标志位的新状态，取值是SET或RESET之一
  */	// 函数说明注释块结束，下一行是函数定义
FlagStatus ADC_GetFlagStatus(ADC_TypeDef* ADCx, uint8_t ADC_FLAG)	// 函数定义：传入外设指针和标志编号，返回标志状态
{
  FlagStatus bitstatus = RESET;	// 先把返回值预设为RESET，按实际判断再修改
  /* Check the parameters */	// 注释行，提示下面检查两个参数是否合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查ADCx只能是ADC1、ADC2或ADC3，防止把错误外设传进来
  assert_param(IS_ADC_GET_FLAG(ADC_FLAG));	// 检查标志编号是否在库定义的合法标志范围内
  /* Check the status of the specified ADC flag */	// 先检查指定的 ADC 标志位当前是否处于置位状态
  if ((ADCx->SR & ADC_FLAG) != (uint8_t)RESET)	// 把状态寄存器与标志掩码按位相与，结果非零说明该标志已置位
  {
    /* ADC_FLAG is set */	// 此处说明所查询的 ADC 标志位确实已被硬件置位
    bitstatus = SET;	// 返回值变量置为 SET，表示该标志处于有效置位状态
  }
  else	// 否则说明标志位未被置位，进入下面的复位分支处理
  {
    /* ADC_FLAG is reset */	// 此处说明所查询的 ADC 标志位仍处于复位状态
    bitstatus = RESET;	// 返回值变量置为 RESET，表示该标志尚未被置位
  }
  /* Return the ADC_FLAG status */	// 把判断得到的标志状态返回给调用者使用
  return  bitstatus;	// 返回 SET 或 RESET，上层据此决定是否处理该标志
}

/**  【译】下面是清除 ADC 标志位函数的说明注释块起始行
  * @brief  Clears the ADCx's pending flags.  【译】函数简介：清除指定 ADC 外设的挂起标志位
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数 ADCx：x 可取 1、2 或 3，用来选择第几个 ADC 外设，本参数必填
  * @param  ADC_FLAG: specifies the flag to clear.  【译】参数 ADC_FLAG：指定需要清除的标志位掩码，可多位组合
  *   This parameter can be any combination of the following values:  【译】该参数可取下列全部取值的任意按位组合，允许一次清多个标志
  *     @arg ADC_FLAG_AWD: Analog watchdog flag  【译】可选值 ADC_FLAG_AWD：模拟看门狗触发标志位，超阈值时置位
  *     @arg ADC_FLAG_EOC: End of conversion flag  【译】可选值 ADC_FLAG_EOC：规则组转换结束标志位，转换完成后置位
  *     @arg ADC_FLAG_JEOC: End of injected group conversion flag  【译】可选值 ADC_FLAG_JEOC：注入组转换结束标志位，注入组转换完置位
  *     @arg ADC_FLAG_JSTRT: Start of injected group conversion flag  【译】可选值 ADC_FLAG_JSTRT：注入组开始转换标志位，启动转换时置位
  *     @arg ADC_FLAG_STRT: Start of regular group conversion flag  【译】可选值 ADC_FLAG_STRT：规则组开始转换标志位，启动转换时置位
  * @retval None  【译】返回值：无，本函数只清除标志，不返回任何结果
  */	// 函数说明注释块到此结束，属于文档注释语法
void ADC_ClearFlag(ADC_TypeDef* ADCx, uint8_t ADC_FLAG)	// 函数定义：第一参数为 ADC 寄存器结构体指针，第二参数为要清掉的标志掩码
{
  /* Check the parameters */	// 先做参数合法性检查，参数非法时由断言立即报错
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查 ADCx 是否为 ADC1、ADC2 或 ADC3 之一，防止传错外设或空指针
  assert_param(IS_ADC_CLEAR_FLAG(ADC_FLAG));	// 检查标志掩码是否只包含允许清除的那些标志位
  /* Clear the selected ADC flags */	// 把选中的标志位对应的位写零，硬件据此清除该标志状态
  ADCx->SR = ~(uint32_t)ADC_FLAG;	// 状态寄存器写一无效，故先把掩码取反，只把目标位置零
}

/**  【译】下面是查询 ADC 中断状态的函数说明注释块起始行
  * @brief  Checks whether the specified ADC interrupt has occurred or not.  【译】函数简介：检查指定的 ADC 中断是否已经发生
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数 ADCx：x 可取 1、2 或 3，用来选择第几个 ADC 外设，通常填 ADC1
  * @param  ADC_IT: specifies the ADC interrupt source to check.  【译】参数 ADC_IT：指定要查询的中断源，编码里含标志位与使能位
  *   This parameter can be one of the following values:  【译】该参数只能取下列取值中的一个，不能多个同时使用
  *     @arg ADC_IT_EOC: End of conversion interrupt mask  【译】可选值 ADC_IT_EOC：规则组转换结束中断掩码，用于查该中断
  *     @arg ADC_IT_AWD: Analog watchdog interrupt mask  【译】可选值 ADC_IT_AWD：模拟看门狗中断掩码，越限时触发该中断
  *     @arg ADC_IT_JEOC: End of injected conversion interrupt mask  【译】可选值 ADC_IT_JEOC：注入组转换结束中断掩码，注入组完成触发
  * @retval The new state of ADC_IT (SET or RESET).  【译】返回值：该中断的新状态，SET 表示已发生，RESET 表示未发生
  */	// 函数说明注释块到此结束，下面开始真正的函数体
ITStatus ADC_GetITStatus(ADC_TypeDef* ADCx, uint16_t ADC_IT)	// 函数定义：返回中断状态，第一参数选 ADC，第二参数为中断源编码
{
  ITStatus bitstatus = RESET;	// 定义返回变量并先赋为 RESET，默认认为中断没有发生
  uint32_t itmask = 0, enablestatus = 0;	// 定义标志掩码与使能状态两个临时变量，并先把它们清零
  /* Check the parameters */	// 先做参数合法性检查，非法参数由断言当场报错
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查 ADCx 是否为 ADC1、ADC2 或 ADC3 之一，避免越界访问寄存器
  assert_param(IS_ADC_GET_IT(ADC_IT));	// 检查中断源编码是否属于本函数允许查询的范围
  /* Get the ADC IT index */	// 从十六位中断编码中提取代表状态寄存器标志位的那部分
  itmask = ADC_IT >> 8;	// 右移八位得到低八位标志掩码，高八位原本存放控制寄存器使能位
  /* Get the ADC_IT enable bit status */	// 再取出该中断在控制寄存器中对应使能位的当前状态
  enablestatus = (ADCx->CR1 & (uint8_t)ADC_IT) ;	// 把中断编码与控制寄存器相与，结果非零说明该中断已使能
  /* Check the status of the specified ADC interrupt */	// 标志已置位且中断已使能时，才算真正发生了一次中断
  if (((ADCx->SR & itmask) != (uint32_t)RESET) && enablestatus)	// 两个条件同时成立才进入置位分支，低八位掩码用于查状态寄存器
  {
    /* ADC_IT is set */	// 说明该中断既已使能又已触发，属于有效的已发生中断
    bitstatus = SET;	// 返回值置为 SET，告知调用者中断确实已经发生
  }
  else	// 否则说明中断条件不满足，可能标志未置位或中断被关闭
  {
    /* ADC_IT is reset */	// 此处说明该中断未发生，可能是标志未置位或使能位为零
    bitstatus = RESET;	// 返回值置为 RESET，告知调用者该中断没有发生
  }
  /* Return the ADC_IT status */	// 把最终判断得到的中断状态返回给上层代码使用
  return  bitstatus;	// 返回 SET 或 RESET，供中断服务函数决定是否进入处理
}

/**  【译】下面是清除 ADC 中断挂起位函数的说明注释块起始行
  * @brief  Clears the ADCx's interrupt pending bits.  【译】函数简介：清除指定 ADC 外设的中断挂起位
  * @param  ADCx: where x can be 1, 2 or 3 to select the ADC peripheral.  【译】参数 ADCx：x 可取 1、2 或 3，用来选择第几个 ADC 外设，不可为空
  * @param  ADC_IT: specifies the ADC interrupt pending bit to clear.  【译】参数 ADC_IT：指定要清除挂起状态的中断源编码
  *   This parameter can be any combination of the following values:  【译】该参数可取下列全部取值的任意按位组合，允许一次清多个中断
  *     @arg ADC_IT_EOC: End of conversion interrupt mask  【译】可选值 ADC_IT_EOC：规则组转换结束中断掩码，用于清除该中断
  *     @arg ADC_IT_AWD: Analog watchdog interrupt mask  【译】可选值 ADC_IT_AWD：模拟看门狗中断掩码，越限时被置起
  *     @arg ADC_IT_JEOC: End of injected conversion interrupt mask  【译】可选值 ADC_IT_JEOC：注入组转换结束中断掩码，注入组完成置起
  * @retval None  【译】返回值：无，本函数只清除挂起位，不返回任何结果
  */	// 函数说明注释块到此结束，下一行开始真正的函数体代码
void ADC_ClearITPendingBit(ADC_TypeDef* ADCx, uint16_t ADC_IT)	// 函数定义：清除中断挂起位，第一参数选 ADC，第二参数为中断源编码
{
  uint8_t itmask = 0;	// 定义八位掩码变量并清零，稍后用它存放真正的标志位
  /* Check the parameters */	// 先做参数合法性检查，保证传入的外设与中断源合法
  assert_param(IS_ADC_ALL_PERIPH(ADCx));	// 检查 ADCx 是否为 ADC1、ADC2 或 ADC3 之一，确保外设编号有效
  assert_param(IS_ADC_IT(ADC_IT));	// 检查中断源编码是否属于本函数允许清除的范围
  /* Get the ADC IT index */	// 从十六位中断编码中提取出低八位的标志位掩码
  itmask = (uint8_t)(ADC_IT >> 8);	// 右移八位后再强转为八位，只保留状态寄存器中的标志位
  /* Clear the selected ADC interrupt pending bits */	// 向状态寄存器目标位写零，从而清除对应的中断挂起标志
  ADCx->SR = ~(uint32_t)itmask;	// 掩码先取反再写入，其余位保持为一，避免误清其它标志
}

/**  【译】下面是本文件分组注释的结束标记起始行，仅作结构标记
  * @}  【译】标记上面这一组函数说明到此结束，属于分组注释语法
  */	// 分组注释块到此结束，编译器会忽略该标记不影响代码

/**  【译】又一层分组注释的起始标记行，只用于文档结构分组
  * @}  【译】标记再上一层分组说明到此结束，仍属分组注释语法
  */	// 该层分组注释块到此结束，对编译结果没有任何影响

/**  【译】最后一层分组注释的起始标记行，用于收尾文档结构
  * @}  【译】标记最外层分组说明到此结束，全部函数说明已收尾
  */	// 最外层分组注释块到此结束，代码部分已全部结束

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结束标记，声明版权属意法半导体公司且文件到此结束
