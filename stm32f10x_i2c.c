/**  【译】文件头注释块开始，双星号表示这是供文档工具提取的说明段落
  ******************************************************************************  【译】以下为文件头注释的装饰分隔线，仅用于排版美观，无程序含义
  * @file    stm32f10x_i2c.c  【译】声明源文件名 stm32f10x_i2c.c，本文件负责 I2C 驱动的全部函数实现
  * @author  MCD Application Team  【译】@author 标注作者为 ST 公司 MCD 应用团队，即官方固件库的编写者
  * @version V3.5.0  【译】@version 标注固件库版本号 V3.5.0，本工程用的正是这一版本
  * @date    11-March-2011  【译】@date 标注发布日期为 2011 年 3 月 11 日，便于追溯代码来源
  * @brief   This file provides all the I2C firmware functions.  【译】@brief 用一句话说明：本文件提供 I2C 外设的全部固件库函数
  ******************************************************************************  【译】文件头基本信息区到此结束，下面是装饰用的分隔线
  * @attention  【译】@attention 提醒使用者特别注意下面的法律与版权条款内容
  *  【译】该行只有一个注释星号，相当于空行，用来隔开前后段落
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】文件头注释的装饰分隔线，标志法律声明段落已经结束
  */	// 文件头注释块到此闭合，双星号开头的块必须用此符号收尾

/* Includes ------------------------------------------------------------------*/	// 包含头文件区开始，下面列出本文件依赖的外部声明
#include "stm32f10x_i2c.h"	// 引入 I2C 外设的头文件，取得寄存器结构体与各类宏定义
#include "stm32f10x_rcc.h"	// 引入 RCC 复位与时钟控制头文件，初始化时要读取总线频率


/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始，把本文件归入标准外设驱动大组便于查阅
  * @{  【译】分组起始标记，表示以下内容都归入上面这个文档分组
  */

/** @defgroup I2C  【译】新建一个名为 I2C 的文档分组，用于存放驱动模块说明
  * @brief I2C driver modules  【译】@brief 说明该分组存放的是 I2C 驱动模块的相关内容
  * @{  【译】分组起始标记，表示下面的说明归入 I2C 这个分组
  */	// 结束本段文档注释，与上面的分组说明块配对闭合

/** @defgroup I2C_Private_TypesDefinitions  【译】私有类型定义分组开始，这里本该放仅供本文件用的类型
  * @{  【译】分组起始标记，本分组内容归入私有类型定义之下
  */	// 注释块结束标记，说明私有类型定义区即将开始具体内容

/**  【译】文档注释块开始，用于给私有类型定义分组做收尾说明
  * @}  【译】分组结束标记，说明私有类型定义分组内没有任何实际定义
  */	// 注释块结束标记，与上方的文档注释起始行配对闭合

/** @defgroup I2C_Private_Defines  【译】私有宏定义分组开始，下面全是寄存器位操作要用的常量
  * @{  【译】分组起始标记，以下宏定义都归入私有宏定义分组
  */	// 结束分组注释块，下面开始逐条定义寄存器屏蔽字常量

/* I2C SPE mask */	// SPE 是使能位，这组宏用来置位或清零该位以开关外设
#define CR1_PE_Set              ((uint16_t)0x0001)	// 定义使能位置位掩码，最低位为 1，按位或即可打开外设
#define CR1_PE_Reset            ((uint16_t)0xFFFE)	// 定义使能位清零掩码，最低位为 0，按位与即可关闭外设

/* I2C START mask */	// START 是起始条件位，这组宏用于发出或清除起始信号
#define CR1_START_Set           ((uint16_t)0x0100)	// 定义起始位置位掩码，第 8 位为 1，置位后硬件发出起始条件
#define CR1_START_Reset         ((uint16_t)0xFEFF)	// 定义起始位清零掩码，第 8 位为 0，用于手动清除该位

/* I2C STOP mask */	// STOP 是停止条件位，这组宏用于发出或清除停止信号
#define CR1_STOP_Set            ((uint16_t)0x0200)	// 定义停止位置位掩码，第 9 位为 1，置位后硬件发出停止条件
#define CR1_STOP_Reset          ((uint16_t)0xFDFF)	// 定义停止位清零掩码，第 9 位为 0，按位与后该位被清掉

/* I2C ACK mask */	// ACK 是应答位，这组宏用于开启或关闭接收字节后的应答
#define CR1_ACK_Set             ((uint16_t)0x0400)	// 定义应答位置位掩码，第 10 位为 1，置位后收到字节会回应答
#define CR1_ACK_Reset           ((uint16_t)0xFBFF)	// 定义应答位清零掩码，第 10 位为 0，清零后收到字节不回应答

/* I2C ENGC mask */	// ENGC 是通用呼叫使能位，这组宏用于打开或关闭广播响应
#define CR1_ENGC_Set            ((uint16_t)0x0040)	// 定义通用呼叫使能掩码，第 6 位为 1，允许响应广播地址
#define CR1_ENGC_Reset          ((uint16_t)0xFFBF)	// 定义通用呼叫清零掩码，第 6 位为 0，用于关闭广播响应

/* I2C SWRST mask */	// SWRST 是软件复位位，这组宏用于复位整个 I2C 外设
#define CR1_SWRST_Set           ((uint16_t)0x8000)	// 定义软件复位掩码，最高位为 1，置位后外设寄存器全部复位
#define CR1_SWRST_Reset         ((uint16_t)0x7FFF)	// 定义软件复位清零掩码，最高位为 0，用于结束软件复位

/* I2C PEC mask */	// PEC 是校验值位，这组宏用于装载或清除数据包校验字节
#define CR1_PEC_Set             ((uint16_t)0x1000)	// 定义校验值置位掩码，第 12 位为 1，表示把校验字节送入寄存器
#define CR1_PEC_Reset           ((uint16_t)0xEFFF)	// 定义校验值清零掩码，第 12 位为 0，用于清除该标志

/* I2C ENPEC mask */	// ENPEC 是校验使能位，这组宏用于开关数据包校验功能
#define CR1_ENPEC_Set           ((uint16_t)0x0020)	// 定义校验使能掩码，第 5 位为 1，打开收发时的校验计算
#define CR1_ENPEC_Reset         ((uint16_t)0xFFDF)	// 定义校验使能清零掩码，第 5 位为 0，关闭校验计算功能

/* I2C ENARP mask */	// ENARP 是地址识别使能位，这组宏用于开关自动地址识别
#define CR1_ENARP_Set           ((uint16_t)0x0010)	// 定义地址识别使能掩码，第 4 位为 1，打开自动地址识别
#define CR1_ENARP_Reset         ((uint16_t)0xFFEF)	// 定义地址识别清零掩码，第 4 位为 0，关闭自动地址识别

/* I2C NOSTRETCH mask */	// NOSTRETCH 是禁止时钟延展位，这组宏用于开关时钟延展
#define CR1_NOSTRETCH_Set       ((uint16_t)0x0080)	// 定义禁止时钟延展掩码，第 7 位为 1，从机忙时不拉低时钟
#define CR1_NOSTRETCH_Reset     ((uint16_t)0xFF7F)	// 定义时钟延展清零掩码，第 7 位为 0，恢复忙时拉低时钟线

/* I2C registers Masks */	// 寄存器综合屏蔽字区，用于一次性保留某些控制位不变
#define CR1_CLEAR_Mask          ((uint16_t)0xFBF5)	// CR1 综合掩码，只清应答位和 SMBus 相关位，其余保持不变

/* I2C DMAEN mask */	// DMAEN 是直接存储器访问使能位，这组宏用于开关请求
#define CR2_DMAEN_Set           ((uint16_t)0x0800)	// 定义直接存储器访问使能掩码，第 11 位为 1，允许产生请求
#define CR2_DMAEN_Reset         ((uint16_t)0xF7FF)	// 定义直接存储器访问清零掩码，第 11 位为 0，停止产生请求

/* I2C LAST mask */	// LAST 是末次传输位，这组宏用于标记最后一次数据搬运
#define CR2_LAST_Set            ((uint16_t)0x1000)	// 定义末次传输掩码，第 12 位为 1，通知硬件本次是最后一字节
#define CR2_LAST_Reset          ((uint16_t)0xEFFF)	// 定义末次传输清零掩码，第 12 位为 0，取消末次传输标记

/* I2C FREQ mask */	// FREQ 是外设输入时钟分频值，这组宏用于清零该字段
#define CR2_FREQ_Reset          ((uint16_t)0xFFC0)	// 定义频率字段清零掩码，低 6 位为 0，保留高位其他配置

/* I2C ADD0 mask */	// ADD0 位决定读写方向，这组宏用于设置或清除该方向位
#define OAR1_ADD0_Set           ((uint16_t)0x0001)	// 定义方向位置位掩码，最低位为 1，表示本次操作是读
#define OAR1_ADD0_Reset         ((uint16_t)0xFFFE)	// 定义方向位清零掩码，最低位为 0，表示本次操作是写

/* I2C ENDUAL mask */	// ENDUAL 是双地址使能位，这组宏用于开关第二个从地址
#define OAR2_ENDUAL_Set         ((uint16_t)0x0001)	// 定义双地址使能掩码，最低位为 1，允许响应第二个地址
#define OAR2_ENDUAL_Reset       ((uint16_t)0xFFFE)	// 定义双地址清零掩码，最低位为 0，只响应第一个地址

/* I2C ADD2 mask */	// ADD2 是第二个从机地址字段，这组宏用于整体清除它
#define OAR2_ADD2_Reset         ((uint16_t)0xFF01)	// 定义第二地址清零掩码，第 1 到 7 位清零，留下最低使能位

/* I2C F/S mask */	// 模式选择位决定用标准还是快速模式，此处定义快速模式掩码
#define CCR_FS_Set              ((uint16_t)0x8000)	// 定义快速模式掩码，最高位为 1，写入后表示快速模式

/* I2C CCR mask */	// CCR 是时钟控制寄存器里的分频值字段，此处定义取值掩码
#define CCR_CCR_Set             ((uint16_t)0x0FFF)	// 定义分频值掩码，低 12 位有效，用于截取或写入分频数

/* I2C FLAG mask */	// 状态标志掩码区，取状态寄存器时只保留低 24 位标志
#define FLAG_Mask               ((uint32_t)0x00FFFFFF)	// 定义标志位掩码，屏蔽高 8 位，只留下真正的状态标志

/* I2C Interrupt Enable mask */	// 中断使能掩码区，用于从状态值中分离出中断相关位
#define ITEN_Mask               ((uint32_t)0x07000000)	// 定义中断使能掩码，取第 24 到 26 位，对应三种中断源

/**  【译】注释块开始，用来给私有宏定义这个空分组做收尾说明
  * @}  【译】分组结束标记，说明私有宏定义分组到此为止
  */	// 注释块结束标记，与上面那行文档注释起始配对闭合

/** @defgroup I2C_Private_Macros  【译】私有宏分组开始，本文件此处没有额外的宏要定义
  * @{  【译】分组起始标记，以下内容归入私有宏这个文档分组
  */	// 结束分组注释块，下面进入私有变量分组说明

/**  【译】注释块开始，用来给私有宏这个空分组做收尾说明
  * @}  【译】分组结束标记，说明私有宏分组内没有任何实际定义
  */	// 注释块结束标记，与上方文档注释起始行配对闭合

/** @defgroup I2C_Private_Variables  【译】私有变量分组开始，本文件此处没有定义文件级变量
  * @{  【译】分组起始标记，以下内容归入私有变量这个文档分组
  */	// 结束分组注释块，下面进入私有函数声明分组说明

/**  【译】注释块开始，用来给私有变量这个空分组做收尾说明
  * @}  【译】分组结束标记，说明私有变量分组内没有任何实际定义
  */	// 注释块结束标记，与上方文档注释起始行配对闭合

/** @defgroup I2C_Private_FunctionPrototypes  【译】私有函数声明分组开始，这里通常会放内部函数原型
  * @{  【译】分组起始标记，以下内容归入私有函数声明这个分组
  */	// 结束分组注释块，本文件没有需要单独声明的内部函数

/**  【译】注释块开始，用来给私有函数声明这个空分组做收尾
  * @}  【译】分组结束标记，说明私有函数声明分组到此为止
  */	// 注释块结束标记，与上方文档注释起始行配对闭合

/** @defgroup I2C_Private_Functions  【译】私有函数分组开始，下面才是本文件真正实现的各个函数
  * @{  【译】分组起始标记，以下所有函数都归入私有函数分组
  */	// 结束分组注释块，紧接着开始第一个函数的说明

/**  【译】函数说明块开始，下面用四行说明反初始化函数的用途和参数
  * @brief  Deinitializes the I2Cx peripheral registers to their default reset values.  【译】@brief 说明本函数把 I2C 外设寄存器恢复为复位后的默认值
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param 说明外设参数，取 1 表示选中 I2C1，取 2 表示选中 I2C2
  * @retval None  【译】@retval 说明本函数没有返回值，只做寄存器复位动作
  */	// 函数说明块结束标记，下面是函数的具体定义与实现
void I2C_DeInit(I2C_TypeDef* I2Cx)	// 反初始化函数定义：传入外设指针，把它的寄存器全部复位
{
  /* Check the parameters */	// 参数合法性检查：先确认传入的是有效外设指针再往下走
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用宏检查外设指针只能是 I2C1 或 I2C2，否则断言会报错

  if (I2Cx == I2C1)	// 判断传入的外设是不是 I2C1，是则走上面这条复位分支
  {
    /* Enable I2C1 reset state */	// 说明接下来要拉低 I2C1 的复位信号，让它进入复位状态
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C1, ENABLE);	// 调用复位与时钟控制库函数，把 I2C1 强制置为复位状态
    /* Release I2C1 from reset state */	// 说明接着要释放复位信号，让 I2C1 退出复位开始工作
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C1, DISABLE);	// 再次调用复位命令并关闭复位，使 I2C1 回到出厂默认值
  }
  else	// 否则说明传进来的是 I2C2，于是转去对 I2C2 做同样的复位
  {
    /* Enable I2C2 reset state */	// 说明要拉低 I2C2 的复位信号，使该外设进入复位状态
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C2, ENABLE);	// 调用复位与时钟控制命令，把 I2C2 外设强制置为复位状态
    /* Release I2C2 from reset state */	// 说明随后释放复位信号，让 I2C2 退出复位状态
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C2, DISABLE);	// 再次调用命令并关闭复位，I2C2 寄存器恢复默认值
  }
}

/**  【译】函数说明块开始，下面逐行说明初始化函数的用途与参数
  * @brief  Initializes the I2Cx peripheral according to the specified  【译】@brief 说明本函数按结构体里给出的参数配置 I2C 外设
  *   parameters in the I2C_InitStruct.  【译】@brief 续行，补齐上句：配置内容由初始化结构体携带
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param 说明外设参数，取值 1 表示选中 I2C1，取值 2 表示选中 I2C2
  * @param  I2C_InitStruct: pointer to a I2C_InitTypeDef structure that  【译】@param 说明第二个参数是指向初始化结构体的指针
  *   contains the configuration information for the specified I2C peripheral.  【译】续行说明该结构体里装着指定 I2C 外设的配置信息
  * @retval None  【译】@retval 说明本函数无返回值，配置结果直接写进寄存器
  */	// 函数说明块结束标记，下面开始写初始化的具体步骤
void I2C_Init(I2C_TypeDef* I2Cx, I2C_InitTypeDef* I2C_InitStruct)	// 初始化函数定义：外设指针加配置结构体指针，共两个参数
{
  uint16_t tmpreg = 0, freqrange = 0;	// 定义临时寄存器变量与时钟频率分频值变量，都先清零
  uint16_t result = 0x04;	// 定义结果变量并初值设为 4，即分频值允许的最小值
  uint32_t pclk1 = 8000000;	// 定义外设时钟频率变量，先给个 8 兆的默认值防止出错
  RCC_ClocksTypeDef  rcc_clocks;	// 定义时钟结构体变量，稍后用它接收各路总线的实际频率
  /* Check the parameters */	// 开始做参数合法性检查，逐个确认结构体成员取值合法
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查传入的外设指针是否合法，只允许写 I2C1 或 I2C2
  assert_param(IS_I2C_CLOCK_SPEED(I2C_InitStruct->I2C_ClockSpeed));	// 检查通信速率是否在允许范围内，即 5 千到 40 万之间
  assert_param(IS_I2C_MODE(I2C_InitStruct->I2C_Mode));	// 检查工作模式，只能是 I2C 模式或 SMBus 两种取值之一
  assert_param(IS_I2C_DUTY_CYCLE(I2C_InitStruct->I2C_DutyCycle));	// 检查占空比，只允许二分频或十六比九这两种比例
  assert_param(IS_I2C_OWN_ADDRESS1(I2C_InitStruct->I2C_OwnAddress1));	// 检查自身地址是否在合法范围内，防止写进保留位
  assert_param(IS_I2C_ACK_STATE(I2C_InitStruct->I2C_Ack));	// 检查应答状态，只能是使能或失能两种取值
  assert_param(IS_I2C_ACKNOWLEDGE_ADDRESS(I2C_InitStruct->I2C_AcknowledgedAddress));	// 检查从机地址位数，只能是 7 位或 10 位两种

/*---------------------------- I2Cx CR2 Configuration ------------------------*/	// 以下进入 CR2 控制寄存器的配置，先算输入时钟频率值
  /* Get the I2Cx CR2 value */	// 先读出 CR2 原有内容，避免破坏其他已经配置好的位
  tmpreg = I2Cx->CR2;	// 把整个 CR2 寄存器读入临时变量，后面在它上面修改
  /* Clear frequency FREQ[5:0] bits */	// 清除频率字段的低 6 位，为写入新的分频值腾出位置
  tmpreg &= CR2_FREQ_Reset;	// 用屏蔽字做与运算，低 6 位变 0，其余位保持不变
  /* Get pclk1 frequency value */	// 调用复位与时钟控制库函数，读取当前各路时钟实际频率
  RCC_GetClocksFreq(&rcc_clocks);	// 传入结构体地址，让库函数把各路时钟频率填进结构体
  pclk1 = rcc_clocks.PCLK1_Frequency;	// 从结构体中取出 APB1 总线频率，I2C 就挂在这条总线上
  /* Set frequency bits depending on pclk1 value */	// 把总线频率换算成兆赫兹数，写进频率字段供硬件分频
  freqrange = (uint16_t)(pclk1 / 1000000);	// 除以一百万得到兆赫兹整数部分，即频率字段要写的值
  tmpreg |= freqrange;	// 把换算好的频率值合并进临时变量，其余位保持不变
  /* Write to I2Cx CR2 */	// 说明接下来要把临时变量写回寄存器，配置才真正生效
  I2Cx->CR2 = tmpreg;	// 写回 CR2，外设从此知道自己的输入时钟是多少兆

/*---------------------------- I2Cx CCR Configuration ------------------------*/	// 以下进入 CCR 时钟控制寄存器的配置，用于决定通信速率
  /* Disable the selected I2C peripheral to configure TRISE */	// 说明配置上升时间寄存器前必须先关闭外设，否则写不进去
  I2Cx->CR1 &= CR1_PE_Reset;	// 用与运算清掉 CR1 的使能位，先把 I2C 外设关掉
  /* Reset tmpreg value */	// 把临时变量重新清零，准备用它拼装新的分频配置
  /* Clear F/S, DUTY and CCR[11:0] bits */	// 清除快速模式位、占空比位和低 12 位的分频值字段
  tmpreg = 0;	// 临时变量赋零，后面按不同模式分别写入分频值

  /* Configure speed in standard mode */	// 如果目标速率不超过 100 千，则按标准模式计算分频
  if (I2C_InitStruct->I2C_ClockSpeed <= 100000)	// 判断速率是否属于标准模式范围，是则走标准模式分支
  {
    /* Standard mode speed calculate */	// 标准模式下分频值等于总线频率除以目标速率的两倍
    result = (uint16_t)(pclk1 / (I2C_InitStruct->I2C_ClockSpeed << 1));	// 左移一位相当于乘 2，因为标准模式高低电平各占一半
    /* Test if CCR value is under 0x4*/	// 检查算出来的分频值是否小于 4，小于则不合规范
    if (result < 0x04)	// 判断分频值是否小于最小值 4，防止配置出非法速率
    {
      /* Set minimum allowed value */	// 把分频值改成分频下限 4，保证硬件能正常工作
      result = 0x04;	// 直接给结果变量赋 4，这就是分频值被允许的下限
    }
    /* Set speed value for standard mode */	// 把算好的分频值合并进临时变量，准备写入寄存器
    tmpreg |= result;	// 用或运算写入分频值，此时其余位仍保持之前的状态
    /* Set Maximum Rise Time for standard mode */	// 标准模式下最大上升时间等于频率值加 1，单位微秒
    I2Cx->TRISE = freqrange + 1;	// 把算好的上升时间写进上升时间寄存器，限制电平爬升
  }
  /* Configure speed in fast mode */	// 如果速率超过 100 千，则按快速模式计算分频值
  else /*(I2C_InitStruct->I2C_ClockSpeed <= 400000)*/	// 否则进入快速模式，注释说明速率上限为 40 万
  {
    if (I2C_InitStruct->I2C_DutyCycle == I2C_DutyCycle_2)	// 快速模式下若占空比为二比一，则低电平时间是高电平两倍
    {
      /* Fast mode speed calculate: Tlow/Thigh = 2 */	// 说明二比一占空比时低电平时间是高电平时间的两倍
      result = (uint16_t)(pclk1 / (I2C_InitStruct->I2C_ClockSpeed * 3));	// 快速模式二比一：分频值等于总线频率除以速率的三倍
    }
    else /*I2C_InitStruct->I2C_DutyCycle == I2C_DutyCycle_16_9*/	// 否则占空比就是十六比九，转到下面那条分支去算
    {
      /* Fast mode speed calculate: Tlow/Thigh = 16/9 */	// 说明十六比九占空比时低电平与高电平的时间比例
      result = (uint16_t)(pclk1 / (I2C_InitStruct->I2C_ClockSpeed * 25));	// 十六比九时用总线频率除以速率的 25 倍得到分频值
      /* Set DUTY bit */	// 把占空比标志位一起置进结果，告诉硬件用的是十六比九
      result |= I2C_DutyCycle_16_9;	// 用或运算设置占空比位，该位为 1 表示十六比九模式
    }

    /* Test if CCR value is under 0x1*/	// 检查分频值是否小于 1，为零时分频没有意义
    if ((result & CCR_CCR_Set) == 0)	// 取出低 12 位分频值判断是否为零，为零则要补一个下限
    {
      /* Set minimum allowed value */	// 把分频值强制改为 1，这是快速模式允许的最小值
      result |= (uint16_t)0x0001;	// 用或运算把最低位置 1，保证分频值不会为零
    }
    /* Set speed value and set F/S bit for fast mode */	// 把分频值与快速模式标志位合并，标记当前为快速模式
    tmpreg |= (uint16_t)(result | CCR_FS_Set);	// 用或运算写入分频值并置快速模式位，最高位表示快速
    /* Set Maximum Rise Time for fast mode */	// 快速模式下最大上升时间按 300 纳秒换算成时钟周期数
    I2Cx->TRISE = (uint16_t)(((freqrange * (uint16_t)300) / (uint16_t)1000) + (uint16_t)1);	// 先乘 300 再除 1000 得周期数，最后加 1 才是寄存器值
  }

  /* Write to I2Cx CCR */	// 把拼好的分频配置写进时钟控制寄存器，速率设置生效
  I2Cx->CCR = tmpreg;	// 写入分频寄存器，标准模式或快速模式的速率配置完成
  /* Enable the selected I2C peripheral */	// 重新打开 I2C 外设，之前为了配置上升时间把它关了
  I2Cx->CR1 |= CR1_PE_Set;	// 用或运算把使能位置 1，外设进入可通信状态

/*---------------------------- I2Cx CR1 Configuration ------------------------*/	// 以下进入 CR1 控制寄存器的配置，设置模式和应答
  /* Get the I2Cx CR1 value */	// 先读出 CR1 原有内容，避免改掉刚配置好的其他位
  tmpreg = I2Cx->CR1;	// 把 CR1 的值读进临时变量，后面在副本上做修改
  /* Clear ACK, SMBTYPE and  SMBUS bits */	// 清除应答位、SMBus 类型位和 SMBus 使能位这三处
  tmpreg &= CR1_CLEAR_Mask;	// 用屏蔽字把这些位清零，其余位保持原有配置不变
  /* Configure I2Cx: mode and acknowledgement */	// 接下来按参数设置工作模式和收到数据后的应答动作
  /* Set SMBTYPE and SMBUS bits according to I2C_Mode value */	// 把模式参数里的位合并进来，决定是 I2C 还是 SMBus
  /* Set ACK bit according to I2C_Ack value */	// 把应答参数里的位合并进来，决定收到字节后是否回应
  tmpreg |= (uint16_t)((uint32_t)I2C_InitStruct->I2C_Mode | I2C_InitStruct->I2C_Ack);	// 用或运算一次性写入模式位和应答位，减少寄存器操作
  /* Write to I2Cx CR1 */	// 说明下面把临时变量写回 CR1，配置立即生效
  I2Cx->CR1 = tmpreg;	// 写回 CR1，模式与应答设置到此完成并开始起作用

/*---------------------------- I2Cx OAR1 Configuration -----------------------*/	// 以下进入自身地址寄存器的配置，写入本机地址
  /* Set I2Cx Own Address1 and acknowledged address */	// 把本机地址和地址位数一起写入，位数决定 7 位还是 10 位
  I2Cx->OAR1 = (I2C_InitStruct->I2C_AcknowledgedAddress | I2C_InitStruct->I2C_OwnAddress1);	// 地址位数标志与自身地址合并后写进寄存器，配置结束
}

/**  【译】函数说明块开始，下面说明结构体默认值填充函数的用途
  * @brief  Fills each I2C_InitStruct member with its default value.  【译】@brief 说明本函数把初始化结构体的每个成员都填上默认值
  * @param  I2C_InitStruct: pointer to an I2C_InitTypeDef structure which will be initialized.  【译】@param 说明参数是指向待初始化结构体的指针，不能为空
  * @retval None  【译】@retval 说明本函数无返回值，结果直接体现在结构体成员上
  */	// 函数说明块结束标记，下面开始写具体的赋值语句
void I2C_StructInit(I2C_InitTypeDef* I2C_InitStruct)	// 结构体初始化函数定义：只接收一个待填充的结构体指针
{
/*---------------- Reset I2C init structure parameters values ----------------*/	// 以下依次把初始化结构体的六个成员恢复成默认取值
  /* initialize the I2C_ClockSpeed member */	// 先给通信速率成员赋默认值，即最低的 5 千比特每秒
  I2C_InitStruct->I2C_ClockSpeed = 5000;	// 速率默认写 5000，属于标准模式，适合上电后先跑通
  /* Initialize the I2C_Mode member */	// 接着给工作模式成员赋默认值，选普通 I2C 模式
  I2C_InitStruct->I2C_Mode = I2C_Mode_I2C;	// 模式默认设为普通 I2C 模式，而不是 SMBus 兼容模式
  /* Initialize the I2C_DutyCycle member */	// 再给占空比成员赋默认值，选二分频那种占空比
  I2C_InitStruct->I2C_DutyCycle = I2C_DutyCycle_2;	// 占空比默认设为二比一，只在快速模式下才有意义
  /* Initialize the I2C_OwnAddress1 member */	// 接着把本机自身地址成员清零，由用户初始化时再填
  I2C_InitStruct->I2C_OwnAddress1 = 0;	// 自身地址默认写零，实际使用前必须改成自己的地址
  /* Initialize the I2C_Ack member */	// 给应答成员赋默认值，默认关闭收到数据后的应答
  I2C_InitStruct->I2C_Ack = I2C_Ack_Disable;	// 应答默认关闭，需要接收数据时再调用函数打开
  /* Initialize the I2C_AcknowledgedAddress member */	// 最后给从机地址位数成员赋默认值，选 7 位地址
  I2C_InitStruct->I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;	// 地址位数默认 7 位，这是最常用的寻址方式
}

/**  【译】函数说明块开始，说明外设开关函数的用途与参数
  * @brief  Enables or disables the specified I2C peripheral.  【译】@brief 说明本函数用来打开或关闭指定的 I2C 外设
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param 说明外设参数，写 1 表示选中 I2C1，写 2 表示选中 I2C2
  * @param  NewState: new state of the I2Cx peripheral.  【译】@param 说明第二个参数是新状态，即要打开还是关闭
  *   This parameter can be: ENABLE or DISABLE.  【译】续行说明该参数只能取使能或失能这两个宏之一
  * @retval None  【译】@retval 说明本函数无返回值，只改控制寄存器的一位
  */	// 函数说明块结束标记，下面是开关函数的具体实现
void I2C_Cmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 开关函数定义：传入外设指针和目标状态，状态只能是两种
{
  /* Check the parameters */	// 先做参数检查，确认外设指针和状态值都合法
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针只能是 I2C1 或 I2C2，写错会触发断言
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态值只能是使能或失能，其他值一律拦下
  if (NewState != DISABLE)	// 判断目标状态不是失能，也就是要求把外设打开
  {
    /* Enable the selected I2C peripheral */	// 说明下面把使能位置 1，让选中的 I2C 开始工作
    I2Cx->CR1 |= CR1_PE_Set;	// 用或运算把 CR1 的使能位置 1，外设被打开
  }
  else	// 否则说明要求关闭外设，转去执行关闭那条分支
  {
    /* Disable the selected I2C peripheral */	// 说明下面把使能位清零，让选中的 I2C 停止工作
    I2Cx->CR1 &= CR1_PE_Reset;	// 用与运算把使能位清成 0，外设停止工作并释放总线
  }
}

/**  【译】函数说明块开始，说明直接存储器访问请求开关函数的用途
  * @brief  Enables or disables the specified I2C DMA requests.  【译】@brief 说明本函数用来打开或关闭 I2C 的搬运请求
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param 说明外设参数，填 1 表示选中 I2C1，填 2 表示选中 I2C2
  * @param  NewState: new state of the I2C DMA transfer.  【译】@param 说明第二个参数是搬运请求的新状态，开或关
  *   This parameter can be: ENABLE or DISABLE.  【译】续行说明该参数只能取使能或失能这两个宏之一
  * @retval None  【译】@retval 说明本函数无返回值，只改控制寄存器的一位
  */	// 函数说明块结束标记，下面是该开关函数的具体实现
void I2C_DMACmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 搬运请求开关函数定义：传入外设指针和目标状态
{
  /* Check the parameters */	// 先做参数检查，确认外设指针和状态值都合法
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针只能是 I2C1 或 I2C2，写错会触发断言
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态值只能是使能或失能，其他值一律拦下
  if (NewState != DISABLE)	// 判断目标状态不是失能，也就是要求允许产生搬运请求
  {
    /* Enable the selected I2C DMA requests */	// 说明下面把请求使能位置 1，此后收发可交给搬运通道
    I2Cx->CR2 |= CR2_DMAEN_Set;	// 用或运算把 CR2 的请求使能位置 1，请求通道打开
  }
  else	// 否则说明要求关闭搬运请求，转去执行关闭分支
  {
    /* Disable the selected I2C DMA requests */	// 说明下面把请求使能位清零，停止产生搬运请求
    I2Cx->CR2 &= CR2_DMAEN_Reset;	// 用与运算把请求使能位清成 0，此后只走查询或中断
  }
}

/**  【译】函数说明块开始，说明末次传输标记函数的用途
  * @brief  Specifies if the next DMA transfer will be the last one.  【译】@brief 说明本函数用来标记下一次搬运是否为最后一笔
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param 说明外设参数，传入 1 表示选中 I2C1，传入 2 表示选中 I2C2
  * @param  NewState: new state of the I2C DMA last transfer.  【译】@param 说明第二个参数是末次标记的新状态，开或关
  *   This parameter can be: ENABLE or DISABLE.  【译】续行说明该参数只能取使能或失能这两个宏之一
  * @retval None  【译】@retval 说明本函数无返回值，只改控制寄存器的一位
  */	// 函数说明块结束标记，下面是末次标记函数的具体实现
void I2C_DMALastTransferCmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 末次传输标记函数定义：传入外设指针和目标状态
{
  /* Check the parameters */	// 先做参数检查，确认外设指针和状态值都合法
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针只能是 I2C1 或 I2C2，写错会触发断言
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态值只能是使能或失能，其他值一律拦下
  if (NewState != DISABLE)	// 判断目标状态不是失能，也就是要把下一笔标成末次
  {
    /* Next DMA transfer is the last transfer */	// 说明置位后硬件在搬完下一笔数据时会自动发出停止条件
    I2Cx->CR2 |= CR2_LAST_Set;	// 用或运算把末次传输位置 1，配合搬运通道收尾
  }
  else	// 否则说明要取消末次标记，转去执行取消那条分支
  {
    /* Next DMA transfer is not the last transfer */	// 说明清零后下一笔搬运不算末次，通信还会继续下去
    I2Cx->CR2 &= CR2_LAST_Reset;	// 用与运算把末次传输位清成 0，取消最后一笔的标记
  }
}

/**  【译】函数说明块开始，说明起始条件产生函数的用途
  * @brief  Generates I2Cx communication START condition.  【译】@brief 说明本函数用来产生 I2C 通信的起始条件
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param 说明外设参数，给 1 表示选中 I2C1，给 2 表示选中 I2C2
  * @param  NewState: new state of the I2C START condition generation.  【译】@param 说明第二个参数是起始条件产生动作的新状态
  *   This parameter can be: ENABLE or DISABLE.  【译】续行说明该参数只能取使能或失能这两个宏之一
  * @retval None.  【译】@retval 说明本函数无返回值，置位后由硬件自动发出信号
  */	// 函数说明块结束标记，下面是起始条件函数的具体实现
void I2C_GenerateSTART(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 起始条件函数定义：传入外设指针和目标状态
{
  /* Check the parameters */	// 先做参数检查，确认外设指针和状态值都合法
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针只能是 I2C1 或 I2C2，写错会触发断言
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态值只能是使能或失能，其他值一律拦下
  if (NewState != DISABLE)	// 判断目标状态不是失能，也就是要求发出起始条件
  {
    /* Generate a START condition */	// 产生起始条件，通知总线上所有从机一次新传输即将开始
    I2Cx->CR1 |= CR1_START_Set;	// 置位 CR1 的 START 位，硬件随后自动发出起始信号并切换到主机模式
  }
  else	// 若传入 DISABLE，则进入关闭分支，撤销起始条件的产生
  {
    /* Disable the START condition generation */	// 关闭起始条件的产生功能，避免芯片再次擅自发出起始信号
    I2Cx->CR1 &= CR1_START_Reset;	// 用与运算清零 START 位，防止复位后被再次触发，需软件逐位清除
  }
}

/**  【译】该函数的说明注释开始，下面逐行翻译各标签的含义与取值
  * @brief  Generates I2Cx communication STOP condition.  【译】@brief 生成 I2C 通信的停止条件，用于顺利结束一次完整传输
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2C STOP condition generation.  【译】@param NewState 停止条件产生功能的新状态，ENABLE 表示使能该功能
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE 两个值，写其他值会被断言拦下
  * @retval None.  【译】@retval 无返回值，只改寄存器位，调用前应先确认总线状态空闲
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_GenerateSTOP(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：按给定状态开启或关闭停止条件的自动产生，操作很简单
{
  /* Check the parameters */	// 执行 assert_param 参数合法性检查，避免传入非法外设或状态值
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查，确认 I2Cx 只能是 I2C1 或 I2C2 这两个编号
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 确认 NewState 参数只能是 ENABLE 或 DISABLE，防止误写其他数值导致异常
  if (NewState != DISABLE)	// 若状态不是 DISABLE，说明需要产生停止条件，进入置位分支
  {
    /* Generate a STOP condition */	// 产生停止条件，通知从机本次传输结束并释放总线控制权
    I2Cx->CR1 |= CR1_STOP_Set;	// 置位 CR1 的 STOP 位，硬件在当前字节结束后自动发出停止信号
  }
  else	// 否则进入关闭分支，用于中途取消停止条件的产生动作
  {
    /* Disable the STOP condition generation */	// 关闭停止条件的产生功能，避免总线上出现多余的停止信号
    I2Cx->CR1 &= CR1_STOP_Reset;	// 用与运算清零 STOP 位，该位通常由硬件自动清除，不用手动干预
  }
}

/**  【译】该函数说明注释开始，下面逐行翻译各标签的内容与取值限制
  * @brief  Enables or disables the specified I2C acknowledge feature.  【译】@brief 使能或关闭 I2C 的应答功能，决定收到字节后是否回 ACK
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2C Acknowledgement.  【译】@param NewState 应答功能的新状态，ENABLE 表示收到数据后回应答
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，不可传入其他数值以免出错
  * @retval None.  【译】@retval 无返回值，只改 CR1 的 ACK 位，改动时要注意接收时序
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_AcknowledgeConfig(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：配置应答位，主机接收最后一个字节之前须关闭应答
{
  /* Check the parameters */	// 先做 assert_param 参数合法性检查，确保外设与状态值都有效
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查，确认 I2Cx 一定是 I2C1 或 I2C2 其中之一
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查 NewState 参数是否合法，只允许 ENABLE 或 DISABLE 这两个取值，别乱填
  if (NewState != DISABLE)	// 若要求使能应答，则进入置位 ACK 位的分支，准备接收数据
  {
    /* Enable the acknowledgement */	// 使能应答，接收方每收到一个字节就拉低数据线回应一个 ACK
    I2Cx->CR1 |= CR1_ACK_Set;	// 置位 CR1 的 ACK 位，此后每接收完一字节硬件自动发出应答
  }
  else	// 否则进入关闭应答的分支，读取最后一个字节时必须这样设置
  {
    /* Disable the acknowledgement */	// 关闭应答，接收方不再回应 ACK，从机据此判断传输已经结束
    I2Cx->CR1 &= CR1_ACK_Reset;	// 清零 CR1 的 ACK 位，改为回 NACK，通知从机停止发送数据
  }
}

/**  【译】该函数说明注释开始，下面逐行翻译各标签的内容与参数说明
  * @brief  Configures the specified I2C own address2.  【译】@brief 配置 I2C 自身的第二个从机地址，主要配合双地址模式使用
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  Address: specifies the 7bit I2C own address2.  【译】@param Address 七位自身地址二，最低位由硬件忽略，只用到高七位
  * @retval None.  【译】@retval 无返回值，写入 OAR2 寄存器后新地址立即参与匹配
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_OwnAddress2Config(I2C_TypeDef* I2Cx, uint8_t Address)	// 函数定义：把七位地址写入 OAR2，供第二个地址匹配时使用
{
  uint16_t tmpreg = 0;	// 定义十六位临时变量，先读出寄存器原值再改位，避免影响其他位

  /* Check the parameters */	// 先做 assert_param 参数合法性检查，保证只操作真实存在的 I2C
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查，确认外设编号在 I2C1 与 I2C2 之中，不能越界

  /* Get the old register value */	// 读出 OAR2 原值，后续只改地址位，保留其他控制位不变
  tmpreg = I2Cx->OAR2;	// 把自身地址二寄存器的内容读入临时变量，准备按位修改

  /* Reset I2Cx Own address2 bit [7:1] */	// 清零地址位段第七位到第一位，为写入新的七位地址腾出位置
  tmpreg &= OAR2_ADD2_Reset;	// 用与运算清除原地址位，掩码由头文件宏给出，其余位保持不变

  /* Set I2Cx Own address2 */	// 写入新的自身地址二，注意硬件只识别七位地址，最低位无效
  tmpreg |= (uint16_t)((uint16_t)Address & (uint16_t)0x00FE);	// 先与十六进制 00FE 屏蔽最低位再按位或入，最低位留作读写标志

  /* Store the new register value */	// 把改好的临时值写回 OAR2，此时新地址正式生效并参与比较
  I2Cx->OAR2 = tmpreg;	// 回写寄存器，之后从机地址匹配就使用这个新的自身地址二
}

/**  【译】该函数说明注释开始，下面逐行翻译各标签的含义与取值方式
  * @brief  Enables or disables the specified I2C dual addressing mode.  【译】@brief 使能或关闭 I2C 双地址模式，让器件能响应两个从机地址
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2C dual addressing mode.  【译】@param NewState 双地址模式的新状态，ENABLE 表示同时响应地址二
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE 这两个状态值，不可乱填其他数字
  * @retval None  【译】@retval 无返回值，通过修改 OAR2 的使能位完成全部配置
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_DualAddressCmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：开关双地址模式，使能时两个自身地址都参与地址匹配
{
  /* Check the parameters */	// 先做 assert_param 参数合法性检查，避免非法外设或状态值
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认 I2Cx 不是其他外设指针
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查 NewState 参数是否只取 ENABLE 或 DISABLE 两个状态值，其他值直接断言报错
  if (NewState != DISABLE)	// 若状态不是 DISABLE，则说明要开启双地址模式，进入置位分支
  {
    /* Enable dual addressing mode */	// 使能双地址模式，器件会同时比较地址一与地址二这两个自身地址
    I2Cx->OAR2 |= OAR2_ENDUAL_Set;	// 置位 OAR2 的 ENDUAL 位，开启第二个自身地址的匹配功能
  }
  else	// 否则进入关闭分支，只保留地址一参与匹配，节省不必要的比较
  {
    /* Disable dual addressing mode */	// 关闭双地址模式，第二个自身地址将不再被本器件响应
    I2Cx->OAR2 &= OAR2_ENDUAL_Reset;	// 清零 ENDUAL 位，恢复单地址工作方式，时序更简单也更省功耗
  }
}

/**  【译】该函数说明注释开始，下面逐行翻译各标签的含义与参数限制
  * @brief  Enables or disables the specified I2C general call feature.  【译】@brief 使能或关闭广播呼叫功能，让器件响应全零的通用地址
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2C General call.  【译】@param NewState 广播呼叫功能的新状态，ENABLE 表示允许响应零地址
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，传入其他值会被断言直接拦下
  * @retval None  【译】@retval 无返回值，只修改 CR1 的广播呼叫使能位，其他位不动
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_GeneralCallCmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：开关广播呼叫，使能后主机可用零地址同时寻址多个从机
{
  /* Check the parameters */	// 先执行 assert_param 参数合法性检查，确保外设与状态值都合法
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认 I2Cx 只可能是 I2C1 或 I2C2
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查 NewState 参数是否合法，仅允许 ENABLE 与 DISABLE 这两个取值
  if (NewState != DISABLE)	// 状态不是 DISABLE 时进入使能分支，准备打开广播呼叫功能
  {
    /* Enable generall call */	// 使能广播呼叫，原注释拼写为 generall，含义仍是通用调用，无影响
    I2Cx->CR1 |= CR1_ENGC_Set;	// 置位 CR1 的 ENGC 位，器件开始响应通用的全零广播地址
  }
  else	// 否则进入关闭分支，器件不再理会广播呼叫使用的全零地址
  {
    /* Disable generall call */	// 关闭广播呼叫功能，让器件只响应自身的正常从机地址，减少干扰
    I2Cx->CR1 &= CR1_ENGC_Reset;	// 清零 ENGC 位，屏蔽全零地址，避免无关的地址事件打断程序
  }
}

/**  【译】该函数说明注释开始，逐行翻译下面各标签，参数取值较多需留意
  * @brief  Enables or disables the specified I2C interrupts.  【译】@brief 使能或关闭指定的 I2C 中断源，如缓冲、事件与错误中断
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  I2C_IT: specifies the I2C interrupts sources to be enabled or disabled.  【译】@param I2C_IT 指定要使能或关闭的中断源，多个源可组合在一起
  *   This parameter can be any combination of the following values:  【译】该参数可以取下列各值的任意按位或组合，一次配置多个中断源
  *     @arg I2C_IT_BUF: Buffer interrupt mask  【译】@arg I2C_IT_BUF 缓冲中断掩码，发送或接收缓冲就绪时触发
  *     @arg I2C_IT_EVT: Event interrupt mask  【译】@arg I2C_IT_EVT 事件中断掩码，起始位发出与地址匹配等事件触发
  *     @arg I2C_IT_ERR: Error interrupt mask  【译】@arg I2C_IT_ERR 错误中断掩码，仲裁丢失或应答失败等情况触发
  * @param  NewState: new state of the specified I2C interrupts.  【译】@param NewState 这些中断的新状态，ENABLE 表示打开选中的中断
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，不能写别的数值或表达式
  * @retval None  【译】@retval 无返回值，只改 CR2 的中断使能位，不直接操作内核
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_ITConfig(I2C_TypeDef* I2Cx, uint16_t I2C_IT, FunctionalState NewState)	// 函数定义：按位配置中断使能，一次可同时打开多个中断源
{
  /* Check the parameters */	// 先做 assert_param 参数合法性检查，防止非法外设与非法掩码
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认 I2Cx 的外设编号是正确的
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查 NewState 参数是否只取 ENABLE 或 DISABLE 这两个状态值，不可随意填写
  assert_param(IS_I2C_CONFIG_IT(I2C_IT));	// 检查中断掩码是否在允许范围内，避免把数值写进保留位
  
  if (NewState != DISABLE)	// 若要求使能，进入置位分支，把掩码写进中断使能寄存器位
  {
    /* Enable the selected I2C interrupts */	// 使能选中的中断源，对应事件发生后会向 NVIC 提出中断请求
    I2Cx->CR2 |= I2C_IT;	// 把中断掩码按位或进 CR2，掩码中的每一位对应一个中断源
  }
  else	// 否则进入关闭分支，把选中的中断源逐位屏蔽掉，不再响应
  {
    /* Disable the selected I2C interrupts */	// 关闭选中的中断源，避免不需要的事件频繁打断主程序运行
    I2Cx->CR2 &= (uint16_t)~I2C_IT;	// 先取反掩码再做与运算，只清零选中的位，其余中断设置不动
  }
}

/**  【译】该函数说明注释开始，下面逐行翻译各标签的内容与参数说明
  * @brief  Sends a data byte through the I2Cx peripheral.  【译】@brief 通过 I2C 外设发送一个数据字节，写入后由硬件串行移出
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  Data: Byte to be transmitted..  【译】@param Data 待发送的八位数据，原注释多写一个句号但不影响含义
  * @retval None  【译】@retval 无返回值，只写数据寄存器，发送过程完全由硬件完成
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_SendData(I2C_TypeDef* I2Cx, uint8_t Data)	// 函数定义：把数据写入 DR，硬件自动按位串行发出到总线上去
{
  /* Check the parameters */	// 先检查外设参数，确认 I2Cx 指向有效的 I2C 外设再写寄存器
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设编号没有写错
  /* Write in the DR register the data to be sent */	// 把待发数据写入数据寄存器，这是整个发送流程的最后一步
  I2Cx->DR = Data;	// 写 DR 即启动发送，硬件会等总线空闲后把数据逐位移出
}

/**  【译】该函数说明注释开始，逐行翻译下面的标签内容与返回值说明
  * @brief  Returns the most recent received data by the I2Cx peripheral.  【译】@brief 读取 I2C 外设最近一次接收到的数据字节并把它返回
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @retval The value of the received data.  【译】@retval 返回接收到的数据值，读 DR 会清除接收缓冲非空标志
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
uint8_t I2C_ReceiveData(I2C_TypeDef* I2Cx)	// 函数定义：从数据寄存器读出接收字节，再强制转成八位返回
{
  /* Check the parameters */	// 先检查外设参数，保证读取的是真实存在的 I2C 外设寄存器
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认 I2Cx 编号合法有效
  /* Return the data in the DR register */	// 取出数据寄存器中的内容，读操作同时会释放接收缓冲，可续收
  return (uint8_t)I2Cx->DR;	// 寄存器为十六位，只取低八位有效数据，高八位属保留位不理会
}

/**  【译】该函数说明注释开始，下面逐行翻译每一行标签的具体内容
  * @brief  Transmits the address byte to select the slave device.  【译】@brief 发送地址字节以选中从机，并把读写方向一并告诉从机
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  Address: specifies the slave address which will be transmitted  【译】@param Address 要发送的从机地址，七位地址共用该字节的高七位
  * @param  I2C_Direction: specifies whether the I2C device will be a  【译】@param I2C_Direction 指定本机作为发送方还是接收方，决定读写位
  *   Transmitter or a Receiver. This parameter can be one of the following values  【译】即发送器或接收器，该参数可取下列各值之一，不能按位组合
  *     @arg I2C_Direction_Transmitter: Transmitter mode  【译】@arg I2C_Direction_Transmitter 发送模式，地址最低位写零表示写方向，从机据此准备接收
  *     @arg I2C_Direction_Receiver: Receiver mode  【译】@arg I2C_Direction_Receiver 接收模式，地址最低位写一表示读方向，从机据此准备发送
  * @retval None.  【译】@retval 无返回值，地址写入 DR 后由硬件自动发送并等待应答
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_Send7bitAddress(I2C_TypeDef* I2Cx, uint8_t Address, uint8_t I2C_Direction)	// 函数定义：拼好带方向位的地址字节并写入 DR 发往从机设备
{
  /* Check the parameters */	// 先检查外设与方向参数，避免把地址字节的读写方向弄反
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设编号是 I2C1 或 I2C2
  assert_param(IS_I2C_DIRECTION(I2C_Direction));	// 检查方向值是否只有发送与接收两种，其他值会被断言停下来
  /* Test on the direction to set/reset the read/write bit */	// 根据方向决定地址最低位的读写标志，先判断方向再改写地址
  if (I2C_Direction != I2C_Direction_Transmitter)	// 方向不是发送，也就是接收模式，需要把地址最低位置一
  {
    /* Set the address bit0 for read */	// 把地址最低位置一，表示主机接下来要从从机读取数据
    Address |= OAR1_ADD0_Set;	// 用或运算置位最低位，其余地址位保持不变，符合标准读时序
  }
  else	// 否则为发送模式，需要把地址最低位清零表示写操作
  {
    /* Reset the address bit0 for write */	// 把地址最低位清零，表示主机接下来要向从机写入数据
    Address &= OAR1_ADD0_Reset;	// 用与运算清零最低位，保证写方向位正确，避免误读成读操作
  }
  /* Send the address */	// 把组装好的地址字节写入数据寄存器，启动地址发送过程
  I2Cx->DR = Address;	// 写 DR 后硬件发出地址，随后等待从机回应的应答位
}

/**  【译】该函数说明注释开始，逐行翻译下面各标签，寄存器取值较多
  * @brief  Reads the specified I2C register and returns its value.  【译】@brief 读取指定 I2C 寄存器的值并返回，常用于调试与状态检查
  * @param  I2C_Register: specifies the register to read.  【译】@param I2C_Register 指定要读取的寄存器，用偏移量宏表示具体寄存器
  *   This parameter can be one of the following values:  【译】该参数只能取下列各值之一，不能随意传入其他偏移量以免越界
  *     @arg I2C_Register_CR1:  CR1 register.  【译】@arg I2C_Register_CR1 控制寄存器一，配置使能、起始位与应答位
  *     @arg I2C_Register_CR2:   CR2 register.  【译】@arg I2C_Register_CR2 控制寄存器二，配置中断使能与外设时钟频率
  *     @arg I2C_Register_OAR1:  OAR1 register.  【译】@arg I2C_Register_OAR1 自身地址寄存器一，存放第一个从机地址
  *     @arg I2C_Register_OAR2:  OAR2 register.  【译】@arg I2C_Register_OAR2 自身地址寄存器二，存放第二个从机地址
  *     @arg I2C_Register_DR:    DR register.  【译】@arg I2C_Register_DR 数据寄存器，发送与接收共用这一个寄存器
  *     @arg I2C_Register_SR1:   SR1 register.  【译】@arg I2C_Register_SR1 状态寄存器一，存放各类事件与错误标志位
  *     @arg I2C_Register_SR2:   SR2 register.  【译】@arg I2C_Register_SR2 状态寄存器二，存放总线忙与地址匹配等状态
  *     @arg I2C_Register_CCR:   CCR register.  【译】@arg I2C_Register_CCR 时钟控制寄存器，设置总线速度与占空比
  *     @arg I2C_Register_TRISE: TRISE register.  【译】@arg I2C_Register_TRISE 上升时间寄存器，限制信号最大上升时间
  * @retval The value of the read register.  【译】@retval 返回所读寄存器的值，注意十六位内容中只有部分位有效
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
uint16_t I2C_ReadRegister(I2C_TypeDef* I2Cx, uint8_t I2C_Register)	// 函数定义：用基地址加偏移的方式定位寄存器，再按十六位读出
{
  __IO uint32_t tmp = 0;	// 定义三十二位临时变量保存寄存器地址，加偏移时不会溢出

  /* Check the parameters */	// 先检查外设与寄存器参数，避免按错误偏移量去访问内存
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设基地址是有效值
  assert_param(IS_I2C_REGISTER(I2C_Register));	// 检查寄存器偏移是否在允许列表内，防止越界读取其他外设

  tmp = (uint32_t) I2Cx;	// 把外设结构体指针转成整数基地址，为后续加偏移做好准备
  tmp += I2C_Register;	// 基地址加上寄存器偏移得到目标地址，偏移量由头文件宏定义

  /* Return the selected register value */	// 把目标地址强制转成十六位指针再取值，即读出寄存器内容
  return (*(__IO uint16_t *) tmp);	// 强制类型转换后解引用取值，读操作会清除某些标志需格外注意
}

/**  【译】该函数说明注释开始，逐行翻译各标签含义与参数取值范围
  * @brief  Enables or disables the specified I2C software reset.  【译】@brief 使能或关闭 I2C 软件复位，可在总线卡死时强制恢复
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2C software reset.  【译】@param NewState 软件复位的新状态，ENABLE 表示让外设处于复位态
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，写入其他值会触发参数检查
  * @retval None  【译】@retval 无返回值，复位期间寄存器被清回默认值，需重新初始化
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_SoftwareResetCmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：通过 CR1 的复位位让整块 I2C 外设回到初始状态
{
  /* Check the parameters */	// 先检查参数，避免对非法外设或非法状态执行复位操作
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认复位对象是 I2C1 或 I2C2
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查 NewState 参数是否只取 ENABLE 或 DISABLE 这两个状态值，不可随意填写
  if (NewState != DISABLE)	// 若要求复位，进入置位分支，让外设保持在复位状态不工作
  {
    /* Peripheral under reset */	// 外设进入复位状态，所有寄存器回到默认值，可用于清理总线
    I2Cx->CR1 |= CR1_SWRST_Set;	// 置位 CR1 的 SWRST 位，复位期间外设不响应任何总线信号
  }
  else	// 否则释放复位，让外设退出复位并重新开始正常工作
  {
    /* Peripheral not under reset */	// 外设退出复位状态，之后需要按正常流程重新配置时钟与参数
    I2Cx->CR1 &= CR1_SWRST_Reset;	// 清零 SWRST 位释放复位，建议随后重新初始化全部参数配置
  }
}

/**  【译】该函数说明注释开始，这段说明较长，逐行翻译每个标签内容
  * @brief  Selects the specified I2C NACK position in master receiver mode.  【译】@brief 在主机接收模式下选择非应答出现的位置，收两字节时用
  *         This function is useful in I2C Master Receiver mode when the number  【译】当主机要接收的数据正好是两个字节时，这个函数特别有用
  *         of data to be received is equal to 2. In this case, this function  【译】因为两字节接收流程与普通流程不同，需要提前安排应答顺序
  *         should be called (with parameter I2C_NACKPosition_Next) before data  【译】应在开始接收数据之前调用本函数，并把参数设为下一个字节位置
  *         reception starts,as described in the 2-byte reception procedure  【译】这正是参考手册主机接收章节给出的两字节接收流程要求
  *         recommended in Reference Manual in Section: Master receiver.  【译】按该流程操作才能正确结束传输并产生停止条件，不会丢数据
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  I2C_NACKPosition: specifies the NACK position.  【译】@param I2C_NACKPosition 指定非应答出现的位置，决定何时回 NACK
  *   This parameter can be one of the following values:  【译】该参数只能取下列两个值之一，分别对应两种不同的结束时机
  *     @arg I2C_NACKPosition_Next: indicates that the next byte will be the last  【译】@arg I2C_NACKPosition_Next 表示下一个字节是最后要接收的字节
  *          received byte.  【译】即收到下一个字节后立即回 NACK，并结束本次接收过程
  *     @arg I2C_NACKPosition_Current: indicates that current byte is the last  【译】@arg I2C_NACKPosition_Current 表示当前字节就是最后一个要接收的字节，即刻结束
  *          received byte.  【译】即收到当前字节时就回 NACK，配合关闭应答位一起使用
  *            
  * @note    This function configures the same bit (POS) as I2C_PECPositionConfig()  【译】@note 本函数配置的 POS 位与 PEC 位置配置函数用的是同一位
  *          but is intended to be used in I2C mode while I2C_PECPositionConfig()  【译】但本函数用于普通 I2C 模式，那个函数则用于 SMBUS 模式
  *          is intended to used in SMBUS mode.  【译】两种模式不要混用，否则 POS 位的含义会互相冲突，容易出错
  *            
  * @retval None  【译】@retval 无返回值，只修改 CR1 的 POS 位，不改动其他配置
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_NACKPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_NACKPosition)	// 函数定义：按参数设置 POS 位，确定非应答在第几个字节后发出
{
  /* Check the parameters */	// 先检查外设与位置参数，避免写入非法值影响总线时序
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设编号是 I2C1 或 I2C2
  assert_param(IS_I2C_NACK_POSITION(I2C_NACKPosition));	// 检查位置参数是否只取下一个或当前这两个合法值，别乱填
  
  /* Check the input parameter */	// 判断传入的位置参数，分别进入置位或者清零这两条分支
  if (I2C_NACKPosition == I2C_NACKPosition_Next)	// 若选择下一个字节为最后字节，则把 POS 位置一，准备回 NACK
  {
    /* Next byte in shift register is the last received byte */	// 移位寄存器中的下一个字节作为最后字节，收到后立即回非应答
    I2Cx->CR1 |= I2C_NACKPosition_Next;	// 置位 CR1 的 POS 位，硬件据此提前一个字节安排非应答
  }
  else	// 否则表示当前字节就是最后字节，需要把 POS 位清零
  {
    /* Current byte in shift register is the last received byte */	// 当前字节即最后一个字节，适合单字节接收或配合关闭应答
    I2Cx->CR1 &= I2C_NACKPosition_Current;	// 用与运算清零 POS 位，此时应答在当前字节之后立即发出
  }
}

/**  【译】该函数说明注释开始，逐行翻译下面标签，属于 SMBus 告警信号
  * @brief  Drives the SMBusAlert pin high or low for the specified I2C.  【译】@brief 驱动 SMBus 告警引脚为高或低，用于 SMBus 的告警机制
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  I2C_SMBusAlert: specifies SMBAlert pin level.  【译】@param I2C_SMBusAlert 指定告警引脚的电平，低电平表示有告警
  *   This parameter can be one of the following values:  【译】该参数只能取下列两个值之一，决定引脚输出高电平还是低电平
  *     @arg I2C_SMBusAlert_Low: SMBAlert pin driven low  【译】@arg I2C_SMBusAlert_Low 告警引脚输出低电平，表示有设备请求处理
  *     @arg I2C_SMBusAlert_High: SMBAlert pin driven high  【译】@arg I2C_SMBusAlert_High 告警引脚输出高电平，表示当前无告警
  * @retval None  【译】@retval 无返回值，只改 CR1 的告警位，实际电平还取决于引脚配置
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_SMBusAlertConfig(I2C_TypeDef* I2Cx, uint16_t I2C_SMBusAlert)	// 函数定义：设置 ALERT 位以控制 SMBus 告警引脚的输出电平
{
  /* Check the parameters */	// 先检查外设与告警参数，避免写入非法的电平配置
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设编号合法有效
  assert_param(IS_I2C_SMBUS_ALERT(I2C_SMBusAlert));	// 检查告警参数是否只取高电平或低电平这两个合法值
  if (I2C_SMBusAlert == I2C_SMBusAlert_Low)	// 若要求输出低电平，则置位对应控制位，表示向外发出告警
  {
    /* Drive the SMBusAlert pin Low */	// 把告警引脚驱动为低电平，通知主机有事件需要及时处理
    I2Cx->CR1 |= I2C_SMBusAlert_Low;	// 置位 CR1 的 ALERT 位，引脚电平被拉低，通常还需外部上拉
  }
  else	// 否则选择高电平，进入清零分支，相当于撤销告警请求
  {
    /* Drive the SMBusAlert pin High  */	// 把告警引脚驱动为高电平，表示释放告警，总线回到空闲
    I2Cx->CR1 &= I2C_SMBusAlert_High;	// 用与运算清零 ALERT 位，引脚回到高电平的空闲状态
  }
}

/**  【译】该函数说明注释开始，下面逐行翻译各标签的内容与取值
  * @brief  Enables or disables the specified I2C PEC transfer.  【译】@brief 使能或关闭 I2C 的 PEC 传输，即随数据附带校验字节
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2C PEC transmission.  【译】@param NewState PEC 传输的新状态，ENABLE 表示发送时附加校验字节
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE，传入其他值会被参数检查拦下
  * @retval None  【译】@retval 无返回值，只改 CR1 的 PEC 使能位，校验值由硬件计算
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_TransmitPEC(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：开关 PEC 传输，使能后每个字节都参与循环冗余校验
{
  /* Check the parameters */	// 先检查参数合法性，防止误改 PEC 使能位而影响通信正确性
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设指针指向真实外设
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查 NewState 参数是否只取 ENABLE 或 DISABLE 这两个状态值，不可随意填写
  if (NewState != DISABLE)	// 若要求使能 PEC，进入置位分支，开始附加校验字节
  {
    /* Enable the selected I2C PEC transmission */	// 使能 PEC 传输，硬件会自动计算校验值并可随数据一起发出
    I2Cx->CR1 |= CR1_PEC_Set;	// 置位 CR1 的 PEC 位，之后发送的字节都会参与校验计算
  }
  else	// 否则关闭 PEC，传输恢复为不带校验字节的普通方式
  {
    /* Disable the selected I2C PEC transmission */	// 关闭 PEC 传输，可兼容不支持校验的普通 I2C 从机设备
    I2Cx->CR1 &= CR1_PEC_Reset;	// 清零 PEC 位，校验寄存器不再随数据自动更新，省去开销
  }
}

/**  【译】该函数说明注释开始，逐行翻译标签内容，此处属于 SMBus 用途
  * @brief  Selects the specified I2C PEC position.  【译】@brief 选择 PEC 校验字节出现的位置，主要供 SMBus 模式使用
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  I2C_PECPosition: specifies the PEC position.  【译】@param I2C_PECPosition 指定 PEC 的位置，决定校验字节何时到达
  *   This parameter can be one of the following values:  【译】该参数只能取下列两个值之一，分别表示下一个或当前字节
  *     @arg I2C_PECPosition_Next: indicates that the next byte is PEC  【译】@arg I2C_PECPosition_Next 表示下一个字节就是 PEC 校验字节，收到后需要比对
  *     @arg I2C_PECPosition_Current: indicates that current byte is PEC  【译】@arg I2C_PECPosition_Current 表示当前字节就是 PEC 校验字节，立即用于比较
  *       
  * @note    This function configures the same bit (POS) as I2C_NACKPositionConfig()  【译】@note 本函数配置的 POS 位与 NACK 位置配置函数共用同一位
  *          but is intended to be used in SMBUS mode while I2C_NACKPositionConfig()  【译】但本函数面向 SMBUS 模式，那个函数面向普通 I2C 模式
  *          is intended to used in I2C mode.  【译】两者不能同时生效，切换模式时要重新设置这个 POS 位
  *               
  * @retval None  【译】@retval 无返回值，仅修改 CR1 的 POS 位来控制校验字节位置
  */	// 该函数说明注释到此结束，接下来是函数定义，参数顺序与类型不能随意改动
void I2C_PECPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_PECPosition)	// 函数定义：按参数设置 POS 位，确定 PEC 字节在传输中的位置
{
  /* Check the parameters */	// 先检查外设与位置参数，避免非法值破坏 SMBus 校验流程
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用 assert_param 参数合法性检查确认外设编号是 I2C1 或 I2C2
  assert_param(IS_I2C_PEC_POSITION(I2C_PECPosition));	// 检查位置参数是否只取下一个或当前这两个合法值
  if (I2C_PECPosition == I2C_PECPosition_Next)	// 若选择下一个字节为 PEC，则把 POS 位置一，等待校验字节
  {
    /* Next byte in shift register is PEC */	// 移位寄存器中的下一个字节作为校验字节，收到后即可比对
    I2Cx->CR1 |= I2C_PECPosition_Next;	// 置位 CR1 的 POS 位，硬件据此判断校验字节的到达时刻
  }
  else	// 否则表示当前字节就是 PEC，进入清零分支处理校验
  {
    /* Current byte in shift register is PEC */	// 当前字节即 PEC 校验字节，收到后立即与计算值比较
    I2Cx->CR1 &= I2C_PECPosition_Current;	// 用与运算清零 POS 位，使校验字节在当前字节位置被识别
  }
}

/**  【译】该函数说明注释开始，下面逐行翻译标签，内容延续到第八百行之后
  * @brief  Enables or disables the PEC value calculation of the transferred bytes.  【译】@brief 使能或关闭对已传输字节的 PEC 校验值计算，不改变传输方式
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】@param I2Cx 选择 I2C 外设编号，x 为 1 或 2，分别指 I2C1 与 I2C2 两个外设，不可传其他指针
  * @param  NewState: new state of the I2Cx PEC value calculation.  【译】@param NewState PEC 校验计算的新状态，ENABLE 表示开始累计计算
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取 ENABLE 或 DISABLE 这两个状态值，其余说明在第八百行之后
  * @retval None  【译】本函数没有返回值，执行完直接回到调用处，不需要接收结果。
  */
void I2C_CalculatePEC(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：开启或关闭指定I2C的PEC校验计算，参数为外设指针与新状态。
{
  /* Check the parameters */	// 下面两行先做参数合法性检查，这是标准库函数开头的固定套路。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 第一句用宏检查外设指针，确认它只指向I2C1或I2C2这两个外设。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 第二句用宏检查状态参数，确认它只能是使能ENABLE或关闭DISABLE。
  if (NewState != DISABLE)	// 若新状态不是DISABLE，说明调用者要求使能PEC校验功能。
  {
    /* Enable the selected I2C PEC calculation */	// 使能PEC校验后，收发数据时硬件会自动计算并附带校验字节。
    I2Cx->CR1 |= CR1_ENPEC_Set;	// 向控制寄存器CR1的ENPEC位置一，用或等于可保留其它配置位。
  }
  else	// 否则分支说明要关闭PEC校验，转到下面的清零处理。
  {
    /* Disable the selected I2C PEC calculation */	// 关闭PEC校验后，通信过程不再自动附带PEC校验字节。
    I2Cx->CR1 &= CR1_ENPEC_Reset;	// 用与等于清零ENPEC位，掩码已确保只改这一位不影响其它配置。
  }
}

/**
  * @brief  Returns the PEC value for the specified I2C.  【译】函数说明：读取并返回指定I2C外设当前计算出的PEC校验值。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @retval The PEC value.  【译】返回值：本次通信计算出的PEC校验字节数值。
  */
uint8_t I2C_GetPEC(I2C_TypeDef* I2Cx)	// 函数定义：返回指定I2C的PEC值，返回类型是无符号八位整数。
{
  /* Check the parameters */	// 进入函数先检查参数，确认外设指针合法后再去读寄存器。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 用断言确认I2Cx只能是I2C1或I2C2，防止写错外设名字。
  /* Return the selected I2C PEC value */	// 读取状态寄存器SR2中的PEC字段，并把它作为函数结果返回。
  return ((I2Cx->SR2) >> 8);	// 把SR2右移八位取出PEC值，其它状态位被移走丢弃。
}

/**
  * @brief  Enables or disables the specified I2C ARP.  【译】函数说明：使能或关闭指定I2C的ARP地址解析协议功能。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  NewState: new state of the I2Cx ARP.  【译】参数NewState：ARP功能的新状态，即要打开还是关闭它。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只能取ENABLE使能或DISABLE关闭这两种取值。
  * @retval None  【译】本函数没有返回值，只修改控制寄存器里的对应位。
  */
void I2C_ARPCmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：配置ARP位，供SMBus从机做地址解析时使用。
{
  /* Check the parameters */	// 先做参数合法性检查，通过后才允许改动硬件寄存器。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针，只允许指向I2C1或I2C2这两个外设。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 检查状态参数只能取ENABLE或DISABLE，防止传入乱值。
  if (NewState != DISABLE)	// 新状态不是关闭，说明调用者要求使能ARP功能。
  {
    /* Enable the selected I2C ARP */	// 使能ARP后，从机收到地址可以自动比较并给出应答。
    I2Cx->CR1 |= CR1_ENARP_Set;	// 置位CR1中的ENARP位，用或等于保持其它配置位不变。
  }
  else	// 否则分支说明要关闭ARP功能，转到下面的清零处理。
  {
    /* Disable the selected I2C ARP */	// 关闭ARP后，从机不再自动比较和应答收到的地址。
    I2Cx->CR1 &= CR1_ENARP_Reset;	// 清零CR1中的ENARP位，掩码保证只改动这一位。
  }
}

/**
  * @brief  Enables or disables the specified I2C Clock stretching.  【译】函数说明：使能或关闭指定I2C的时钟延展功能。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  NewState: new state of the I2Cx Clock stretching.  【译】参数NewState：时钟延展的新状态，即允许还是禁止它。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数只允许取ENABLE使能或DISABLE关闭两种取值。
  * @retval None  【译】本函数无返回值，只改动控制寄存器中的一个位。
  */
void I2C_StretchClockCmd(I2C_TypeDef* I2Cx, FunctionalState NewState)	// 函数定义：设置是否允许从机拉低时钟线来延展时钟。
{
  /* Check the parameters */	// 先检查参数是否合法，再决定怎么改动寄存器。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 确认外设指针只能是I2C1或I2C2，避免误操作别的外设。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 确认状态参数只能是使能ENABLE或关闭DISABLE，防止写错。
  if (NewState == DISABLE)	// 注意这里判断关闭，因为寄存器位是禁止延展，逻辑相反。
  {
    /* Enable the selected I2C Clock stretching */	// 允许时钟延展，从机来不及处理时会拉低时钟线拖住主机。
    I2Cx->CR1 |= CR1_NOSTRETCH_Set;	// 置位NOSTRETCH位实际是禁止延展，此处注释与代码含义相反。
  }
  else	// 传入ENABLE时走这个分支，表示要允许时钟延展。
  {
    /* Disable the selected I2C Clock stretching */	// 关闭时钟延展，清除NOSTRETCH位，从机不能再拉低时钟。
    I2Cx->CR1 &= CR1_NOSTRETCH_Reset;	// 清零NOSTRETCH位，掩码只影响这一位，其它配置保留。
  }
}

/**
  * @brief  Selects the specified I2C fast mode duty cycle.  【译】函数说明：选择快速模式下时钟低电平与高电平的时间比例。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  I2C_DutyCycle: specifies the fast mode duty cycle.  【译】参数I2C_DutyCycle：指定快速模式下要使用的占空比取值。
  *   This parameter can be one of the following values:  【译】该参数只能取下面列出的两个宏之一，不能随意填数。
  *     @arg I2C_DutyCycle_2: I2C fast mode Tlow/Thigh = 2  【译】取值一：低电平时间是高电平的两倍，比例约二比一。
  *     @arg I2C_DutyCycle_16_9: I2C fast mode Tlow/Thigh = 16/9  【译】取值二：低电平与高电平的时间之比为十六比九。
  * @retval None  【译】本函数没有返回值，只配置时钟控制寄存器里的占空比位。
  */
void I2C_FastModeDutyCycleConfig(I2C_TypeDef* I2Cx, uint16_t I2C_DutyCycle)	// 函数定义：设置CCR寄存器中的占空比位，只在快速模式下有效。
{
  /* Check the parameters */	// 先检查外设指针与占空比参数是否合法，再改寄存器。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 确认外设指针只能是I2C1或I2C2，防止传到别的外设。
  assert_param(IS_I2C_DUTY_CYCLE(I2C_DutyCycle));	// 确认占空比参数只能是两个允许的宏，避免写入非法值。
  if (I2C_DutyCycle != I2C_DutyCycle_16_9)	// 不是十六比九，就按二比一处理，即把占空比位清零。
  {
    /* I2C fast mode Tlow/Thigh=2 */	// 二比一时占空比位清零，用与等于保持其它位不变。
    I2Cx->CCR &= I2C_DutyCycle_2;	// 用与等于清零占空比位，掩码由宏I2C_DutyCycle_2给出。
  }
  else	// 否则分支说明选的是十六比九的占空比，需要置位。
  {
    /* I2C fast mode Tlow/Thigh=16/9 */	// 十六比九时把占空比位置一，得到更短的低电平时间。
    I2Cx->CCR |= I2C_DutyCycle_16_9;	// 置位CCR中的占空比位，实际得到十六比九的时间比例。
  }
}



/**
 * @brief
 ****************************************************************************************
 *
 *                         I2C State Monitoring Functions  【译】这一段是说明文字，介绍I2C状态监测的三种实现方式。
 *                       
 ****************************************************************************************   
 * This I2C driver provides three different ways for I2C state monitoring  【译】本驱动提供三种不同的I2C状态监测方式，可按需求选择。
 *  depending on the application requirements and constraints:  【译】具体选哪一种，取决于应用的实时要求和资源限制。
 *        
 *  
 * 1) Basic state monitoring:  【译】方式一：基础状态监测，用检查事件函数来实现。
 *    Using I2C_CheckEvent() function:  【译】具体做法是调用I2C_CheckEvent检查事件是否匹配。
 *    It compares the status registers (SR1 and SR2) content to a given event  【译】它把状态寄存器SR1和SR2的内容与给定事件逐一比较。
 *    (can be the combination of one or more flags).  【译】这个事件可以是一个标志，也可以是多个标志的组合。
 *    It returns SUCCESS if the current status includes the given flags  【译】若当前状态包含全部所需标志，函数返回成功SUCCESS。
 *    and returns ERROR if one or more flags are missing in the current status.  【译】只要缺少一个所需标志，函数就返回错误ERROR。
 *    - When to use:  【译】下面说明什么场合适合使用这种基础方式。
 *      - This function is suitable for most applications as well as for startup  【译】它适合大多数应用，也适合初始化启动阶段的流程控制。
 *      activity since the events are fully described in the product reference manual  【译】因为各事件的标志组合在产品参考手册中有完整定义。
 *      (RM0008).  【译】该手册编号为RM0008，是STM32F10x系列的完整参考手册。
 *      - It is also suitable for users who need to define their own events.  【译】它也适合需要自己定义事件组合的用户使用。
 *    - Limitations:  【译】下面说明这种基础方式在使用上的局限。
 *      - If an error occurs (ie. error flags are set besides to the monitored flags),  【译】若出错，即除被监测标志外还有错误标志被置位。
 *        the I2C_CheckEvent() function may return SUCCESS despite the communication  【译】此时函数仍可能返回成功，而实际通信已经出错。
 *        hold or corrupted real state.  【译】也就是总线已经挂死，或者数据已经被破坏。
 *        In this case, it is advised to use error interrupts to monitor the error  【译】这种情况下建议改用错误中断来监视出错事件。
 *        events and handle them in the interrupt IRQ handler.  【译】并在对应的中断服务函数里处理这些错误。
 *        
 *        @note  【译】提示：错误管理建议用下面几个函数配合完成。
 *        For error management, it is advised to use the following functions:  【译】即配置错误中断、写中断服务函数、查标志、清标志。
 *          - I2C_ITConfig() to configure and enable the error interrupts (I2C_IT_ERR).  【译】用中断配置函数打开错误中断I2C_IT_ERR，才能及时发现。
 *          - I2Cx_ER_IRQHandler() which is called when the error interrupt occurs.  【译】错误中断发生时，硬件会调用带ER后缀的中断服务函数。
 *            Where x is the peripheral instance (I2C1, I2C2 ...)  【译】其中x是外设编号，例如数字一对应I2C1的错误中断。
 *          - I2C_GetFlagStatus() or I2C_GetITStatus() to be called into I2Cx_ER_IRQHandler()  【译】在中断服务函数里用查标志或查中断状态的函数判断原因。
 *            in order to determine which error occured.  【译】这样就能确定究竟是哪一种错误发生了。
 *          - I2C_ClearFlag() or I2C_ClearITPendingBit() and/or I2C_SoftwareResetCmd()  【译】再用清标志、清中断挂起位或软件复位函数来处理。
 *            and/or I2C_GenerateStop() in order to clear the error flag and source,  【译】必要时产生停止条件，把错误标志和错误源一起清掉。
 *            and return to correct communication status.  【译】处理后让总线回到正常的通信状态，可以继续收发。
 *            
 *
 *  2) Advanced state monitoring:  【译】方式二：高级状态监测，一次读回两个状态寄存器的内容。
 *     Using the function I2C_GetLastEvent() which returns the image of both status  【译】调用取最近事件的函数，可以取回两个状态寄存器的镜像。
 *     registers in a single word (uint32_t) (Status Register 2 value is shifted left  【译】结果拼成一个三十二位字，SR2左移十六位后放在高半部分。
 *     by 16 bits and concatenated to Status Register 1).  【译】再与SR1按位或拼接，得到完整的事件数值。
 *     - When to use:  【译】下面说明适合使用这种高级方式的场合。
 *       - This function is suitable for the same applications above but it allows to  【译】它适用场合与方式一相同，但能弥补方式一的不足。
 *         overcome the mentioned limitation of I2C_GetFlagStatus() function.  【译】也就是能克服前面提到的误判为成功的局限。
 *         The returned value could be compared to events already defined in the  【译】返回值可与库中已经定义好的事件宏直接比较。
 *         library (stm32f10x_i2c.h) or to custom values defined by user.  【译】这些事件宏在头文件stm32f10x_i2c.h中已经定义好。
 *       - This function is suitable when multiple flags are monitored at the same time.  【译】需要同时监测多个标志时，这种方式用起来最方便。
 *       - At the opposite of I2C_CheckEvent() function, this function allows user to  【译】与方式一不同，本方式允许用户自己决定判定标准。
 *         choose when an event is accepted (when all events flags are set and no  【译】可以要求全部事件标志都置位且没有多余标志被置位。
 *         other flags are set or just when the needed flags are set like  【译】也可以只要求所需标志置位，与方式一的判定相同。
 *         I2C_CheckEvent() function).  【译】后者就是检查事件函数所用的宽松判定方式。
 *     - Limitations:  【译】下面说明这种高级方式在使用上的局限。
 *       - User may need to define his own events.  【译】用户可能需要自己定义事件组合的宏，略显麻烦。
 *       - Same remark concerning the error management is applicable for this  【译】错误管理方面的注意事项与方式一完全相同。
 *         function if user decides to check only regular communication flags (and  【译】若只检查常规通信标志而忽略错误标志，仍有风险。
 *         ignores error flags).  【译】就可能漏掉总线错误，导致误判通信正常。
 *     
 *
 *  3) Flag-based state monitoring:  【译】方式三：基于单个标志的监测，直接查某一位的状态。
 *     Using the function I2C_GetFlagStatus() which simply returns the status of  【译】调用查标志函数，直接返回单个标志是置位还是复位。
 *     one single flag (ie. I2C_FLAG_RXNE ...).  【译】例如接收寄存器非空标志，用来判断有没有数据可读。
 *     - When to use:  【译】下面说明这种方式在什么场合下比较好用。
 *        - This function could be used for specific applications or in debug phase.  【译】可用于特定应用，也常在调试阶段临时查看某个标志。
 *        - It is suitable when only one flag checking is needed (most I2C events  【译】只需查一个标志时适用，但多数I2C事件要靠多个标志。
 *          are monitored through multiple flags).  【译】因为一个事件往往由几个标志共同表示。
 *     - Limitations:  【译】下面说明这种方式使用中存在的问题。
 *        - When calling this function, the Status register is accessed. Some flags are  【译】调用它会读状态寄存器，而有些标志一读就被自动清除。
 *          cleared when the status register is accessed. So checking the status  【译】所以查一个标志时，可能把别的标志顺手清掉。
 *          of one Flag, may clear other ones.  【译】这就是读状态寄存器带来的副作用，需要特别小心。
 *        - Function may need to be called twice or more in order to monitor one  【译】因此判断一个事件可能要连续调用两次或更多次。
 *          single event.  【译】只调用一次往往得不到可靠的结论，需要多读几次。
 *
 *  For detailed description of Events, please refer to section I2C_Events in  【译】各事件的详细定义请看头文件中关于I2C事件的那一节。
 *  stm32f10x_i2c.h file.  【译】这一节的内容位于头文件stm32f10x_i2c.h里面，可以对照代码看。
 *  
 */

/**
 * 
 *  1) Basic state monitoring  【译】下面开始是方式一基础状态监测的函数实现代码。
 *******************************************************************************
 */

/**
  * @brief  Checks whether the last I2Cx Event is equal to the one passed  【译】函数说明：检查最近一次I2C事件是否等于传入的事件。
  *   as parameter.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2C_EVENT：指定要拿来比对的事件宏，可用多个标志组合。
  * @param  I2C_EVENT: specifies the event to be checked.  【译】该参数可以取下面列出的事件宏中的任意一个。
  *   This parameter can be one of the following values:  【译】从机发送模式下地址匹配的事件，对应事件EV1。
  *     @arg I2C_EVENT_SLAVE_TRANSMITTER_ADDRESS_MATCHED           : EV1  【译】从机接收模式下地址匹配的事件，同样对应EV1。
  *     @arg I2C_EVENT_SLAVE_RECEIVER_ADDRESS_MATCHED              : EV1  【译】从机发送时第二个地址匹配的事件，也归入EV1。
  *     @arg I2C_EVENT_SLAVE_TRANSMITTER_SECONDADDRESS_MATCHED     : EV1  【译】从机接收时第二个地址匹配的事件，也归入EV1。
  *     @arg I2C_EVENT_SLAVE_RECEIVER_SECONDADDRESS_MATCHED        : EV1  【译】从机收到广播呼叫地址并匹配的事件，属于EV1。
  *     @arg I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED            : EV1  【译】从机成功收到一个字节数据的事件，对应EV2。
  *     @arg I2C_EVENT_SLAVE_BYTE_RECEIVED                         : EV2  【译】双地址标志与收到字节组合成的事件，仍属EV2。
  *     @arg (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_DUALF)      : EV2  【译】广播呼叫标志与收到字节组合成的事件，仍属EV2。
  *     @arg (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_GENCALL)    : EV2  【译】从机成功发送完一个字节数据的事件，对应EV3。
  *     @arg I2C_EVENT_SLAVE_BYTE_TRANSMITTED                      : EV3  【译】双地址标志与发送完成组合成的事件，仍属EV3。
  *     @arg (I2C_EVENT_SLAVE_BYTE_TRANSMITTED | I2C_FLAG_DUALF)   : EV3  【译】广播呼叫标志与发送完成组合成的事件，仍属EV3。
  *     @arg (I2C_EVENT_SLAVE_BYTE_TRANSMITTED | I2C_FLAG_GENCALL) : EV3  【译】从机应答失败的事件，是EV3之后补充的判断条件。
  *     @arg I2C_EVENT_SLAVE_ACK_FAILURE                           : EV3_2  【译】从机检测到停止条件的事件，对应事件EV4，用于结束接收。
  *     @arg I2C_EVENT_SLAVE_STOP_DETECTED                         : EV4  【译】主机发出起始条件之后的事件，对应EV5。
  *     @arg I2C_EVENT_MASTER_MODE_SELECT                          : EV5  【译】主机发送模式的地址已发出并被应答，对应EV6。
  *     @arg I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED            : EV6  【译】主机接收模式的地址已发出并被应答，对应EV6。
  *     @arg I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED               : EV6  【译】主机收到一个字节数据的事件，对应EV7。
  *     @arg I2C_EVENT_MASTER_BYTE_RECEIVED                        : EV7  【译】主机正在发送数据、寄存器为空的事件，对应EV8。
  *     @arg I2C_EVENT_MASTER_BYTE_TRANSMITTING                    : EV8  【译】主机一个字节发送结束的事件，是EV8的第二阶段。
  *     @arg I2C_EVENT_MASTER_BYTE_TRANSMITTED                     : EV8_2  【译】主机发送十位地址头完成的事件，对应EV9。
  *     @arg I2C_EVENT_MASTER_MODE_ADDRESS10                       : EV9
  *  【译】提示：各事件的含义请查阅头文件里的事件说明部分。
  * @note: For detailed description of Events, please refer to section  【译】这些事件说明的具体位置在头文件事件章节里。
  *    I2C_Events in stm32f10x_i2c.h file.
  *  【译】返回值是错误状态枚举类型的取值，只有两种可能。
  * @retval An ErrorStatus enumeration value:  【译】返回SUCCESS表示最近事件与传入的事件一致。
  * - SUCCESS: Last event is equal to the I2C_EVENT  【译】返回ERROR表示最近事件与传入的事件不一致。
  * - ERROR: Last event is different from the I2C_EVENT
  */	// 函数定义：比对当前状态与给定事件，返回成功或失败。
ErrorStatus I2C_CheckEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT)
{	// 定义变量保存拼好的最近事件值，先清零再使用。
  uint32_t lastevent = 0;	// 定义两个变量分别暂存SR1和SR2的读取结果。
  uint32_t flag1 = 0, flag2 = 0;	// 状态变量默认置为错误，即先假定两事件不匹配。
  ErrorStatus status = ERROR;
	// 下面两句检查外设指针与事件参数是否合法。
  /* Check the parameters */	// 确认外设指针只能是I2C1或I2C2，防止误写寄存器。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 确认事件宏是库中允许的取值，避免拼错宏名。
  assert_param(IS_I2C_EVENT(I2C_EVENT));
	// 连续读取两个状态寄存器，取得当前状态的快照。
  /* Read the I2Cx status register */	// 读SR1并存入变量，读的动作会清除其中部分标志。
  flag1 = I2Cx->SR1;	// 再读SR2存入另一个变量，两句的先后顺序不能颠倒。
  flag2 = I2Cx->SR2;	// 把SR2整体左移十六位，为拼接到高半部分做准备。
  flag2 = flag2 << 16;
	// 把两个寄存器的值拼在一起，并只保留真正的标志位。
  /* Get the last event value from I2C status register */	// 按位或合并后与掩码相与，过滤掉无效位得到事件值。
  lastevent = (flag1 | flag2) & FLAG_Mask;
	// 判断最近事件中是否包含全部所需的事件标志。
  /* Check whether the last event contains the I2C_EVENT */	// 用与运算取交集，结果等于原事件说明全部匹配。
  if ((lastevent & I2C_EVENT) == I2C_EVENT)
  {	// 匹配成功，把状态变量改为成功，准备返回。
    /* SUCCESS: last event is equal to I2C_EVENT */	// 记录成功标志，供函数末尾统一返回时使用。
    status = SUCCESS;
  }	// 否则说明至少缺少一个标志，判定为不匹配。
  else
  {	// 不匹配时保持错误状态，这里再写一次便于阅读。
    /* ERROR: last event is different from I2C_EVENT */	// 明确赋值为错误，防止以后改动代码时遗漏。
    status = ERROR;
  }	// 把最终状态返回给调用者，供其决定下一步动作。
  /* Return status */	// 返回成功或错误，调用者据此分支处理后续流程。
  return status;
}

/**
 *  【译】下面开始是方式二高级状态监测的函数实现代码。
 *  2) Advanced state monitoring
 *******************************************************************************
 */

/**  【译】函数说明：返回最近一次I2C事件的完整数值。
  * @brief  Returns the last I2Cx Event.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.
  *  【译】提示：事件各标志的含义请查阅头文件里的说明。
  * @note: For detailed description of Events, please refer to section  【译】具体内容位于头文件stm32f10x_i2c.h的事件章节中间。
  *    I2C_Events in stm32f10x_i2c.h file.
  *  【译】返回值就是拼好的最近事件值，类型为三十二位无符号数。
  * @retval The last event
  */	// 函数定义：把SR1和SR2拼成一个字返回，本身不做判断。
uint32_t I2C_GetLastEvent(I2C_TypeDef* I2Cx)
{	// 定义事件变量并清零，准备存放拼接后的结果。
  uint32_t lastevent = 0;	// 定义两个临时变量，分别用来存放两个状态寄存器的值。
  uint32_t flag1 = 0, flag2 = 0;
	// 进入函数先检查外设指针是否合法，再读寄存器。
  /* Check the parameters */	// 确认外设指针只能是I2C1或I2C2，避免误操作。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));
	// 连续读取两个状态寄存器，取得当前状态的快照。
  /* Read the I2Cx status register */	// 读SR1存入变量，注意读操作会影响其中部分标志。
  flag1 = I2Cx->SR1;	// 再读SR2，两句顺序必须是先SR1后SR2，不能颠倒。
  flag2 = I2Cx->SR2;	// 将SR2左移十六位，腾出低半部分给SR1使用。
  flag2 = flag2 << 16;
	// 合并两个寄存器的值，并去掉其中的无效位。
  /* Get the last event value from I2C status register */	// 按位或拼接后与掩码相与，只保留标志相关的位。
  lastevent = (flag1 | flag2) & FLAG_Mask;
	// 把事件值原样返回，由调用者自己比较判断。
  /* Return status */	// 直接返回三十二位事件值，不做成功或失败的判定。
  return lastevent;
}

/**
 *  【译】下面开始是方式三单标志监测的函数实现代码。
 *  3) Flag-based state monitoring
 *******************************************************************************
 */

/**  【译】函数说明：检查指定的I2C标志位当前是否被置位。
  * @brief  Checks whether the specified I2C flag is set or not.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2C_FLAG：指定要查询的标志宏名字，来自头文件。
  * @param  I2C_FLAG: specifies the flag to check.  【译】该参数可以取下面列出的标志宏中的任意一个。
  *   This parameter can be one of the following values:  【译】双地址标志，仅在从机模式下才有意义。
  *     @arg I2C_FLAG_DUALF: Dual flag (Slave mode)  【译】SMBus主机头标志，只在从机模式下由硬件置位。
  *     @arg I2C_FLAG_SMBHOST: SMBus host header (Slave mode)  【译】SMBus默认地址头标志，只在从机模式下使用。
  *     @arg I2C_FLAG_SMBDEFAULT: SMBus default header (Slave mode)  【译】广播呼叫地址头标志，只在从机模式下使用。
  *     @arg I2C_FLAG_GENCALL: General call header flag (Slave mode)  【译】发送或接收方向标志，置位表示发送，复位表示接收。
  *     @arg I2C_FLAG_TRA: Transmitter/Receiver flag  【译】总线忙标志，置位说明总线上正在进行通信。
  *     @arg I2C_FLAG_BUSY: Bus busy flag  【译】主从模式标志，置位表示当前芯片是主机。
  *     @arg I2C_FLAG_MSL: Master/Slave flag  【译】SMBus告警标志，表示从机向主机发出告警请求。
  *     @arg I2C_FLAG_SMBALERT: SMBus Alert flag  【译】超时或低电平时间错误标志，属于总线错误的一种。
  *     @arg I2C_FLAG_TIMEOUT: Timeout or Tlow error flag  【译】接收数据的PEC校验错误标志，说明校验不通过。
  *     @arg I2C_FLAG_PECERR: PEC error in reception flag  【译】上溢或下溢标志，只在从机模式下出现。
  *     @arg I2C_FLAG_OVR: Overrun/Underrun flag (Slave mode)  【译】应答失败标志，通常表示从机没有给出应答。
  *     @arg I2C_FLAG_AF: Acknowledge failure flag  【译】仲裁丢失标志，只在主机模式下出现。
  *     @arg I2C_FLAG_ARLO: Arbitration lost flag (Master mode)  【译】总线错误标志，多因起始或停止条件出现异常。
  *     @arg I2C_FLAG_BERR: Bus error flag  【译】发送数据寄存器为空标志，表示可以写入下一个字节。
  *     @arg I2C_FLAG_TXE: Data register empty flag (Transmitter)  【译】接收数据寄存器非空标志，表示有数据可以读取。
  *     @arg I2C_FLAG_RXNE: Data register not empty (Receiver) flag  【译】停止条件检测标志，只在从机模式下使用。
  *     @arg I2C_FLAG_STOPF: Stop detection flag (Slave mode)  【译】十位地址头已发送标志，只在主机模式下使用。
  *     @arg I2C_FLAG_ADD10: 10-bit header sent flag (Master mode)  【译】字节传输完成标志，表示一个字节的收发已经结束。
  *     @arg I2C_FLAG_BTF: Byte transfer finished flag  【译】主机时表示地址已发送，从机时表示地址已匹配。
  *     @arg I2C_FLAG_ADDR: Address sent flag (Master mode) "ADSL"  【译】从机模式下这一位表示地址匹配，手册中称为ENDA。
  *   Address matched flag (Slave mode)"ENDA"  【译】起始条件已发送标志，只在主机模式下有效。
  *     @arg I2C_FLAG_SB: Start bit flag (Master mode)  【译】返回值是标志的新状态，置位时返回SET，复位时返回RESET。
  * @retval The new state of I2C_FLAG (SET or RESET).
  */	// 函数定义：查询单个标志位，返回置位或复位状态。
FlagStatus I2C_GetFlagStatus(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG)
{	// 定义返回变量并默认复位，即先假定该标志没有置位。
  FlagStatus bitstatus = RESET;	// 定义寄存器编号和基地址变量，两个都先清零。
  __IO uint32_t i2creg = 0, i2cxbase = 0;
	// 先检查外设指针和标志参数是否合法，再访问寄存器。
  /* Check the parameters */	// 确认外设指针只能是I2C1或I2C2，防止越界访问。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 确认标志宏在允许范围内，避免把非法值当地址用。
  assert_param(IS_I2C_GET_FLAG(I2C_FLAG));
	// 把外设指针转换成整数，作为寄存器基地址使用。
  /* Get the I2Cx peripheral base address */	// 强制类型转换得到外设基地址，后面加偏移就能定位。
  i2cxbase = (uint32_t)I2Cx;
	// 从标志宏的高四位取出它属于哪一个状态寄存器。
  /* Read flag register index */	// 右移二十八位得到寄存器编号，非零表示在SR1里面。
  i2creg = I2C_FLAG >> 28;
	// 用掩码去掉高位的编号，只留下真正的位掩码。
  /* Get bit[23:0] of the flag */	// 与掩码相与，把高四位清零，得到干净的位掩码。
  I2C_FLAG &= FLAG_Mask;
	// 编号非零说明这个标志位于SR1寄存器中。
  if(i2creg != 0)
  {	// 在基地址上加偏移，得到SR1寄存器的地址。
    /* Get the I2Cx SR1 register address */	// SR1相对外设基地址的偏移是十六进制的十四。
    i2cxbase += 0x14;
  }	// 编号为零说明这个标志位于SR2寄存器中。
  else
  {	// 因为SR2的位只占低十六位，所以掩码要右移对齐。
    /* Flag in I2Cx SR2 Register */	// 右移十六位，把SR2相关的位对齐到低半部分。
    I2C_FLAG = (uint32_t)(I2C_FLAG >> 16);	// 在基地址上加偏移，得到SR2寄存器的地址。
    /* Get the I2Cx SR2 register address */	// SR2相对外设基地址的偏移是十六进制的十八。
    i2cxbase += 0x18;
  }
	// 把地址转成寄存器指针读出数值，再与掩码相与判断。
  if(((*(__IO uint32_t *)i2cxbase) & I2C_FLAG) != (uint32_t)RESET)
  {	// 相与结果非零，说明该标志位当前是置位状态。
    /* I2C_FLAG is set */	// 记录为置位，函数最后把这个值返回给调用者。
    bitstatus = SET;
  }	// 否则说明该标志位为零，也就是处于复位状态。
  else
  {	// 标志没有置位，返回变量保持复位状态不变。
    /* I2C_FLAG is reset */	// 记录为复位，与默认值一致，写出来更清楚。
    bitstatus = RESET;
  }
	// 把查到的标志状态返回给调用者使用。
  /* Return the I2C_FLAG status */	// 返回置位SET或复位RESET，调用者据此分支处理后续程序。
  return  bitstatus;
}



/**  【译】函数说明：清除指定I2C外设中已经挂起的标志位。
  * @brief  Clears the I2Cx's pending flags.  【译】参数I2Cx：x可以取数字1或2，用来选择I2C1还是I2C2外设。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数I2C_FLAG：指定要清除的标志，可以多个一起组合。
  * @param  I2C_FLAG: specifies the flag to clear.  【译】该参数可以是下列标志宏的任意按位组合，用或连接。
  *   This parameter can be any combination of the following values:  【译】清除SMBus告警标志，向该位写零就能清掉。
  *     @arg I2C_FLAG_SMBALERT: SMBus Alert flag  【译】清除超时或低电平时间错误标志，总线异常后要清掉。
  *     @arg I2C_FLAG_TIMEOUT: Timeout or Tlow error flag  【译】清除PEC校验错误标志，表示已经处理完这次错误。
  *     @arg I2C_FLAG_PECERR: PEC error in reception flag  【译】清除从机模式下的上溢或下溢标志，避免数据错位。
  *     @arg I2C_FLAG_OVR: Overrun/Underrun flag (Slave mode)  【译】清除应答失败标志，主机常用它跳过没有应答的器件。
  *     @arg I2C_FLAG_AF: Acknowledge failure flag  【译】清除仲裁丢失标志，恢复主机的通信控制权。
  *     @arg I2C_FLAG_ARLO: Arbitration lost flag (Master mode)  【译】清除总线错误标志，总线异常后必须清掉。
  *     @arg I2C_FLAG_BERR: Bus error flag
  *  【译】提示：下面说明两个不能直接写零清除的标志。
  * @note  【译】停止检测标志要靠读SR1再写CR1的软件序列来清除。
  *   - STOPF (STOP detection) is cleared by software sequence: a read operation  【译】即先读一次SR1，再由后面的写操作配合完成清除。
  *     to I2C_SR1 register (I2C_GetFlagStatus()) followed by a write operation  【译】接着写CR1重新使能外设，标志才真正被清除。
  *     to I2C_CR1 register (I2C_Cmd() to re-enable the I2C peripheral).  【译】十位地址头标志也要靠读SR1的软件序列来清除。
  *   - ADD10 (10-bit header sent) is cleared by software sequence: a read  【译】先读SR1，然后需要向数据寄存器写入地址的第二字节。
  *     operation to I2C_SR1 (I2C_GetFlagStatus()) followed by writing the  【译】也就是把地址的第二个字节写进DR寄存器里。
  *     second byte of the address in DR register.
  *   - BTF (Byte Transfer Finished) is cleared by software sequence: a read  【译】BTF 字节传输完成标志位的清除办法：先读取状态寄存器一
  *     operation to I2C_SR1 register (I2C_GetFlagStatus()) followed by a  【译】再对数据寄存器执行一次读或写操作，这两步顺序不可颠倒。
  *     read/write to I2C_DR register (I2C_SendData()).  【译】实际调用时先取标志，再调发送数据函数，顺序必须一致。
  *   - ADDR (Address sent) is cleared by software sequence: a read operation to  【译】ADDR 地址发送完成标志位的清除办法：先读取状态寄存器一
  *     I2C_SR1 register (I2C_GetFlagStatus()) followed by a read operation to  【译】随后再读取状态寄存器二，读寄存器二这一动作即可清标志。
  *     I2C_SR2 register ((void)(I2Cx->SR2)).  【译】代码中对寄存器二直接取值后丢弃，靠这次访问完成清除。
  *   - SB (Start Bit) is cleared software sequence: a read operation to I2C_SR1  【译】SB 起始位标志位的清除办法：先读取状态寄存器一
  *     register (I2C_GetFlagStatus()) followed by a write operation to I2C_DR  【译】再向数据寄存器写入一次数据，用发数据的动作完成清除。
  *     register  (I2C_SendData()).  【译】因此先查标志再发数据，两次操作缺一不可，不能省略。
  * @retval None  【译】返回值说明：无，本函数只负责清除标志，不返回任何结果。
  */
void I2C_ClearFlag(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG)	// 函数 I2C_ClearFlag 的定义，参数为外设指针与待清标志。
{
  uint32_t flagpos = 0;	// 定义局部变量 flagpos，用来存放标志位在寄存器中的位置。
  /* Check the parameters */	// 以下为参数合法性检查，只有定义了断言宏才会真正生效。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查传入的外设指针是否合法，只允许 1 号或 2 号外设。
  assert_param(IS_I2C_CLEAR_FLAG(I2C_FLAG));	// 检查待清标志是否属于本函数允许清除的那几个标志之一。
  /* Get the I2C flag position */	// 取得待清标志在寄存器中的具体位位置，供后面取反使用。
  flagpos = I2C_FLAG & FLAG_Mask;	// 用掩码取出标志的低位，得到一个只含目标位的位图。
  /* Clear the selected I2C flag */	// 向状态寄存器一写入反码，把对应位写零完成清除。
  I2Cx->SR1 = (uint16_t)~flagpos;	// 取反后目标位为零其余位为一，写一的位保持原状不变。
}

/**
  * @brief  Checks whether the specified I2C interrupt has occurred or not.  【译】简要说明：检查指定的 I2C 中断是否已发生，返回置位或复位。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数 I2Cx 选择 I2C 外设，x 只能取 1 或 2，对应两个外设。
  * @param  I2C_IT: specifies the interrupt source to check.  【译】参数 I2C_IT 指定要检查的中断源，一次只能传入一个取值。
  *   This parameter can be one of the following values:  【译】该参数可以取下面列出的任意一个值，含义逐条说明。
  *     @arg I2C_IT_SMBALERT: SMBus Alert flag  【译】取值 I2C_IT_SMBALERT 系统管理总线告警事件对应的中断源。
  *     @arg I2C_IT_TIMEOUT: Timeout or Tlow error flag  【译】取值 I2C_IT_TIMEOUT 超时或低电平时间过长错误的中断源。
  *     @arg I2C_IT_PECERR: PEC error in reception flag  【译】取值 I2C_IT_PECERR 接收时包错误校验失败对应的中断源。
  *     @arg I2C_IT_OVR: Overrun/Underrun flag (Slave mode)  【译】取值 I2C_IT_OVR 从机模式下溢出或欠载错误的中断源。
  *     @arg I2C_IT_AF: Acknowledge failure flag  【译】取值 I2C_IT_AF 从机应答失败，即没有收到应答的中断源。
  *     @arg I2C_IT_ARLO: Arbitration lost flag (Master mode)  【译】取值 I2C_IT_ARLO 主机模式下总线仲裁丢失对应的中断源。
  *     @arg I2C_IT_BERR: Bus error flag  【译】取值 I2C_IT_BERR 总线出错，检测到非法起始或停止的中断源。
  *     @arg I2C_IT_TXE: Data register empty flag (Transmitter)  【译】取值 I2C_IT_TXE 发送时数据寄存器为空，可写新数据的中断源。
  *     @arg I2C_IT_RXNE: Data register not empty (Receiver) flag  【译】取值 I2C_IT_RXNE 接收时数据寄存器非空，可读数据的中断源。
  *     @arg I2C_IT_STOPF: Stop detection flag (Slave mode)  【译】取值 I2C_IT_STOPF 从机模式下检测到停止条件对应的中断源。
  *     @arg I2C_IT_ADD10: 10-bit header sent flag (Master mode)  【译】取值 I2C_IT_ADD10 主机模式下十位地址头已发送的中断源。
  *     @arg I2C_IT_BTF: Byte transfer finished flag  【译】取值 I2C_IT_BTF 一个字节传输完成，可进行下一步的中断源。
  *     @arg I2C_IT_ADDR: Address sent flag (Master mode) "ADSL"  【译】取值 I2C_IT_ADDR 主机模式下地址已发送标志，库内记为 ADSL。
  *                       Address matched flag (Slave mode)"ENDAD"  【译】同一标志在从机模式下表示地址已匹配，库内记为 ENDAD。
  *     @arg I2C_IT_SB: Start bit flag (Master mode)  【译】取值 I2C_IT_SB 主机模式下已产生起始位对应的中断源。
  * @retval The new state of I2C_IT (SET or RESET).  【译】返回值：该中断的新状态，取值为置位或复位两种之一。
  */
ITStatus I2C_GetITStatus(I2C_TypeDef* I2Cx, uint32_t I2C_IT)	// 函数 I2C_GetITStatus 的定义，用于查询某个中断是否发生。
{
  ITStatus bitstatus = RESET;	// 定义局部变量 bitstatus 存放结果，先默认设为复位状态。
  uint32_t enablestatus = 0;	// 定义局部变量 enablestatus，用来暂存中断使能位的值。

  /* Check the parameters */	// 以下开始做参数合法性检查，先确认外设指针是否可用。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针是否合法，只允许 1 号或 2 号 I2C 外设。
  assert_param(IS_I2C_GET_IT(I2C_IT));	// 检查传入的中断源是否属于本函数支持的那几种中断。

  /* Check if the interrupt source is enabled or not */	// 判断该中断源在控制寄存器二中是否已经被使能打开。
  enablestatus = (uint32_t)(((I2C_IT & ITEN_Mask) >> 16) & (I2Cx->CR2)) ;	// 取出中断号高十六位里的使能位，与寄存器二做按位与运算。
  
  /* Get bit[23:0] of the flag */	// 取出标志部分用到的低二十四位，也就是标志位掩码范围。
  I2C_IT &= FLAG_Mask;	// 用掩码把中断号中的高位清掉，只保留标志位信息。

  /* Check the status of the specified I2C flag */	// 查看状态寄存器一中对应的标志位是否真的被置起。
  if (((I2Cx->SR1 & I2C_IT) != (uint32_t)RESET) && enablestatus)	// 标志已置位且该中断已使能，两个条件同时成立才算发生。
  {
    /* I2C_IT is set */	// 条件成立，说明中断确实已经发生，结果记为置位状态。
    bitstatus = SET;	// 把返回值变量设为置位，代表该中断处于有效状态。
  }
  else	// 否则说明中断未发生或未使能，走下面的分支来处理。
  {
    /* I2C_IT is reset */	// 中断未发生，或者虽然标志置位但该中断源没有使能。
    bitstatus = RESET;	// 把返回值变量设为复位，代表该中断当前处于无效状态。
  }
  /* Return the I2C_IT status */	// 把查询结果返回给调用者，供上层判断后做相应处理。
  return  bitstatus;	// 函数返回中断状态，调用处用判断语句即可分支处理。
}

/**
  * @brief  Clears the I2Cx�s interrupt pending bits.  【译】简要说明：清除指定 I2C 外设的中断挂起位，即中断标志。
  * @param  I2Cx: where x can be 1 or 2 to select the I2C peripheral.  【译】参数 I2Cx 选择 I2C 外设，x 只能取 1 或 2，共两个外设。
  * @param  I2C_IT: specifies the interrupt pending bit to clear.  【译】参数 I2C_IT 指定要清除的中断挂起位，可多个组合传入。
  *   This parameter can be any combination of the following values:  【译】该参数可以是下面几个取值的任意按位组合，能同时清多位。
  *     @arg I2C_IT_SMBALERT: SMBus Alert interrupt  【译】取值 I2C_IT_SMBALERT 系统管理总线告警事件对应的中断。
  *     @arg I2C_IT_TIMEOUT: Timeout or Tlow error interrupt  【译】取值 I2C_IT_TIMEOUT 超时或低电平时间过长错误对应的中断。
  *     @arg I2C_IT_PECERR: PEC error in reception  interrupt  【译】取值 I2C_IT_PECERR 接收时包错误校验失败对应的中断。
  *     @arg I2C_IT_OVR: Overrun/Underrun interrupt (Slave mode)  【译】取值 I2C_IT_OVR 从机模式下溢出或欠载错误对应的中断。
  *     @arg I2C_IT_AF: Acknowledge failure interrupt  【译】取值 I2C_IT_AF 从机应答失败，即没有收到应答对应的中断。
  *     @arg I2C_IT_ARLO: Arbitration lost interrupt (Master mode)  【译】取值 I2C_IT_ARLO 主机模式下总线仲裁丢失对应的中断。
  *     @arg I2C_IT_BERR: Bus error interrupt  【译】取值 I2C_IT_BERR 总线出错，检测到非法起始或停止对应的中断。
  *   
  * @note  【译】注意事项：下面几条说明各标志的清除顺序，必须照着做。
  *   - STOPF (STOP detection) is cleared by software sequence: a read operation  【译】STOPF 停止条件检测标志的清除顺序：先读状态寄存器一。
  *     to I2C_SR1 register (I2C_GetITStatus()) followed by a write operation to  【译】随后再写控制寄存器一，通过重新使能外设来完成清除。
  *     I2C_CR1 register (I2C_Cmd() to re-enable the I2C peripheral).  【译】也就是先查标志，再调用外设使能函数重新打开 I2C 外设。
  *   - ADD10 (10-bit header sent) is cleared by software sequence: a read  【译】ADD10 十位地址头已发送标志的清除顺序：先读状态寄存器一。
  *     operation to I2C_SR1 (I2C_GetITStatus()) followed by writing the second  【译】再把地址的第二个字节写入数据寄存器，即可清除该标志。
  *     byte of the address in I2C_DR register.  【译】代码上表现为查完标志后再调一次发送数据函数写入地址。
  *   - BTF (Byte Transfer Finished) is cleared by software sequence: a read  【译】BTF 字节传输完成标志的清除顺序：先读状态寄存器一。
  *     operation to I2C_SR1 register (I2C_GetITStatus()) followed by a  【译】此后对数据寄存器做一次读或写操作，标志才会被清除。
  *     read/write to I2C_DR register (I2C_SendData()).  【译】即先查标志再调发送数据函数，中间不能插入别的操作。
  *   - ADDR (Address sent) is cleared by software sequence: a read operation to  【译】ADDR 地址发送完成标志的清除顺序：先读状态寄存器一。
  *     I2C_SR1 register (I2C_GetITStatus()) followed by a read operation to  【译】随后再读状态寄存器二，用这次读取动作把该标志清掉。
  *     I2C_SR2 register ((void)(I2Cx->SR2)).  【译】代码中对寄存器二直接取值并丢弃，靠这次访问完成清除。
  *   - SB (Start Bit) is cleared by software sequence: a read operation to  【译】SB 起始位标志的清除顺序：先读状态寄存器一。
  *     I2C_SR1 register (I2C_GetITStatus()) followed by a write operation to  【译】再向数据寄存器写入一次数据，用发送动作完成清除。
  *     I2C_DR register (I2C_SendData()).  【译】实际调用时先查标志再发数据，两次操作缺一不可。
  * @retval None  【译】返回值说明：无，本函数只清挂起位，不返回任何结果。
  */
void I2C_ClearITPendingBit(I2C_TypeDef* I2Cx, uint32_t I2C_IT)	// 函数 I2C_ClearITPendingBit 的定义，参数为外设与待清中断。
{
  uint32_t flagpos = 0;	// 定义局部变量 flagpos，存放待清中断位在寄存器中的位置。
  /* Check the parameters */	// 以下为参数合法性检查，确认外设指针与中断参数都可用。
  assert_param(IS_I2C_ALL_PERIPH(I2Cx));	// 检查外设指针是否合法，只允许 1 号或 2 号 I2C 外设。
  assert_param(IS_I2C_CLEAR_IT(I2C_IT));	// 检查待清除的中断位是否属于本函数允许清除的那几位。
  /* Get the I2C flag position */	// 取得待清中断位在寄存器中的具体位置，供后续取反使用。
  flagpos = I2C_IT & FLAG_Mask;	// 用掩码取出低位部分，只留标志位，去掉使能位等高位。
  /* Clear the selected I2C flag */	// 最后向状态寄存器一写入反码，把对应位写零完成清除。
  I2Cx->SR1 = (uint16_t)~flagpos;	// 取反后目标位为零其余位为一，写一的位保持原状不变。
}

/**
  * @}  【译】文档分组结束标记，表示本组函数的说明文字到此结束。
  */ 

/**
  * @}  【译】文档分组结束标记，继续关闭上一层分组，属于格式标记。
  */ 

/**
  * @}  【译】最外层分组结束标记，整个文件的对外接口说明到此收尾。
  */ 

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾标记，声明本文件版权归意法半导体公司所有。
