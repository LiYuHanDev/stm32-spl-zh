/**  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  ******************************************************************************  【译】注释框上边的星号分隔线，只起排版美观作用，不影响程序运行
  * @file    stm32f10x_tim.h  【译】@file 是文件标识，说明本文件名为 stm32f10x_tim.h，是定时器头文件
  * @author  MCD Application Team  【译】@author 是作者栏，标明由 ST 公司 MCD 应用团队集体编写，不是个人
  * @version V3.5.0  【译】@version 是版本号 V3.5.0，即标准外设库第三版第五次修订，查资料要对齐
  * @date    11-March-2011  【译】@date 是发布日期，2011 年 3 月 11 日定稿，是标准库最后一批文件
  * @brief   This file contains all the functions prototypes for the TIM firmware  【译】@brief 是摘要，说明本文件收齐 TIM 定时器固件库的全部函数原型
  *          library.  【译】承接上一行，library 指固件库，意为这些函数声明都属于 TIM 库
  ******************************************************************************  【译】又一条星号分隔线，把摘要与下面的注意事项分开，仅为排版
  * @attention  【译】@attention 是注意事项标题，提示后面一段是使用前必须知道的提示
  *  【译】注释里的空占位行，只用来分隔段落，不含任何代码
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】注释框下边的星号分隔线，与开头呼应，仍然只是排版装饰
  */	// 文档注释块的结束符，从第一行开始的整段说明到这里闭合

/* Define to prevent recursive inclusion -------------------------------------*/	// 说明行，本段用条件编译防止头文件被重复包含，避免重复定义
#ifndef __STM32F10x_TIM_H	// #ifndef 判断这个宏还没定义过才继续编译，保证文件只被展开一次
#define __STM32F10x_TIM_H	// #define 定义同名宏作为已包含标记，与上一行配对形成包含保护

#ifdef __cplusplus	// #ifdef 判断是不是 C++ 编译器在编译，是则走下面的 C 链接声明
 extern "C" {	// extern C 告诉 C++ 编译器按 C 规则链接，防止函数名被改编后找不到
#endif	// #endif 结束上面的 C++ 判断，用 C 编译器时这一段整体被跳过

/* Includes ------------------------------------------------------------------*/	// 包含文件区标题，下面列出本文件所依赖的其他头文件
#include "stm32f10x.h"	// #include 引入芯片总头文件，定时器寄存器地址与外设指针都在里面

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组标记，把本文件归入标准外设驱动大组，方便生成帮助文档
  * @{  【译】Doxygen 语法，表示该分组成员的列举从这里开始，不影响编译
  */	// 文档注释结束符，闭合上面那条分组开始说明

/** @addtogroup TIM  【译】文档分组标记，把本文件内容归到 TIM 定时器模块之下
  * @{  【译】表示 TIM 分组成员从这一行开始，纯注释语法，不产生代码
  */	// 结束分组开始说明的注释块，编译器会直接忽略

/** @defgroup TIM_Exported_Types  【译】定义子分组 对外类型，下面集中放定时器相关的几个结构体
  * @{  【译】子分组成员的开始标记，只供文档工具识别，不参与编译
  */	// 结束子分组说明的注释，对生成的代码没有任何影响

/**  【译】结构体说明注释开始，接下来描述时基初始化结构体的用途
  * @brief  TIM Time Base Init structure definition  【译】@brief 摘要，说明下面这个是定时器时基初始化结构体的定义
  * @note   This structure is used with all TIMx except for TIM6 and TIM7.  【译】@note 注意，除 TIM6 和 TIM7 外所有定时器都用它，这两个是基本定时器
  */	// 结构体说明注释结束，下面开始真正的类型定义

typedef struct	// typedef struct 开始定义结构体类型，成员依次描述时基参数
{
  uint16_t TIM_Prescaler;         /*!< Specifies the prescaler value used to divide the TIM clock.  【译】预分频值，把定时器时钟先除以 该值加一 得到计数时钟，决定计数快慢
                                       This parameter can be a number between 0x0000 and 0xFFFF */	// 接着上一行，该参数取值 0x0000 到 0xFFFF 即 0 到 65535，常用 7199

  uint16_t TIM_CounterMode;       /*!< Specifies the counter mode.  【译】计数模式，决定计数器向上加还是向下减，取值见计数模式一组宏
                                       This parameter can be a value of @ref TIM_Counter_Mode */	// 接着上一行，可选向上 向下 中央对齐一 二 三 共五种，填宏名即可

  uint16_t TIM_Period;            /*!< Specifies the period value to be loaded into the active  【译】周期值，即自动重装值，计到这个数就产生更新事件并从头重新计数
                                       Auto-Reload Register at the next update event.  【译】接着上一行，它是下次更新事件时装入自动重装寄存器的值，决定计数范围
                                       This parameter must be a number between 0x0000 and 0xFFFF.  */	// 接着上一行，取值 0x0000 到 0xFFFF，做 PWM 时它与预分频共同决定频率

  uint16_t TIM_ClockDivision;     /*!< Specifies the clock division.  【译】时钟分频，设置数字滤波器采样时钟相对定时器时钟的分频比，不改变计数时钟
                                      This parameter can be a value of @ref TIM_Clock_Division_CKD */	// 接着上一行，取值见时钟分频宏，有一分频 二分频 四分频三种可选

  uint8_t TIM_RepetitionCounter;  /*!< Specifies the repetition counter value. Each time the RCR downcounter  【译】重复计数器值，每向下计到零就产生一次更新事件，再从该值重新装载
                                       reaches zero, an update event is generated and counting restarts  【译】接着上一行，只有高级定时器 TIM1 和 TIM8 有这个计数器，其余填零
                                       from the RCR value (N).  【译】接着上一行，含义是每计满 该值加一 个计数周期才真正产生一次更新
                                       This means in PWM mode that (N+1) corresponds to:  【译】接着上一行，在 PWM 模式下该值加一表示边沿对齐时的 PWM 周期个数
                                          - the number of PWM periods in edge-aligned mode  【译】接着上一行，在中央对齐模式下该值加一表示半个 PWM 周期的个数
                                          - the number of half PWM period in center-aligned mode  【译】接着上一行，相当于对更新事件再分频，电机控制里用它降低中断频率
                                       This parameter must be a number between 0x00 and 0xFF.  【译】接着上一行，取值 0x00 到 0xFF 即 0 到 255，普通定时器会忽略此成员
                                       @note This parameter is valid only for TIM1 and TIM8. */	// 接着上一行，再次强调本成员只对 TIM1 与 TIM8 有效，其他定时器填零
} TIM_TimeBaseInitTypeDef;	// 结构体类型名定为 TIM_TimeBaseInitTypeDef，声明变量时用这个名字

/**  【译】下一个结构体的说明注释开始，讲输出比较与 PWM 初始化结构体
  * @brief  TIM Output Compare Init structure definition  【译】@brief 摘要，说明这是输出比较与 PWM 初始化结构体的定义
  */	// 结束该结构体的文档注释，下面进入类型定义

typedef struct	// 开始定义输出比较初始化结构体，成员依次描述比较通道的参数
{
  uint16_t TIM_OCMode;        /*!< Specifies the TIM mode.  【译】输出比较模式，决定通道工作在冻结 有效 无效 翻转 还是 PWM 模式
                                   This parameter can be a value of @ref TIM_Output_Compare_and_PWM_modes */	// 接着上一行，取值见输出比较与 PWM 模式宏，做 PWM 常填 PWM1

  uint16_t TIM_OutputState;   /*!< Specifies the TIM Output Compare state.  【译】输出使能状态，决定该通道的比较结果是否真的送到对应的引脚上
                                   This parameter can be a value of @ref TIM_Output_Compare_state */	// 接着上一行，取值见输出比较状态宏，填 Enable 使能，Disable 关闭

  uint16_t TIM_OutputNState;  /*!< Specifies the TIM complementary Output Compare state.  【译】互补输出使能状态，控制通道互补端即带 N 字母的那一路是否输出
                                   This parameter can be a value of @ref TIM_Output_Compare_N_state  【译】接着上一行，取值见互补输出状态宏，只有 TIM1 与 TIM8 有效
                                   @note This parameter is valid only for TIM1 and TIM8. */	// 接着上一行，普通定时器没有互补引脚，这个成员写什么都不起作用

  uint16_t TIM_Pulse;         /*!< Specifies the pulse value to be loaded into the Capture Compare Register.  【译】脉冲值，也就是比较值，写入捕获比较寄存器，决定 PWM 的占空比
                                   This parameter can be a number between 0x0000 and 0xFFFF */	// 接着上一行，取值 0x0000 到 0xFFFF，占空比约等于该值除以周期值

  uint16_t TIM_OCPolarity;    /*!< Specifies the output polarity.  【译】输出极性，决定有效电平是高电平还是低电平，相当于是否反相输出
                                   This parameter can be a value of @ref TIM_Output_Compare_Polarity */	// 接着上一行，取值见输出比较极性宏，高有效填 High，低有效填 Low

  uint16_t TIM_OCNPolarity;   /*!< Specifies the complementary output polarity.  【译】互补输出极性，单独设置互补端的有效电平高低，可以与主输出不同
                                   This parameter can be a value of @ref TIM_Output_Compare_N_Polarity  【译】接着上一行，取值见互补输出极性宏，仅 TIM1 与 TIM8 有效
                                   @note This parameter is valid only for TIM1 and TIM8. */	// 接着上一行，普通定时器没有互补端，这个成员会被库函数忽略

  uint16_t TIM_OCIdleState;   /*!< Specifies the TIM Output Compare pin state during Idle state.  【译】空闲状态电平，指刹车或停机时主输出引脚被强制成高电平还是低电平
                                   This parameter can be a value of @ref TIM_Output_Compare_Idle_State  【译】接着上一行，取值见输出比较空闲状态宏，仅 TIM1 与 TIM8 有效
                                   @note This parameter is valid only for TIM1 and TIM8. */	// 接着上一行，电机控制里用它保证故障停机时引脚处于安全电平

  uint16_t TIM_OCNIdleState;  /*!< Specifies the TIM Output Compare pin state during Idle state.  【译】互补端空闲状态电平，刹车停机时互补引脚被强制成高电平还是低电平
                                   This parameter can be a value of @ref TIM_Output_Compare_N_Idle_State  【译】接着上一行，取值见互补输出空闲状态宏，同样只对 TIM1 与 TIM8 有效
                                   @note This parameter is valid only for TIM1 and TIM8. */	// 接着上一行，与主输出空闲电平配合，确保停机时上下桥臂都不误导通
} TIM_OCInitTypeDef;	// 结构体类型名为 TIM_OCInitTypeDef，输出比较初始化函数靠它传参

/**  【译】开始写输入捕获初始化结构体的说明注释，用于测量外部信号
  * @brief  TIM Input Capture Init structure definition  【译】@brief 摘要，说明这是输入捕获初始化结构体的定义
  */	// 结束输入捕获结构体的文档注释，下面开始类型定义

typedef struct	// 开始定义输入捕获初始化结构体，用来测量外部信号的频率或脉宽
{

  uint16_t TIM_Channel;      /*!< Specifies the TIM channel.  【译】通道号，指定这次配置的是第一 第二 第三 还是第四通道
                                  This parameter can be a value of @ref TIM_Channel */	// 接着上一行，取值见 TIM 通道宏，做输入捕获时四个通道都可用

  uint16_t TIM_ICPolarity;   /*!< Specifies the active edge of the input signal.  【译】捕获极性，指定在信号上升沿 下降沿 还是双边沿触发一次捕获
                                  This parameter can be a value of @ref TIM_Input_Capture_Polarity */	// 接着上一行，测频率常填上升沿，测占空比则要填双边沿

  uint16_t TIM_ICSelection;  /*!< Specifies the input.  【译】输入选择，指定通道引脚直连还是交叉映射到其他定时器的输入脚
                                  This parameter can be a value of @ref TIM_Input_Capture_Selection */	// 接着上一行，一般填直接映射，只有需要重映射引脚时才改这一项

  uint16_t TIM_ICPrescaler;  /*!< Specifies the Input Capture Prescaler.  【译】输入捕获预分频，每来几个有效边沿才捕获一次，用来降低捕获频率
                                  This parameter can be a value of @ref TIM_Input_Capture_Prescaler */	// 接着上一行，可选不分频 二分频 四分频 八分频，按信号频率选取

  uint16_t TIM_ICFilter;     /*!< Specifies the input capture filter.  【译】输入滤波器长度，用多次采样滤掉毛刺，数值越大抗干扰越强但延迟越大
                                  This parameter can be a number between 0x0 and 0xF */	// 接着上一行，取值 0x0 到 0xF 即 0 到 15，填 0 表示完全不滤波
} TIM_ICInitTypeDef;	// 结构体类型名 TIM_ICInitTypeDef，供输入捕获初始化函数使用

/**  【译】开始写刹车与死区结构体的说明注释，这是高级定时器专有的功能
  * @brief  BDTR structure definition  【译】@brief 摘要，说明这是刹车死区寄存器结构体的定义，BDTR 是寄存器名
  * @note   This structure is used only with TIM1 and TIM8.  【译】@note 注意，本结构体只用于 TIM1 和 TIM8 这两个高级定时器
  */	// 结束该结构体的文档注释，下面开始类型定义

typedef struct	// 开始定义刹车死区初始化结构体，配置高级定时器的安全保护功能
{

  uint16_t TIM_OSSRState;        /*!< Specifies the Off-State selection used in Run mode.  【译】运行模式下的关闭状态选择，决定通道关闭时输出由定时器还是引脚接管
                                      This parameter can be a value of @ref OSSR_Off_State_Selection_for_Run_mode_state */	// 接着上一行，使能后关闭的通道由定时器强制输出空闲电平，否则引脚浮空

  uint16_t TIM_OSSIState;        /*!< Specifies the Off-State used in Idle state.  【译】空闲模式下的关闭状态选择，决定空闲时输出是高阻态还是空闲电平
                                      This parameter can be a value of @ref OSSI_Off_State_Selection_for_Idle_mode_state */	// 接着上一行，使能后空闲时输出空闲电平，否则引脚呈高阻，一般选使能

  uint16_t TIM_LOCKLevel;        /*!< Specifies the LOCK level parameters.  【译】锁定级别，锁定后关键寄存器不能再改，防止程序跑飞时误改输出
                                      This parameter can be a value of @ref Lock_level */	// 接着上一行，取值见锁定级别宏，级别越高锁定的寄存器越多，一般填关闭

  uint16_t TIM_DeadTime;         /*!< Specifies the delay time between the switching-off and the  【译】死区时间，上下桥臂关断与开通之间插入的延时，防止同时导通短路
                                      switching-on of the outputs.  【译】接着上一行，取值 0x00 到 0xFF，实际延时由这个编码和定时器时钟共同决定
                                      This parameter can be a number between 0x00 and 0xFF  */	// 接着上一行，做电机或逆变电源必须留死区，只做普通 PWM 时填零即可

  uint16_t TIM_Break;            /*!< Specifies whether the TIM Break input is enabled or not.  【译】刹车输入使能，决定刹车引脚能否在故障时立刻封住所有输出
                                      This parameter can be a value of @ref Break_Input_enable_disable */	// 接着上一行，取值见刹车使能宏，填 Enable 启用，普通应用可关闭

  uint16_t TIM_BreakPolarity;    /*!< Specifies the TIM Break Input pin polarity.  【译】刹车输入极性，指定刹车引脚是高电平还是低电平算有效故障
                                      This parameter can be a value of @ref Break_Polarity */	// 接着上一行，要按外部保护电路输出的电平来选，选反了会一直刹车

  uint16_t TIM_AutomaticOutput;  /*!< Specifies whether the TIM Automatic Output feature is enabled or not.  【译】自动输出使能，决定下一次更新事件时是否自动恢复被刹车关掉的输出
                                      This parameter can be a value of @ref TIM_AOE_Bit_Set_Reset */	// 接着上一行，使能后故障消失输出自动恢复，否则要软件手动重新使能
} TIM_BDTRInitTypeDef;	// 结构体类型名 TIM_BDTRInitTypeDef，供刹车死区初始化函数使用

/** @defgroup TIM_Exported_constants  【译】定义子分组 对外常量，下面全是宏定义和参数合法性检查宏
  * @{  【译】该子分组的开始标记，只影响文档生成，不产生代码
  */	// 结束子分组标题的注释，编译器直接忽略

#define IS_TIM_ALL_PERIPH(PERIPH) (((PERIPH) == TIM1) || /* 参数检查宏，判断传进来的定时器指针是不是全部 17 个定时器之一 */ \
                                   ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，它是通用定时器，逻辑或继续向后判断 */ \
                                   ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，同样是通用定时器，有四个通道 */ \
                                   ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，用法与 TIM3 基本相同 */ \
                                   ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，它是三十二位定时器，计数值更大 */ \
                                   ((PERIPH) == TIM6) || /* 接着上一行，等于 TIM6 则通过，它是基本定时器，没有输出通道 */ \
                                   ((PERIPH) == TIM7) || /* 接着上一行，等于 TIM7 则通过，同样是基本定时器，常做时基用 */ \
                                   ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，它是高级定时器，带互补输出和刹车 */ \
                                   ((PERIPH) == TIM9) || /* 接着上一行，等于 TIM9 则通过，它是互联型芯片上的通用定时器 */ \
                                   ((PERIPH) == TIM10)|| /* 接着上一行，等于 TIM10 则通过，只有单通道，适合简单定时 */ \
                                   ((PERIPH) == TIM11)|| /* 接着上一行，等于 TIM11 则通过，与 TIM10 类似，通道数少 */ \
                                   ((PERIPH) == TIM12)|| /* 接着上一行，等于 TIM12 则通过，两个通道，常用于普通定时 */ \
                                   ((PERIPH) == TIM13)|| /* 接着上一行，等于 TIM13 则通过，单通道通用定时器 */ \
                                   ((PERIPH) == TIM14)|| /* 接着上一行，等于 TIM14 则通过，单通道，功能与 TIM13 相近 */ \
                                   ((PERIPH) == TIM15)|| /* 接着上一行，等于 TIM15 则通过，带互补输出的通用定时器 */ \
                                   ((PERIPH) == TIM16)|| /* 接着上一行，等于 TIM16 则通过，带互补输出，可用于半桥驱动 */ \
                                   ((PERIPH) == TIM17))	// 接着上一行，等于 TIM17 则通过，全部定时器列举到此结束

/* LIST1: TIM 1 and 8 */	// 注释说明，清单一只含 TIM1 与 TIM8 两个高级定时器，供带刹车功能的函数用
#define IS_TIM_LIST1_PERIPH(PERIPH)  (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单一，即是不是 TIM1 或 TIM8 */ \
                                      ((PERIPH) == TIM8))	// 接着上一行，等于 TIM8 则通过，本清单用于互补输出等高级功能检查

/* LIST2: TIM 1, 8, 15 16 and 17 */	// 注释说明，清单二含 TIM1 TIM8 与 TIM15 到 TIM17，都是带互补输出的型号
#define IS_TIM_LIST2_PERIPH(PERIPH) (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单二，决定能否使用这组高级功能 */ \
                                     ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，逻辑或继续检查后面的定时器 */ \
                                     ((PERIPH) == TIM15)|| /* 接着上一行，等于 TIM15 则通过，它是带互补输出的通用定时器 */ \
                                     ((PERIPH) == TIM16)|| /* 接着上一行，等于 TIM16 则通过，同样属于带互补输出的通用定时器 */ \
                                     ((PERIPH) == TIM17))	// 接着上一行，等于 TIM17 则通过，清单二的判断到此结束

/* LIST3: TIM 1, 2, 3, 4, 5 and 8 */	// 注释说明，清单三含 TIM1 到 TIM5 以及 TIM8，都是有四个通道的定时器
#define IS_TIM_LIST3_PERIPH(PERIPH) (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单三，供四通道相关函数使用 */ \
                                     ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，它是通用定时器，有四个通道 */ \
                                     ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，同样四个通道 */ \
                                     ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，常用来输出多路 PWM */ \
                                     ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，它是三十二位定时器，计数范围更大 */ \
                                     ((PERIPH) == TIM8))	// 接着上一行，等于 TIM8 则通过，清单三判断到此结束
									                                 
/* LIST4: TIM 1, 2, 3, 4, 5, 8, 15, 16 and 17 */	// 注释说明，清单四含 TIM1 到 TIM5 与 TIM8 以及 TIM15 到 TIM17 共九个
#define IS_TIM_LIST4_PERIPH(PERIPH) (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单四，这是覆盖面比较广的一组 */ \
                                     ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，通用定时器，有四个通道 */ \
                                     ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，常做编码器接口 */ \
                                     ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，通用定时器，用法同 TIM3 */ \
                                     ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，三十二位通用定时器，精度更高 */ \
                                     ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，高级定时器，带刹车与互补输出 */ \
                                     ((PERIPH) == TIM15)|| /* 接着上一行，等于 TIM15 则通过，带互补输出的通用定时器 */ \
                                     ((PERIPH) == TIM16)|| /* 接着上一行，等于 TIM16 则通过，单通道带互补输出 */ \
                                     ((PERIPH) == TIM17))	// 接着上一行，等于 TIM17 则通过，清单四判断到此结束

/* LIST5: TIM 1, 2, 3, 4, 5, 8 and 15 */	// 注释说明，清单五含 TIM1 到 TIM5 与 TIM8 和 TIM15，共七个定时器
#define IS_TIM_LIST5_PERIPH(PERIPH) (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单五，用于某组特定功能检查 */ \
                                     ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，通用定时器，四个通道 */ \
                                     ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，常做输入捕获 */ \
                                     ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，通用定时器，与 TIM3 基本相同 */ \
                                     ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，三十二位通用定时器，计数更大 */ \
                                     ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，高级定时器，功能最全的一类 */ \
                                     ((PERIPH) == TIM15))	// 接着上一行，等于 TIM15 则通过，清单五判断到此结束

/* LIST6: TIM 1, 2, 3, 4, 5, 8, 9, 12 and 15 */	// 注释说明，清单六含 TIM1 到 TIM5 与 TIM8 以及 TIM9 TIM12 和 TIM15 等型号
#define IS_TIM_LIST6_PERIPH(PERIPH)  (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单六，用于相关函数的前置检查 */ \
                                      ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，通用定时器，四个通道 */ \
                                      ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，通道数同样是四个 */ \
                                      ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，通用定时器，常输出多路 PWM */ \
                                      ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，三十二位通用定时器，计数值更大 */ \
                                      ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，高级定时器，带刹车与互补输出 */ \
                                      ((PERIPH) == TIM9) || /* 接着上一行，等于 TIM9 则通过，互联型芯片上的两通道定时器 */ \
									  ((PERIPH) == TIM12)|| /* 接着上一行，等于 TIM12 则通过，两通道通用定时器 */ \
                                      ((PERIPH) == TIM15))	// 接着上一行，等于 TIM15 则通过，清单六判断到此结束

/* LIST7: TIM 1, 2, 3, 4, 5, 6, 7, 8, 9, 12 and 15 */	// 注释说明，清单七在清单六基础上再加入 TIM6 与 TIM7 两个基本定时器
#define IS_TIM_LIST7_PERIPH(PERIPH)  (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单七，允许基本定时器通过 */ \
                                      ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，通用定时器，有四个通道 */ \
                                      ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，常做编码器接口 */ \
                                      ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，通用定时器，用法与 TIM3 相同 */ \
                                      ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，三十二位通用定时器，精度更高 */ \
                                      ((PERIPH) == TIM6) || /* 接着上一行，等于 TIM6 则通过，基本定时器，只能做时基与中断 */ \
                                      ((PERIPH) == TIM7) || /* 接着上一行，等于 TIM7 则通过，同样是基本定时器，无输出引脚 */ \
                                      ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，高级定时器，功能最完整 */ \
                                      ((PERIPH) == TIM9) || /* 接着上一行，等于 TIM9 则通过，互联型芯片上的通用定时器 */ \
                                      ((PERIPH) == TIM12)|| /* 接着上一行，等于 TIM12 则通过，两通道通用定时器 */ \
                                      ((PERIPH) == TIM15))	// 接着上一行，等于 TIM15 则通过，清单七判断到此结束

/* LIST8: TIM 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16 and 17 */	// 注释说明，清单八覆盖除 TIM6 TIM7 外的几乎全部定时器，型号最多
#define IS_TIM_LIST8_PERIPH(PERIPH)  (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单八，这是最宽的一组检查 */ \
                                      ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，通用定时器，四个通道 */ \
                                      ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，常做输入捕获 */ \
                                      ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，通用定时器，用法与 TIM3 相同 */ \
                                      ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，三十二位通用定时器，计数更大 */ \
                                      ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，高级定时器，带刹车与互补输出 */ \
                                      ((PERIPH) == TIM9) || /* 接着上一行，等于 TIM9 则通过，互联型芯片上的通用定时器 */ \
                                      ((PERIPH) == TIM10)|| /* 接着上一行，等于 TIM10 则通过，单通道通用定时器 */ \
                                      ((PERIPH) == TIM11)|| /* 接着上一行，等于 TIM11 则通过，单通道，功能与 TIM10 相近 */ \
                                      ((PERIPH) == TIM12)|| /* 接着上一行，等于 TIM12 则通过，两通道通用定时器 */ \
                                      ((PERIPH) == TIM13)|| /* 接着上一行，等于 TIM13 则通过，单通道通用定时器 */ \
                                      ((PERIPH) == TIM14)|| /* 接着上一行，等于 TIM14 则通过，单通道，与 TIM13 类似 */ \
                                      ((PERIPH) == TIM15)|| /* 接着上一行，等于 TIM15 则通过，带互补输出的通用定时器 */ \
                                      ((PERIPH) == TIM16)|| /* 接着上一行，等于 TIM16 则通过，单通道带互补输出 */ \
                                      ((PERIPH) == TIM17))	// 接着上一行，等于 TIM17 则通过，清单八判断到此结束

/* LIST9: TIM 1, 2, 3, 4, 5, 6, 7, 8, 15, 16, and 17 */	// 注释说明，清单九含 TIM1 到 TIM8 中的大部分以及 TIM15 到 TIM17
#define IS_TIM_LIST9_PERIPH(PERIPH)  (((PERIPH) == TIM1) || /* 参数检查宏，判断外设是否属于清单九，供带更新事件的函数使用 */ \
                                      ((PERIPH) == TIM2) || /* 接着上一行，等于 TIM2 则通过，通用定时器，四个通道 */ \
                                      ((PERIPH) == TIM3) || /* 接着上一行，等于 TIM3 则通过，通用定时器，常做定时中断 */ \
                                      ((PERIPH) == TIM4) || /* 接着上一行，等于 TIM4 则通过，通用定时器，用法与 TIM3 相同 */ \
                                      ((PERIPH) == TIM5) || /* 接着上一行，等于 TIM5 则通过，三十二位通用定时器，计数范围大 */ \
                                      ((PERIPH) == TIM6) || /* 接着上一行，等于 TIM6 则通过，基本定时器，只能做时基 */ \
                                      ((PERIPH) == TIM7) || /* 接着上一行，等于 TIM7 则通过，同样是基本定时器，无输出通道 */ \
                                      ((PERIPH) == TIM8) || /* 接着上一行，等于 TIM8 则通过，高级定时器，功能最完整 */ \
                                      ((PERIPH) == TIM15)|| /* 接着上一行，等于 TIM15 则通过，带互补输出的通用定时器 */ \
                                      ((PERIPH) == TIM16)|| /* 接着上一行，等于 TIM16 则通过，单通道带互补输出 */ \
                                      ((PERIPH) == TIM17))	// 接着上一行，等于 TIM17 则通过，全部清单列举到此结束
                                                                                                                                                                                                                          
/**  【译】文档注释开始，用来关闭上面那组常量分组的说明
  * @}  【译】Doxygen 语法，表示该分组的成员列举到此结束
  */	// 结束分组结束标记的注释块，编译器直接忽略

/** @defgroup TIM_Output_Compare_and_PWM_modes  【译】定义分组 输出比较与 PWM 模式，下面给出该模式的所有取值宏
  * @{  【译】表示该分组成员从这一行开始，只供文档工具识别
  */	// 结束分组开始说明的注释，不产生任何代码

#define TIM_OCMode_Timing                  ((uint16_t)0x0000)	// 输出比较模式 定时模式，匹配时只产生中断，不改变引脚电平
#define TIM_OCMode_Active                  ((uint16_t)0x0010)	// 输出比较模式 有效电平，比较匹配时把引脚强制为有效电平
#define TIM_OCMode_Inactive                ((uint16_t)0x0020)	// 输出比较模式 无效电平，比较匹配时把引脚强制为无效电平
#define TIM_OCMode_Toggle                  ((uint16_t)0x0030)	// 输出比较模式 翻转模式，每次比较匹配就把引脚电平取反一次
#define TIM_OCMode_PWM1                    ((uint16_t)0x0060)	// PWM 模式 1，计数值小于比较值时输出有效电平，是最常用的 PWM 模式
#define TIM_OCMode_PWM2                    ((uint16_t)0x0070)	// PWM 模式 2，与模式 1 相反，计数值小于比较值时输出无效电平
#define IS_TIM_OC_MODE(MODE) (((MODE) == TIM_OCMode_Timing) || /* 参数检查宏，判断输出比较模式取值是否合法，只有六种可选值 */ \
                              ((MODE) == TIM_OCMode_Active) || /* 接着上一行，等于有效电平模式则通过，逻辑或继续向后判断 */ \
                              ((MODE) == TIM_OCMode_Inactive) || /* 接着上一行，等于无效电平模式则通过，继续检查后面的取值 */ \
                              ((MODE) == TIM_OCMode_Toggle)|| /* 接着上一行，等于翻转模式则通过，下面开始检查两种 PWM 模式 */ \
                              ((MODE) == TIM_OCMode_PWM1) || /* 接着上一行，等于 PWM 模式 1 则通过，最后还剩 PWM 模式 2 */ \
                              ((MODE) == TIM_OCMode_PWM2))	// 接着上一行，等于 PWM 模式 2 则通过，六种模式检查到此结束
#define IS_TIM_OCM(MODE) (((MODE) == TIM_OCMode_Timing) || /* 参数检查宏，检查更宽，除六种比较模式外还允许两种强制动作 */ \
                          ((MODE) == TIM_OCMode_Active) || /* 接着上一行，等于有效电平模式则通过，逻辑或继续检查下一种 */ \
                          ((MODE) == TIM_OCMode_Inactive) || /* 接着上一行，等于无效电平模式则通过，继续向后判断 */ \
                          ((MODE) == TIM_OCMode_Toggle)|| /* 接着上一行，等于翻转模式则通过，下面开始检查两种 PWM 模式 */ \
                          ((MODE) == TIM_OCMode_PWM1) || /* 接着上一行，等于 PWM 模式 1 则通过，还要检查 PWM 模式 2 */ \
                          ((MODE) == TIM_OCMode_PWM2) ||	/* 接着上一行，等于 PWM 模式 2 则通过，开始检查强制动作 */ \
                          ((MODE) == TIM_ForcedAction_Active) || /* 接着上一行，等于强制为有效电平则通过，这是强制动作的一种 */ \
                          ((MODE) == TIM_ForcedAction_InActive))	// 接着上一行，等于强制为无效电平则通过，检查到此全部结束
/**  【译】文档注释开始，用来关闭上面的输出比较模式分组
  * @}  【译】Doxygen 语法，表示该分组的成员列举到此结束
  */	// 结束分组结束标记的注释块，对编译没有任何影响

/** @defgroup TIM_One_Pulse_Mode  【译】定义分组 单脉冲模式，下面给出该模式的两个取值宏
  * @{  【译】该分组成员的开始标记，只供文档工具识别
  */	// 结束分组开始说明的注释，编译器会直接忽略

#define TIM_OPMode_Single                  ((uint16_t)0x0008)	// 单脉冲模式，触发一次只输出一个脉冲就停止计数，适合精确定时
#define TIM_OPMode_Repetitive              ((uint16_t)0x0000)	// 重复脉冲模式，触发后连续不断输出脉冲，是默认的连续计数方式
#define IS_TIM_OPM_MODE(MODE) (((MODE) == TIM_OPMode_Single) || /* 参数检查宏，判断单脉冲模式取值是否合法，只有单次与重复两种 */ \
                               ((MODE) == TIM_OPMode_Repetitive))	// 接着上一行，等于重复模式则通过，其余取值都被视为非法
/**  【译】文档注释开始，用来关闭上面的单脉冲模式分组
  * @}  【译】Doxygen 语法，表示该分组成员列举到此结束
  */	// 结束分组结束标记的注释块，编译器直接忽略

/** @defgroup TIM_Channel  【译】定义分组 TIM 通道，下面给出四个通道各自的取值宏
  * @{  【译】该分组成员的开始标记，只供文档工具识别
  */	// 结束分组开始说明的注释，不产生任何代码

#define TIM_Channel_1                      ((uint16_t)0x0000)	// 通道一，对应捕获比较寄存器一，占一个引脚，是四通道里最常用的
#define TIM_Channel_2                      ((uint16_t)0x0004)	// 通道二，对应捕获比较寄存器二，可与通道一配合输出错相波形
#define TIM_Channel_3                      ((uint16_t)0x0008)	// 通道三，对应捕获比较寄存器三，部分定时器此通道没有引脚引出
#define TIM_Channel_4                      ((uint16_t)0x000C)	// 通道四，对应捕获比较寄存器四，通常只能做输入捕获或普通输出
#define IS_TIM_CHANNEL(CHANNEL) (((CHANNEL) == TIM_Channel_1) || /* 参数检查宏，判断通道号是否在四个通道之内，防止填错通道 */ \
                                 ((CHANNEL) == TIM_Channel_2) || /* 接着上一行，等于通道二则通过，逻辑或继续检查下一个通道 */ \
                                 ((CHANNEL) == TIM_Channel_3) || /* 接着上一行，等于通道三则通过，继续检查最后一个通道号 */ \
                                 ((CHANNEL) == TIM_Channel_4))	// 接着上一行，等于通道四则通过，四个通道的检查到此结束
#define IS_TIM_PWMI_CHANNEL(CHANNEL) (((CHANNEL) == TIM_Channel_1) || /* 参数检查宏，判断通道能否做 PWM 输入，只有通道一与通道二可以 */ \
                                      ((CHANNEL) == TIM_Channel_2))	// 接着上一行，等于通道二则通过，第三第四通道不支持该模式
#define IS_TIM_COMPLEMENTARY_CHANNEL(CHANNEL) (((CHANNEL) == TIM_Channel_1) || /* 参数检查宏，判断通道有没有互补输出，仅通道一至通道三具备 */ \
                                               ((CHANNEL) == TIM_Channel_2) || /* 接着上一行，等于通道二则通过，互补输出总是成对出现 */ \
                                               ((CHANNEL) == TIM_Channel_3))	// 接着上一行，等于通道三则通过，通道四没有互补端，检查结束
/**  【译】文档注释开始，用来关闭上面的通道分组
  * @}  【译】Doxygen 语法，表示该分组成员列举到此结束
  */	// 结束分组结束标记的注释块，对编译没有任何影响

/** @defgroup TIM_Clock_Division_CKD  【译】定义分组 时钟分频，下面给出滤波器采样时钟的三种分频取值
  * @{  【译】该分组成员的开始标记，只供文档工具识别
  */	// 结束分组开始说明的注释，编译器会直接忽略

#define TIM_CKD_DIV1                       ((uint16_t)0x0000)	// 时钟分频 不分频，滤波器采样时钟等于定时器时钟，采样最快
#define TIM_CKD_DIV2                       ((uint16_t)0x0100)	// 时钟分频 二分频，采样时钟降为一半，抗干扰稍好但响应变慢
#define TIM_CKD_DIV4                       ((uint16_t)0x0200)	// 时钟分频 四分频，采样时钟再降一半，滤波最强但延迟最大
#define IS_TIM_CKD_DIV(DIV) (((DIV) == TIM_CKD_DIV1) || /* 参数检查宏，判断时钟分频取值是否合法，只有一二四三种 */ \
                             ((DIV) == TIM_CKD_DIV2) || /* 接着上一行，等于二分频则通过，逻辑或继续检查四分频 */ \
                             ((DIV) == TIM_CKD_DIV4))	// 接着上一行，等于四分频则通过，三种分频检查到此结束
/**  【译】文档注释开始，用来关闭上面的时钟分频分组
  * @}  【译】Doxygen 语法，表示该分组成员列举到此结束
  */	// 结束分组结束标记的注释块，对编译没有影响

/** @defgroup TIM_Counter_Mode  【译】定义分组 计数模式，下面给出计数器五种计数方向的取值宏
  * @{  【译】该分组成员的开始标记，只供文档工具识别
  */	// 结束分组开始说明的注释，编译器会直接忽略

#define TIM_CounterMode_Up                 ((uint16_t)0x0000)	// 向上计数模式，从零加到周期值再回零，最常用，PWM 多是这种
#define TIM_CounterMode_Down               ((uint16_t)0x0010)	// 向下计数模式，从周期值减到零再重装，波形与向上计数正好相反
#define TIM_CounterMode_CenterAligned1     ((uint16_t)0x0020)	// 中央对齐模式一，先加后减，只在向下计数时产生比较中断
#define TIM_CounterMode_CenterAligned2     ((uint16_t)0x0040)	// 中央对齐模式二，先加后减，只在向上计数时产生比较中断
#define TIM_CounterMode_CenterAligned3     ((uint16_t)0x0060)	// 中央对齐模式三，先加后减，上下计数都产生中断，波形左右对称
#define IS_TIM_COUNTER_MODE(MODE) (((MODE) == TIM_CounterMode_Up) ||  /* 参数检查宏，判断计数模式取值是否合法，共五种计数方式 */ \
                                   ((MODE) == TIM_CounterMode_Down) || /* 接着上一行，等于向下计数则通过，逻辑或继续检查中央对齐三种 */ \
                                   ((MODE) == TIM_CounterMode_CenterAligned1) || /* 接着上一行，等于中央对齐模式一则通过，继续向后判断 */ \
                                   ((MODE) == TIM_CounterMode_CenterAligned2) || /* 接着上一行，等于中央对齐模式二则通过，还剩模式三 */ \
                                   ((MODE) == TIM_CounterMode_CenterAligned3))	// 接着上一行，等于中央对齐模式三则通过，检查到此结束
/**  【译】文档注释开始，用来关闭上面的计数模式分组
  * @}  【译】Doxygen 语法，表示该分组成员列举到此结束
  */	// 结束分组结束标记的注释块，对编译没有影响

/** @defgroup TIM_Output_Compare_Polarity  【译】定义分组 输出比较极性，下面给出两种极性取值
  * @{  【译】该分组成员的开始标记，只供文档工具识别
  */	// 结束分组开始说明的注释，编译器会直接忽略

#define TIM_OCPolarity_High                ((uint16_t)0x0000)	// 输出极性 高电平有效，比较匹配时引脚输出高电平，最常见接法
#define TIM_OCPolarity_Low                 ((uint16_t)0x0002)	// 输出极性 低电平有效，比较匹配时引脚输出低电平，相当于反相
#define IS_TIM_OC_POLARITY(POLARITY) (((POLARITY) == TIM_OCPolarity_High) || /* 参数检查宏，判断输出极性取值是否合法，只有高有效与低有效 */ \
                                      ((POLARITY) == TIM_OCPolarity_Low))	// 接着上一行，等于低电平有效则通过，其他数值都判为非法
/**  【译】文档注释开始，用来关闭上面的输出比较极性分组
  * @}  【译】Doxygen 语法，表示该分组成员列举到此结束
  */	// 结束分组结束标记的注释块，对编译没有影响

/** @defgroup TIM_Output_Compare_N_Polarity  【译】定义分组 互补输出极性，下面给出互补端的两种极性取值
  * @{  【译】该分组成员的开始标记，只供文档工具识别
  */	// 结束分组开始说明的注释，编译器会直接忽略
  
#define TIM_OCNPolarity_High               ((uint16_t)0x0000)	// 互补输出极性 高电平有效，互补端与主输出同相，是默认设置
#define TIM_OCNPolarity_Low                ((uint16_t)0x0008)	// 互补输出极性 低电平有效，互补端与主输出反相，用于全桥驱动
#define IS_TIM_OCN_POLARITY(POLARITY) (((POLARITY) == TIM_OCNPolarity_High) || /* 参数检查宏，判断互补输出极性是否合法，只有两种取值 */ \
                                       ((POLARITY) == TIM_OCNPolarity_Low))	// 接着上一行，等于低电平有效则通过，其余取值都判为非法
/**  【译】文档注释开始，用来关闭上面的互补输出极性分组
  * @}  【译】Doxygen 语法，表示该分组成员列举到此结束
  */	// 结束分组结束标记的注释块，对编译没有影响

/** @defgroup TIM_Output_Compare_state  【译】输出比较输出状态宏分组开始，控制各通道主输出引脚是否使能
  * @{
  */

#define TIM_OutputState_Disable            ((uint16_t)0x0000)	// 主输出禁止，对应输出使能位清零，引脚不再输出比较波形
#define TIM_OutputState_Enable             ((uint16_t)0x0001)	// 主输出使能，比较匹配时引脚才按设定模式翻转，输出 PWM 必须选它
#define IS_TIM_OUTPUT_STATE(STATE) (((STATE) == TIM_OutputState_Disable) || /* 参数合法性检查宏，判断传入的输出状态是否为禁止或使能 */ \
                                    ((STATE) == TIM_OutputState_Enable))	// 继续判断是否等于输出使能值，两个合法值之一才允许通过检查
/**
  * @}
  */ 

/** @defgroup TIM_Output_Compare_N_state  【译】互补输出状态宏分组开始，供高级定时器带死区的互补输出使用
  * @{
  */

#define TIM_OutputNState_Disable           ((uint16_t)0x0000)	// 互补输出禁止，CHxN 引脚保持无效电平，只有主通道参与输出
#define TIM_OutputNState_Enable            ((uint16_t)0x0004)	// 互补输出使能，CHxN 输出与主通道互补波形，常用于半桥驱动
#define IS_TIM_OUTPUTN_STATE(STATE) (((STATE) == TIM_OutputNState_Disable) || /* 参数合法性检查宏，判断互补输出状态参数是否合法 */ \
                                     ((STATE) == TIM_OutputNState_Enable))	// 继续判断是否等于互补输出使能值，两者之一才允许通过
/**
  * @}
  */ 

/** @defgroup TIM_Capture_Compare_state  【译】捕获比较通道总使能宏分组开始，决定通道是否与引脚接通
  * @{
  */

#define TIM_CCx_Enable                      ((uint16_t)0x0001)	// 捕获比较通道使能，对应使能位置一，引脚才接入定时器内部
#define TIM_CCx_Disable                     ((uint16_t)0x0000)	// 捕获比较通道关闭，引脚与定时器断开，可临时停止输出或捕获
#define IS_TIM_CCX(CCX) (((CCX) == TIM_CCx_Enable) || /* 参数合法性检查宏，判断捕获比较通道使能参数是否合法 */ \
                         ((CCX) == TIM_CCx_Disable))	// 继续判断是否等于通道关闭值，两种取值之一才允许通过
/**
  * @}
  */ 

/** @defgroup TIM_Capture_Compare_N_state  【译】互补捕获比较通道宏分组开始，单独控制 CHxN 引脚开关
  * @{
  */

#define TIM_CCxN_Enable                     ((uint16_t)0x0004)	// 互补通道使能，对应互补使能位置一，CHxN 引脚输出互补信号
#define TIM_CCxN_Disable                    ((uint16_t)0x0000)	// 互补通道关闭，CHxN 引脚为无效电平，只保留单路输出时选用
#define IS_TIM_CCXN(CCXN) (((CCXN) == TIM_CCxN_Enable) || /* 参数合法性检查宏，确认互补通道使能参数的取值是否合法 */ \
                           ((CCXN) == TIM_CCxN_Disable))	// 继续判断是否等于互补通道关闭值，两者之一才允许通过
/**
  * @}
  */ 

/** @defgroup Break_Input_enable_disable  【译】刹车输入使能宏分组开始，用于故障时立即封锁定时器输出
  * @{
  */

#define TIM_Break_Enable                   ((uint16_t)0x1000)	// 刹车功能使能，BKIN 引脚有效时硬件立刻关闭输出，保护功率管
#define TIM_Break_Disable                  ((uint16_t)0x0000)	// 刹车功能关闭，BKIN 引脚不再影响输出，调试时可先用它
#define IS_TIM_BREAK_STATE(STATE) (((STATE) == TIM_Break_Enable) || /* 参数合法性检查宏，判断刹车使能参数是否只有两种合法值 */ \
                                   ((STATE) == TIM_Break_Disable))	// 继续判断是否等于刹车关闭值，两者之一才允许通过检查
/**
  * @}
  */ 

/** @defgroup Break_Polarity  【译】刹车输入极性宏分组开始，决定 BKIN 引脚何种电平算有效
  * @{
  */

#define TIM_BreakPolarity_Low              ((uint16_t)0x0000)	// 刹车低电平有效，BKIN 引脚为低时触发封锁，按硬件接法选择
#define TIM_BreakPolarity_High             ((uint16_t)0x2000)	// 刹车高电平有效，BKIN 引脚为高时触发封锁输出
#define IS_TIM_BREAK_POLARITY(POLARITY) (((POLARITY) == TIM_BreakPolarity_Low) || /* 参数合法性检查宏，确认刹车极性参数为低有效或高有效 */ \
                                         ((POLARITY) == TIM_BreakPolarity_High))	// 继续判断是否等于高电平有效，两个合法值之一才通过
/**
  * @}
  */ 

/** @defgroup TIM_AOE_Bit_Set_Reset  【译】自动输出使能宏分组开始，决定刹车解除后输出能否自动恢复
  * @{
  */

#define TIM_AutomaticOutput_Enable         ((uint16_t)0x4000)	// 自动输出使能，刹车信号消失后主输出自动恢复，无需软件干预
#define TIM_AutomaticOutput_Disable        ((uint16_t)0x0000)	// 自动输出关闭，刹车后必须由软件重新使能主输出才能继续工作
#define IS_TIM_AUTOMATIC_OUTPUT_STATE(STATE) (((STATE) == TIM_AutomaticOutput_Enable) || /* 参数合法性检查宏，判断自动输出使能参数是否为两种合法值 */ \
                                              ((STATE) == TIM_AutomaticOutput_Disable))	// 继续判断是否等于自动输出关闭值，两者之一才允许通过
/**
  * @}
  */ 

/** @defgroup Lock_level  【译】锁定级别宏分组开始，防止程序跑飞时误改关键寄存器位
  * @{
  */

#define TIM_LOCKLevel_OFF                  ((uint16_t)0x0000)	// 锁定关闭，所有相关位都能改写，配置阶段常用这一级
#define TIM_LOCKLevel_1                    ((uint16_t)0x0100)	// 锁定级别一，冻结部分保护位，仍允许修改输出使能和极性
#define TIM_LOCKLevel_2                    ((uint16_t)0x0200)	// 锁定级别二，再冻结更多位，只留少数位可改，安全性更高
#define TIM_LOCKLevel_3                    ((uint16_t)0x0300)	// 锁定级别三，全部相关位冻结，只能靠复位才能解除锁定
#define IS_TIM_LOCK_LEVEL(LEVEL) (((LEVEL) == TIM_LOCKLevel_OFF) || /* 参数合法性检查宏，判断锁定级别是否为关闭或一至三级 */ \
                                  ((LEVEL) == TIM_LOCKLevel_1) || /* 继续判断是否等于锁定级别一，是则参数合法 */ \
                                  ((LEVEL) == TIM_LOCKLevel_2) || /* 继续判断是否等于锁定级别二，是则参数合法 */ \
                                  ((LEVEL) == TIM_LOCKLevel_3))	// 最后判断是否等于锁定级别三，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup OSSI_Off_State_Selection_for_Idle_mode_state  【译】空闲关闭状态宏分组开始，决定主输出关闭时引脚输出什么电平
  * @{
  */

#define TIM_OSSIState_Enable               ((uint16_t)0x0400)	// 空闲时若主输出关闭则强制输出无效电平，避免功率管误导通
#define TIM_OSSIState_Disable              ((uint16_t)0x0000)	// 空闲时不强制无效电平，引脚电平由各通道空闲状态位决定
#define IS_TIM_OSSI_STATE(STATE) (((STATE) == TIM_OSSIState_Enable) || /* 参数合法性检查宏，判断空闲关闭状态参数是否为合法取值 */ \
                                  ((STATE) == TIM_OSSIState_Disable))	// 继续判断是否等于空闲关闭状态禁止值，两者之一才通过
/**
  * @}
  */

/** @defgroup OSSR_Off_State_Selection_for_Run_mode_state  【译】运行关闭状态宏分组开始，决定运行中关闭通道时引脚的电平
  * @{
  */

#define TIM_OSSRState_Enable               ((uint16_t)0x0800)	// 运行中通道关闭时强制输出无效电平，适合驱动半桥避免直通
#define TIM_OSSRState_Disable              ((uint16_t)0x0000)	// 运行中通道关闭时不强制，输出电平仍由比较结果决定
#define IS_TIM_OSSR_STATE(STATE) (((STATE) == TIM_OSSRState_Enable) || /* 参数合法性检查宏，判断运行关闭状态参数是否为合法取值 */ \
                                  ((STATE) == TIM_OSSRState_Disable))	// 继续判断是否等于运行关闭状态禁止值，两者之一才通过
/**
  * @}
  */ 

/** @defgroup TIM_Output_Compare_Idle_State  【译】主输出空闲电平宏分组开始，设定刹车或空闲时主通道的电平
  * @{
  */

#define TIM_OCIdleState_Set                ((uint16_t)0x0100)	// 空闲时主输出置高电平，对应空闲状态位写一，适合低有效电路
#define TIM_OCIdleState_Reset              ((uint16_t)0x0000)	// 空闲时主输出置低电平，对应空闲状态位写零，最常见的选择
#define IS_TIM_OCIDLE_STATE(STATE) (((STATE) == TIM_OCIdleState_Set) || /* 参数合法性检查宏，判断主输出空闲电平参数是否合法 */ \
                                    ((STATE) == TIM_OCIdleState_Reset))	// 继续判断是否等于空闲复位即低电平，两者之一才允许通过
/**
  * @}
  */ 

/** @defgroup TIM_Output_Compare_N_Idle_State  【译】互补输出空闲电平宏分组开始，设定空闲时 CHxN 引脚的电平
  * @{
  */

#define TIM_OCNIdleState_Set               ((uint16_t)0x0200)	// 空闲时互补输出置高电平，适合低电平有效的互补驱动电路
#define TIM_OCNIdleState_Reset             ((uint16_t)0x0000)	// 空闲时互补输出置低电平，适合高电平有效的互补驱动电路
#define IS_TIM_OCNIDLE_STATE(STATE) (((STATE) == TIM_OCNIdleState_Set) || /* 参数合法性检查宏，判断互补输出空闲电平参数是否合法 */ \
                                     ((STATE) == TIM_OCNIdleState_Reset))	// 继续判断是否等于空闲复位即低电平，两者之一才允许通过
/**
  * @}
  */ 

/** @defgroup TIM_Input_Capture_Polarity  【译】输入捕获极性宏分组开始，决定捕获单元记录哪种边沿
  * @{
  */

#define  TIM_ICPolarity_Rising             ((uint16_t)0x0000)	// 上升沿捕获，信号由低变高时把计数器当前值锁存到比较寄存器
#define  TIM_ICPolarity_Falling            ((uint16_t)0x0002)	// 下降沿捕获，信号由高变低时锁存计数值，可算低电平宽度
#define  TIM_ICPolarity_BothEdge           ((uint16_t)0x000A)	// 双边沿捕获，上升沿和下降沿都锁存，常用来测量脉宽和周期
#define IS_TIM_IC_POLARITY(POLARITY) (((POLARITY) == TIM_ICPolarity_Rising) || /* 参数合法性检查宏，只允许上升沿或下降沿两种极性通过 */ \
                                      ((POLARITY) == TIM_ICPolarity_Falling))	// 继续判断是否等于下降沿捕获值，两者之一才允许通过
#define IS_TIM_IC_POLARITY_LITE(POLARITY) (((POLARITY) == TIM_ICPolarity_Rising) || /* 放宽版极性检查宏，额外允许双边沿，供编码器等场景使用 */ \
                                           ((POLARITY) == TIM_ICPolarity_Falling)|| /* 继续判断是否等于下降沿捕获值，是则参数合法 */ \
                                           ((POLARITY) == TIM_ICPolarity_BothEdge))	// 最后允许双边沿捕获，三种取值都算合法，注意仅高级用法
/**
  * @}
  */ 

/** @defgroup TIM_Input_Capture_Selection  【译】输入捕获映射宏分组开始，选择输入引脚接到哪个捕获单元
  * @{
  */

#define TIM_ICSelection_DirectTI           ((uint16_t)0x0001) /*!< TIM Input 1, 2, 3 or 4 is selected to be  【译】直连映射，输入一二三四分别接捕获一二三四，最常用测频率
                                                                   connected to IC1, IC2, IC3 or IC4, respectively */	// 英文原文续行，说明直连时输入与捕获单元的对应关系
#define TIM_ICSelection_IndirectTI         ((uint16_t)0x0002) /*!< TIM Input 1, 2, 3 or 4 is selected to be  【译】交叉映射，输入一接捕获二、输入二接捕获一，可同时测频率和占空比
                                                                   connected to IC2, IC1, IC4 or IC3, respectively. */	// 英文原文续行，说明交叉连接时输入与捕获单元的对应关系
#define TIM_ICSelection_TRC                ((uint16_t)0x0003) /*!< TIM Input 1, 2, 3 or 4 is selected to be connected to TRC. */	// 接到触发控制器，作为从模式触发源使用，不占用捕获寄存器
#define IS_TIM_IC_SELECTION(SELECTION) (((SELECTION) == TIM_ICSelection_DirectTI) || /* 参数合法性检查宏，判断捕获映射方式是否为三种合法值之一 */ \
                                        ((SELECTION) == TIM_ICSelection_IndirectTI) || /* 继续判断是否等于交叉映射值，是则参数合法 */ \
                                        ((SELECTION) == TIM_ICSelection_TRC))	// 最后判断是否等于触发控制器映射，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup TIM_Input_Capture_Prescaler  【译】输入捕获分频宏分组开始，决定检测到几个边沿才捕获一次
  * @{
  */

#define TIM_ICPSC_DIV1                     ((uint16_t)0x0000) /*!< Capture performed each time an edge is detected on the capture input. */	// 不分频，每个有效边沿都捕获一次，测量分辨率最高
#define TIM_ICPSC_DIV2                     ((uint16_t)0x0004) /*!< Capture performed once every 2 events. */	// 二分频，每两个有效边沿才捕获一次，适合边沿很密的信号
#define TIM_ICPSC_DIV4                     ((uint16_t)0x0008) /*!< Capture performed once every 4 events. */	// 四分频，每四个有效边沿捕获一次，可进一步降低捕获频率
#define TIM_ICPSC_DIV8                     ((uint16_t)0x000C) /*!< Capture performed once every 8 events. */	// 八分频，每八个有效边沿捕获一次，用于频率很高的输入信号
#define IS_TIM_IC_PRESCALER(PRESCALER) (((PRESCALER) == TIM_ICPSC_DIV1) || /* 参数合法性检查宏，判断捕获分频值是否为不二四八分频之一 */ \
                                        ((PRESCALER) == TIM_ICPSC_DIV2) || /* 继续判断是否等于二分频值，是则参数合法 */ \
                                        ((PRESCALER) == TIM_ICPSC_DIV4) || /* 继续判断是否等于四分频值，是则参数合法 */ \
                                        ((PRESCALER) == TIM_ICPSC_DIV8))	// 最后判断是否等于八分频值，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup TIM_interrupt_sources  【译】定时器中断源宏分组开始，用于开中断、查标志和清标志
  * @{
  */

#define TIM_IT_Update                      ((uint16_t)0x0001)	// 更新中断，计数器溢出或重装载时触发，最常用于定时任务
#define TIM_IT_CC1                         ((uint16_t)0x0002)	// 捕获比较一中断，通道一捕获到边沿或比较匹配时触发
#define TIM_IT_CC2                         ((uint16_t)0x0004)	// 捕获比较二中断，通道二捕获到边沿或比较匹配时触发
#define TIM_IT_CC3                         ((uint16_t)0x0008)	// 捕获比较三中断，通道三捕获到边沿或比较匹配时触发
#define TIM_IT_CC4                         ((uint16_t)0x0010)	// 捕获比较四中断，通道四捕获到边沿或比较匹配时触发
#define TIM_IT_COM                         ((uint16_t)0x0020)	// 换相中断，换相事件发生时触发，只有高级定时器才具备
#define TIM_IT_Trigger                     ((uint16_t)0x0040)	// 触发中断，外部触发信号到来时产生，常用于从模式计数
#define TIM_IT_Break                       ((uint16_t)0x0080)	// 刹车中断，BKIN 引脚有效触发时产生，可记录故障原因
#define IS_TIM_IT(IT) ((((IT) & (uint16_t)0xFF00) == 0x0000) && ((IT) != 0x0000))	// 参数合法性检查宏，高八位必须为零且整体非零，即只含合法中断位

#define IS_TIM_GET_IT(IT) (((IT) == TIM_IT_Update) || /* 参数合法性检查宏，确认查询标志时传入的是单个中断源 */ \
                           ((IT) == TIM_IT_CC1) || /* 继续判断是否等于捕获比较一中断值，是则合法 */ \
                           ((IT) == TIM_IT_CC2) || /* 继续判断是否等于捕获比较二中断值，是则合法 */ \
                           ((IT) == TIM_IT_CC3) || /* 继续判断是否等于捕获比较三中断值，是则合法 */ \
                           ((IT) == TIM_IT_CC4) || /* 继续判断是否等于捕获比较四中断值，是则合法 */ \
                           ((IT) == TIM_IT_COM) || /* 继续判断是否等于换相中断值，是则合法 */ \
                           ((IT) == TIM_IT_Trigger) || /* 继续判断是否等于触发中断值，是则合法 */ \
                           ((IT) == TIM_IT_Break))	// 最后判断是否等于刹车中断值，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup TIM_DMA_Base_address  【译】DMA 基地址宏分组开始，指明突发传输从哪个寄存器开始访问
  * @{
  */

#define TIM_DMABase_CR1                    ((uint16_t)0x0000)	// 控制寄存器一的地址偏移为零，突发可从它开始写
#define TIM_DMABase_CR2                    ((uint16_t)0x0001)	// 控制寄存器二偏移一，含输出比较空闲电平和捕获预分频等位
#define TIM_DMABase_SMCR                   ((uint16_t)0x0002)	// 从模式控制寄存器偏移二，配置触发源选择和从模式
#define TIM_DMABase_DIER                   ((uint16_t)0x0003)	// 中断使能寄存器偏移三，突发写它可一次开关多个中断
#define TIM_DMABase_SR                     ((uint16_t)0x0004)	// 状态寄存器偏移四，突发读它可一次取回多个标志
#define TIM_DMABase_EGR                    ((uint16_t)0x0005)	// 事件产生寄存器偏移五，写它可软件产生更新等事件
#define TIM_DMABase_CCMR1                  ((uint16_t)0x0006)	// 捕获比较模式寄存器一偏移六，配置通道一和通道二的模式
#define TIM_DMABase_CCMR2                  ((uint16_t)0x0007)	// 捕获比较模式寄存器二偏移七，配置通道三和通道四的模式
#define TIM_DMABase_CCER                   ((uint16_t)0x0008)	// 捕获比较使能寄存器偏移八，总开关各通道的输出与捕获
#define TIM_DMABase_CNT                    ((uint16_t)0x0009)	// 计数器寄存器偏移九，突发读它可多次取回当前计数值
#define TIM_DMABase_PSC                    ((uint16_t)0x000A)	// 预分频寄存器偏移十，写入计数时钟的分频系数
#define TIM_DMABase_ARR                    ((uint16_t)0x000B)	// 自动重装载寄存器偏移十一，决定计数周期也就是定时时间
#define TIM_DMABase_RCR                    ((uint16_t)0x000C)	// 重复计数器偏移十二，高级定时器每几次溢出才更新一次
#define TIM_DMABase_CCR1                   ((uint16_t)0x000D)	// 捕获比较寄存器一偏移十三，存放通道一比较值或捕获值
#define TIM_DMABase_CCR2                   ((uint16_t)0x000E)	// 捕获比较寄存器二偏移十四，存放通道二比较值或捕获值
#define TIM_DMABase_CCR3                   ((uint16_t)0x000F)	// 捕获比较寄存器三偏移十五，存放通道三比较值或捕获值
#define TIM_DMABase_CCR4                   ((uint16_t)0x0010)	// 捕获比较寄存器四偏移十六，存放通道四比较值或捕获值
#define TIM_DMABase_BDTR                   ((uint16_t)0x0011)	// 刹车死区寄存器偏移十七，配置死区时间和刹车相关极性
#define TIM_DMABase_DCR                    ((uint16_t)0x0012)	// DMA 控制寄存器偏移十八，配置突发长度和本次基地址
#define IS_TIM_DMA_BASE(BASE) (((BASE) == TIM_DMABase_CR1) || /* 参数合法性检查宏，判断 DMA 基地址是否为十九个寄存器之一 */ \
                               ((BASE) == TIM_DMABase_CR2) || /* 继续判断是否等于控制寄存器二的偏移值 */ \
                               ((BASE) == TIM_DMABase_SMCR) || /* 继续判断是否等于从模式控制寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_DIER) || /* 继续判断是否等于中断使能寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_SR) || /* 继续判断是否等于状态寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_EGR) || /* 继续判断是否等于事件产生寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCMR1) || /* 继续判断是否等于捕获比较模式寄存器一的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCMR2) || /* 继续判断是否等于捕获比较模式寄存器二的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCER) || /* 继续判断是否等于捕获比较使能寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_CNT) || /* 继续判断是否等于计数器寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_PSC) || /* 继续判断是否等于预分频寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_ARR) || /* 继续判断是否等于自动重装载寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_RCR) || /* 继续判断是否等于重复计数器的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCR1) || /* 继续判断是否等于捕获比较寄存器一的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCR2) || /* 继续判断是否等于捕获比较寄存器二的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCR3) || /* 继续判断是否等于捕获比较寄存器三的偏移值 */ \
                               ((BASE) == TIM_DMABase_CCR4) || /* 继续判断是否等于捕获比较寄存器四的偏移值 */ \
                               ((BASE) == TIM_DMABase_BDTR) || /* 继续判断是否等于刹车死区寄存器的偏移值 */ \
                               ((BASE) == TIM_DMABase_DCR))	// 最后判断是否等于 DMA 控制寄存器的偏移值，任一成立即合法
/**
  * @}
  */ 

/** @defgroup TIM_DMA_Burst_Length  【译】DMA 突发长度宏分组开始，设定一次触发连续传输几个寄存器
  * @{
  */

#define TIM_DMABurstLength_1Transfer           ((uint16_t)0x0000)	// 一次突发只传一个寄存器，最短最省总线时间
#define TIM_DMABurstLength_2Transfers          ((uint16_t)0x0100)	// 一次突发传两个寄存器，常用于同时更新周期和比较值
#define TIM_DMABurstLength_3Transfers          ((uint16_t)0x0200)	// 一次突发传三个寄存器，适合连续更新通道一二三的比较值
#define TIM_DMABurstLength_4Transfers          ((uint16_t)0x0300)	// 一次突发传四个寄存器，可一次性刷完四个比较值
#define TIM_DMABurstLength_5Transfers          ((uint16_t)0x0400)	// 一次突发传五个寄存器，长度字段按传输个数减一填写
#define TIM_DMABurstLength_6Transfers          ((uint16_t)0x0500)	// 一次突发传六个寄存器，适合批量刷新相邻配置
#define TIM_DMABurstLength_7Transfers          ((uint16_t)0x0600)	// 一次突发传七个寄存器，长度字段随个数递增
#define TIM_DMABurstLength_8Transfers          ((uint16_t)0x0700)	// 一次突发传八个寄存器，DMA 连续搬运八个半字
#define TIM_DMABurstLength_9Transfers          ((uint16_t)0x0800)	// 一次突发传九个寄存器，适合较长的一串配置刷新
#define TIM_DMABurstLength_10Transfers         ((uint16_t)0x0900)	// 一次突发传十个寄存器，长度字段继续加一
#define TIM_DMABurstLength_11Transfers         ((uint16_t)0x0A00)	// 一次突发传十一个寄存器，注意源缓冲区也要足够大
#define TIM_DMABurstLength_12Transfers         ((uint16_t)0x0B00)	// 一次突发传十二个寄存器，传输期间配置连续变化
#define TIM_DMABurstLength_13Transfers         ((uint16_t)0x0C00)	// 一次突发传十三个寄存器，属于很长的突发，慎用
#define TIM_DMABurstLength_14Transfers         ((uint16_t)0x0D00)	// 一次突发传十四个寄存器，需确认 DMA 允许的最大长度
#define TIM_DMABurstLength_15Transfers         ((uint16_t)0x0E00)	// 一次突发传十五个寄存器，长度字段以十六进制零 E 开头
#define TIM_DMABurstLength_16Transfers         ((uint16_t)0x0F00)	// 一次突发传十六个寄存器，接近整组寄存器的规模
#define TIM_DMABurstLength_17Transfers         ((uint16_t)0x1000)	// 一次突发传十七个寄存器，只在特殊批量配置时使用
#define TIM_DMABurstLength_18Transfers         ((uint16_t)0x1100)	// 一次突发传十八个寄存器，是本芯片允许的最长突发长度
#define IS_TIM_DMA_LENGTH(LENGTH) (((LENGTH) == TIM_DMABurstLength_1Transfer) || /* 参数合法性检查宏，判断突发长度是否为一至十八个传输之一 */ \
                                   ((LENGTH) == TIM_DMABurstLength_2Transfers) || /* 继续判断是否等于突发传两个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_3Transfers) || /* 继续判断是否等于突发传三个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_4Transfers) || /* 继续判断是否等于突发传四个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_5Transfers) || /* 继续判断是否等于突发传五个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_6Transfers) || /* 继续判断是否等于突发传六个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_7Transfers) || /* 继续判断是否等于突发传七个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_8Transfers) || /* 继续判断是否等于突发传八个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_9Transfers) || /* 继续判断是否等于突发传九个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_10Transfers) || /* 继续判断是否等于突发传十个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_11Transfers) || /* 继续判断是否等于突发传十一个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_12Transfers) || /* 继续判断是否等于突发传十二个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_13Transfers) || /* 继续判断是否等于突发传十三个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_14Transfers) || /* 继续判断是否等于突发传十四个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_15Transfers) || /* 继续判断是否等于突发传十五个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_16Transfers) || /* 继续判断是否等于突发传十六个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_17Transfers) || /* 继续判断是否等于突发传十七个寄存器的长度值 */ \
                                   ((LENGTH) == TIM_DMABurstLength_18Transfers))	// 最后判断是否等于突发传十八个寄存器的长度值，任一成立即合法
/**
  * @}
  */ 

/** @defgroup TIM_DMA_sources  【译】DMA 请求源宏分组开始，指定哪个事件向 DMA 发出请求
  * @{
  */

#define TIM_DMA_Update                     ((uint16_t)0x0100)	// 更新事件产生 DMA 请求，可周期搬运数据，例如调亮度
#define TIM_DMA_CC1                        ((uint16_t)0x0200)	// 通道一捕获比较事件产生 DMA 请求，捕获后自动搬走结果
#define TIM_DMA_CC2                        ((uint16_t)0x0400)	// 通道二捕获比较事件产生 DMA 请求，捕获后自动搬走结果
#define TIM_DMA_CC3                        ((uint16_t)0x0800)	// 通道三捕获比较事件产生 DMA 请求，捕获后自动搬走结果
#define TIM_DMA_CC4                        ((uint16_t)0x1000)	// 通道四捕获比较事件产生 DMA 请求，捕获后自动搬走结果
#define TIM_DMA_COM                        ((uint16_t)0x2000)	// 换相事件产生 DMA 请求，只有高级定时器支持这个请求源
#define TIM_DMA_Trigger                    ((uint16_t)0x4000)	// 触发事件产生 DMA 请求，外部信号可启动一次 DMA 传输
#define IS_TIM_DMA_SOURCE(SOURCE) ((((SOURCE) & (uint16_t)0x80FF) == 0x0000) && ((SOURCE) != 0x0000))	// 参数合法性检查宏，屏蔽无效位后须为零且整体非零，即只含合法请求位

/**
  * @}
  */ 

/** @defgroup TIM_External_Trigger_Prescaler  【译】外部触发预分频宏分组开始，先把外部触发信号分频再计数
  * @{
  */

#define TIM_ExtTRGPSC_OFF                  ((uint16_t)0x0000)	// 外部触发不分频，每个有效边沿都让计数器加一或减一
#define TIM_ExtTRGPSC_DIV2                 ((uint16_t)0x1000)	// 外部触发二分频，两个边沿计一个数，适合较快的信号
#define TIM_ExtTRGPSC_DIV4                 ((uint16_t)0x2000)	// 外部触发四分频，四个边沿计一个数，进一步降低计数频率
#define TIM_ExtTRGPSC_DIV8                 ((uint16_t)0x3000)	// 外部触发八分频，八个边沿计一个数，适合高频外部时钟
#define IS_TIM_EXT_PRESCALER(PRESCALER) (((PRESCALER) == TIM_ExtTRGPSC_OFF) || /* 参数合法性检查宏，确认外部触发分频为不分频或二四八分频 */ \
                                         ((PRESCALER) == TIM_ExtTRGPSC_DIV2) || /* 继续判断是否等于外部触发二分频值，是则合法 */ \
                                         ((PRESCALER) == TIM_ExtTRGPSC_DIV4) || /* 继续判断是否等于外部触发四分频值，是则合法 */ \
                                         ((PRESCALER) == TIM_ExtTRGPSC_DIV8))	// 最后判断是否等于外部触发八分频值，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup TIM_Internal_Trigger_Selection  【译】触发源选择宏分组开始，决定从模式或计数时钟取自哪个信号
  * @{
  */

#define TIM_TS_ITR0                        ((uint16_t)0x0000)	// 内部触发零，接内部 ITR0 线，常由另一个定时器的输出提供
#define TIM_TS_ITR1                        ((uint16_t)0x0010)	// 内部触发一，接内部 ITR1 线，级联时按芯片手册连线选用
#define TIM_TS_ITR2                        ((uint16_t)0x0020)	// 内部触发二，接内部 ITR2 线，用于定时器之间的联动
#define TIM_TS_ITR3                        ((uint16_t)0x0030)	// 内部触发三，接内部 ITR3 线，用于定时器之间的联动
#define TIM_TS_TI1F_ED                     ((uint16_t)0x0040)	// 触发源为 TI1 边沿检测器，上升沿和下降沿都触发，常用作外部时钟
#define TIM_TS_TI1FP1                      ((uint16_t)0x0050)	// 触发源为经滤波和极性选择的 TI1，只按设定边沿触发
#define TIM_TS_TI2FP2                      ((uint16_t)0x0060)	// 触发源为经滤波和极性选择的 TI2，可让通道二作外部时钟输入
#define TIM_TS_ETRF                        ((uint16_t)0x0070)	// 触发源为外部触发 ETRF，经 ETR 引脚滤波分频后送入
#define IS_TIM_TRIGGER_SELECTION(SELECTION) (((SELECTION) == TIM_TS_ITR0) || /* 参数合法性检查宏，判断触发源是否为八种合法取值之一 */ \
                                             ((SELECTION) == TIM_TS_ITR1) || /* 继续判断是否等于内部触发一值，是则合法 */ \
                                             ((SELECTION) == TIM_TS_ITR2) || /* 继续判断是否等于内部触发二值，是则合法 */ \
                                             ((SELECTION) == TIM_TS_ITR3) || /* 继续判断是否等于内部触发三值，是则合法 */ \
                                             ((SELECTION) == TIM_TS_TI1F_ED) || /* 继续判断是否等于 TI1 边沿检测值，是则合法 */ \
                                             ((SELECTION) == TIM_TS_TI1FP1) || /* 继续判断是否等于 TI1 滤波后信号值，是则合法 */ \
                                             ((SELECTION) == TIM_TS_TI2FP2) || /* 继续判断是否等于 TI2 滤波后信号值，是则合法 */ \
                                             ((SELECTION) == TIM_TS_ETRF))	// 最后判断是否等于外部触发值，任一成立即允许通过
#define IS_TIM_INTERNAL_TRIGGER_SELECTION(SELECTION) (((SELECTION) == TIM_TS_ITR0) || /* 参数合法性检查宏，只允许四个内部触发线，供内部触发场景调用 */ \
                                                      ((SELECTION) == TIM_TS_ITR1) || /* 继续判断是否等于内部触发一值，是则合法 */ \
                                                      ((SELECTION) == TIM_TS_ITR2) || /* 继续判断是否等于内部触发二值，是则合法 */ \
                                                      ((SELECTION) == TIM_TS_ITR3))	// 最后判断是否等于内部触发三值，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup TIM_TIx_External_Clock_Source  【译】外部时钟源宏分组开始，指定用哪个输入引脚作为计数时钟
  * @{
  */

#define TIM_TIxExternalCLK1Source_TI1      ((uint16_t)0x0050)	// 选 TI1 引脚作外部时钟一，信号经滤波后驱动计数器
#define TIM_TIxExternalCLK1Source_TI2      ((uint16_t)0x0060)	// 选 TI2 引脚作外部时钟一，常用于编码器或外部脉冲计数
#define TIM_TIxExternalCLK1Source_TI1ED    ((uint16_t)0x0040)	// 选 TI1 边沿检测作外部时钟，上升沿和下降沿都计数，测速更细
#define IS_TIM_TIXCLK_SOURCE(SOURCE) (((SOURCE) == TIM_TIxExternalCLK1Source_TI1) || /* 参数合法性检查宏，确认外部时钟源为 TI1、TI2 或 TI1 边沿 */ \
                                      ((SOURCE) == TIM_TIxExternalCLK1Source_TI2) || /* 继续判断是否等于 TI2 引脚作为时钟源，是则合法 */ \
                                      ((SOURCE) == TIM_TIxExternalCLK1Source_TI1ED))	// 最后判断是否等于 TI1 边沿检测时钟源，任一成立即允许通过
/**
  * @}
  */ 

/** @defgroup TIM_External_Trigger_Polarity  【译】外部触发极性宏分组开始，决定 ETR 引脚何种电平算有效
  * @{
  */ 
#define TIM_ExtTRGPolarity_Inverted        ((uint16_t)0x8000)	// 外部触发反相，ETR 低电平或下降沿为有效，按硬件接法选择
#define TIM_ExtTRGPolarity_NonInverted     ((uint16_t)0x0000)	// 外部触发同相，ETR 高电平或上升沿为有效，最常用的接法
#define IS_TIM_EXT_POLARITY(POLARITY) (((POLARITY) == TIM_ExtTRGPolarity_Inverted) || /* 参数合法性检查宏，确认外部触发极性为反相或同相 */ \
                                       ((POLARITY) == TIM_ExtTRGPolarity_NonInverted))	// 继续判断是否等于同相值，两个合法值之一才允许通过
/**
  * @}
  */

/** @defgroup TIM_Prescaler_Reload_Mode  【译】预分频重装载模式宏分组开始，决定预分频值何时真正生效
  * @{
  */

#define TIM_PSCReloadMode_Update           ((uint16_t)0x0000)	// 预分频重装载模式为更新：新分频值等计数器溢出产生更新事件后才生效
#define TIM_PSCReloadMode_Immediate        ((uint16_t)0x0001)	// 预分频重装载模式为立即：写分频值后马上生效，不等更新事件，适合快速改频率
#define IS_TIM_PRESCALER_RELOAD(RELOAD) (((RELOAD) == TIM_PSCReloadMode_Update) || /* 参数合法性检查：确认重装载模式只能是立即或更新两种取值，否则报错 */ \
                                         ((RELOAD) == TIM_PSCReloadMode_Immediate))	// 继续上一行检查：等于立即模式也算合法，两项都不满足就判定参数错误
/**
  * @}
  */ 

/** @defgroup TIM_Forced_Action  【译】强制输出动作相关宏的分组说明：可用软件把某个通道拉成固定电平
  * @{
  */

#define TIM_ForcedAction_Active            ((uint16_t)0x0050)	// 强制动作取有效电平：让该通道直接输出高电平，不再看比较结果
#define TIM_ForcedAction_InActive          ((uint16_t)0x0040)	// 强制动作取无效电平：让该通道输出低电平，常用来紧急关断输出
#define IS_TIM_FORCED_ACTION(ACTION) (((ACTION) == TIM_ForcedAction_Active) || /* 参数合法性检查：强制动作只能是有效电平或无效电平两种 */ \
                                      ((ACTION) == TIM_ForcedAction_InActive))	// 继续检查：动作值等于无效电平也算合法，其余数值一律报错
/**
  * @}
  */ 

/** @defgroup TIM_Encoder_Mode  【译】编码器接口模式分组说明：把编码器两路正交信号接到定时器计数
  * @{
  */

#define TIM_EncoderMode_TI1                ((uint16_t)0x0001)	// 编码器模式一：只按输入通道一的边沿计数，通道二仅用来判断方向
#define TIM_EncoderMode_TI2                ((uint16_t)0x0002)	// 编码器模式二：只按输入通道二的边沿计数，通道一仅用来判断方向
#define TIM_EncoderMode_TI12               ((uint16_t)0x0003)	// 编码器模式三：两路信号的上升沿和下降沿都计数，可获得四倍频精度
#define IS_TIM_ENCODER_MODE(MODE) (((MODE) == TIM_EncoderMode_TI1) || /* 参数合法性检查：编码器模式只能取通道一、通道二或双通道三种 */ \
                                   ((MODE) == TIM_EncoderMode_TI2) || /* 继续检查：等于通道二模式也算合法，逐项排除写错的模式名 */ \
                                   ((MODE) == TIM_EncoderMode_TI12))	// 继续检查：等于双通道模式才合法，检查通过后才允许写进寄存器
/**
  * @}
  */ 


/** @defgroup TIM_Event_Source  【译】软件事件源分组说明：可用软件主动产生某类事件去触发中断或直接存储器访问
  * @{
  */

#define TIM_EventSource_Update             ((uint16_t)0x0001)	// 事件源为更新事件：相当于让计数器溢出一次，产生更新事件和中断请求
#define TIM_EventSource_CC1                ((uint16_t)0x0002)	// 事件源为捕获比较通道一：软件强制触发一次通道一事件，无需真实捕获
#define TIM_EventSource_CC2                ((uint16_t)0x0004)	// 事件源为捕获比较通道二：用软件让通道二产生一次事件，便于调试
#define TIM_EventSource_CC3                ((uint16_t)0x0008)	// 事件源为捕获比较通道三：软件触发通道三事件，多用于模拟外部捕获
#define TIM_EventSource_CC4                ((uint16_t)0x0010)	// 事件源为捕获比较通道四：软件强制通道四产生一次事件请求
#define TIM_EventSource_COM                ((uint16_t)0x0020)	// 事件源为换向事件：高级定时器换向时可同时改变多路输出的极性
#define TIM_EventSource_Trigger            ((uint16_t)0x0040)	// 事件源为触发事件：软件主动产生一次触发输出，用来同步其他外设
#define TIM_EventSource_Break              ((uint16_t)0x0080)	// 事件源为刹车事件：高级定时器紧急关断输出，常用于过流保护
#define IS_TIM_EVENT_SOURCE(SOURCE) ((((SOURCE) & (uint16_t)0xFF00) == 0x0000) && ((SOURCE) != 0x0000))	// 参数合法性检查：高八位必须为零且整体不能为零，即只能选低八位事件源

/**
  * @}
  */ 

/** @defgroup TIM_Update_Source  【译】更新中断源分组说明：决定哪些情况会产生更新事件和更新中断请求
  * @{
  */

#define TIM_UpdateSource_Global            ((uint16_t)0x0000) /*!< Source of update is the counter overflow/underflow  【译】更新源为全局：计数溢出、软件置位更新位、从模式触发都算更新
                                                                   or the setting of UG bit, or an update generation  【译】英文续行原文补充：更新来源包括计数器上溢下溢、置位更新位和从控制器产生
                                                                   through the slave mode controller. */	// 英文注释最后一行：说明上面三种情况都属于全局更新源，可跳过不读
#define TIM_UpdateSource_Regular           ((uint16_t)0x0001) /*!< Source of update is counter overflow/underflow. */	// 更新源为常规：只有计数器上溢或下溢才算更新，软件置位不算
#define IS_TIM_UPDATE_SOURCE(SOURCE) (((SOURCE) == TIM_UpdateSource_Global) || /* 参数合法性检查：更新源只能是全局或常规两种，其他取值报错 */ \
                                      ((SOURCE) == TIM_UpdateSource_Regular))	// 继续检查：等于常规更新源也合法，两项都不满足则提示参数非法
/**
  * @}
  */ 

/** @defgroup TIM_Output_Compare_Preload_State  【译】输出比较预装载分组说明：控制新的比较值先写影子寄存器还是立刻生效
  * @{
  */

#define TIM_OCPreload_Enable               ((uint16_t)0x0008)	// 开启比较预装载：新比较值先存影子寄存器，下次更新事件才搬到工作寄存器，防毛刺
#define TIM_OCPreload_Disable              ((uint16_t)0x0000)	// 关闭比较预装载：写入比较值立刻生效，可能在当前周期截断波形
#define IS_TIM_OCPRELOAD_STATE(STATE) (((STATE) == TIM_OCPreload_Enable) || /* 参数合法性检查：预装载状态只能是开启或关闭两种 */ \
                                       ((STATE) == TIM_OCPreload_Disable))	// 继续检查：等于关闭状态也算合法，防止传入无关数值导致配置混乱
/**
  * @}
  */ 

/** @defgroup TIM_Output_Compare_Fast_State  【译】输出比较快速使能分组说明：用于单脉冲模式下让比较动作立即响应
  * @{
  */

#define TIM_OCFast_Enable                  ((uint16_t)0x0004)	// 开启快速模式：比较匹配时立即强制输出有效电平，不等更新事件
#define TIM_OCFast_Disable                 ((uint16_t)0x0000)	// 关闭快速模式：按普通比较逻辑，在更新事件到来时才改变输出电平
#define IS_TIM_OCFAST_STATE(STATE) (((STATE) == TIM_OCFast_Enable) || /* 参数合法性检查：快速模式状态只能是开启或关闭两种 */ \
                                    ((STATE) == TIM_OCFast_Disable))	// 继续检查：等于关闭状态也合法，其余取值判定为参数错误
                                     
/**
  * @}
  */ 

/** @defgroup TIM_Output_Compare_Clear_State  【译】输出比较清零分组说明：控制比较匹配时是否用外部触发信号把参考电平清零
  * @{
  */

#define TIM_OCClear_Enable                 ((uint16_t)0x0080)	// 开启比较清零：外部触发信号有效时，比较匹配会把参考信号拉低清零
#define TIM_OCClear_Disable                ((uint16_t)0x0000)	// 关闭比较清零：参考信号保持正常翻转，不受外部触发信号影响
#define IS_TIM_OCCLEAR_STATE(STATE) (((STATE) == TIM_OCClear_Enable) || /* 参数合法性检查：比较清零状态只能是开启或关闭两种 */ \
                                     ((STATE) == TIM_OCClear_Disable))	// 继续检查：等于关闭状态也合法，不满足则直接报参数错误
/**
  * @}
  */ 

/** @defgroup TIM_Trigger_Output_Source  【译】触发输出源分组说明：选择触发输出引脚到底输出哪一种内部信号
  * @{
  */

#define TIM_TRGOSource_Reset               ((uint16_t)0x0000)	// 触发输出源为复位：触发输出引脚送出复位信号，可用于复位从定时器
#define TIM_TRGOSource_Enable              ((uint16_t)0x0010)	// 触发输出源为使能：计数器启动时输出一个使能信号，通知从设备开始工作
#define TIM_TRGOSource_Update              ((uint16_t)0x0020)	// 触发输出源为更新事件：每计数一个周期溢出时输出一个脉冲
#define TIM_TRGOSource_OC1                 ((uint16_t)0x0030)	// 触发输出源为通道一输出：直接把通道一的输出波形当作触发信号
#define TIM_TRGOSource_OC1Ref              ((uint16_t)0x0040)	// 触发输出源为通道一参考信号：即比较器内部参考电平，未经极性处理
#define TIM_TRGOSource_OC2Ref              ((uint16_t)0x0050)	// 触发输出源为通道二参考信号：常用来同步模数转换器启动采样
#define TIM_TRGOSource_OC3Ref              ((uint16_t)0x0060)	// 触发输出源为通道三参考信号：可作为另一个定时器的启动信号
#define TIM_TRGOSource_OC4Ref              ((uint16_t)0x0070)	// 触发输出源为通道四参考信号：同样用于驱动外部同步触发输入
#define IS_TIM_TRGO_SOURCE(SOURCE) (((SOURCE) == TIM_TRGOSource_Reset) || /* 参数合法性检查：触发输出源必须是下面列出的八种之一，否则报错 */ \
                                    ((SOURCE) == TIM_TRGOSource_Enable) || /* 继续检查：等于使能输出源也合法，逐个比对可发现宏名写错 */ \
                                    ((SOURCE) == TIM_TRGOSource_Update) || /* 继续检查：等于更新事件输出源也合法，溢出即可触发其他外设 */ \
                                    ((SOURCE) == TIM_TRGOSource_OC1) || /* 继续检查：等于通道一直接输出也合法，注意它已经过极性处理 */ \
                                    ((SOURCE) == TIM_TRGOSource_OC1Ref) || /* 继续检查：等于通道一参考信号也合法，比较器电平可作触发源 */ \
                                    ((SOURCE) == TIM_TRGOSource_OC2Ref) || /* 继续检查：等于通道二参考信号也合法，常用来同步模数转换器 */ \
                                    ((SOURCE) == TIM_TRGOSource_OC3Ref) || /* 继续检查：等于通道三参考信号也合法，可级联多路定时器做同步 */ \
                                    ((SOURCE) == TIM_TRGOSource_OC4Ref))	// 继续检查：等于通道四参考信号才合法，全部比对完返回最终结果
/**
  * @}
  */ 

/** @defgroup TIM_Slave_Mode  【译】从模式分组说明：决定外部触发信号到来时定时器如何响应与计数
  * @{
  */

#define TIM_SlaveMode_Reset                ((uint16_t)0x0004)	// 从模式为复位：触发信号到来时计数器和预分频器全部清零重新开始
#define TIM_SlaveMode_Gated                ((uint16_t)0x0005)	// 从模式为门控：触发信号为高电平时才允许计数器计数，类似闸门
#define TIM_SlaveMode_Trigger              ((uint16_t)0x0006)	// 从模式为触发：触发信号一到计数器就开始计数，相当于启动按钮
#define TIM_SlaveMode_External1            ((uint16_t)0x0007)	// 从模式为外部时钟一：直接用外部触发信号当作计数时钟使用
#define IS_TIM_SLAVE_MODE(MODE) (((MODE) == TIM_SlaveMode_Reset) || /* 参数合法性检查：从模式只能填复位、门控、触发或外部时钟一 */ \
                                 ((MODE) == TIM_SlaveMode_Gated) || /* 继续检查：等于门控模式也合法，其余取值一律视为参数错误 */ \
                                 ((MODE) == TIM_SlaveMode_Trigger) || /* 继续检查：等于触发模式也合法，用于外部信号启动计数 */ \
                                 ((MODE) == TIM_SlaveMode_External1))	// 继续检查：等于外部时钟一模式也合法，全部通过才写入配置
/**
  * @}
  */ 

/** @defgroup TIM_Master_Slave_Mode  【译】主从模式分组说明：使能后触发输出可去复位或启动其他定时器
  * @{
  */

#define TIM_MasterSlaveMode_Enable         ((uint16_t)0x0080)	// 开启主从同步模式：允许触发输出信号复位或启动其他定时器
#define TIM_MasterSlaveMode_Disable        ((uint16_t)0x0000)	// 关闭主从同步模式：各定时器独立运行，互不干扰
#define IS_TIM_MSM_STATE(STATE) (((STATE) == TIM_MasterSlaveMode_Enable) || /* 参数合法性检查：主从模式状态只能是开启或关闭两种 */ \
                                 ((STATE) == TIM_MasterSlaveMode_Disable))	// 继续检查：等于关闭状态也合法，否则提示参数错误
/**
  * @}
  */ 

/** @defgroup TIM_Flags  【译】标志位分组说明：用于查询和清除定时器的各种运行状态标志
  * @{
  */

#define TIM_FLAG_Update                    ((uint16_t)0x0001)	// 更新标志：计数器溢出或软件置位更新位时硬件置一，表示可产生更新中断
#define TIM_FLAG_CC1                       ((uint16_t)0x0002)	// 通道一捕获比较标志：通道一发生捕获或比较匹配时由硬件置位
#define TIM_FLAG_CC2                       ((uint16_t)0x0004)	// 通道二捕获比较标志：通道二发生捕获或比较匹配时由硬件置位
#define TIM_FLAG_CC3                       ((uint16_t)0x0008)	// 通道三捕获比较标志：通道三发生捕获或比较匹配时由硬件置位
#define TIM_FLAG_CC4                       ((uint16_t)0x0010)	// 通道四捕获比较标志：通道四发生捕获或比较匹配时由硬件置位
#define TIM_FLAG_COM                       ((uint16_t)0x0020)	// 换向标志：高级定时器发生换向事件时置位，表示输出极性已更新
#define TIM_FLAG_Trigger                   ((uint16_t)0x0040)	// 触发标志：检测到外部触发输入有效时置位，表示从模式被触发
#define TIM_FLAG_Break                     ((uint16_t)0x0080)	// 刹车标志：刹车输入有效时置位，表示输出已被强制关闭进入安全状态
#define TIM_FLAG_CC1OF                     ((uint16_t)0x0200)	// 通道一捕获溢出标志：捕获值还没读走又来了新的捕获，发生覆盖时置位
#define TIM_FLAG_CC2OF                     ((uint16_t)0x0400)	// 通道二捕获溢出标志：通道二捕获值被覆盖时置位，提醒读取太慢
#define TIM_FLAG_CC3OF                     ((uint16_t)0x0800)	// 通道三捕获溢出标志：通道三捕获寄存器被覆盖时置位，说明漏读数据
#define TIM_FLAG_CC4OF                     ((uint16_t)0x1000)	// 通道四捕获溢出标志：通道四捕获值被新数据覆盖时置位
#define IS_TIM_GET_FLAG(FLAG) (((FLAG) == TIM_FLAG_Update) || /* 参数合法性检查：查询标志时传入的值必须是下列十二种之一 */ \
                               ((FLAG) == TIM_FLAG_CC1) || /* 继续检查：等于通道一标志也合法，逐个比对可发现拼写错误 */ \
                               ((FLAG) == TIM_FLAG_CC2) || /* 继续检查：等于通道二标志也合法，注意这里只允许单个标志 */ \
                               ((FLAG) == TIM_FLAG_CC3) || /* 继续检查：等于通道三标志也合法，不允许用或运算组合多个标志 */ \
                               ((FLAG) == TIM_FLAG_CC4) || /* 继续检查：等于通道四标志也合法，多通道查询要分多次调用 */ \
                               ((FLAG) == TIM_FLAG_COM) || /* 继续检查：等于换向标志也合法，仅高级定时器会用到这个标志 */ \
                               ((FLAG) == TIM_FLAG_Trigger) || /* 继续检查：等于触发标志也合法，用于判断从模式是否被外部触发 */ \
                               ((FLAG) == TIM_FLAG_Break) || /* 继续检查：等于刹车标志也合法，常配合刹车中断做故障处理 */ \
                               ((FLAG) == TIM_FLAG_CC1OF) || /* 继续检查：等于通道一捕获溢出标志也合法，用于检测是否丢数据 */ \
                               ((FLAG) == TIM_FLAG_CC2OF) || /* 继续检查：等于通道二捕获溢出标志也合法，提醒加快读取速度 */ \
                               ((FLAG) == TIM_FLAG_CC3OF) || /* 继续检查：等于通道三捕获溢出标志也合法，与前面几项同理 */ \
                               ((FLAG) == TIM_FLAG_CC4OF))	// 继续检查：等于通道四捕获溢出标志才合法，比对完返回判断结果
                               
                               
#define IS_TIM_CLEAR_FLAG(TIM_FLAG) ((((TIM_FLAG) & (uint16_t)0xE100) == 0x0000) && ((TIM_FLAG) != 0x0000))	// 清除标志的参数检查：高三位必须为零且不能全零，即只允许低九位标志
/**
  * @}
  */ 

/** @defgroup TIM_Input_Capture_Filer_Value  【译】输入捕获滤波器取值分组说明：规定滤波系数允许的取值范围
  * @{
  */

#define IS_TIM_IC_FILTER(ICFILTER) ((ICFILTER) <= 0xF)	// 参数合法性检查：输入捕获滤波系数必须小于等于十五，即只占四位
/**
  * @}
  */ 

/** @defgroup TIM_External_Trigger_Filter  【译】外部触发滤波器分组说明：规定外部时钟滤波系数允许的取值范围
  * @{
  */

#define IS_TIM_EXT_FILTER(EXTFILTER) ((EXTFILTER) <= 0xF)	// 参数合法性检查：外部触发滤波系数必须小于等于十五，超出即报错
/**
  * @}
  */ 

/** @defgroup TIM_Legacy  【译】旧版本名称兼容分组说明：把带字节字样的旧宏指向新名字，方便老代码编译
  * @{
  */

#define TIM_DMABurstLength_1Byte           TIM_DMABurstLength_1Transfer	// 旧名兼容：一次突发传送一个字节，实际指向一次传输的新宏，功能相同
#define TIM_DMABurstLength_2Bytes          TIM_DMABurstLength_2Transfers	// 旧名兼容：一次突发传送两个字节，内部指向两次传输的新宏
#define TIM_DMABurstLength_3Bytes          TIM_DMABurstLength_3Transfers	// 旧名兼容：一次突发传送三个字节，指向三次传输的新宏，写法更旧
#define TIM_DMABurstLength_4Bytes          TIM_DMABurstLength_4Transfers	// 旧名兼容：一次突发传送四个字节，等同于四次传输的新宏
#define TIM_DMABurstLength_5Bytes          TIM_DMABurstLength_5Transfers	// 旧名兼容：一次突发传送五个字节，老代码里常见这种命名
#define TIM_DMABurstLength_6Bytes          TIM_DMABurstLength_6Transfers	// 旧名兼容：一次突发传送六个字节，指向六次传输的新宏
#define TIM_DMABurstLength_7Bytes          TIM_DMABurstLength_7Transfers	// 旧名兼容：一次突发传送七个字节，功能与七次传输完全一致
#define TIM_DMABurstLength_8Bytes          TIM_DMABurstLength_8Transfers	// 旧名兼容：一次突发传送八个字节，方便从旧工程直接搬代码
#define TIM_DMABurstLength_9Bytes          TIM_DMABurstLength_9Transfers	// 旧名兼容：九个字节的旧写法，编译器会把它替换成九次传输
#define TIM_DMABurstLength_10Bytes         TIM_DMABurstLength_10Transfers	// 旧名兼容：十个字节的旧写法，等价于十次传输的新宏
#define TIM_DMABurstLength_11Bytes         TIM_DMABurstLength_11Transfers	// 旧名兼容：十一个字节的旧写法，实际还是十一次传输
#define TIM_DMABurstLength_12Bytes         TIM_DMABurstLength_12Transfers	// 旧名兼容：十二个字节的旧写法，等价于十二次传输的新宏
#define TIM_DMABurstLength_13Bytes         TIM_DMABurstLength_13Transfers	// 旧名兼容：十三个字节的旧写法，编译器会自动换成新名字
#define TIM_DMABurstLength_14Bytes         TIM_DMABurstLength_14Transfers	// 旧名兼容：十四个字节的旧写法，语义与十四次传输相同
#define TIM_DMABurstLength_15Bytes         TIM_DMABurstLength_15Transfers	// 旧名兼容：十五个字节的旧写法，指向十五次传输的新宏
#define TIM_DMABurstLength_16Bytes         TIM_DMABurstLength_16Transfers	// 旧名兼容：十六个字节的旧写法，参考手册里已不推荐使用
#define TIM_DMABurstLength_17Bytes         TIM_DMABurstLength_17Transfers	// 旧名兼容：十七个字节的旧写法，仅为兼容早期工程而保留
#define TIM_DMABurstLength_18Bytes         TIM_DMABurstLength_18Transfers	// 旧名兼容：十八个字节的旧写法，也是本组兼容宏的最后一项
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup TIM_Exported_Macros  【译】对外导出的宏定义分组说明：本文件此处为空，不影响实际使用
  * @{
  */

/**
  * @}
  */ 

/** @defgroup TIM_Exported_Functions  【译】对外导出的函数分组说明：下面是本头文件声明的全部定时器库函数
  * @{
  */

void TIM_DeInit(TIM_TypeDef* TIMx);	// 把指定定时器的全部寄存器恢复成复位默认值，参数填定时器一到八
void TIM_TimeBaseInit(TIM_TypeDef* TIMx, TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);	// 配置时基：预分频、计数模式、周期和时钟分频，参数是填好的结构体指针
void TIM_OC1Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);	// 初始化通道一输出比较：模式、极性、比较值和预装载，常用于输出脉宽调制波
void TIM_OC2Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);	// 初始化通道二输出比较，参数填通道二的结构体，常与通道一配合做互补输出
void TIM_OC3Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);	// 初始化通道三输出比较，本函数用于第三路脉宽调制或比较输出
void TIM_OC4Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);	// 初始化通道四输出比较，是四路脉宽调制输出的最后一路
void TIM_ICInit(TIM_TypeDef* TIMx, TIM_ICInitTypeDef* TIM_ICInitStruct);	// 初始化输入捕获：选通道、极性、滤波和分频，用于测频率或测脉宽
void TIM_PWMIConfig(TIM_TypeDef* TIMx, TIM_ICInitTypeDef* TIM_ICInitStruct);	// 把输入捕获配成脉宽调制输入模式，用两个通道同时测周期和占空比
void TIM_BDTRConfig(TIM_TypeDef* TIMx, TIM_BDTRInitTypeDef *TIM_BDTRInitStruct);	// 配置刹车与死区：死区时间、刹车极性、空闲状态等，仅高级定时器有效
void TIM_TimeBaseStructInit(TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);	// 把时基结构体各成员先填为默认值，再只改需要的成员，避免乱值出错
void TIM_OCStructInit(TIM_OCInitTypeDef* TIM_OCInitStruct);	// 把输出比较结构体填成默认值，防止未赋值的成员导致配置异常
void TIM_ICStructInit(TIM_ICInitTypeDef* TIM_ICInitStruct);	// 把输入捕获结构体填为默认值，之后只改关心的成员即可开始配置
void TIM_BDTRStructInit(TIM_BDTRInitTypeDef* TIM_BDTRInitStruct);	// 把刹车死区结构体填成默认值，配置前先调用可减少参数遗漏
void TIM_Cmd(TIM_TypeDef* TIMx, FunctionalState NewState);	// 启动或停止定时器计数，参数填使能则开始、填禁止则停，相当于电源开关
void TIM_CtrlPWMOutputs(TIM_TypeDef* TIMx, FunctionalState NewState);	// 使能或关闭高级定时器的主输出，不使能则脉宽调制引脚上没有任何波形
void TIM_ITConfig(TIM_TypeDef* TIMx, uint16_t TIM_IT, FunctionalState NewState);	// 开启或关闭指定中断源，参数用更新中断等宏，之后还要在中断控制器里使能
void TIM_GenerateEvent(TIM_TypeDef* TIMx, uint16_t TIM_EventSource);	// 用软件强制产生指定事件，例如不等溢出就手动触发一次更新事件
void TIM_DMAConfig(TIM_TypeDef* TIMx, uint16_t TIM_DMABase, uint16_t TIM_DMABurstLength);	// 配置直接存储器访问的突发传输：基地址和突发长度，为批量读写寄存器做准备
void TIM_DMACmd(TIM_TypeDef* TIMx, uint16_t TIM_DMASource, FunctionalState NewState);	// 使能或关闭某个直接存储器访问请求源，例如让更新事件触发自动搬运数据
void TIM_InternalClockConfig(TIM_TypeDef* TIMx);	// 选择内部时钟作为定时器时钟源，这是最常用的默认计数方式
void TIM_ITRxExternalClockConfig(TIM_TypeDef* TIMx, uint16_t TIM_InputTriggerSource);	// 用其他定时器的触发输出作为本定时器时钟，可实现定时器级联
void TIM_TIxExternalClockConfig(TIM_TypeDef* TIMx, uint16_t TIM_TIxExternalCLKSource,	// 用通道一或通道二的输入引脚作为外部时钟，按外部脉冲个数计数
                                uint16_t TIM_ICPolarity, uint16_t ICFilter);	// 本调用还要填捕获极性和滤波系数，极性决定上升沿还是下降沿计数
void TIM_ETRClockMode1Config(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, uint16_t TIM_ExtTRGPolarity,	// 外部时钟模式一：外部触发引脚经滤波分频后作为计数时钟，仍可作触发源
                             uint16_t ExtTRGFilter);	// 继续填外部触发极性和滤波系数，滤波系数越大对外部噪声抑制越强
void TIM_ETRClockMode2Config(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler,	// 外部时钟模式二：外部触发信号直接当计数时钟，不占用从模式触发通道
                             uint16_t TIM_ExtTRGPolarity, uint16_t ExtTRGFilter);	// 参数同样是分频、极性和滤波，应按外部信号质量选择合适滤波值
void TIM_ETRConfig(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, uint16_t TIM_ExtTRGPolarity,	// 单独配置外部触发引脚：分频、极性和滤波，供从模式或外部时钟使用
                   uint16_t ExtTRGFilter);	// 三个参数依次为分频值、触发极性和滤波系数，滤波器越大抗干扰越强
void TIM_PrescalerConfig(TIM_TypeDef* TIMx, uint16_t Prescaler, uint16_t TIM_PSCReloadMode);	// 修改预分频值，第二个参数决定立即生效还是等下次更新事件才生效
void TIM_CounterModeConfig(TIM_TypeDef* TIMx, uint16_t TIM_CounterMode);	// 修改计数模式：向上、向下或中央对齐，中央对齐常用在三相电机控制
void TIM_SelectInputTrigger(TIM_TypeDef* TIMx, uint16_t TIM_InputTriggerSource);	// 选择从模式的输入触发源，例如用另一个定时器的触发输出来同步本定时器
void TIM_EncoderInterfaceConfig(TIM_TypeDef* TIMx, uint16_t TIM_EncoderMode,	// 配置编码器接口：模式与两路输入极性，配合编码器测量转速和转动方向
                                uint16_t TIM_IC1Polarity, uint16_t TIM_IC2Polarity);	// 继续填通道二的极性，两路极性可单独设置以便调整计数方向
void TIM_ForcedOC1Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);	// 强制通道一输出固定电平，可用于验证通道是否接好或紧急设置电平
void TIM_ForcedOC2Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);	// 强制通道二输出固定电平，参数填有效或无效，不受比较结果影响
void TIM_ForcedOC3Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);	// 强制通道三输出固定电平，调试时能快速确认该路引脚是否正常
void TIM_ForcedOC4Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);	// 强制通道四输出固定电平，与前三路用法相同，可用于关断输出
void TIM_ARRPreloadConfig(TIM_TypeDef* TIMx, FunctionalState NewState);	// 开关自动重装载预装载，开启后写入的周期值要到下次更新事件才生效
void TIM_SelectCOM(TIM_TypeDef* TIMx, FunctionalState NewState);	// 使能或关闭换向事件，换向时可按配置同时改变多路输出极性
void TIM_SelectCCDMA(TIM_TypeDef* TIMx, FunctionalState NewState);	// 使能或关闭捕获比较的自动搬运请求，让捕获值直接进内存不占处理器
void TIM_CCPreloadControl(TIM_TypeDef* TIMx, FunctionalState NewState);	// 统一控制所有通道的捕获比较预装载，一次开关四个通道更省事
void TIM_OC1PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);	// 设置通道一比较值是否预装载，开启后改占空比不会产生波形毛刺
void TIM_OC2PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);	// 设置通道二比较值是否预装载，用法与通道一完全相同
void TIM_OC3PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);	// 设置通道三比较值是否预装载，开启可避免改占空比时出现毛刺
void TIM_OC4PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);	// 设置通道四比较值是否预装载，四路通道需分别调用本函数
void TIM_OC1FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);	// 设置通道一快速使能，单脉冲模式下比较匹配能立即改变输出电平
void TIM_OC2FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);	// 设置通道二快速使能，仅在单脉冲等特殊模式才有实际作用
void TIM_OC3FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);	// 设置通道三快速使能，普通脉宽调制场合保持关闭即可
void TIM_OC4FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);	// 设置通道四快速使能，含义与前三路一致，按需开启
void TIM_ClearOC1Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);	// 设置通道一参考信号在比较匹配时是否被外部触发信号清零
void TIM_ClearOC2Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);	// 设置通道二参考信号是否被外部触发信号清零，用法同通道一
void TIM_ClearOC3Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);	// 设置通道三参考信号的清零方式，用于精确控制输出脉宽
void TIM_ClearOC4Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);	// 设置通道四参考信号的清零方式，四路需分别调用配置
void TIM_OC1PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);	// 设置通道一输出极性，决定有效电平是高电平还是低电平
void TIM_OC1NPolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCNPolarity);	// 设置通道一互补输出极性，只有高级定时器才有互补通道
void TIM_OC2PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);	// 设置通道二输出极性，极性反了会导致驱动信号完全相反
void TIM_OC2NPolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCNPolarity);	// 设置通道二互补输出极性，常用于半桥驱动的上下管控制
void TIM_OC3PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);	// 设置通道三输出极性，含义与前面各通道完全相同
void TIM_OC3NPolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCNPolarity);	// 设置通道三互补输出极性，仅高级定时器的对应通道有效
void TIM_OC4PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);	// 设置通道四输出极性，通道四没有互补输出所以只需设置这一项
void TIM_CCxCmd(TIM_TypeDef* TIMx, uint16_t TIM_Channel, uint16_t TIM_CCx);	// 使能或关闭指定通道的捕获比较输出，可临时关断某一路波形
void TIM_CCxNCmd(TIM_TypeDef* TIMx, uint16_t TIM_Channel, uint16_t TIM_CCxN);	// 使能或关闭指定通道的互补输出，只有高级定时器支持此功能
void TIM_SelectOCxM(TIM_TypeDef* TIMx, uint16_t TIM_Channel, uint16_t TIM_OCMode);	// 选择指定通道的输出比较模式，例如脉宽调制模式一或强制电平
void TIM_UpdateDisableConfig(TIM_TypeDef* TIMx, FunctionalState NewState);	// 使能则禁止更新事件，溢出也不产生更新，适合调周期时防止抖动
void TIM_UpdateRequestConfig(TIM_TypeDef* TIMx, uint16_t TIM_UpdateSource);	// 选择更新请求来源：全局来源或仅计数器溢出，影响中断产生条件
void TIM_SelectHallSensor(TIM_TypeDef* TIMx, FunctionalState NewState);	// 使能或关闭霍尔传感器接口，用于三相无刷电机换相位置检测
void TIM_SelectOnePulseMode(TIM_TypeDef* TIMx, uint16_t TIM_OPMode);	// 选择单脉冲模式，触发一次后计数器自动停止，适合发单个脉冲
void TIM_SelectOutputTrigger(TIM_TypeDef* TIMx, uint16_t TIM_TRGOSource);	// 选择触发输出信号来源，用于同步模数转换器或另一个定时器
void TIM_SelectSlaveMode(TIM_TypeDef* TIMx, uint16_t TIM_SlaveMode);	// 选择从模式类型：复位、门控、触发或外部时钟一
void TIM_SelectMasterSlaveMode(TIM_TypeDef* TIMx, uint16_t TIM_MasterSlaveMode);	// 使能或关闭主从模式，使触发输出能复位或启动其他定时器
void TIM_SetCounter(TIM_TypeDef* TIMx, uint16_t Counter);	// 直接写入计数器当前值，可用来重新开始计时或软件清零
void TIM_SetAutoreload(TIM_TypeDef* TIMx, uint16_t Autoreload);	// 写入自动重装载值即计数周期，它决定定时时间或脉宽调制频率
void TIM_SetCompare1(TIM_TypeDef* TIMx, uint16_t Compare1);	// 写入通道一比较值，脉宽调制模式下它直接决定该路占空比
void TIM_SetCompare2(TIM_TypeDef* TIMx, uint16_t Compare2);	// 写入通道二比较值，占空比等于比较值除以重装载值加一
void TIM_SetCompare3(TIM_TypeDef* TIMx, uint16_t Compare3);	// 写入通道三比较值，与通道一通道二用法完全相同
void TIM_SetCompare4(TIM_TypeDef* TIMx, uint16_t Compare4);	// 写入通道四比较值，四路占空比可以各自独立调节
void TIM_SetIC1Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);	// 设置通道一捕获分频，每几次捕获才记录一次，降低捕获频率
void TIM_SetIC2Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);	// 设置通道二捕获分频，分频越大能测的最高频率越低
void TIM_SetIC3Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);	// 设置通道三捕获分频，按信号频率选择合适分频避免溢出
void TIM_SetIC4Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);	// 设置通道四捕获分频，四个通道需分别调用设置
void TIM_SetClockDivision(TIM_TypeDef* TIMx, uint16_t TIM_CKD);	// 设置时钟分频，影响死区与滤波器的采样时钟，一般填不分频
uint16_t TIM_GetCapture1(TIM_TypeDef* TIMx);	// 读取通道一捕获寄存器数值，通常就是测得的计数值
uint16_t TIM_GetCapture2(TIM_TypeDef* TIMx);	// 读取通道二捕获寄存器数值，配合中断可算出脉宽
uint16_t TIM_GetCapture3(TIM_TypeDef* TIMx);	// 读取通道三捕获寄存器数值，用于测频率或记录时刻
uint16_t TIM_GetCapture4(TIM_TypeDef* TIMx);	// 读取通道四捕获寄存器数值，含义与前面三个通道一致
uint16_t TIM_GetCounter(TIM_TypeDef* TIMx);	// 读取计数器当前值，可用于测量时间间隔或做软件计时
uint16_t TIM_GetPrescaler(TIM_TypeDef* TIMx);	// 读取当前预分频值，用于核对分频是否已被更新事件刷新
FlagStatus TIM_GetFlagStatus(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);	// 查询指定标志是否置位，返回置位或复位，常用于轮询判断
void TIM_ClearFlag(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);	// 清除指定标志位，中断处理完必须清除，否则会反复进入中断
ITStatus TIM_GetITStatus(TIM_TypeDef* TIMx, uint16_t TIM_IT);	// 查询指定中断是否发生，比查标志更准确，会同时检查中断使能
void TIM_ClearITPendingBit(TIM_TypeDef* TIMx, uint16_t TIM_IT);	// 清除中断挂起位，中断服务函数末尾调用以防重复进入中断

#ifdef __cplusplus	// 若按C++方式编译则采用外部C语言链接，避免函数名被编译器改编
}
#endif	// 结束C++条件编译判断，回到普通C语言编译环境继续处理

#endif /*__STM32F10x_TIM_H */	// 结束头文件防重复包含判断，避免同一文件被多次引入导致重定义
/**
  * @}
  */ 

/**
  * @}
  */ 

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件到此结束，本行是意法半导体公司二零一一年的版权声明
