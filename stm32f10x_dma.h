/**  【译】本文件总注释开始，下面用文档格式说明这个头文件的用途
  ******************************************************************************  【译】分隔装饰线，只为排版美观，没有实际代码含义
  * @file    stm32f10x_dma.h  【译】文件标识行，标明本头文件名字是 stm32f10x_dma.h，即 DMA 驱动对外接口
  * @author  MCD Application Team  【译】作者行，说明本文件由 ST 公司 MCD 应用团队编写，不是个人作者
  * @version V3.5.0  【译】版本行，标注固件库版本为 V3.5.0，本工程用的正是这一版
  * @date    11-March-2011  【译】日期行，说明这份固件库文件的最后修订日期是 2011 年 3 月 11 日
  * @brief   This file contains all the functions prototypes for the DMA firmware  【译】简要说明行，指出本文件收录 DMA 固件库中的全部函数原型声明
  *          library.  【译】承接上一行，即本文件就是 DMA 固件库的头文件，供用户调用
  ******************************************************************************  【译】分隔装饰线，仅用于排版，提醒上面是文件元信息
  * @attention  【译】注意事项段落标记，提醒读者留意下面的法律与版权说明
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】分隔装饰线，表示上面的法律声明段落内容到此结束
  */	// 本文件开头的说明注释块到此结束，下面是真正的代码内容

/* Define to prevent recursive inclusion -------------------------------------*/	// 用宏定义防止头文件被重复包含，避免重复定义造成编译错误
#ifndef __STM32F10x_DMA_H	// 如果没有定义过这个宏，就继续编译下面的内容，否则整段跳过
#define __STM32F10x_DMA_H	// 定义头文件保护宏，与上一行的判断配合，实现只包含一次

#ifdef __cplusplus	// 判断当前是否用 C 加加 编译器编译，以便做链接名称兼容处理
 extern "C" {	// 告诉 C 加加 编译器按 C 语言规则链接，防止函数名被修饰改动
#endif	// 结束上面的条件编译块，普通 C 工程不会进入该分支

/* Includes ------------------------------------------------------------------*/	// 包含区提示注释，说明下面开始列出本文件需要的其他头文件
#include "stm32f10x.h"	// 包含芯片总头文件，取得寄存器地址与基本数据类型定义，必需

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】把本节内容归入标准外设驱动文档组，便于生成帮助文档
  * @{  【译】文档组的左花括号，表示从这里开始进入该分组的内容
  */	// 标准外设驱动文档组的说明注释结束，没有可执行的代码

/** @addtogroup DMA  【译】把本节归入 DMA 直接存储器访问文档分组，方便分类查阅
  * @{  【译】DMA 文档分组的起始左花括号标记，与后面的右花括号配对
  */	// DMA 文档分组的注释结束，下面开始具体的类型定义

/** @defgroup DMA_Exported_Types  【译】新开一个类型定义分组，集中存放 DMA 对外公开的结构体类型
  * @{  【译】类型分组起始标记，文档工具据此归类下面所有的类型定义
  */	// 类型定义分组的注释结束，下面开始结构体定义

/**  【译】类型说明注释开始，用于描述紧接着的这个结构体类型
  * @brief  DMA Init structure definition  【译】简要说明行，指出下面是 DMA 初始化参数结构体的定义
  */	// 结构体说明注释结束，紧接着开始写结构体的代码

typedef struct	// 开始定义结构体类型，用来一次性描述 DMA 通道的全部参数
{
  uint32_t DMA_PeripheralBaseAddr; /*!< Specifies the peripheral base address for DMAy Channelx. */	// 外设基地址成员，指明从哪个外设的数据寄存器搬运数据

  uint32_t DMA_MemoryBaseAddr;     /*!< Specifies the memory base address for DMAy Channelx. */	// 存储器基地址成员，指明数据要搬到内存中的哪个起始位置

  uint32_t DMA_DIR;                /*!< Specifies if the peripheral is the source or destination.  【译】传输方向成员，决定外设当源还是当目的，取方向分组的宏
                                        This parameter can be a value of @ref DMA_data_transfer_direction */	// 取值来自传输方向分组，外设可作目的或作源，二选一填写

  uint32_t DMA_BufferSize;         /*!< Specifies the buffer size, in data unit, of the specified Channel.  【译】缓冲区大小成员，按数据单位计算，即一共要搬运多少个数据
                                        The data unit is equal to the configuration set in DMA_PeripheralDataSize  【译】数据单位等于外设数据宽度或存储器数据宽度，两者需一致
                                        or DMA_MemoryDataSize members depending in the transfer direction. */	// 具体按哪个宽度计算取决于传输方向，按实际配置填写即可

  uint32_t DMA_PeripheralInc;      /*!< Specifies whether the Peripheral address register is incremented or not.  【译】外设地址自增成员，决定每次搬运后外设地址要不要自动加一
                                        This parameter can be a value of @ref DMA_peripheral_incremented_mode */	// 取值来自外设地址自增分组，单寄存器外设一般选禁止自增

  uint32_t DMA_MemoryInc;          /*!< Specifies whether the memory address register is incremented or not.  【译】存储器地址自增成员，决定搬运后内存地址要不要自动加一
                                        This parameter can be a value of @ref DMA_memory_incremented_mode */	// 取值来自存储器地址自增分组，搬运数组数据时通常选使能

  uint32_t DMA_PeripheralDataSize; /*!< Specifies the Peripheral data width.  【译】外设数据宽度成员，可选字节、半字或字，即八位十六位三十二位
                                        This parameter can be a value of @ref DMA_peripheral_data_size */	// 取值来自外设数据宽度分组，必须与存储器宽度设置保持一致

  uint32_t DMA_MemoryDataSize;     /*!< Specifies the Memory data width.  【译】存储器数据宽度成员，可选字节、半字或字三种宽度
                                        This parameter can be a value of @ref DMA_memory_data_size */	// 取值来自存储器数据宽度分组，宽度不一致会导致数据错位

  uint32_t DMA_Mode;               /*!< Specifies the operation mode of the DMAy Channelx.  【译】工作模式成员，可选循环模式或普通单次模式，决定是否重装
                                        This parameter can be a value of @ref DMA_circular_normal_mode.  【译】取值来自循环与普通模式分组，循环模式搬完自动重装继续
                                        @note: The circular buffer mode cannot be used if the memory-to-memory  【译】注意事项：选定通道做存储器之间互传时不能用循环缓冲模式
                                              data transfer is configured on the selected Channel */	// 原因是内存互传不经过外设请求，硬件不支持循环重装计数

  uint32_t DMA_Priority;           /*!< Specifies the software priority for the DMAy Channelx.  【译】软件优先级成员，多个通道同时请求时高优先级先占用总线
                                        This parameter can be a value of @ref DMA_priority_level */	// 取值来自优先级分组，共有很高、高、中、低四档可选

  uint32_t DMA_M2M;                /*!< Specifies if the DMAy Channelx will be used in memory-to-memory transfer.  【译】存储器互传成员，决定该通道是否做存储器到存储器的搬运
                                        This parameter can be a value of @ref DMA_memory_to_memory */	// 取值来自存储器互传分组，仅内存搬内存的测试场合才使能
}DMA_InitTypeDef;	// 结构体到此定义结束，并用新名字 DMA_InitTypeDef 作为类型别名

/**  【译】分组结束说明注释开始，用于标记类型分组的收尾
  * @}  【译】类型分组的右花括号，表示结构体类型定义部分到此结束
  */	// 分组结束说明注释完成，类型定义这一段正式收尾

/** @defgroup DMA_Exported_Constants  【译】新开常量分组，集中存放 DMA 对外公开的宏定义常量
  * @{  【译】常量分组起始标记，下面所有宏定义都属于这个文档分组
  */	// 常量分组的注释结束，下面开始逐个定义宏常量

#define IS_DMA_ALL_PERIPH(PERIPH) (((PERIPH) == DMA1_Channel1) || /* 通道参数合法性检查宏开始，判断传入的是否为某个 DMA 通道 */ \
                                   ((PERIPH) == DMA1_Channel2) || /* 继续枚举合法通道，此行为 DMA1 通道 2 的判断，相等即为真 */ \
                                   ((PERIPH) == DMA1_Channel3) || /* 继续判断 DMA1 通道 3，任一项成立宏就返回真值 */ \
                                   ((PERIPH) == DMA1_Channel4) || /* 继续判断 DMA1 通道 4，任一通道相等就算参数合法 */ \
                                   ((PERIPH) == DMA1_Channel5) || /* 继续判断 DMA1 通道 5，宏把所有可用通道并列成一张检查表 */ \
                                   ((PERIPH) == DMA1_Channel6) || /* 继续判断 DMA1 通道 6，可用通道越多可接的外设请求越多 */ \
                                   ((PERIPH) == DMA1_Channel7) || /* 继续判断 DMA1 通道 7，DMA1 共七个通道，到此列完 */ \
                                   ((PERIPH) == DMA2_Channel1) || /* 转向 DMA2，此行为 DMA2 通道 1 的判断，大容量芯片才有 */ \
                                   ((PERIPH) == DMA2_Channel2) || /* 继续判断 DMA2 通道 2，DMA2 只在大容量型号上存在 */ \
                                   ((PERIPH) == DMA2_Channel3) || /* 继续判断 DMA2 通道 3，小容量芯片没有 DMA2，会编译报错 */ \
                                   ((PERIPH) == DMA2_Channel4) || /* 继续判断 DMA2 通道 4，注意通道 4 和 5 有特殊用途 */ \
                                   ((PERIPH) == DMA2_Channel5))	// 合法性检查宏结束，十二个通道任一相等即通过参数检查

/** @defgroup DMA_data_transfer_direction  【译】新开分组，定义数据传输方向相关的宏常量值
  * @{  【译】方向分组起始标记，下面两个宏都属于这个文档分组
  */	// 方向分组的注释结束，下面开始定义方向相关的宏

#define DMA_DIR_PeripheralDST              ((uint32_t)0x00000010)	// 方向宏：外设作为目的地，数据由存储器搬到外设，值为十六
#define DMA_DIR_PeripheralSRC              ((uint32_t)0x00000000)	// 方向宏：外设作为源，数据由外设搬到存储器，值为零
#define IS_DMA_DIR(DIR) (((DIR) == DMA_DIR_PeripheralDST) || /* 方向参数合法性检查宏，只允许上面两个方向宏之一 */ \
                         ((DIR) == DMA_DIR_PeripheralSRC))	// 检查的第二项，是否为外设作源，两项不满足就报参数错误
/**  【译】分组结束说明注释开始，用于闭合数据方向分组
  * @}  【译】方向分组右花括号，方向相关的宏定义到此结束
  */	// 方向分组的结束注释完成，本组宏全部定义完毕

/** @defgroup DMA_peripheral_incremented_mode  【译】新开分组，定义外设地址是否自增的宏，供结构体成员取值
  * @{  【译】外设自增分组起始标记，下面两个宏属于这个文档分组
  */	// 外设自增分组注释结束，下面开始定义相关宏

#define DMA_PeripheralInc_Enable           ((uint32_t)0x00000040)	// 外设地址自增使能，每次搬运后地址自动加一，适合连续数据
#define DMA_PeripheralInc_Disable          ((uint32_t)0x00000000)	// 外设地址自增禁止，地址保持不变，适合单寄存器外设如串口
#define IS_DMA_PERIPHERAL_INC_STATE(STATE) (((STATE) == DMA_PeripheralInc_Enable) || /* 外设自增参数检查宏，只接受使能与禁止这两个宏值 */ \
                                            ((STATE) == DMA_PeripheralInc_Disable))	// 检查的另一项，是否为禁止自增，二者都不是就触发断言
/**  【译】分组结束说明注释开始，用于闭合外设地址自增分组
  * @}  【译】外设自增分组右花括号，本组宏定义到此结束
  */	// 外设自增分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_memory_incremented_mode  【译】新开分组，定义存储器地址是否自增的宏，供成员取值
  * @{  【译】存储器自增分组起始标记，下面两个宏属于这个文档分组
  */	// 存储器自增分组注释结束，下面开始定义相关宏

#define DMA_MemoryInc_Enable               ((uint32_t)0x00000080)	// 存储器地址自增使能，搬数组时每搬一次地址自动加一
#define DMA_MemoryInc_Disable              ((uint32_t)0x00000000)	// 存储器地址自增禁止，多次向同一地址写数据时使用
#define IS_DMA_MEMORY_INC_STATE(STATE) (((STATE) == DMA_MemoryInc_Enable) || /* 存储器自增参数检查宏，只接受使能与禁止这两个值 */ \
                                        ((STATE) == DMA_MemoryInc_Disable))	// 检查的另一项，是否为禁止自增，否则参数非法触发断言
/**  【译】分组结束说明注释开始，用于闭合存储器地址自增分组
  * @}  【译】存储器自增分组右花括号，本组宏定义到此结束
  */	// 存储器自增分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_peripheral_data_size  【译】新开分组，定义外设数据宽度可选值的宏，供成员取值
  * @{  【译】外设数据宽度分组起始标记，下面三个宏属于此分组
  */	// 外设数据宽度分组注释结束，下面开始定义宽度宏

#define DMA_PeripheralDataSize_Byte        ((uint32_t)0x00000000)	// 外设数据宽度为字节，即每次搬八位，宏值为零
#define DMA_PeripheralDataSize_HalfWord    ((uint32_t)0x00000100)	// 外设数据宽度为半字，即每次搬十六位，也就是两个字节
#define DMA_PeripheralDataSize_Word        ((uint32_t)0x00000200)	// 外设数据宽度为字，即每次搬三十二位，也就是四个字节
#define IS_DMA_PERIPHERAL_DATA_SIZE(SIZE) (((SIZE) == DMA_PeripheralDataSize_Byte) || /* 外设数据宽度检查宏，只接受字节、半字或字三种取值 */ \
                                           ((SIZE) == DMA_PeripheralDataSize_HalfWord) || /* 检查的第二项，是否为半字，与字节项并列判断 */ \
                                           ((SIZE) == DMA_PeripheralDataSize_Word))	// 检查的第三项，是否为字，三项都不符合就报参数非法
/**  【译】分组结束说明注释开始，用于闭合外设数据宽度分组
  * @}  【译】外设数据宽度分组右花括号，本组宏定义到此结束
  */	// 外设数据宽度分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_memory_data_size  【译】新开分组，定义存储器数据宽度可选值的宏，供成员取值
  * @{  【译】存储器数据宽度分组起始标记，下面三个宏属于此分组
  */	// 存储器数据宽度分组注释结束，下面开始定义宽度宏

#define DMA_MemoryDataSize_Byte            ((uint32_t)0x00000000)	// 存储器数据宽度为字节，八位数据，常用于串口逐字节搬运
#define DMA_MemoryDataSize_HalfWord        ((uint32_t)0x00000400)	// 存储器数据宽度为半字，十六位，常用于模数转换结果搬运
#define DMA_MemoryDataSize_Word            ((uint32_t)0x00000800)	// 存储器数据宽度为字，三十二位，常用于整型数组批量搬运
#define IS_DMA_MEMORY_DATA_SIZE(SIZE) (((SIZE) == DMA_MemoryDataSize_Byte) || /* 存储器数据宽度检查宏，只接受字节、半字或字三种取值 */ \
                                       ((SIZE) == DMA_MemoryDataSize_HalfWord) || /* 检查的第二项，是否为半字，与字节项并列比较 */ \
                                       ((SIZE) == DMA_MemoryDataSize_Word))	// 检查的第三项，是否为字，三项都不符合就触发断言
/**  【译】分组结束说明注释开始，用于闭合存储器数据宽度分组
  * @}  【译】存储器数据宽度分组右花括号，本组宏定义到此结束
  */	// 存储器数据宽度分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_circular_normal_mode  【译】新开分组，定义 DMA 工作模式的宏，供结构体成员取值
  * @{  【译】工作模式分组起始标记，下面两个宏属于此文档分组
  */	// 工作模式分组注释结束，下面开始定义模式宏

#define DMA_Mode_Circular                  ((uint32_t)0x00000020)	// 循环模式宏，搬运完成后计数自动重装，反复循环搬同一缓冲
#define DMA_Mode_Normal                    ((uint32_t)0x00000000)	// 普通模式宏，搬完指定数量就停止，需要软件重新开启通道
#define IS_DMA_MODE(MODE) (((MODE) == DMA_Mode_Circular) || ((MODE) == DMA_Mode_Normal))	// 工作模式检查宏，只接受循环与普通这两个宏值
/**  【译】分组结束说明注释开始，用于闭合工作模式分组
  * @}  【译】工作模式分组右花括号，本组宏定义到此结束
  */	// 工作模式分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_priority_level  【译】新开分组，定义 DMA 通道软件优先级的宏，供成员取值
  * @{  【译】优先级分组起始标记，下面四个宏属于此文档分组
  */	// 优先级分组注释结束，下面开始定义优先级宏

#define DMA_Priority_VeryHigh              ((uint32_t)0x00003000)	// 优先级很高档，多个通道同时请求时最先获得总线使用权
#define DMA_Priority_High                  ((uint32_t)0x00002000)	// 优先级高档，仅次于很高档，也会抢占中低优先级的请求
#define DMA_Priority_Medium                ((uint32_t)0x00001000)	// 优先级中档，比低档优先，常用于一般外设的数据搬运
#define DMA_Priority_Low                   ((uint32_t)0x00000000)	// 优先级低档，值最小，总线空闲时才轮到它搬运数据
#define IS_DMA_PRIORITY(PRIORITY) (((PRIORITY) == DMA_Priority_VeryHigh) || /* 优先级检查宏，只允许四档优先级中的任意一个 */ \
                                   ((PRIORITY) == DMA_Priority_High) || /* 检查的第二项，是否为高档，逐项与宏值进行比较 */ \
                                   ((PRIORITY) == DMA_Priority_Medium) || /* 检查的第三项，是否为中档，写法与前面保持一致 */ \
                                   ((PRIORITY) == DMA_Priority_Low))	// 检查的第四项，是否为低档，四项都不满足即参数非法
/**  【译】分组结束说明注释开始，用于闭合优先级分组
  * @}  【译】优先级分组右花括号，本组宏定义到此结束
  */	// 优先级分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_memory_to_memory  【译】新开分组，定义存储器到存储器传输开关的宏
  * @{  【译】存储器互传分组起始标记，下面两个宏属于此分组
  */	// 存储器互传分组注释结束，下面开始定义开关宏

#define DMA_M2M_Enable                     ((uint32_t)0x00004000)	// 存储器互传使能宏，此时不经过外设请求，直接搬内存数据
#define DMA_M2M_Disable                    ((uint32_t)0x00000000)	// 存储器互传禁止宏，正常的外设搬运使用这个值
#define IS_DMA_M2M_STATE(STATE) (((STATE) == DMA_M2M_Enable) || ((STATE) == DMA_M2M_Disable))	// 存储器互传开关检查宏，只接受使能与禁止两个值

/**  【译】分组结束说明注释开始，用于闭合存储器互传分组
  * @}  【译】存储器互传分组右花括号，本组宏定义到此结束
  */	// 存储器互传分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_interrupts_definition  【译】新开分组，定义 DMA 中断相关标志位的宏，供中断函数使用
  * @{  【译】中断定义分组起始标记，下面所有中断宏都归入此分组
  */	// 中断定义分组注释结束，下面开始定义中断宏

#define DMA_IT_TC                          ((uint32_t)0x00000002)	// 中断源宏：传输完成中断，整块缓冲区搬完时触发，值为二
#define DMA_IT_HT                          ((uint32_t)0x00000004)	// 中断源宏：半传输中断，搬完一半数据时触发，值为四
#define DMA_IT_TE                          ((uint32_t)0x00000008)	// 中断源宏：传输错误中断，总线访问出错时触发，值为八
#define IS_DMA_CONFIG_IT(IT) ((((IT) & 0xFFFFFFF1) == 0x00) && ((IT) != 0x00))	// 中断配置检查宏，屏蔽无关位后必须为零，且不能全部为零

#define DMA1_IT_GL1                        ((uint32_t)0x00000001)	// DMA1 通道 1 的全局中断标志，占第一位，含三种中断来源
#define DMA1_IT_TC1                        ((uint32_t)0x00000002)	// DMA1 通道 1 的传输完成中断标志，位于第二位
#define DMA1_IT_HT1                        ((uint32_t)0x00000004)	// DMA1 通道 1 的半传输中断标志，位于第三位，搬到一半置位
#define DMA1_IT_TE1                        ((uint32_t)0x00000008)	// DMA1 通道 1 的传输错误中断标志，位于第四位，出错置位
#define DMA1_IT_GL2                        ((uint32_t)0x00000010)	// DMA1 通道 2 的全局中断标志，位于第五位，每通道占四位
#define DMA1_IT_TC2                        ((uint32_t)0x00000020)	// DMA1 通道 2 的传输完成中断标志，位于第六位
#define DMA1_IT_HT2                        ((uint32_t)0x00000040)	// DMA1 通道 2 的半传输中断标志，位于第七位，可分半处理
#define DMA1_IT_TE2                        ((uint32_t)0x00000080)	// DMA1 通道 2 的传输错误中断标志，位于第八位
#define DMA1_IT_GL3                        ((uint32_t)0x00000100)	// DMA1 通道 3 的全局中断标志，位于第九位，规律是每次加四
#define DMA1_IT_TC3                        ((uint32_t)0x00000200)	// DMA1 通道 3 的传输完成中断标志，位于第十位
#define DMA1_IT_HT3                        ((uint32_t)0x00000400)	// DMA1 通道 3 的半传输中断标志，位于第十一位
#define DMA1_IT_TE3                        ((uint32_t)0x00000800)	// DMA1 通道 3 的传输错误中断标志，位于第十二位
#define DMA1_IT_GL4                        ((uint32_t)0x00001000)	// DMA1 通道 4 的全局中断标志，位于第十三位
#define DMA1_IT_TC4                        ((uint32_t)0x00002000)	// DMA1 通道 4 的传输完成中断标志，位于第十四位
#define DMA1_IT_HT4                        ((uint32_t)0x00004000)	// DMA1 通道 4 的半传输中断标志，位于第十五位
#define DMA1_IT_TE4                        ((uint32_t)0x00008000)	// DMA1 通道 4 的传输错误中断标志，位于第十六位
#define DMA1_IT_GL5                        ((uint32_t)0x00010000)	// DMA1 通道 5 的全局中断标志，位于第十七位
#define DMA1_IT_TC5                        ((uint32_t)0x00020000)	// DMA1 通道 5 的传输完成中断标志，位于第十八位
#define DMA1_IT_HT5                        ((uint32_t)0x00040000)	// DMA1 通道 5 的半传输中断标志，位于第十九位
#define DMA1_IT_TE5                        ((uint32_t)0x00080000)	// DMA1 通道 5 的传输错误中断标志，位于第二十位
#define DMA1_IT_GL6                        ((uint32_t)0x00100000)	// DMA1 通道 6 的全局中断标志，位于第二十一位
#define DMA1_IT_TC6                        ((uint32_t)0x00200000)	// DMA1 通道 6 的传输完成中断标志，位于第二十二位
#define DMA1_IT_HT6                        ((uint32_t)0x00400000)	// DMA1 通道 6 的半传输中断标志，位于第二十三位
#define DMA1_IT_TE6                        ((uint32_t)0x00800000)	// DMA1 通道 6 的传输错误中断标志，位于第二十四位
#define DMA1_IT_GL7                        ((uint32_t)0x01000000)	// DMA1 通道 7 的全局中断标志，位于第二十五位
#define DMA1_IT_TC7                        ((uint32_t)0x02000000)	// DMA1 通道 7 的传输完成中断标志，位于第二十六位
#define DMA1_IT_HT7                        ((uint32_t)0x04000000)	// DMA1 通道 7 的半传输中断标志，位于第二十七位
#define DMA1_IT_TE7                        ((uint32_t)0x08000000)	// DMA1 通道 7 的传输错误中断标志，位于第二十八位，到此列完

#define DMA2_IT_GL1                        ((uint32_t)0x10000001)	// DMA2 通道 1 的全局中断标志，高位为一，表示属于 DMA2
#define DMA2_IT_TC1                        ((uint32_t)0x10000002)	// DMA2 通道 1 的传输完成中断标志，低两位的值为二
#define DMA2_IT_HT1                        ((uint32_t)0x10000004)	// DMA2 通道 1 的半传输中断标志，低三位的值为四
#define DMA2_IT_TE1                        ((uint32_t)0x10000008)	// DMA2 通道 1 的传输错误中断标志，低四位的值为八
#define DMA2_IT_GL2                        ((uint32_t)0x10000010)	// DMA2 通道 2 的全局中断标志，高位标记仍然是一
#define DMA2_IT_TC2                        ((uint32_t)0x10000020)	// DMA2 通道 2 的传输完成中断标志，每通道占四位的规律
#define DMA2_IT_HT2                        ((uint32_t)0x10000040)	// DMA2 通道 2 的半传输中断标志，数值继续按位左移
#define DMA2_IT_TE2                        ((uint32_t)0x10000080)	// DMA2 通道 2 的传输错误中断标志，含义与通道 1 相同
#define DMA2_IT_GL3                        ((uint32_t)0x10000100)	// DMA2 通道 3 的全局中断标志，高半字节用来标记 DMA2
#define DMA2_IT_TC3                        ((uint32_t)0x10000200)	// DMA2 通道 3 的传输完成中断标志，低位数按通道推算
#define DMA2_IT_HT3                        ((uint32_t)0x10000400)	// DMA2 通道 3 的半传输中断标志，用于半缓冲处理场合
#define DMA2_IT_TE3                        ((uint32_t)0x10000800)	// DMA2 通道 3 的传输错误中断标志，出错时硬件自动置位
#define DMA2_IT_GL4                        ((uint32_t)0x10001000)	// DMA2 通道 4 的全局中断标志，注意通道 4 与 5 用途特殊
#define DMA2_IT_TC4                        ((uint32_t)0x10002000)	// DMA2 通道 4 的传输完成中断标志，低位数仍按位左移
#define DMA2_IT_HT4                        ((uint32_t)0x10004000)	// DMA2 通道 4 的半传输中断标志，只在大容量芯片上存在
#define DMA2_IT_TE4                        ((uint32_t)0x10008000)	// DMA2 通道 4 的传输错误中断标志，同样带 DMA2 的高标记
#define DMA2_IT_GL5                        ((uint32_t)0x10010000)	// DMA2 通道 5 的全局中断标志，DMA2 共有五个可用通道
#define DMA2_IT_TC5                        ((uint32_t)0x10020000)	// DMA2 通道 5 的传输完成中断标志，数值含 DMA2 的标识位
#define DMA2_IT_HT5                        ((uint32_t)0x10040000)	// DMA2 通道 5 的半传输中断标志，是 DMA2 中断宏的最后一项
#define DMA2_IT_TE5                        ((uint32_t)0x10080000)	// DMA2 通道 5 的传输错误中断标志，中断标志表到此列完

#define IS_DMA_CLEAR_IT(IT) (((((IT) & 0xF0000000) == 0x00) || (((IT) & 0xEFF00000) == 0x00)) && ((IT) != 0x00))	// 清除中断标志的参数检查宏，用掩码判断高四位是否合法

#define IS_DMA_GET_IT(IT) (((IT) == DMA1_IT_GL1) || ((IT) == DMA1_IT_TC1) || /* 读取中断状态的检查宏开始，逐个比对是否等于下面的合法宏 */ \
                           ((IT) == DMA1_IT_HT1) || ((IT) == DMA1_IT_TE1) || /* 比对 DMA1 通道 1 的半传输与传输错误中断宏，任一相等即合法 */ \
                           ((IT) == DMA1_IT_GL2) || ((IT) == DMA1_IT_TC2) || /* 比对 DMA1 通道 2 的全局与传输完成中断宏，每通道占两行 */ \
                           ((IT) == DMA1_IT_HT2) || ((IT) == DMA1_IT_TE2) || /* 比对 DMA1 通道 2 的半传输与传输错误中断宏，写法逐项并列 */ \
                           ((IT) == DMA1_IT_GL3) || ((IT) == DMA1_IT_TC3) || /* 比对 DMA1 通道 3 的全局与传输完成中断宏，通道号逐渐增大 */ \
                           ((IT) == DMA1_IT_HT3) || ((IT) == DMA1_IT_TE3) || /* 比对 DMA1 通道 3 的半传输与传输错误中断宏，检查不能漏项 */ \
                           ((IT) == DMA1_IT_GL4) || ((IT) == DMA1_IT_TC4) || /* 比对 DMA1 通道 4 的全局与传输完成中断宏，四行一组循环 */ \
                           ((IT) == DMA1_IT_HT4) || ((IT) == DMA1_IT_TE4) || /* 比对 DMA1 通道 4 的半传输与传输错误中断宏，含义与前相同 */ \
                           ((IT) == DMA1_IT_GL5) || ((IT) == DMA1_IT_TC5) || /* 比对 DMA1 通道 5 的全局与传输完成中断宏，继续枚举合法值 */ \
                           ((IT) == DMA1_IT_HT5) || ((IT) == DMA1_IT_TE5) || /* 比对 DMA1 通道 5 的半传输与传输错误中断宏，校验逐行进行 */ \
                           ((IT) == DMA1_IT_GL6) || ((IT) == DMA1_IT_TC6) || /* 比对 DMA1 通道 6 的全局与传输完成中断宏，避免漏掉小通道 */ \
                           ((IT) == DMA1_IT_HT6) || ((IT) == DMA1_IT_TE6) || /* 比对 DMA1 通道 6 的半传输与传输错误中断宏，并列判断方式 */ \
                           ((IT) == DMA1_IT_GL7) || ((IT) == DMA1_IT_TC7) || /* 比对 DMA1 通道 7 的全局与传输完成中断宏，DMA1 到此列完 */ \
                           ((IT) == DMA1_IT_HT7) || ((IT) == DMA1_IT_TE7) || /* 比对 DMA1 通道 7 的半传输与传输错误中断宏，之后转向 DMA2 */ \
                           ((IT) == DMA2_IT_GL1) || ((IT) == DMA2_IT_TC1) || /* 比对 DMA2 通道 1 的全局与传输完成中断宏，高位标记为一 */ \
                           ((IT) == DMA2_IT_HT1) || ((IT) == DMA2_IT_TE1) || /* 比对 DMA2 通道 1 的半传输与传输错误中断宏，低位数同 DMA1 */ \
                           ((IT) == DMA2_IT_GL2) || ((IT) == DMA2_IT_TC2) || /* 比对 DMA2 通道 2 的全局与传输完成中断宏，通道号逐渐变大 */ \
                           ((IT) == DMA2_IT_HT2) || ((IT) == DMA2_IT_TE2) || /* 比对 DMA2 通道 2 的半传输与传输错误中断宏，保持并列结构 */ \
                           ((IT) == DMA2_IT_GL3) || ((IT) == DMA2_IT_TC3) || /* 比对 DMA2 通道 3 的全局与传输完成中断宏，DMA2 通道较少 */ \
                           ((IT) == DMA2_IT_HT3) || ((IT) == DMA2_IT_TE3) || /* 比对 DMA2 通道 3 的半传输与传输错误中断宏，逐项都要枚举 */ \
                           ((IT) == DMA2_IT_GL4) || ((IT) == DMA2_IT_TC4) || /* 比对 DMA2 通道 4 的全局与传输完成中断宏，仅大容量芯片有 */ \
                           ((IT) == DMA2_IT_HT4) || ((IT) == DMA2_IT_TE4) || /* 比对 DMA2 通道 4 的半传输与传输错误中断宏，检查范围较全 */ \
                           ((IT) == DMA2_IT_GL5) || ((IT) == DMA2_IT_TC5) || /* 比对 DMA2 通道 5 的全局与传输完成中断宏，已是最后一个通道 */ \
                           ((IT) == DMA2_IT_HT5) || ((IT) == DMA2_IT_TE5))	// 检查宏末尾，比对 DMA2 通道 5 的半传输与错误中断后结束

/**  【译】分组结束说明注释开始，用于闭合中断定义分组
  * @}  【译】中断定义分组右花括号，本组中断宏定义到此结束
  */	// 中断定义分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_flags_definition  【译】新开分组，定义 DMA 标志位相关的宏，供查询函数使用
  * @{  【译】标志位分组起始标记，下面所有标志宏都归入此分组
  */	// 标志位分组的注释结束，下面开始逐个定义标志宏
#define DMA1_FLAG_GL1                      ((uint32_t)0x00000001)	// DMA1 通道 1 的全局标志位，用于查询通道是否有中断待处理
#define DMA1_FLAG_TC1                      ((uint32_t)0x00000002)	// DMA1 通道 1 的传输完成标志，读状态寄存器可判断搬运结束
#define DMA1_FLAG_HT1                      ((uint32_t)0x00000004)	// DMA1 通道 1 的半传输标志，搬到一半时会置位，供查询用
#define DMA1_FLAG_TE1                      ((uint32_t)0x00000008)	// DMA1 通道 1 的传输错误标志，出现总线错误时会置位
#define DMA1_FLAG_GL2                      ((uint32_t)0x00000010)	// DMA1 通道 2 的全局标志，位排布与中断位完全对应
#define DMA1_FLAG_TC2                      ((uint32_t)0x00000020)	// DMA1 通道 2 的传输完成标志，查询方式与中断宏一致
#define DMA1_FLAG_HT2                      ((uint32_t)0x00000040)	// DMA1 通道 2 的半传输标志，常用于双缓冲的分半处理
#define DMA1_FLAG_TE2                      ((uint32_t)0x00000080)	// DMA1 通道 2 的传输错误标志，硬件置位后需软件清除
#define DMA1_FLAG_GL3                      ((uint32_t)0x00000100)	// DMA1 通道 3 的全局标志，每通道固定占四个位
#define DMA1_FLAG_TC3                      ((uint32_t)0x00000200)	// DMA1 通道 3 的传输完成标志，数值随通道号依次左移
#define DMA1_FLAG_HT3                      ((uint32_t)0x00000400)	// DMA1 通道 3 的半传输标志，含义与前面的通道相同
#define DMA1_FLAG_TE3                      ((uint32_t)0x00000800)	// DMA1 通道 3 的传输错误标志，出现异常时硬件自动置位
#define DMA1_FLAG_GL4                      ((uint32_t)0x00001000)	// DMA1 通道 4 的全局标志，可用于轮询方式判断通道状态
#define DMA1_FLAG_TC4                      ((uint32_t)0x00002000)	// DMA1 通道 4 的传输完成标志，与中断宏的数值一一对应
#define DMA1_FLAG_HT4                      ((uint32_t)0x00004000)	// DMA1 通道 4 的半传输标志，用于判断是否搬够一半数据
#define DMA1_FLAG_TE4                      ((uint32_t)0x00008000)	// DMA1 通道 4 的传输错误标志，配置错误时会置起该位
#define DMA1_FLAG_GL5                      ((uint32_t)0x00010000)	// DMA1 通道 5 的全局标志，查询时用按位与运算取出该位
#define DMA1_FLAG_TC5                      ((uint32_t)0x00020000)	// DMA1 通道 5 的传输完成标志，表示整个缓冲区搬运完成
#define DMA1_FLAG_HT5                      ((uint32_t)0x00040000)	// DMA1 通道 5 的半传输标志，可与完成标志配合做流水处理
#define DMA1_FLAG_TE5                      ((uint32_t)0x00080000)	// DMA1 通道 5 的传输错误标志，清除后通道才可以继续使用
#define DMA1_FLAG_GL6                      ((uint32_t)0x00100000)	// DMA1 通道 6 的全局标志，DMA1 共七个通道逐个列出
#define DMA1_FLAG_TC6                      ((uint32_t)0x00200000)	// DMA1 通道 6 的传输完成标志，数值已到十六进制两万位置
#define DMA1_FLAG_HT6                      ((uint32_t)0x00400000)	// DMA1 通道 6 的半传输标志，位数继续按通道顺序增加
#define DMA1_FLAG_TE6                      ((uint32_t)0x00800000)	// DMA1 通道 6 的传输错误标志，出现错误应检查外设配置
#define DMA1_FLAG_GL7                      ((uint32_t)0x01000000)	// DMA1 通道 7 的全局标志，是 DMA1 标志表里的最后一组
#define DMA1_FLAG_TC7                      ((uint32_t)0x02000000)	// DMA1 通道 7 的传输完成标志，数值已到高字节位置
#define DMA1_FLAG_HT7                      ((uint32_t)0x04000000)	// DMA1 通道 7 的半传输标志，查询时注意不要与完成位混
#define DMA1_FLAG_TE7                      ((uint32_t)0x08000000)	// DMA1 通道 7 的传输错误标志，本组标志位到此全部列完

#define DMA2_FLAG_GL1                      ((uint32_t)0x10000001)	// DMA2 通道 1 的全局标志，高半字节为一表示属于 DMA2
#define DMA2_FLAG_TC1                      ((uint32_t)0x10000002)	// DMA2 通道 1 的传输完成标志，低位数与 DMA1 相同
#define DMA2_FLAG_HT1                      ((uint32_t)0x10000004)	// DMA2 通道 1 的半传输标志，带 DMA2 的高位标识位
#define DMA2_FLAG_TE1                      ((uint32_t)0x10000008)	// DMA2 通道 1 的传输错误标志，仅大容量芯片上可用
#define DMA2_FLAG_GL2                      ((uint32_t)0x10000010)	// DMA2 通道 2 的全局标志，与中断宏的编号规则一致
#define DMA2_FLAG_TC2                      ((uint32_t)0x10000020)	// DMA2 通道 2 的传输完成标志，读状态寄存器对应位
#define DMA2_FLAG_HT2                      ((uint32_t)0x10000040)	// DMA2 通道 2 的半传输标志，用于半缓冲完成的判断
#define DMA2_FLAG_TE2                      ((uint32_t)0x10000080)	// DMA2 通道 2 的传输错误标志，错误清除后才能重新开启
#define DMA2_FLAG_GL3                      ((uint32_t)0x10000100)	// DMA2 通道 3 的全局标志，高位标记用来区分两个控制器
#define DMA2_FLAG_TC3                      ((uint32_t)0x10000200)	// DMA2 通道 3 的传输完成标志，低四位的规律保持不变
#define DMA2_FLAG_HT3                      ((uint32_t)0x10000400)	// DMA2 通道 3 的半传输标志，与前面通道的含义相同
#define DMA2_FLAG_TE3                      ((uint32_t)0x10000800)	// DMA2 通道 3 的传输错误标志，置位说明总线访问失败
#define DMA2_FLAG_GL4                      ((uint32_t)0x10001000)	// DMA2 通道 4 的全局标志，通道 4 与 5 常用于存储器互传
#define DMA2_FLAG_TC4                      ((uint32_t)0x10002000)	// DMA2 通道 4 的传输完成标志，查询用法与中断相同
#define DMA2_FLAG_HT4                      ((uint32_t)0x10004000)	// DMA2 通道 4 的半传输标志，配合完成位可实现双缓冲
#define DMA2_FLAG_TE4                      ((uint32_t)0x10008000)	// DMA2 通道 4 的传输错误标志，错误类型需看状态寄存器
#define DMA2_FLAG_GL5                      ((uint32_t)0x10010000)	// DMA2 通道 5 的全局标志，DMA2 只有五个可用通道
#define DMA2_FLAG_TC5                      ((uint32_t)0x10020000)	// DMA2 通道 5 的传输完成标志，是标志查询常用的值
#define DMA2_FLAG_HT5                      ((uint32_t)0x10040000)	// DMA2 通道 5 的半传输标志，数值仍带 DMA2 的高标记
#define DMA2_FLAG_TE5                      ((uint32_t)0x10080000)	// DMA2 通道 5 的传输错误标志，标志表到此处全部结束

#define IS_DMA_CLEAR_FLAG(FLAG) (((((FLAG) & 0xF0000000) == 0x00) || (((FLAG) & 0xEFF00000) == 0x00)) && ((FLAG) != 0x00))	// 清除标志参数的检查宏，先看高四位是否为合法控制器标记

#define IS_DMA_GET_FLAG(FLAG) (((FLAG) == DMA1_FLAG_GL1) || ((FLAG) == DMA1_FLAG_TC1) || /* 标志获取检查宏开始，逐个比对是否等于下面的合法标志宏 */ \
                               ((FLAG) == DMA1_FLAG_HT1) || ((FLAG) == DMA1_FLAG_TE1) || /* 比对 DMA1 通道 1 的半传输与传输错误标志，任一相等即合法 */ \
                               ((FLAG) == DMA1_FLAG_GL2) || ((FLAG) == DMA1_FLAG_TC2) || /* 比对 DMA1 通道 2 的全局与传输完成标志，每通道占两行 */ \
                               ((FLAG) == DMA1_FLAG_HT2) || ((FLAG) == DMA1_FLAG_TE2) || /* 比对 DMA1 通道 2 的半传输与传输错误标志，写法保持并列 */ \
                               ((FLAG) == DMA1_FLAG_GL3) || ((FLAG) == DMA1_FLAG_TC3) || /* 比对 DMA1 通道 3 的全局与传输完成标志，通道号逐渐增大 */ \
                               ((FLAG) == DMA1_FLAG_HT3) || ((FLAG) == DMA1_FLAG_TE3) || /* 比对 DMA1 通道 3 的半传输与传输错误标志，检查不能漏项 */ \
                               ((FLAG) == DMA1_FLAG_GL4) || ((FLAG) == DMA1_FLAG_TC4) || /* 比对 DMA1 通道 4 的全局与传输完成标志，规律与中断一致 */ \
                               ((FLAG) == DMA1_FLAG_HT4) || ((FLAG) == DMA1_FLAG_TE4) || /* 比对 DMA1 通道 4 的半传输与传输错误标志，含义与前相同 */ \
                               ((FLAG) == DMA1_FLAG_GL5) || ((FLAG) == DMA1_FLAG_TC5) || /* 比对 DMA1 通道 5 的全局与传输完成标志，继续枚举合法值 */ \
                               ((FLAG) == DMA1_FLAG_HT5) || ((FLAG) == DMA1_FLAG_TE5) || /* 比对 DMA1 通道 5 的半传输与传输错误标志，逐行往下校验 */ \
                               ((FLAG) == DMA1_FLAG_GL6) || ((FLAG) == DMA1_FLAG_TC6) || /* 比对 DMA1 通道 6 的全局与传输完成标志，避免漏掉小通道 */ \
                               ((FLAG) == DMA1_FLAG_HT6) || ((FLAG) == DMA1_FLAG_TE6) || /* 比对 DMA1 通道 6 的半传输与传输错误标志，并列判断方式 */ \
                               ((FLAG) == DMA1_FLAG_GL7) || ((FLAG) == DMA1_FLAG_TC7) || /* 比对 DMA1 通道 7 的全局与传输完成标志，DMA1 到此列完 */ \
                               ((FLAG) == DMA1_FLAG_HT7) || ((FLAG) == DMA1_FLAG_TE7) || /* 比对 DMA1 通道 7 的半传输与传输错误标志，之后转向 DMA2 */ \
                               ((FLAG) == DMA2_FLAG_GL1) || ((FLAG) == DMA2_FLAG_TC1) || /* 比对 DMA2 通道 1 的全局与传输完成标志，高位标记为一 */ \
                               ((FLAG) == DMA2_FLAG_HT1) || ((FLAG) == DMA2_FLAG_TE1) || /* 比对 DMA2 通道 1 的半传输与传输错误标志，低位数同 DMA1 */ \
                               ((FLAG) == DMA2_FLAG_GL2) || ((FLAG) == DMA2_FLAG_TC2) || /* 比对 DMA2 通道 2 的全局与传输完成标志，通道号逐渐变大 */ \
                               ((FLAG) == DMA2_FLAG_HT2) || ((FLAG) == DMA2_FLAG_TE2) || /* 比对 DMA2 通道 2 的半传输与传输错误标志，保持并列结构 */ \
                               ((FLAG) == DMA2_FLAG_GL3) || ((FLAG) == DMA2_FLAG_TC3) || /* 比对 DMA2 通道 3 的全局与传输完成标志，DMA2 通道较少 */ \
                               ((FLAG) == DMA2_FLAG_HT3) || ((FLAG) == DMA2_FLAG_TE3) || /* 比对 DMA2 通道 3 的半传输与传输错误标志，逐项都要枚举 */ \
                               ((FLAG) == DMA2_FLAG_GL4) || ((FLAG) == DMA2_FLAG_TC4) || /* 比对 DMA2 通道 4 的全局与传输完成标志，仅大容量芯片有 */ \
                               ((FLAG) == DMA2_FLAG_HT4) || ((FLAG) == DMA2_FLAG_TE4) || /* 比对 DMA2 通道 4 的半传输与传输错误标志，检查范围较全 */ \
                               ((FLAG) == DMA2_FLAG_GL5) || ((FLAG) == DMA2_FLAG_TC5) || /* 比对 DMA2 通道 5 的全局与传输完成标志，是最后一个通道 */ \
                               ((FLAG) == DMA2_FLAG_HT5) || ((FLAG) == DMA2_FLAG_TE5))	// 检查宏末尾，比对 DMA2 通道 5 的半传输与错误标志后结束
/**  【译】分组结束说明注释开始，用于闭合 DMA 标志位分组
  * @}  【译】标志位分组右花括号，本组标志宏定义到此结束
  */	// 标志位分组的结束注释完成，本组宏定义完毕

/** @defgroup DMA_Buffer_Size  【译】新开分组，定义缓冲区大小的合法性检查宏
  * @{  【译】缓冲区大小分组起始标记，本组只有一个检查宏
  */	// 缓冲区大小分组注释结束，下面开始定义检查宏

#define IS_DMA_BUFFER_SIZE(SIZE) (((SIZE) >= 0x1) && ((SIZE) < 0x10000))	// 缓冲区大小检查宏，必须大于零且小于六五五三六，否则非法

/**  【译】分组结束说明注释开始，用于闭合缓冲区大小分组
  * @}  【译】缓冲区大小分组右花括号，本组宏定义到此结束
  */	// 缓冲区大小分组的结束注释完成，本组宏定义完毕

/**  【译】分组结束说明注释开始，用于闭合常量总分组
  * @}  【译】常量大分组右花括号，全部宏常量定义到此结束
  */	// 常量总分组注释结束，全部宏常量定义完毕

/** @defgroup DMA_Exported_Macros  【译】新开分组，准备存放 DMA 对外公开的宏函数定义
  * @{  【译】宏函数分组起始标记，本行之后开始具体的宏函数定义
  */	// 宏函数分组注释结束，后面紧跟真正的宏函数代码

/**  【译】文档注释块开始，下面说明本模块对外提供的函数声明
  * @}  【译】注释分组结束标记，表示上面那一组说明内容到此收尾
  */	// 注释块结束标记，这段文档注释到这里写完

/** @defgroup DMA_Exported_Functions  【译】注释块开始并声明分组，组名意思是对外导出的 DMA 函数
  * @{  【译】分组开始标记，下面列出的函数声明都属于这个组
  */	// 注释块结束标记，这个分组的说明文字到此结束

void DMA_DeInit(DMA_Channel_TypeDef* DMAy_Channelx);	// 把指定 DMA 通道的寄存器恢复成复位默认值，便于重新配置
void DMA_Init(DMA_Channel_TypeDef* DMAy_Channelx, DMA_InitTypeDef* DMA_InitStruct);	// 按结构体里填好的参数配置 DMA 通道，是初始化流程的核心
void DMA_StructInit(DMA_InitTypeDef* DMA_InitStruct);	// 给初始化结构体各成员填入默认值，避免用到未初始化的随机数
void DMA_Cmd(DMA_Channel_TypeDef* DMAy_Channelx, FunctionalState NewState);	// 使能或关闭指定 DMA 通道，第二个参数填 ENABLE 或 DISABLE
void DMA_ITConfig(DMA_Channel_TypeDef* DMAy_Channelx, uint32_t DMA_IT, FunctionalState NewState);	// 使能或关闭指定通道的某个中断，中断源由第二个参数选择
void DMA_SetCurrDataCounter(DMA_Channel_TypeDef* DMAy_Channelx, uint16_t DataNumber);	// 设置通道本轮还要搬运多少个数据，单位是数据项不是字节
uint16_t DMA_GetCurrDataCounter(DMA_Channel_TypeDef* DMAy_Channelx);	// 读出通道当前还剩多少个数据没搬完，可用来估算传输进度
FlagStatus DMA_GetFlagStatus(uint32_t DMAy_FLAG);	// 查询某个 DMA 标志位当前是否置位，返回 SET 或 RESET 两种状态
void DMA_ClearFlag(uint32_t DMAy_FLAG);	// 清除指定的 DMA 标志位，不清除它下次判断会一直为真
ITStatus DMA_GetITStatus(uint32_t DMAy_IT);	// 查询某个 DMA 中断事件是否真的发生，返回 SET 或 RESET 状态
void DMA_ClearITPendingBit(uint32_t DMAy_IT);	// 清除 DMA 中断挂起标志，不清除会反复进入中断服务函数

#ifdef __cplusplus	// 如果是用 C++ 编译器编译，下面的内容按 C++ 规则处理
}
#endif	// 条件编译结束，与前面的 C++ 判断配对使用

#endif /*__STM32F10x_DMA_H */	// 头文件包含守卫结束，作用是防止本文件被重复包含
/**  【译】文档注释块开始，这一段只是收尾用的空注释
  * @}  【译】分组结束标记，关闭前面打开的那个注释分组
  */	// 注释块结束标记，这一小段收尾注释到此结束

/**  【译】又一个文档注释块开始，用于逐层关闭前面的分组
  * @}  【译】分组结束标记，把开头打开的注释分组再关掉一层
  */	// 注释块结束标记，这个收尾的注释块写完了

/**  【译】最后一层文档注释块开始，只是结构上的收尾
  * @}  【译】分组结束标记，关闭最外层的那个注释分组
  */	// 注释块结束标记，全部注释分组到这里关闭完成

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 版权声明与文件结束标记，表示本头文件内容全部结束
