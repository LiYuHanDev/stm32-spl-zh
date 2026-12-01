/**  【译】文件头注释开始，用来写本文件的文件名、作者与版本等信息
  ******************************************************************************  【译】注释框的装饰分隔线，只起排版美化作用，不参与程序编译
  * @file    stm32f10x_gpio.c  【译】文件名声明：本文件是 GPIO 通用输入输出口的驱动源码文件
  * @author  MCD Application Team  【译】作者声明：本文件由 ST 公司 MCD 应用团队编写
  * @version V3.5.0  【译】版本号声明：本文件所属标准外设库版本为 V3.5.0
  * @date    11-March-2011  【译】日期声明：本文件发布于 2011 年 3 月 11 日，属于旧版库
  * @brief   This file provides all the GPIO firmware functions.  【译】简要说明：本文件提供 GPIO 通用输入输出口的全部固件函数
  ******************************************************************************  【译】注释框的装饰分隔线，把简要说明与注意事项区分开
  * @attention  【译】注意事项声明：以下是 ST 公司的法律免责条款，与本工程无关可跳过
  *  【译】这一行只有一个星号，是注释框里的空行，仅用于排版
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】注释框的装饰分隔线，标记文件头注释的内容到此结束
  */	// 文件头注释到此结束，下面开始写正式的程序代码

/* Includes ------------------------------------------------------------------*/	// 包含头文件区段的分隔注释，提示下面开始列出所包含的头文件
#include "stm32f10x_gpio.h"	// 包含 GPIO 通用输入输出口头文件，以获得引脚与模式的定义
#include "stm32f10x_rcc.h"	// 包含 RCC 复位与时钟控制头文件，因为复位端口要调用其函数

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组注释：把本文件归入 STM32F10x 标准外设驱动这个大组
  * @{  【译】分组起始标记，表示该大组的内容从这个花括号开始
  */

/** @defgroup GPIO  【译】子分组注释：定义 GPIO 驱动模块这个小分组
  * @brief GPIO driver modules  【译】分组简要说明：本组是 GPIO 通用输入输出口的驱动模块
  * @{  【译】子分组起始标记，表示 GPIO 驱动模块的内容从此处开始
  */ 

/** @defgroup GPIO_Private_TypesDefinitions  【译】子分组注释：私有类型定义区，放仅供本文件使用的类型
  * @{  【译】私有类型定义区的起始标记，本文件此处实际没有类型定义
  */

/**  【译】私有类型定义区的结束注释开始行，用于闭合上面的分组说明
  * @}  【译】分组结束标记，表示私有类型定义区到此为止
  */	// 注释到此结束，私有类型定义区为空，什么都没有定义

/** @defgroup GPIO_Private_Defines  【译】子分组注释：私有宏定义区，放仅供本文件使用的宏
  * @{  【译】私有宏定义区的起始标记，下面开始定义各种常量宏
  */	// 私有宏定义区结束标记，表示这个区段到这里为止

/* ------------ RCC registers bit address in the alias region ----------------*/	// 分隔注释：下面开始写与 RCC 及 AFIO 寄存器位地址有关的换算
#define AFIO_OFFSET                 (AFIO_BASE - PERIPH_BASE)	// 算出 AFIO 外设相对外设基址的偏移量，供后面换算别名地址使用

/* --- EVENTCR Register -----*/	// 分隔注释：下面定义事件控制寄存器 EVENTCR 的相关换算宏

/* Alias word address of EVOE bit */	// 说明下面这个宏是事件输出使能位 EVOE 的别名区字地址
#define EVCR_OFFSET                 (AFIO_OFFSET + 0x00)	// 事件控制寄存器相对 AFIO 的偏移为 0，因为它是第一个寄存器
#define EVOE_BitNumber              ((uint8_t)0x07)	// 事件输出使能位 EVOE 位于该寄存器的第 7 位，所以位号取 7
#define EVCR_EVOE_BB                (PERIPH_BB_BASE + (EVCR_OFFSET * 32) + (EVOE_BitNumber * 4))	// 按位带公式算出 EVOE 位的别名区字地址，写该地址即可置位


/* ---  MAPR Register ---*/	// 分隔注释：下面定义复用重映射寄存器 MAPR 的相关换算宏
/* Alias word address of MII_RMII_SEL bit */	// 说明下面这个宏是 MII 与 RMII 选择位的别名区字地址
#define MAPR_OFFSET                 (AFIO_OFFSET + 0x04)	// 重映射寄存器相对 AFIO 基址的偏移为 4，因为它排在前一寄存器后面
#define MII_RMII_SEL_BitNumber      ((u8)0x17)	// MII 与 RMII 选择位位于该寄存器第 23 位，故位号写成十六进制的 0x17
#define MAPR_MII_RMII_SEL_BB        (PERIPH_BB_BASE + (MAPR_OFFSET * 32) + (MII_RMII_SEL_BitNumber * 4))	// 按位带公式算出该选择位的别名区字地址，便于单独改写它


#define EVCR_PORTPINCONFIG_MASK     ((uint16_t)0xFF80)	// 事件控制寄存器的端口引脚配置掩码，用于保留高位并清除低 7 位
#define LSB_MASK                    ((uint16_t)0xFFFF)	// 低 16 位全为 1 的掩码，用来取出或屏蔽一个端口的全部 16 个引脚
#define DBGAFR_POSITION_MASK        ((uint32_t)0x000F0000)	// 调试复用功能寄存器的位段位置掩码，用于定位第 16 至 19 位
#define DBGAFR_SWJCFG_MASK          ((uint32_t)0xF0FFFFFF)	// 清除调试复用功能寄存器 SWJ 配置位的掩码，即把相关位清零
#define DBGAFR_LOCATION_MASK        ((uint32_t)0x00200000)	// 调试复用功能寄存器中定位位段起点的掩码，对应第 21 位
#define DBGAFR_NUMBITS_MASK         ((uint32_t)0x00100000)	// 调试复用功能寄存器中表示位段位数的掩码，对应第 20 位
/**  【译】私有宏定义区的结束注释开始行，用来闭合上面的宏定义分组
  * @}  【译】分组结束标记，表示私有宏定义区到这里为止
  */	// 注释结束，私有宏定义区的内容已经全部写完了

/** @defgroup GPIO_Private_Macros  【译】分组注释：私有宏区，存放仅供本文件使用的函数式宏
  * @{  【译】私有宏区的起始标记，下面若有函数式宏就写在这里
  */

/**  【译】私有宏区的结束注释开始行，用于闭合上面的分组说明
  * @}  【译】分组结束标记，表示私有宏区到这里为止
  */	// 注释结束，本文件的私有宏区为空，没有定义任何函数式宏

/** @defgroup GPIO_Private_Variables  【译】分组注释：私有变量区，存放仅供本文件使用的变量
  * @{  【译】私有变量区的起始标记，下面若有变量就定义在这里
  */

/**  【译】私有变量区的结束注释开始行，用于闭合上面的分组说明
  * @}  【译】分组结束标记，表示私有变量区到这里为止
  */	// 注释结束，本文件没有定义任何私有变量

/** @defgroup GPIO_Private_FunctionPrototypes  【译】分组注释：私有函数声明区，放仅供本文件调用的函数原型
  * @{  【译】私有函数声明区的起始标记，下面若有函数原型就写在这里
  */

/**  【译】私有函数声明区的结束注释开始行，用于闭合上面的分组说明
  * @}  【译】分组结束标记，表示私有函数声明区到这里为止
  */	// 注释结束，本文件没有私有函数，也没有相应的函数声明

/** @defgroup GPIO_Private_Functions  【译】分组注释：函数实现区，下面开始写具体的 GPIO 函数代码
  * @{  【译】函数实现区的起始标记，表示下面的代码都属于本分组
  */	// 注释结束，紧接着就是本文件里的第一个函数

/**  【译】函数注释开始，说明反初始化函数的作用与参数
  * @brief  Deinitializes the GPIOx peripheral registers to their default reset values.  【译】简要说明：把 GPIOx 端口寄存器恢复成复位后的默认值，即反初始化
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要反初始化的那个端口
  * @retval None  【译】返回值说明：本函数没有返回值，只做寄存器复位
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_DeInit(GPIO_TypeDef* GPIOx)	// 函数定义：反初始化 GPIOx 端口，参数为指向端口寄存器的指针
{
  /* Check the parameters */	// 注释：先检查传进来的参数是否合法，不合法就进入断言死循环
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 确实是 A 到 G 中某个端口的地址
  
  if (GPIOx == GPIOA)	// 判断传入的是不是 GPIOA 端口，是就复位该端口
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOA, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOA 的复位信号
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOA, DISABLE);	// 再关闭 GPIOA 的复位信号，一开一关就把寄存器清成默认值
  }
  else if (GPIOx == GPIOB)	// 判断传入的是不是 GPIOB 端口，是就复位该端口
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOB, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOB 的复位信号
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOB, DISABLE);	// 再关闭 GPIOB 的复位信号，使 B 口寄存器恢复复位默认值
  }
  else if (GPIOx == GPIOC)	// 判断传入的是不是 GPIOC 端口，是就复位该端口
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOC, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOC 的复位信号
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOC, DISABLE);	// 再关闭 GPIOC 的复位信号，使 C 口寄存器恢复复位默认值
  }
  else if (GPIOx == GPIOD)	// 判断传入的是不是 GPIOD 端口，是就复位该端口
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOD, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOD 的复位信号
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOD, DISABLE);	// 再关闭 GPIOD 的复位信号，使 D 口寄存器恢复复位默认值
  }    
  else if (GPIOx == GPIOE)	// 判断传入的是不是 GPIOE 端口，是就复位该端口
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOE, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOE 的复位信号
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOE, DISABLE);	// 再关闭 GPIOE 的复位信号，使 E 口寄存器恢复复位默认值
  } 
  else if (GPIOx == GPIOF)	// 判断传入的是不是 GPIOF 端口，是就复位该端口
  {
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOF, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOF 的复位信号
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOF, DISABLE);	// 再关闭 GPIOF 的复位信号，使 F 口寄存器恢复复位默认值
  }
  else	// 前面的判断都不成立时走这里，剩下的只可能是 GPIOG 端口
  {
    if (GPIOx == GPIOG)	// 再判断一次确认为 GPIOG 端口，才执行复位操作
    {
      RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOG, ENABLE);	// 先通过 RCC 复位与时钟控制使能 GPIOG 的复位信号
      RCC_APB2PeriphResetCmd(RCC_APB2Periph_GPIOG, DISABLE);	// 再关闭 GPIOG 的复位信号，使 G 口寄存器恢复复位默认值
    }
  }	// 结束最外层判断，端口复位的流程到此完成
}

/**  【译】函数注释开始，说明复用功能反初始化函数的作用
  * @brief  Deinitializes the Alternate Functions (remap, event control  【译】简要说明：把复用重映射、事件控制与外部中断配置寄存器恢复默认值
  *   and EXTI configuration) registers to their default reset values.  【译】接上一行：这些寄存器都在 AFIO 里，所以要一起反初始化
  * @param  None  【译】参数说明：本函数没有参数，因为它固定复位 AFIO 的全部配置
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不必再检查结果
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_AFIODeInit(void)	// 函数定义：反初始化 AFIO 复用功能，本函数不需要任何参数
{
  RCC_APB2PeriphResetCmd(RCC_APB2Periph_AFIO, ENABLE);	// 使能 AFIO 的复位信号，让复用功能相关寄存器回到默认值
  RCC_APB2PeriphResetCmd(RCC_APB2Periph_AFIO, DISABLE);	// 关闭 AFIO 的复位信号，反初始化完成，寄存器保持默认值
}

/**  【译】函数注释开始，说明 GPIO 初始化函数的作用与两个参数
  * @brief  Initializes the GPIOx peripheral according to the specified  【译】简要说明：按照结构体里给出的参数来初始化 GPIOx 端口
  *         parameters in the GPIO_InitStruct.  【译】接上一行：结构体里装着模式、速度、引脚等全部配置信息
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要初始化的端口
  * @param  GPIO_InitStruct: pointer to a GPIO_InitTypeDef structure that  【译】参数说明：GPIO_InitStruct 是指向初始化结构体的指针
  *         contains the configuration information for the specified GPIO peripheral.  【译】接上一行：该结构体为指定端口提供配置信息，调用前要先填好
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不必再检查结果
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct)	// 函数定义：初始化 GPIOx 端口，第二个参数是配置结构体指针
{
  uint32_t currentmode = 0x00, currentpin = 0x00, pinpos = 0x00, pos = 0x00;	// 定义四个局部变量：当前模式、当前引脚、引脚序号、位偏移
  uint32_t tmpreg = 0x00, pinmask = 0x00;	// 定义两个局部变量：临时寄存器值、引脚屏蔽掩码
  /* Check the parameters */	// 注释：先检查参数，把不合法的情况挡在函数入口
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  assert_param(IS_GPIO_MODE(GPIO_InitStruct->GPIO_Mode));	// 参数合法性检查：确认模式字段是枚举里允许的输入或输出模式
  assert_param(IS_GPIO_PIN(GPIO_InitStruct->GPIO_Pin));	// 参数合法性检查：确认引脚字段至少选中了一个有效引脚
  
/*---------------------------- GPIO Mode Configuration -----------------------*/	// 分隔注释：下面开始根据模式字段算出要写进配置寄存器的值
  currentmode = ((uint32_t)GPIO_InitStruct->GPIO_Mode) & ((uint32_t)0x0F);	// 先取模式字段的低 4 位，得到输入或输出模式对应的编码
  if ((((uint32_t)GPIO_InitStruct->GPIO_Mode) & ((uint32_t)0x10)) != 0x00)	// 判断模式字段的第 4 位是否为 1，为 1 说明配置的是输出模式
  { 
    /* Check the parameters */	// 注释：输出模式还要检查速度参数是否合法
    assert_param(IS_GPIO_SPEED(GPIO_InitStruct->GPIO_Speed));	// 参数合法性检查：确认速度字段是枚举里允许的 2 兆等取值
    /* Output mode */	// 注释：下面把速度编码拼进模式值，因为输出模式要同时设速度
    currentmode |= (uint32_t)GPIO_InitStruct->GPIO_Speed;	// 把速度编码按位或进模式值，组成完整的两比特配置码
  }
/*---------------------------- GPIO CRL Configuration ------------------------*/	// 分隔注释：下面配置低 8 位引脚，它们由端口配置低寄存器管理
  /* Configure the eight low port pins */	// 注释：先处理 0 到 7 号引脚，这些引脚在低配置寄存器里
  if (((uint32_t)GPIO_InitStruct->GPIO_Pin & ((uint32_t)0x00FF)) != 0x00)	// 判断引脚字段的低 8 位是否非零，非零说明有引脚要配置
  {
    tmpreg = GPIOx->CRL;	// 先把低配置寄存器的当前值读出来，避免改到其它引脚的设置
    for (pinpos = 0x00; pinpos < 0x08; pinpos++)	// 循环 8 次，依次检查 0 到 7 号引脚是否需要配置
    {
      pos = ((uint32_t)0x01) << pinpos;	// 把 1 左移引脚序号位，得到一个只含该引脚位置的测试值
      /* Get the port pins position */	// 注释：下面用与运算判断当前引脚是否被调用者选中
      currentpin = (GPIO_InitStruct->GPIO_Pin) & pos;	// 把引脚字段与测试值相与，结果非零说明该引脚被选中
      if (currentpin == pos)	// 判断当前引脚确实被选中，就进入下面开始改它的配置位
      {
        pos = pinpos << 2;	// 每个引脚占 4 个配置位，故把引脚序号左移两位算出位偏移
        /* Clear the corresponding low control register bits */	// 注释：先把该引脚原来的 4 位配置清掉再写新值
        pinmask = ((uint32_t)0x0F) << pos;	// 生成只覆盖这 4 个配置位的掩码，其余位都是 0
        tmpreg &= ~pinmask;	// 把掩码取反后与寄存器值相与，清掉这 4 个旧配置位
        /* Write the mode configuration in the corresponding bits */	// 注释：下面把算好的模式与速度写入这 4 个位
        tmpreg |= (currentmode << pos);	// 把配置码左移到该引脚对应的位置，再按位或进临时寄存器值
        /* Reset the corresponding ODR bit */	// 注释：下拉输入要在输出数据寄存器里清掉对应位
        if (GPIO_InitStruct->GPIO_Mode == GPIO_Mode_IPD)	// 判断模式是否为下拉输入，下拉要求内部下拉电阻接通
        {
          GPIOx->BRR = (((uint32_t)0x01) << pinpos);	// 向下拉复位寄存器写该引脚对应的位，把输出数据位清零
        }
        else	// 不是下拉输入，再单独判断是不是上拉输入
        {
          /* Set the corresponding ODR bit */	// 注释：上拉输入要在输出数据寄存器里把对应位置一
          if (GPIO_InitStruct->GPIO_Mode == GPIO_Mode_IPU)	// 判断模式是否为上拉输入，上拉要求内部上拉电阻接通
          {
            GPIOx->BSRR = (((uint32_t)0x01) << pinpos);	// 向置位复位寄存器写该引脚对应的位，把输出数据位置一
          }
        }
      }
    }
    GPIOx->CRL = tmpreg;	// 把改好的临时值一次性写回低配置寄存器，完成配置
  }
/*---------------------------- GPIO CRH Configuration ------------------------*/	// 分隔注释：下面配置高 8 位引脚，它们由端口配置高寄存器管理
  /* Configure the eight high port pins */	// 注释：再处理 8 到 15 号引脚，这些引脚在高配置寄存器里
  if (GPIO_InitStruct->GPIO_Pin > 0x00FF)	// 判断引脚字段的低 8 位之外是否还有位，有则说明要配高 8 位
  {
    tmpreg = GPIOx->CRH;	// 先把高配置寄存器的当前值读出来，保留其它引脚的设置
    for (pinpos = 0x00; pinpos < 0x08; pinpos++)	// 循环 8 次，依次检查 8 到 15 号引脚是否需要配置
    {
      pos = (((uint32_t)0x01) << (pinpos + 0x08));	// 把 1 左移引脚序号加 8 位，得到对应高 8 位引脚的测试值
      /* Get the port pins position */	// 注释：下面用与运算判断当前高位引脚是否被选中
      currentpin = ((GPIO_InitStruct->GPIO_Pin) & pos);	// 把引脚字段与测试值相与，结果非零说明该引脚被选中
      if (currentpin == pos)	// 判断当前引脚确实被选中，就进入下面改它的配置位
      {
        pos = pinpos << 2;	// 每个引脚占 4 个配置位，故把引脚序号左移两位算出位偏移
        /* Clear the corresponding high control register bits */	// 注释：先把该高位引脚原来的 4 位配置清掉再写新值
        pinmask = ((uint32_t)0x0F) << pos;	// 生成只覆盖这 4 个配置位的掩码，其余位都是 0
        tmpreg &= ~pinmask;	// 把掩码取反后与寄存器值相与，清掉这 4 个旧配置位
        /* Write the mode configuration in the corresponding bits */	// 注释：下面把算好的模式与速度写入这 4 个位
        tmpreg |= (currentmode << pos);	// 把配置码左移到该引脚对应的位置，再按位或进临时寄存器值
        /* Reset the corresponding ODR bit */	// 注释：下拉输入要在输出数据寄存器里清掉对应位
        if (GPIO_InitStruct->GPIO_Mode == GPIO_Mode_IPD)	// 判断模式是否为下拉输入，下拉要求内部下拉电阻接通
        {
          GPIOx->BRR = (((uint32_t)0x01) << (pinpos + 0x08));	// 向下拉复位寄存器写该高位引脚对应的位，把输出数据位清零
        }
        /* Set the corresponding ODR bit */	// 注释：上拉输入要在输出数据寄存器里把对应位置一
        if (GPIO_InitStruct->GPIO_Mode == GPIO_Mode_IPU)	// 判断模式是否为上拉输入，上拉要求内部上拉电阻接通
        {
          GPIOx->BSRR = (((uint32_t)0x01) << (pinpos + 0x08));	// 向置位复位寄存器写该高位引脚对应的位，把输出数据位置一
        }
      }
    }
    GPIOx->CRH = tmpreg;	// 把改好的临时值一次性写回高配置寄存器，完成配置
  }
}

/**  【译】函数注释开始，说明结构体初始化函数的作用
  * @brief  Fills each GPIO_InitStruct member with its default value.  【译】简要说明：把结构体每个成员都填上默认值，防止用到随机值
  * @param  GPIO_InitStruct : pointer to a GPIO_InitTypeDef structure which will  【译】参数说明：GPIO_InitStruct 是要被初始化填充的结构体指针
  *         be initialized.  【译】接上一行：该结构体先在这里赋默认值，再由用户按需修改
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不必再检查结果
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_StructInit(GPIO_InitTypeDef* GPIO_InitStruct)	// 函数定义：给初始化结构体填默认值，参数为结构体指针
{
  /* Reset GPIO init structure parameters values */	// 注释：下面开始给结构体的每个成员逐个赋上默认值
  GPIO_InitStruct->GPIO_Pin  = GPIO_Pin_All;	// 默认选中全部引脚，用户可再改成只选需要的引脚
  GPIO_InitStruct->GPIO_Speed = GPIO_Speed_2MHz;	// 默认速度设为 2 兆赫兹，这是输出模式能选的最低速度
  GPIO_InitStruct->GPIO_Mode = GPIO_Mode_IN_FLOATING;	// 默认模式设为浮空输入，此时引脚状态完全由外部电路决定
}

/**  【译】函数注释开始，说明读取指定输入引脚电平函数的作用
  * @brief  Reads the specified input port pin.  【译】简要说明：读取指定输入引脚的电平，返回高电平或低电平
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要读的端口
  * @param  GPIO_Pin:  specifies the port bit to read.  【译】参数说明：GPIO_Pin 用来指定要读的是哪个引脚，只选一个
  *   This parameter can be GPIO_Pin_x where x can be (0..15).  【译】接上一行：该参数取引脚宏，编号可以是 0 到 15
  * @retval The input port pin value.  【译】返回值说明：返回该输入引脚的电平值，高电平或低电平
  */	// 函数注释结束，接下来是本函数的定义
uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)	// 函数定义：读单个输入引脚，返回 8 位状态值
{
  uint8_t bitstatus = 0x00;	// 定义保存引脚状态的局部变量，先清成 0 表示低电平
  
  /* Check the parameters */	// 注释：先检查参数是否合法，防止访问到错误的端口
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  assert_param(IS_GET_GPIO_PIN(GPIO_Pin));	// 参数合法性检查：确认只选中了一个有效引脚
  
  if ((GPIOx->IDR & GPIO_Pin) != (uint32_t)Bit_RESET)	// 把输入数据寄存器与引脚掩码相与，看该位是否为高电平
  {
    bitstatus = (uint8_t)Bit_SET;	// 结果非零说明引脚为高电平，把状态变量置成置位值
  }
  else	// 否则走这里，说明读到的该引脚此刻就是低电平
  {
    bitstatus = (uint8_t)Bit_RESET;	// 把状态变量置成复位值，用这个值表示低电平
  }
  return bitstatus;	// 把读到的电平状态返回给调用者使用
}

/**  【译】函数注释开始，说明读取整个输入端口函数的作用
  * @brief  Reads the specified GPIO input data port.  【译】简要说明：一次读出指定端口全部 16 个引脚的输入电平
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要读的端口
  * @retval GPIO input data port value.  【译】返回值说明：返回该端口输入数据寄存器的 16 位值
  */	// 函数注释结束，接下来是本函数的定义
uint16_t GPIO_ReadInputData(GPIO_TypeDef* GPIOx)	// 函数定义：读整个端口的输入电平，无需引脚参数
{
  /* Check the parameters */	// 注释：先检查参数，确保端口地址合法
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  
  return ((uint16_t)GPIOx->IDR);	// 直接读输入数据寄存器并转成 16 位，每一位对应一个引脚
}

/**  【译】函数注释开始，说明读取指定输出引脚函数的作用
  * @brief  Reads the specified output data port bit.  【译】简要说明：读取指定输出引脚的输出电平，不是引脚上的实际电平
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要读的端口
  * @param  GPIO_Pin:  specifies the port bit to read.  【译】参数说明：GPIO_Pin 用来指定要读的是哪个引脚，只选一个
  *   This parameter can be GPIO_Pin_x where x can be (0..15).  【译】接上一行：该参数取引脚宏，编号可以是 0 到 15
  * @retval The output port pin value.  【译】返回值说明：返回该输出引脚此刻的输出电平值
  */	// 函数注释结束，接下来是本函数的定义
uint8_t GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)	// 函数定义：读单个输出引脚，返回 8 位状态值
{
  uint8_t bitstatus = 0x00;	// 定义保存引脚状态的局部变量，先清成 0 表示低电平
  /* Check the parameters */	// 注释：先检查传入的参数是否合法，不合法就触发断言
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  assert_param(IS_GET_GPIO_PIN(GPIO_Pin));	// 参数合法性检查：确认只选中了一个有效引脚
  
  if ((GPIOx->ODR & GPIO_Pin) != (uint32_t)Bit_RESET)	// 把输出数据寄存器与引脚掩码相与，看该位是否为高电平
  {
    bitstatus = (uint8_t)Bit_SET;	// 结果非零说明输出为高电平，把状态变量置成置位值
  }
  else	// 否则走这里，说明该引脚输出低电平
  {
    bitstatus = (uint8_t)Bit_RESET;	// 把状态变量置成复位值，用这个值表示低电平
  }
  return bitstatus;	// 把读到的输出状态返回给调用者使用
}

/**  【译】函数注释开始，说明读取整个输出端口函数的作用
  * @brief  Reads the specified GPIO output data port.  【译】简要说明：一次读出指定端口全部 16 个引脚的输出电平
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要读的端口
  * @retval GPIO output data port value.  【译】返回值说明：返回该端口输出数据寄存器的 16 位值
  */	// 函数注释结束，接下来是本函数的定义
uint16_t GPIO_ReadOutputData(GPIO_TypeDef* GPIOx)	// 函数定义：读整个端口的输出电平，无需引脚参数
{
  /* Check the parameters */	// 注释：先检查参数，确保端口地址合法
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
    
  return ((uint16_t)GPIOx->ODR);	// 直接读输出数据寄存器并转成 16 位，每一位对应一个引脚
}

/**  【译】函数注释开始，说明置位函数的作用
  * @brief  Sets the selected data port bits.  【译】简要说明：把选中的数据端口引脚置成高电平
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要操作的端口
  * @param  GPIO_Pin: specifies the port bits to be written.  【译】参数说明：GPIO_Pin 指定要置位的引脚，可以同时选多个
  *   This parameter can be any combination of GPIO_Pin_x where x can be (0..15).  【译】接上一行：该参数可取任意引脚宏的组合，编号是 0 到 15
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不必再检查结果
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_SetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)	// 函数定义：置位指定引脚，参数为端口与引脚掩码
{
  /* Check the parameters */	// 注释：先检查传入的参数是否合法，不合法就触发断言
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  assert_param(IS_GPIO_PIN(GPIO_Pin));	// 参数合法性检查：确认引脚掩码至少选中了一个有效引脚
  
  GPIOx->BSRR = GPIO_Pin;	// 向置位复位寄存器写引脚掩码，对应位被置一且不影响其它位
}

/**  【译】函数注释开始，说明清零函数的作用
  * @brief  Clears the selected data port bits.  【译】简要说明：把选中的数据端口引脚清成低电平
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要操作的端口
  * @param  GPIO_Pin: specifies the port bits to be written.  【译】参数说明：GPIO_Pin 指定要清零的引脚，可以同时选多个
  *   This parameter can be any combination of GPIO_Pin_x where x can be (0..15).  【译】接上一行：该参数可取任意引脚宏的组合，编号是 0 到 15
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不必再检查结果
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_ResetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)	// 函数定义：清零指定引脚，参数为端口与引脚掩码
{
  /* Check the parameters */	// 注释：先检查传入的参数是否合法，不合法就触发断言
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  assert_param(IS_GPIO_PIN(GPIO_Pin));	// 参数合法性检查：确认引脚掩码至少选中了一个有效引脚
  
  GPIOx->BRR = GPIO_Pin;	// 向复位寄存器写引脚掩码，对应位被清零且不影响其它位
}

/**  【译】函数注释开始，说明按值写单个引脚函数的作用
  * @brief  Sets or clears the selected data port bit.  【译】简要说明：按给定值把选中的引脚置一或清零，只影响一个引脚
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数说明：GPIOx 取 A 到 G，用来选择要操作的端口
  * @param  GPIO_Pin: specifies the port bit to be written.  【译】参数说明：GPIO_Pin 指定要被写入的那一个引脚
  *   This parameter can be one of GPIO_Pin_x where x can be (0..15).  【译】接上一行：该参数只能从引脚宏中选一个，编号是 0 到 15
  * @param  BitVal: specifies the value to be written to the selected bit.  【译】参数说明：BitVal 指定要写进该引脚的电平值
  *   This parameter can be one of the BitAction enum values:  【译】接上一行：该参数只能取位操作枚举里的两个值之一
  *     @arg Bit_RESET: to clear the port pin  【译】枚举取值说明：取复位值表示把该引脚清零成低电平
  *     @arg Bit_SET: to set the port pin  【译】枚举取值说明：取置位值表示把该引脚置一为高电平
  * @retval None  【译】返回值说明：本函数没有返回值，调用后不必再检查结果
  */	// 函数注释结束，接下来是本函数的定义
void GPIO_WriteBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, BitAction BitVal)	// 函数定义：按值写单个引脚，第三个参数是枚举型的电平值
{
  /* Check the parameters */	// 注释：先检查传入的参数是否合法，不合法就触发断言
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 参数合法性检查：确认 GPIOx 是 A 到 G 中某个端口的地址
  assert_param(IS_GET_GPIO_PIN(GPIO_Pin));	// 参数合法性检查：确认只选中了一个有效引脚
  assert_param(IS_GPIO_BIT_ACTION(BitVal));	// 参数合法性检查：确认电平值是枚举里允许的置位或复位
  
  if (BitVal != Bit_RESET)	// 判断要写入的值是不是复位状态，也就是低电平，从而决定清零还是置位。
  {
    GPIOx->BSRR = GPIO_Pin;	// 向置位寄存器写1，把所选引脚置为高电平，而且不影响同一端口的其他引脚。
  }
  else	// 否则进入复位分支，说明本次操作是要把引脚拉成低电平。
  {
    GPIOx->BRR = GPIO_Pin;	// 向复位寄存器写1，把所选引脚清成低电平，同样不会动到其他引脚。
  }
}

/**  【译】下面这个注释块说明写端口函数的用法，逐行介绍参数和返回值。
  * @brief  Writes data to the specified GPIO data port.  【译】函数功能简介：把一整组数据一次性写入指定GPIO端口的数据输出寄存器。
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数GPIOx：x可取A到G，用来选择具体是哪一个GPIO外设端口。
  * @param  PortVal: specifies the value to be written to the port output data register.  【译】参数PortVal：要写入端口输出数据寄存器的16位数值，每一位对应一个引脚。
  * @retval None  【译】返回值：无返回值，调用后整个端口的引脚电平同时被更新。
  */	// 函数说明注释块到此结束，紧接着是真正的函数定义语句。
void GPIO_Write(GPIO_TypeDef* GPIOx, uint16_t PortVal)	// 定义GPIO通用输入输出口的写数据函数，一次把16位数据送到整个端口。
{
  /* Check the parameters */	// 先检查传入参数是否合法，防止给错端口号导致程序跑飞。
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 用参数合法性检查宏确认端口是GPIOA到GPIOG之一，不合法就报错。
  
  GPIOx->ODR = PortVal;	// 直接把数值写进输出数据寄存器，16个引脚的电平同时改变。
}

/**  【译】下面注释块介绍引脚锁定函数，它的作用是保护配置寄存器不被误改。
  * @brief  Locks GPIO Pins configuration registers.  【译】函数功能简介：锁定指定引脚的配置寄存器，锁定后配置位不能再修改。
  * @param  GPIOx: where x can be (A..G) to select the GPIO peripheral.  【译】参数GPIOx：x取A到G，用来选择要锁定的那一个GPIO端口。
  * @param  GPIO_Pin: specifies the port bit to be written.  【译】参数GPIO_Pin：指定要锁定的引脚位，用位掩码可以同时选中多个引脚。
  *   This parameter can be any combination of GPIO_Pin_x where x can be (0..15).  【译】该参数可以是第0号到第15号引脚的任意组合，多个引脚能一起锁定。
  * @retval None  【译】返回值：无返回值，锁定是否成功只能靠读回寄存器来判断。
  */	// 注释块结束，下面开始定义引脚锁定函数的函数体内容。
void GPIO_PinLockConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)	// 定义引脚锁定函数，把选中引脚的配置寄存器低16位永久锁住。
{
  uint32_t tmp = 0x00010000;	// 先构造临时变量，把第16位置1，这是写锁定键位要用的前置值。
  
  /* Check the parameters */	// 先检查端口和引脚参数是否合法，避免访问不存在的寄存器。
  assert_param(IS_GPIO_ALL_PERIPH(GPIOx));	// 用参数合法性检查宏确认端口号在GPIOA到GPIOG范围内。
  assert_param(IS_GPIO_PIN(GPIO_Pin));	// 再检查引脚掩码是否只用了有效引脚位，防止位越界出错。
  
  tmp |= GPIO_Pin;	// 把要锁定的引脚位合并进临时值，低16位就表示锁哪几个引脚。
  /* Set LCKK bit */	// 第一次向锁定寄存器写入，把锁定键位置1，开始整个锁定序列。
  GPIOx->LCKR = tmp;	// 写锁定寄存器，键位为1并带上引脚掩码，这是序列的第一步。
  /* Reset LCKK bit */	// 第二次写入要把锁定键位清零，形成一次电平翻转动作。
  GPIOx->LCKR =  GPIO_Pin;	// 写入不含键位的引脚掩码，等于把锁定键位清0，这是第二步。
  /* Set LCKK bit */	// 第三次写入再把锁定键位置1，向硬件确认锁定动作。
  GPIOx->LCKR = tmp;	// 再写一次带键位的值，此时锁定序列已经被硬件认可。
  /* Read LCKK bit*/	// 第四次操作改成读锁定寄存器，硬件要求读一次才算序列完整。
  tmp = GPIOx->LCKR;	// 第一次读锁定寄存器，读回的值里能看到锁定键位的状态。
  /* Read LCKK bit*/	// 还要再读一次，连续两次读之后锁定序列才算真正结束。
  tmp = GPIOx->LCKR;	// 第二次读回锁定寄存器，读到的键位为1说明锁定成功。
}

/**  【译】下面注释块介绍事件输出配置函数，说明它如何选择输出引脚。
  * @brief  Selects the GPIO pin used as Event output.  【译】函数功能简介：选择用哪一个GPIO引脚作为事件输出，供外部观察。
  * @param  GPIO_PortSource: selects the GPIO port to be used as source  【译】参数GPIO_PortSource：选择作为事件输出源的GPIO端口，例如端口A。
  *   for Event output.  【译】这一行继续说明上一个参数，指出它决定事件输出来自哪个端口。
  *   This parameter can be GPIO_PortSourceGPIOx where x can be (A..E).  【译】该参数可填端口来源加字母的形式，字母范围只能是A到E。
  * @param  GPIO_PinSource: specifies the pin for the Event output.  【译】参数GPIO_PinSource：指定事件输出用的是该端口的第几号引脚。
  *   This parameter can be GPIO_PinSourcex where x can be (0..15).  【译】该参数可填引脚来源加数字的形式，数字范围是0到15。
  * @retval None  【译】返回值：无返回值，只修改事件控制寄存器就完成设置。
  */	// 函数说明注释块到此结束，下面写事件输出配置函数的定义。
void GPIO_EventOutputConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource)	// 定义事件输出引脚配置函数，两个参数分别是端口来源和引脚编号。
{
  uint32_t tmpreg = 0x00;	// 定义临时寄存器变量并清零，用来暂存读出的寄存器内容再改写。
  /* Check the parameters */	// 先做参数合法性检查，确认端口和引脚编号都在允许范围内。
  assert_param(IS_GPIO_EVENTOUT_PORT_SOURCE(GPIO_PortSource));	// 检查事件输出端口来源是否合法，只允许A到E这几组取值。
  assert_param(IS_GPIO_PIN_SOURCE(GPIO_PinSource));	// 再检查引脚编号是否在0到15之间，防止写错位域。
    
  tmpreg = AFIO->EVCR;	// 先读出复用功能IO的事件控制寄存器，保留原有配置再修改。
  /* Clear the PORT[6:4] and PIN[3:0] bits */	// 先把端口号占用的第4到6位和引脚号占用的低4位清掉，给新值让位。
  tmpreg &= EVCR_PORTPINCONFIG_MASK;	// 用掩码清零需要改动的位，其他位保持不变，避免影响别的配置。
  tmpreg |= (uint32_t)GPIO_PortSource << 0x04;	// 把端口来源左移4位放到第4到6位，与寄存器位定义对齐。
  tmpreg |= GPIO_PinSource;	// 再把引脚编号填进最低4位，因为这段位域正好在低位不用移位。
  AFIO->EVCR = tmpreg;	// 把拼好的值写回事件控制寄存器，配置立即生效。
}

/**  【译】下面注释块说明事件输出的使能与关闭函数该怎么使用。
  * @brief  Enables or disables the Event Output.  【译】函数功能简介：打开或关闭事件输出，决定脉冲是否送到引脚上。
  * @param  NewState: new state of the Event output.  【译】参数NewState：事件输出的新状态，用使能或关闭两个宏来表示。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数可填ENABLE或DISABLE，分别表示开启和关闭事件输出。
  * @retval None  【译】返回值：无返回值，只通过位带地址改写一个控制位。
  */	// 注释块结束，下一行是事件输出开关函数的定义。
void GPIO_EventOutputCmd(FunctionalState NewState)	// 定义事件输出开关函数，参数就是要设置的新开关状态值。
{
  /* Check the parameters */	// 先检查状态参数是否为使能或关闭，避免写入非法数值。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 用参数合法性检查宏确认参数只是ENABLE或DISABLE之一。
  
  *(__IO uint32_t *) EVCR_EVOE_BB = (uint32_t)NewState;	// 通过位带别名地址直接改写事件输出使能位，一次赋值完成开关。
}

/**  【译】下面是很长的注释块，逐项列出引脚重映射函数可选的取值。
  * @brief  Changes the mapping of the specified pin.  【译】函数功能简介：改变指定引脚的功能映射，把外设功能挪到别的引脚。
  * @param  GPIO_Remap: selects the pin to remap.  【译】参数GPIO_Remap：选择要做哪一种重映射，具体取值见下面清单。
  *   This parameter can be one of the following values:  【译】该参数只能取下面列出的值之一，每个值对应一种重映射组合。
  *     @arg GPIO_Remap_SPI1             : SPI1 Alternate Function mapping  【译】取该值表示把SPI1串行外设接口的引脚重映射到备用引脚组。
  *     @arg GPIO_Remap_I2C1             : I2C1 Alternate Function mapping  【译】取该值表示把I2C1集成电路总线的引脚重映射到备用引脚组。
  *     @arg GPIO_Remap_USART1           : USART1 Alternate Function mapping  【译】取该值表示把USART1通用同步异步收发器的引脚换到备用引脚组。
  *     @arg GPIO_Remap_USART2           : USART2 Alternate Function mapping  【译】取该值表示把USART2通用同步异步收发器的引脚换到备用引脚组。
  *     @arg GPIO_PartialRemap_USART3    : USART3 Partial Alternate Function mapping  【译】取该值表示USART3只做部分重映射，只挪动其中一部分引脚。
  *     @arg GPIO_FullRemap_USART3       : USART3 Full Alternate Function mapping  【译】取该值表示USART3做完全重映射，全部功能引脚都换位置。
  *     @arg GPIO_PartialRemap_TIM1      : TIM1 Partial Alternate Function mapping  【译】取该值表示定时器TIM1做部分重映射，只更换一部分通道引脚。
  *     @arg GPIO_FullRemap_TIM1         : TIM1 Full Alternate Function mapping  【译】取该值表示定时器TIM1做完全重映射，所有通道引脚都换位置。
  *     @arg GPIO_PartialRemap1_TIM2     : TIM2 Partial1 Alternate Function mapping  【译】取该值表示定时器TIM2采用第一种部分重映射方案。
  *     @arg GPIO_PartialRemap2_TIM2     : TIM2 Partial2 Alternate Function mapping  【译】取该值表示定时器TIM2采用第二种部分重映射方案。
  *     @arg GPIO_FullRemap_TIM2         : TIM2 Full Alternate Function mapping  【译】取该值表示定时器TIM2做完全重映射，全部通道引脚都换位置。
  *     @arg GPIO_PartialRemap_TIM3      : TIM3 Partial Alternate Function mapping  【译】取该值表示定时器TIM3做部分重映射，只更换一部分通道引脚。
  *     @arg GPIO_FullRemap_TIM3         : TIM3 Full Alternate Function mapping  【译】取该值表示定时器TIM3做完全重映射，所有通道引脚都换位置。
  *     @arg GPIO_Remap_TIM4             : TIM4 Alternate Function mapping  【译】取该值表示把定时器TIM4的引脚重映射到另一组备用引脚上。
  *     @arg GPIO_Remap1_CAN1            : CAN1 Alternate Function mapping  【译】取该值表示控制器局域网CAN1采用第一组重映射方案。
  *     @arg GPIO_Remap2_CAN1            : CAN1 Alternate Function mapping  【译】取该值表示控制器局域网CAN1采用第二组重映射方案。
  *     @arg GPIO_Remap_PD01             : PD01 Alternate Function mapping  【译】取该值表示把第0和第1号引脚释放成普通IO或者晶振引脚使用。
  *     @arg GPIO_Remap_TIM5CH4_LSI      : LSI connected to TIM5 Channel4 input capture for calibration  【译】取该值表示把内部低速时钟接到TIM5第四通道做输入捕获，用于校准。
  *     @arg GPIO_Remap_ADC1_ETRGINJ     : ADC1 External Trigger Injected Conversion remapping  【译】取该值表示ADC1模数转换器的注入组外部触发信号改用备用引脚。
  *     @arg GPIO_Remap_ADC1_ETRGREG     : ADC1 External Trigger Regular Conversion remapping  【译】取该值表示ADC1模数转换器的规则组外部触发信号改用备用引脚。
  *     @arg GPIO_Remap_ADC2_ETRGINJ     : ADC2 External Trigger Injected Conversion remapping  【译】取该值表示ADC2模数转换器的注入组外部触发信号改用备用引脚。
  *     @arg GPIO_Remap_ADC2_ETRGREG     : ADC2 External Trigger Regular Conversion remapping  【译】取该值表示ADC2模数转换器的规则组外部触发信号改用备用引脚。
  *     @arg GPIO_Remap_ETH              : Ethernet remapping (only for Connectivity line devices)  【译】取该值表示以太网接口重映射，只有互联型芯片才支持这个取值。
  *     @arg GPIO_Remap_CAN2             : CAN2 remapping (only for Connectivity line devices)  【译】取该值表示控制器局域网CAN2重映射，只有互联型芯片支持。
  *     @arg GPIO_Remap_SWJ_NoJTRST      : Full SWJ Enabled (JTAG-DP + SW-DP) but without JTRST  【译】取该值表示保留完整调试接口但去掉其复位引脚，腾出一个引脚。
  *     @arg GPIO_Remap_SWJ_JTAGDisable  : JTAG-DP Disabled and SW-DP Enabled  【译】取该值表示关闭JTAG调试只保留两线调试，可以多释放几个引脚。
  *     @arg GPIO_Remap_SWJ_Disable      : Full SWJ Disabled (JTAG-DP + SW-DP)  【译】取该值表示把调试接口全部关闭，相关引脚都变成普通输入输出口。
  *     @arg GPIO_Remap_SPI3             : SPI3/I2S3 Alternate Function mapping (only for Connectivity line devices)  【译】取该值表示SPI3串行外设接口的引脚重映射，仅互联型芯片支持。
  *                                        When the SPI3/I2S3 is remapped using this function, the SWJ is configured  【译】补充说明：用这个值重映射时，调试接口会被设成没有复位脚的完整模式。
  *                                        to Full SWJ Enabled (JTAG-DP + SW-DP) but without JTRST.  【译】这一行继续说明调试接口的组合，即保留两线调试但去掉那个复位脚。
  *     @arg GPIO_Remap_TIM2ITR1_PTP_SOF : Ethernet PTP output or USB OTG SOF (Start of Frame) connected  【译】取该值表示把以太网时间戳或USB帧起始信号接到TIM2触发1做校准。
  *                                        to TIM2 Internal Trigger 1 for calibration (only for Connectivity line devices)  【译】补充说明：该功能只有互联型芯片才有，其他型号不支持。
  *                                        If the GPIO_Remap_TIM2ITR1_PTP_SOF is enabled the TIM2 ITR1 is connected to  【译】若选择该值，TIM2内部触发1接以太网时间戳输出，用来校准时钟。
  *                                        Ethernet PTP output. When Reset TIM2 ITR1 is connected to USB OTG SOF output.  【译】复位后该触发默认接USB帧起始输出，所以这个选项用于切换信号来源。
  *     @arg GPIO_Remap_PTP_PPS          : Ethernet MAC PPS_PTS output on PB05 (only for Connectivity line devices)  【译】取该值表示把以太网秒脉冲信号从第5号引脚输出，仅互联型芯片支持。
  *     @arg GPIO_Remap_TIM15            : TIM15 Alternate Function mapping (only for Value line devices)  【译】取该值表示把定时器TIM15的功能引脚重映射，仅超值型芯片支持。
  *     @arg GPIO_Remap_TIM16            : TIM16 Alternate Function mapping (only for Value line devices)  【译】取该值表示把定时器TIM16的功能引脚重映射，仅超值型芯片支持。
  *     @arg GPIO_Remap_TIM17            : TIM17 Alternate Function mapping (only for Value line devices)  【译】取该值表示把定时器TIM17的功能引脚重映射，仅超值型芯片支持。
  *     @arg GPIO_Remap_CEC              : CEC Alternate Function mapping (only for Value line devices)  【译】取该值表示把消费电子控制接口的引脚重映射，仅超值型芯片支持。
  *     @arg GPIO_Remap_TIM1_DMA         : TIM1 DMA requests mapping (only for Value line devices)  【译】取该值表示把定时器TIM1的DMA请求改到备用通道，仅超值型支持。
  *     @arg GPIO_Remap_TIM9             : TIM9 Alternate Function mapping (only for XL-density devices)  【译】取该值表示把定时器TIM9的功能引脚重映射，仅超高密度芯片支持。
  *     @arg GPIO_Remap_TIM10            : TIM10 Alternate Function mapping (only for XL-density devices)  【译】取该值表示把定时器TIM10的功能引脚重映射，仅超高密度芯片支持。
  *     @arg GPIO_Remap_TIM11            : TIM11 Alternate Function mapping (only for XL-density devices)  【译】取该值表示把定时器TIM11的功能引脚重映射，仅超高密度芯片支持。
  *     @arg GPIO_Remap_TIM13            : TIM13 Alternate Function mapping (only for High density Value line and XL-density devices)  【译】取该值表示把定时器TIM13的功能引脚重映射，仅部分大容量型号支持。
  *     @arg GPIO_Remap_TIM14            : TIM14 Alternate Function mapping (only for High density Value line and XL-density devices)  【译】取该值表示把定时器TIM14的功能引脚重映射，仅部分大容量型号支持。
  *     @arg GPIO_Remap_FSMC_NADV        : FSMC_NADV Alternate Function mapping (only for High density Value line and XL-density devices)  【译】取该值表示把灵活静态存储器控制器的地址锁存信号引脚重映射。
  *     @arg GPIO_Remap_TIM67_DAC_DMA    : TIM6/TIM7 and DAC DMA requests remapping (only for High density Value line devices)  【译】取该值表示把定时器6和7以及DAC数模转换器的DMA请求重新映射。
  *     @arg GPIO_Remap_TIM12            : TIM12 Alternate Function mapping (only for High density Value line devices)  【译】取该值表示把定时器TIM12的功能引脚重映射，仅大容量超值型支持。
  *     @arg GPIO_Remap_MISC             : Miscellaneous Remap (DMA2 Channel5 Position and DAC Trigger remapping,  【译】取该值表示杂项重映射，包含DMA2第五通道位置和DAC触发源选择。
  *                                        only for High density Value line devices)  【译】补充说明：这种杂项重映射只在大容量超值型芯片上提供。
  * @param  NewState: new state of the port pin remapping.  【译】参数NewState：引脚重映射的新状态，也就是使能还是关闭这个映射。
  *   This parameter can be: ENABLE or DISABLE.  【译】该参数可填ENABLE或DISABLE，表示打开或者关闭选中的重映射。
  * @retval None  【译】返回值：无返回值，函数内部直接改写复用功能重映射寄存器。
  */	// 超长的参数取值清单到此结束，下面是重映射函数本体。
void GPIO_PinRemapConfig(uint32_t GPIO_Remap, FunctionalState NewState)	// 定义重映射配置函数，第一个参数选用哪种映射，第二个参数决定开关。
{
  uint32_t tmp = 0x00, tmp1 = 0x00, tmpreg = 0x00, tmpmask = 0x00;	// 定义四个临时变量分别存放掩码、中间值和寄存器内容，全部先清零。

  /* Check the parameters */	// 先检查重映射取值和开关状态是否合法，防止写错寄存器位。
  assert_param(IS_GPIO_REMAP(GPIO_Remap));	// 用参数合法性检查宏确认重映射取值在支持的清单范围之内。
  assert_param(IS_FUNCTIONAL_STATE(NewState));	// 再检查开关状态只能为使能或关闭，其他取值一律报错。
  
  if((GPIO_Remap & 0x80000000) == 0x80000000)	// 判断最高位是否为1，为1说明这个映射放在第二个重映射寄存器里。
  {
    tmpreg = AFIO->MAPR2;	// 于是先读出第二个重映射寄存器的当前值，保留其他位的原有配置。
  }
  else	// 否则说明该映射位于第一个重映射寄存器，要走另一个分支处理。
  {
    tmpreg = AFIO->MAPR;	// 读出第一个重映射寄存器的原值，后面在它的基础上做修改。
  }

  tmpmask = (GPIO_Remap & DBGAFR_POSITION_MASK) >> 0x10;	// 从编码里取出位域的起始位置，右移16位后得到真正的移位量。
  tmp = GPIO_Remap & LSB_MASK;	// 取出编码低16位里的配置值，这就是最终要写进寄存器的内容。

  if ((GPIO_Remap & (DBGAFR_LOCATION_MASK | DBGAFR_NUMBITS_MASK)) == (DBGAFR_LOCATION_MASK | DBGAFR_NUMBITS_MASK))	// 判断是否属于调试接口类映射，这类映射的位编码要走专门处理。
  {
    tmpreg &= DBGAFR_SWJCFG_MASK;	// 先用掩码清掉调试配置相关位，因为这几位必须整体重新写入。
    AFIO->MAPR &= DBGAFR_SWJCFG_MASK;	// 同时把第一个重映射寄存器的调试位也清零，保证两个寄存器一致。
  }
  else if ((GPIO_Remap & DBGAFR_NUMBITS_MASK) == DBGAFR_NUMBITS_MASK)	// 再判断是否为双位宽映射，这类映射需要一次改动两个相邻的位。
  {
    tmp1 = ((uint32_t)0x03) << tmpmask;	// 构造两位宽的掩码并移到对应位置，用来清除原来的两位配置。
    tmpreg &= ~tmp1;	// 先用取反后的掩码把这段位区域清空，等待写入新的配置值。
    tmpreg |= ~DBGAFR_SWJCFG_MASK;	// 把调试掩码以外的低位全部置1，先使能该重映射需要的基础位。
  }
  else	// 剩下的就是普通的单位映射，按常规的读改写流程处理即可。
  {
    tmpreg &= ~(tmp << ((GPIO_Remap >> 0x15)*0x10));	// 按编码给出的位置把旧值清零，右移21位再乘16得到真正的移位量。
    tmpreg |= ~DBGAFR_SWJCFG_MASK;	// 先把使能相关的基础位全部置1，为后面写入具体配置值做准备。
  }

  if (NewState != DISABLE)	// 如果要求使能该映射，就把配置值真正写进寄存器对应的位。
  {
    tmpreg |= (tmp << ((GPIO_Remap >> 0x15)*0x10));	// 把配置值移到编码规定的位置后合并进寄存器，完成映射选择。
  }

  if((GPIO_Remap & 0x80000000) == 0x80000000)	// 再次判断该映射属于哪个寄存器，决定写回第一个还是第二个。
  {
    AFIO->MAPR2 = tmpreg;	// 把改好的值写回第二个重映射寄存器，配置立即生效。
  }
  else	// 不是第二个寄存器就写第一个，普通的外设映射都放在那里。
  {
    AFIO->MAPR = tmpreg;	// 把改好的值写回第一个重映射寄存器，本次配置到此完成。
  }  
}

/**  【译】下面注释块介绍外部中断线路配置函数，它决定中断信号来自哪个端口。
  * @brief  Selects the GPIO pin used as EXTI Line.  【译】函数功能简介：选择用哪一个GPIO引脚接到EXTI外部中断线上。
  * @param  GPIO_PortSource: selects the GPIO port to be used as source for EXTI lines.  【译】参数GPIO_PortSource：选择作为外部中断来源的GPIO端口，例如端口B。
  *   This parameter can be GPIO_PortSourceGPIOx where x can be (A..G).  【译】该参数可填端口来源加字母的形式，字母范围是A到G。
  * @param  GPIO_PinSource: specifies the EXTI line to be configured.  【译】参数GPIO_PinSource：指定要配置的外部中断线编号，与引脚号对应。
  *   This parameter can be GPIO_PinSourcex where x can be (0..15).  【译】该参数可填引脚来源加数字的形式，数字范围是0到15。
  * @retval None  【译】返回值：无返回值，只改写外部中断配置寄存器的相应半字节。
  */	// 注释块结束，下一行开始定义外部中断线路配置函数。
void GPIO_EXTILineConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource)	// 定义外部中断线路配置函数，用端口来源和引脚号选出中断来源。
{
  uint32_t tmp = 0x00;	// 定义临时变量存放四位掩码，先清零再按引脚号构造。
  /* Check the parameters */	// 先检查端口来源和引脚编号是否合法，避免写错寄存器位。
  assert_param(IS_GPIO_EXTI_PORT_SOURCE(GPIO_PortSource));	// 用参数合法性检查宏确认外部中断的端口来源取值合法。
  assert_param(IS_GPIO_PIN_SOURCE(GPIO_PinSource));	// 再确认引脚编号在0到15之间，超出范围会得到错误的配置。
  
  tmp = ((uint32_t)0x0F) << (0x04 * (GPIO_PinSource & (uint8_t)0x03));	// 按引脚号算出半字节位置，构造四位掩码，用于清除这一段内容。
  AFIO->EXTICR[GPIO_PinSource >> 0x02] &= ~tmp;	// 引脚号除以4得到用第几个配置寄存器，先清掉其中对应的四位。
  AFIO->EXTICR[GPIO_PinSource >> 0x02] |= (((uint32_t)GPIO_PortSource) << (0x04 * (GPIO_PinSource & (uint8_t)0x03)));	// 再把端口来源移到同样的位置写进去，这条中断线就绑定到该端口。
}

/**  【译】下面注释块介绍以太网接口选择函数，它只适用于互联型芯片。
  * @brief  Selects the Ethernet media interface.  【译】函数功能简介：选择以太网使用的介质接口模式，即精简或标准模式。
  * @note   This function applies only to STM32 Connectivity line devices.  【译】注意：本函数只适用于STM32互联型芯片，其他型号没有以太网外设。
  * @param  GPIO_ETH_MediaInterface: specifies the Media Interface mode.  【译】参数GPIO_ETH_MediaInterface：指定介质接口模式，决定用哪种接线方式。
  *   This parameter can be one of the following values:  【译】该参数只能取下面两个值之一，每一个对应一种接口模式。
  *     @arg GPIO_ETH_MediaInterface_MII: MII mode  【译】取该值表示使用标准介质接口模式，所需引脚较多，速率可达百兆。
  *     @arg GPIO_ETH_MediaInterface_RMII: RMII mode  【译】取该值表示使用精简介质接口模式，引脚更少但要共用时钟信号。
  * @retval None  【译】返回值：无返回值，只改写一个二选一的选择位。
  */	// 注释块结束，下面是介质接口配置函数的定义。
void GPIO_ETH_MediaInterfaceConfig(uint32_t GPIO_ETH_MediaInterface)	// 定义以太网介质接口配置函数，参数直接就是要写入寄存器的选择值。
{ 
  assert_param(IS_GPIO_ETH_MEDIA_INTERFACE(GPIO_ETH_MediaInterface));	// 用参数合法性检查宏确认接口模式取值合法，防止写入错误的位值。

  /* Configure MII_RMII selection bit */	// 下面直接改写两种接口模式的选择位，一个位就能切换接口。
  *(__IO uint32_t *) MAPR_MII_RMII_SEL_BB = GPIO_ETH_MediaInterface;	// 通过位带别名地址把选择值写进该位，省去读改写整个寄存器的麻烦。
}
  
/**  【译】下面是分组注释的收尾标记，表示这一组函数的说明到此为止。
  * @}  【译】分组注释的结束标记，代表本组函数的文档说明整体结束。
  */	// 该注释块结束，这一组函数的说明文字在这里闭合。

/**  【译】又一个分组注释的开始标记，用来结束更外一层的函数分组。
  * @}  【译】外一层分组注释的结束标记，表示这一大类函数已经介绍完毕。
  */	// 该注释块结束，函数的分组结构在这里再收拢一层。

/**  【译】最外层分组注释的开始标记，用于闭合整个文件的函数分组。
  * @}  【译】最外层分组注释的结束标记，全部函数分组到此全部结束。
  */	// 注释块结束，下面只剩版权声明和文件结束标记。

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件末尾的版权声明，写明2011年意法半导体公司保留所有权利。
