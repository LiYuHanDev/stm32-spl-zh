/**  【译】文件头注释开始，下面依次给出文件名、作者、版本等基本信息
  ******************************************************************************
  * @file    stm32f10x_fsmc.h  【译】文件标识：本文件为 FSMC 模块头文件，文件名为 stm32f10x_fsmc.h
  * @author  MCD Application Team  【译】作者：MCD 应用团队，即 ST 官方固件库编写小组
  * @version V3.5.0  【译】版本：V3.5.0，本工程使用的标准外设库版本号
  * @date    11-March-2011  【译】日期：2011 年 3 月 11 日，该版本为官方最终发布版
  * @brief   This file contains all the functions prototypes for the FSMC firmware  【译】摘要：本文件给出 FSMC 固件库全部函数原型与宏的声明
  *          library.  【译】承接上行：说明这里提供的是 FSMC 库对外接口的声明部分
  ******************************************************************************
  * @attention  【译】注意事项：提醒使用者先看清下面的法律免责条款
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

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释说明：下面用条件编译防止本头文件被重复包含
#ifndef __STM32F10x_FSMC_H	// 若防重复包含宏尚未定义，则继续编译后面的内容
#define __STM32F10x_FSMC_H	// 定义该宏，保证同一个源文件中只展开本头文件一次

#ifdef __cplusplus	// 判断当前是否由 C++ 编译器编译，以决定采用哪种链接方式
 extern "C" {	// 以 C 语言链接方式声明，防止 C++ 改写函数名导致链接失败
#endif	// 结束 C++ 兼容的条件编译，回到普通的 C 语言声明

/* Includes ------------------------------------------------------------------*/	// 说明下面是本头文件需要包含的其他头文件
#include "stm32f10x.h"	// 包含器件总头文件，从而获得寄存器地址与基本数据类型定义

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始：本库属于 STM32F10x 标准外设驱动库
  * @{
  */

/** @addtogroup FSMC  【译】文档分组开始：FSMC 灵活静态存储器控制器模块
  * @{
  */

/** @defgroup FSMC_Exported_Types  【译】文档分组：FSMC 对外公开的类型定义部分
  * @{
  */

/** 
  * @brief  Timing parameters For NOR/SRAM Banks  【译】摘要：NOR 与 SRAM 存储器体访问时序参数结构体
  */

typedef struct	// 定义结构体类型，用来描述 NOR 或 SRAM 的读写时序
{
  uint32_t FSMC_AddressSetupTime;       /*!< Defines the number of HCLK cycles to configure  【译】成员：地址建立时间，以 HCLK 周期数表示地址有效的时长
                                             the duration of the address setup time.  【译】取值 0 到 15，周期越多地址越早稳定，适合慢速器件
                                             This parameter can be a value between 0 and 0xF.  【译】取值范围为 0 到 0xF，即十六进制的 0 到 15，最多 15 个 HCLK 周期
                                             @note: It is not used with synchronous NOR Flash memories. */	// 注意：同步 NOR 闪存不使用此参数，异步访问才需要

  uint32_t FSMC_AddressHoldTime;        /*!< Defines the number of HCLK cycles to configure  【译】成员：地址保持时间，地址撤销后仍需保持的周期数
                                             the duration of the address hold time.  【译】取值 0 到 15，保证读写期间地址不会提前变化
                                             This parameter can be a value between 0 and 0xF.  【译】取值范围为 0 到 0xF，共 16 档可选，数值越大保持时间越长
                                             @note: It is not used with synchronous NOR Flash memories.*/	// 注意：同步 NOR 闪存模式下该参数不起作用

  uint32_t FSMC_DataSetupTime;          /*!< Defines the number of HCLK cycles to configure  【译】成员：数据建立时间，数据有效到被采样之间的周期数
                                             the duration of the data setup time.  【译】数值越大读写越慢但越可靠，应按外设手册计算取值
                                             This parameter can be a value between 0 and 0xFF.  【译】取值范围为 0 到 0xFF，即最多 255 个 HCLK 周期的建立时间
                                             @note: It is used for SRAMs, ROMs and asynchronous multiplexed NOR Flash memories. */	// 该参数只用于 SRAM、ROM 以及异步复用模式的 NOR 闪存

  uint32_t FSMC_BusTurnAroundDuration;  /*!< Defines the number of HCLK cycles to configure  【译】成员：总线换向时间，读改写切换时总线空闲的周期数
                                             the duration of the bus turnaround.  【译】用于复用总线上地址与数据方向切换，避免总线冲突
                                             This parameter can be a value between 0 and 0xF.  【译】取值范围为 0 到 0xF，即最多 15 个 HCLK 周期的总线空闲时间
                                             @note: It is only used for multiplexed NOR Flash memories. */	// 仅复用模式的 NOR 闪存需要使用该参数

  uint32_t FSMC_CLKDivision;            /*!< Defines the period of CLK clock output signal, expressed in number of HCLK cycles.  【译】成员：时钟分频，决定输出时钟 CLK 的周期长度
                                             This parameter can be a value between 1 and 0xF.  【译】该值表示几个 HCLK 周期组成一个存储器时钟，范围 1 到 15
                                             @note: This parameter is not used for asynchronous NOR Flash, SRAM or ROM accesses. */	// 注意：异步 NOR、SRAM 与 ROM 访问时都不需要使用该参数

  uint32_t FSMC_DataLatency;            /*!< Defines the number of memory clock cycles to issue  【译】成员：数据延迟，读数据前需要等待的存储器时钟数
                                             to the memory before getting the first data.  【译】同步突发读时用它补偿存储器输出数据的延迟
                                             The value of this parameter depends on the memory type as shown below:  【译】取值取决于存储器类型，下面分三种情况说明
                                              - It must be set to 0 in case of a CRAM  【译】若外设是 CRAM，则该参数必须强制设置为 0，不可随意填写
                                              - It is don't care in asynchronous NOR, SRAM or ROM accesses  【译】异步 NOR、SRAM 或 ROM 访问时该参数任意，不起作用
                                              - It may assume a value between 0 and 0xF in NOR Flash memories  【译】同步突发模式 NOR 闪存时，可取 0 到 0xF 之间的值
                                                with synchronous burst mode enable */	// 承接上行：说明该取值仅在同步突发闪存下有效

  uint32_t FSMC_AccessMode;             /*!< Specifies the asynchronous access mode.  【译】成员：访问模式，指定异步访问时采用哪一套时序关系
                                             This parameter can be a value of @ref FSMC_Access_Mode */	// 取值来自访问模式宏，可选模式 A、B、C、D 之一
}FSMC_NORSRAMTimingInitTypeDef;	// 结构体类型定义结束，类型名为 NOR 与 SRAM 时序初始化

/** 
  * @brief  FSMC NOR/SRAM Init structure definition  【译】摘要：NOR 与 SRAM 存储器体初始化结构体定义
  */

typedef struct	// 定义初始化结构体，用于配置 NOR 或 SRAM 的存储器体
{
  uint32_t FSMC_Bank;                /*!< Specifies the NOR/SRAM memory bank that will be used.  【译】成员：存储器体编号，指定使用哪一个 NOR 或 SRAM 片选
                                          This parameter can be a value of @ref FSMC_NORSRAM_Bank */	// 取值来自存储器体宏，即第一到第四存储器体

  uint32_t FSMC_DataAddressMux;      /*!< Specifies whether the address and data values are  【译】成员：数据地址复用，指定地址与数据是否共用总线
                                          multiplexed on the databus or not.  【译】复用可减少引脚，但需要额外的总线换向时间
                                          This parameter can be a value of @ref FSMC_Data_Address_Bus_Multiplexing */	// 取值为复用使能或复用禁止两个宏之一

  uint32_t FSMC_MemoryType;          /*!< Specifies the type of external memory attached to  【译】成员：存储器类型，指定所接外部存储器的种类
                                          the corresponding memory bank.  【译】必须与实际焊接的器件一致，否则读写时序会出错
                                          This parameter can be a value of @ref FSMC_Memory_Type */	// 可选 SRAM、PSRAM 与 NOR 闪存三种取值，按实际器件填写

  uint32_t FSMC_MemoryDataWidth;     /*!< Specifies the external memory device width.  【译】成员：存储器数据宽度，指定外部器件的数据线位数
                                          This parameter can be a value of @ref FSMC_Data_Width */	// 可选 8 位或 16 位，必须与硬件接线方式一致

  uint32_t FSMC_BurstAccessMode;     /*!< Enables or disables the burst access mode for Flash memory,  【译】成员：突发访问模式，是否允许一次给出多个地址访问
                                          valid only with synchronous burst Flash memories.  【译】仅同步突发闪存支持，普通 SRAM 应设为禁止
                                          This parameter can be a value of @ref FSMC_Burst_Access_Mode */	// 取值为突发使能或突发禁止两个宏之一
                                       
  uint32_t FSMC_AsynchronousWait;     /*!< Enables or disables wait signal during asynchronous transfers,  【译】成员：异步等待，是否在本存储器体上使用等待信号
                                          valid only with asynchronous Flash memories.  【译】仅异步闪存有效，接有等待引脚时才需要使能
                                          This parameter can be a value of @ref FSMC_AsynchronousWait */	// 取值为异步等待使能或禁止两个宏之一

  uint32_t FSMC_WaitSignalPolarity;  /*!< Specifies the wait signal polarity, valid only when accessing  【译】成员：等待信号极性，决定等待信号低有效还是高有效
                                          the Flash memory in burst mode.  【译】仅突发模式访问闪存时该参数才有意义
                                          This parameter can be a value of @ref FSMC_Wait_Signal_Polarity */	// 根据存储器手册选择低电平有效或高电平有效

  uint32_t FSMC_WrapMode;            /*!< Enables or disables the Wrapped burst access mode for Flash  【译】成员：回卷模式，突发访问时是否允许地址回卷
                                          memory, valid only when accessing Flash memories in burst mode.  【译】地址回卷适合处理器取指时按缓存行读取的方式
                                          This parameter can be a value of @ref FSMC_Wrap_Mode */	// 仅突发模式访问闪存时生效，可取使能或禁止

  uint32_t FSMC_WaitSignalActive;    /*!< Specifies if the wait signal is asserted by the memory one  【译】成员：等待信号生效时刻，决定等待信号何时被采样
                                          clock cycle before the wait state or during the wait state,  【译】可在等待状态之前一个时钟生效，也可在等待状态中生效
                                          valid only when accessing memories in burst mode.  【译】仅突发模式访问存储器时有效，通常按器件手册设置
                                          This parameter can be a value of @ref FSMC_Wait_Timing */	// 取值来自等待时机宏，即之前生效或其中生效两种

  uint32_t FSMC_WriteOperation;      /*!< Enables or disables the write operation in the selected bank by the FSMC.  【译】成员：写操作，决定本存储器体是否允许写入
                                          This parameter can be a value of @ref FSMC_Write_Operation */	// 取值为写使能或写禁止，接只读器件时应设为禁止

  uint32_t FSMC_WaitSignal;          /*!< Enables or disables the wait-state insertion via wait  【译】成员：等待信号使能，是否用等待信号插入等待周期
                                          signal, valid for Flash memory access in burst mode.  【译】仅突发模式访问闪存时有效，用来延长访问周期
                                          This parameter can be a value of @ref FSMC_Wait_Signal */	// 取值来自等待信号宏，即使能或禁止两个选项

  uint32_t FSMC_ExtendedMode;        /*!< Enables or disables the extended mode.  【译】成员：扩展模式，是否把读时序与写时序分开设置
                                          This parameter can be a value of @ref FSMC_Extended_Mode */	// 使能后读写可用两套时序，适合写慢读快的器件

  uint32_t FSMC_WriteBurst;          /*!< Enables or disables the write burst operation.  【译】成员：写突发，写访问时是否允许突发方式
                                          This parameter can be a value of @ref FSMC_Write_Burst */	// 仅突发模式且需要连续写多个数据时才有意义

  FSMC_NORSRAMTimingInitTypeDef* FSMC_ReadWriteTimingStruct; /*!< Timing Parameters for write and read access if the  ExtendedMode is not used*/	// 指针成员：读写共用时序，扩展模式未使用时指向它

  FSMC_NORSRAMTimingInitTypeDef* FSMC_WriteTimingStruct;     /*!< Timing Parameters for write access if the  ExtendedMode is used*/	// 指针成员：写时序，仅在扩展模式使能时才使用
}FSMC_NORSRAMInitTypeDef;	// 结构体定义结束，类型名为 NOR 与 SRAM 初始化结构体

/** 
  * @brief  Timing parameters For FSMC NAND and PCCARD Banks  【译】摘要：NAND 闪存与 PC 卡存储器体的时序参数结构体
  */

typedef struct	// 定义时序结构体，用于 NAND 或 PC 卡的公共与属性空间
{
  uint32_t FSMC_SetupTime;      /*!< Defines the number of HCLK cycles to setup address before  【译】成员：建立时间，命令有效前地址需提前建立的周期数
                                     the command assertion for NAND-Flash read or write access  【译】即读写 NAND 时先送地址、再拉低命令之间的等待
                                     to common/Attribute or I/O memory space (depending on  【译】数值按存储器手册给出的建立时间换算成 HCLK 周期
                                     the memory space timing to be configured).  【译】该参数作用于所选时序空间，即公共、属性或输入输出空间
                                     This parameter can be a value between 0 and 0xFF.*/	// 取值范围为 0 到 0xFF，即最多 255 个 HCLK 周期的建立时间

  uint32_t FSMC_WaitSetupTime;  /*!< Defines the minimum number of HCLK cycles to assert the  【译】成员：等待建立时间，命令保持有效的最少周期数
                                     command for NAND-Flash read or write access to  【译】保证命令脉冲宽度足够，慢速器件需要更大的值
                                     common/Attribute or I/O memory space (depending on the  【译】读写 NAND 时该值应大于存储器要求的最小脉宽
                                     memory space timing to be configured).  【译】同样按所选时序空间生效，取值需与手册匹配
                                     This parameter can be a number between 0x00 and 0xFF */	// 该参数取值范围为 0x00 到 0xFF，共 256 档，需按器件手册填写

  uint32_t FSMC_HoldSetupTime;  /*!< Defines the number of HCLK clock cycles to hold address  【译】成员：保持建立时间，命令撤销后地址与数据的保持周期
                                     (and data for write access) after the command deassertion  【译】写访问时数据也需要保持，防止器件采错数据
                                     for NAND-Flash read or write access to common/Attribute  【译】供 NAND 读写公共、属性或输入输出空间使用
                                     or I/O memory space (depending on the memory space timing  【译】具体作用于哪一个空间，由所配置的时序寄存器决定
                                     to be configured).  【译】取值参照 NAND 手册中的保持时间换算而来
                                     This parameter can be a number between 0x00 and 0xFF */	// 该参数取值范围为 0x00 到 0xFF，共 256 档，按保持时间换算

  uint32_t FSMC_HiZSetupTime;   /*!< Defines the number of HCLK clock cycles during which the  【译】成员：高阻建立时间，写访问开始后数据总线保持高阻的周期数
                                     databus is kept in HiZ after the start of a NAND-Flash  【译】写 NAND 时先让总线悬浮一段时间，再驱动数据
                                     write access to common/Attribute or I/O memory space (depending  【译】这样可以避免总线争用，适用于公共、属性或输入输出空间
                                     on the memory space timing to be configured).  【译】具体作用于哪个空间，由所配置的时序寄存器决定
                                     This parameter can be a number between 0x00 and 0xFF */	// 该参数取值范围为 0x00 到 0xFF，共 256 档，按高阻时间换算
}FSMC_NAND_PCCARDTimingInitTypeDef;	// 结构体定义结束，类型名为 NAND 与 PC 卡时序初始化

/** 
  * @brief  FSMC NAND Init structure definition  【译】摘要：NAND 闪存存储器体的初始化结构体定义
  */

typedef struct	// 定义结构体，用于配置 NAND 闪存存储器体
{
  uint32_t FSMC_Bank;              /*!< Specifies the NAND memory bank that will be used.  【译】成员：存储器体编号，指定使用第二或第三存储器体
                                      This parameter can be a value of @ref FSMC_NAND_Bank */	// NAND 只能使用第二或第三存储器体，取值来自存储器体宏

  uint32_t FSMC_Waitfeature;      /*!< Enables or disables the Wait feature for the NAND Memory Bank.  【译】成员：等待特性，是否启用就绪引脚判断器件状态
                                       This parameter can be any value of @ref FSMC_Wait_feature */	// NAND 就绪后用该信号告知控制器可以继续访问

  uint32_t FSMC_MemoryDataWidth;  /*!< Specifies the external memory device width.  【译】成员：存储器数据宽度，指定 NAND 芯片的数据线位数
                                       This parameter can be any value of @ref FSMC_Data_Width */	// 可选 8 位或 16 位，需与芯片实际接线保持一致

  uint32_t FSMC_ECC;              /*!< Enables or disables the ECC computation.  【译】成员：ECC 使能，是否自动计算并校验纠错码
                                       This parameter can be any value of @ref FSMC_ECC */	// NAND 易出现位翻转，通常开启以便发现并纠正错误

  uint32_t FSMC_ECCPageSize;      /*!< Defines the page size for the extended ECC.  【译】成员：ECC 页大小，指定计算纠错码时每页多少字节
                                       This parameter can be any value of @ref FSMC_ECC_Page_Size */	// 取值需与 NAND 芯片的页大小匹配，否则校验失败

  uint32_t FSMC_TCLRSetupTime;    /*!< Defines the number of HCLK cycles to configure the  【译】成员：CLE 建立时间，命令锁存到读使能之间的延时周期
                                       delay between CLE low and RE low.  【译】该延时控制 CLE 拉低到 RE 拉低之间的间隔
                                       This parameter can be a value between 0 and 0xFF. */	// 该参数取值范围为 0 到 0xFF，需按 NAND 手册给出的时间换算

  uint32_t FSMC_TARSetupTime;     /*!< Defines the number of HCLK cycles to configure the  【译】成员：ALE 建立时间，地址锁存到读使能之间的延时周期
                                       delay between ALE low and RE low.  【译】该延时控制 ALE 拉低到 RE 拉低之间的间隔
                                       This parameter can be a number between 0x0 and 0xFF */	// 该参数取值范围为 0x0 到 0xFF，需按 NAND 手册给出的时间换算

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_CommonSpaceTimingStruct;   /*!< FSMC Common Space Timing */	// 指针成员：公共空间时序，指向公共存储区的时序参数

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_AttributeSpaceTimingStruct; /*!< FSMC Attribute Space Timing */	// 指针成员：属性空间时序，指向属性存储区的时序参数
}FSMC_NANDInitTypeDef;	// 结构体定义结束，类型名为 NAND 初始化结构体

/** 
  * @brief  FSMC PCCARD Init structure definition  【译】摘要：PC 卡的存储器体初始化结构体定义
  */

typedef struct	// 定义结构体，用于配置第四存储器体上的 PC 卡
{
  uint32_t FSMC_Waitfeature;    /*!< Enables or disables the Wait feature for the Memory Bank.  【译】成员：等待特性，是否启用等待信号判断卡是否就绪
                                    This parameter can be any value of @ref FSMC_Wait_feature */	// 取值来自等待特性宏，即使能或禁止两个选项

  uint32_t FSMC_TCLRSetupTime;  /*!< Defines the number of HCLK cycles to configure the  【译】成员：CLE 建立时间，命令锁存到读使能之间的延时
                                     delay between CLE low and RE low.  【译】该延时以 HCLK 周期为单位，具体数值由硬件手册给出
                                     This parameter can be a value between 0 and 0xFF. */	// 该参数取值范围为 0 到 0xFF，共 256 档，由器件手册给出

  uint32_t FSMC_TARSetupTime;   /*!< Defines the number of HCLK cycles to configure the  【译】成员：ALE 建立时间，地址锁存到读使能之间的延时
                                     delay between ALE low and RE low.  【译】访问时先锁存地址、再给读信号，中间需留出间隔
                                     This parameter can be a number between 0x0 and 0xFF */	// 该参数取值范围为 0x0 到 0xFF，需按卡的手册换算得出

  
  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_CommonSpaceTimingStruct; /*!< FSMC Common Space Timing */	// 指针成员：公共空间时序，指向公共存储区的读写时序

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_AttributeSpaceTimingStruct;  /*!< FSMC Attribute Space Timing */	// 指针成员：属性空间时序，指向属性存储区的读写时序
  
  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_IOSpaceTimingStruct; /*!< FSMC IO Space Timing */	// 指针成员：输入输出空间时序，指向卡的输入输出区时序
}FSMC_PCCARDInitTypeDef;	// 结构体定义结束，类型名为 PC 卡初始化结构体

/**
  * @}
  */

/** @defgroup FSMC_Exported_Constants  【译】文档分组：FSMC 对外公开的常量与宏定义
  * @{
  */

/** @defgroup FSMC_NORSRAM_Bank  【译】常量分组：NOR 与 SRAM 存储器体编号的选择宏定义
  * @{
  */
#define FSMC_Bank1_NORSRAM1                             ((uint32_t)0x00000000)	// 第一存储器体编号宏，取值 0，对应片选信号 NE1
#define FSMC_Bank1_NORSRAM2                             ((uint32_t)0x00000002)	// 第二存储器体编号宏，取值 2，对应片选信号 NE2
#define FSMC_Bank1_NORSRAM3                             ((uint32_t)0x00000004)	// 第三存储器体编号宏，取值 4，对应片选信号 NE3
#define FSMC_Bank1_NORSRAM4                             ((uint32_t)0x00000006)	// 第四存储器体编号宏，取值 6，对应片选信号 NE4
/**
  * @}
  */

/** @defgroup FSMC_NAND_Bank  【译】常量分组：NAND 闪存的存储器体编号选择
  * @{
  */  
#define FSMC_Bank2_NAND                                 ((uint32_t)0x00000010)	// NAND 使用第二存储器体，编号取值 0x10，对应片选 NCE2
#define FSMC_Bank3_NAND                                 ((uint32_t)0x00000100)	// NAND 使用第三存储器体，编号取值 0x100，对应片选 NCE3
/**
  * @}
  */

/** @defgroup FSMC_PCCARD_Bank  【译】常量分组：PC 卡存储器体编号的选择宏定义
  * @{
  */    
#define FSMC_Bank4_PCCARD                               ((uint32_t)0x00001000)	// PC 卡使用第四存储器体，编号取值 0x1000，对应片选 NCE4
/**
  * @}
  */

#define IS_FSMC_NORSRAM_BANK(BANK) (((BANK) == FSMC_Bank1_NORSRAM1) || /* 参数合法性检查宏：判断存储器体是否为 NOR 或 SRAM 的合法编号 */ \
                                    ((BANK) == FSMC_Bank1_NORSRAM2) || /* 继续判断是否为第二存储器体，满足其一即通过检查 */ \
                                    ((BANK) == FSMC_Bank1_NORSRAM3) || /* 继续判断是否为第三存储器体，满足其一即通过检查 */ \
                                    ((BANK) == FSMC_Bank1_NORSRAM4))	// 继续判断是否为第四存储器体，末尾是宏定义的结束括号

#define IS_FSMC_NAND_BANK(BANK) (((BANK) == FSMC_Bank2_NAND) || /* 参数合法性检查宏：判断 NAND 存储器体编号是否合法 */ \
                                 ((BANK) == FSMC_Bank3_NAND))	// 第二或第三存储器体任一成立，检查即通过

#define IS_FSMC_GETFLAG_BANK(BANK) (((BANK) == FSMC_Bank2_NAND) || /* 参数合法性检查宏：判断能否查询该存储器体的状态标志 */ \
                                    ((BANK) == FSMC_Bank3_NAND) || /* 第二与第三存储器体支持查询标志，先判断第二存储器体 */ \
                                    ((BANK) == FSMC_Bank4_PCCARD))	// 再判断第三存储器体，末尾是宏定义的结束括号

#define IS_FSMC_IT_BANK(BANK) (((BANK) == FSMC_Bank2_NAND) || /* 参数合法性检查宏：判断该存储器体能否使用中断与状态标志 */ \
                               ((BANK) == FSMC_Bank3_NAND) || /* 只有第二与第三存储器体支持中断与状态标志查询 */ \
                               ((BANK) == FSMC_Bank4_PCCARD))	// 第四存储器体同样支持，任一项成立检查即通过

/** @defgroup NOR_SRAM_Controller  【译】常量分组：NOR 与 SRAM 控制器各项配置选项的取值
  * @{
  */

/** @defgroup FSMC_Data_Address_Bus_Multiplexing  【译】常量分组：地址与数据总线是否复用
  * @{
  */

#define FSMC_DataAddressMux_Disable                       ((uint32_t)0x00000000)	// 禁止地址与数据复用，地址线与数据线分开使用
#define FSMC_DataAddressMux_Enable                        ((uint32_t)0x00000002)	// 允许地址与数据复用，可省引脚但需要换向时间
#define IS_FSMC_MUX(MUX) (((MUX) == FSMC_DataAddressMux_Disable) || /* 参数合法性检查宏：判断复用选项取值是否合法 */ \
                          ((MUX) == FSMC_DataAddressMux_Enable))	// 等于复用禁止或复用使能时检查通过

/**
  * @}
  */

/** @defgroup FSMC_Memory_Type  【译】常量分组：外部存储器类型的可选宏取值
  * @{
  */

#define FSMC_MemoryType_SRAM                            ((uint32_t)0x00000000)	// 存储器类型设为 SRAM，即普通静态随机存取存储器
#define FSMC_MemoryType_PSRAM                           ((uint32_t)0x00000004)	// 存储器类型设为 PSRAM，即同步动态随机存取存储器
#define FSMC_MemoryType_NOR                             ((uint32_t)0x00000008)	// 存储器类型设为 NOR 闪存，支持异步与同步两种访问方式
#define IS_FSMC_MEMORY(MEMORY) (((MEMORY) == FSMC_MemoryType_SRAM) || /* 参数合法性检查宏：判断存储器类型取值是否合法 */ \
                                ((MEMORY) == FSMC_MemoryType_PSRAM)|| /* 当取值等于 SRAM 或 PSRAM 之一时，参数检查即通过 */ \
                                ((MEMORY) == FSMC_MemoryType_NOR))	// 等于 NOR 闪存时也通过，末尾是宏定义的结束括号

/**
  * @}
  */

/** @defgroup FSMC_Data_Width  【译】常量分组：外部存储器的数据总线宽度
  * @{
  */

#define FSMC_MemoryDataWidth_8b                         ((uint32_t)0x00000000)	// 数据宽度设为 8 位，外部器件只用 8 根数据线传输
#define FSMC_MemoryDataWidth_16b                        ((uint32_t)0x00000010)	// 数据宽度设为 16 位，外部器件使用 16 根数据线传输
#define IS_FSMC_MEMORY_WIDTH(WIDTH) (((WIDTH) == FSMC_MemoryDataWidth_8b) || /* 参数合法性检查宏：判断数据宽度设置是否合法 */ \
                                     ((WIDTH) == FSMC_MemoryDataWidth_16b))	// 等于 8 位或 16 位时检查通过，其他取值会报错

/**
  * @}
  */

/** @defgroup FSMC_Burst_Access_Mode  【译】常量分组：突发访问模式使能或禁止的取值宏
  * @{
  */

#define FSMC_BurstAccessMode_Disable                    ((uint32_t)0x00000000)	// 禁止突发访问，每次总线访问只读写一个数据单元
#define FSMC_BurstAccessMode_Enable                     ((uint32_t)0x00000100)	// 使能突发访问，一次可连续读写多个数据以提高速度
#define IS_FSMC_BURSTMODE(STATE) (((STATE) == FSMC_BurstAccessMode_Disable) || /* 参数合法性检查宏：判断突发模式取值是否合法 */ \
                                  ((STATE) == FSMC_BurstAccessMode_Enable))	// 等于突发禁止或突发使能时检查通过
/**
  * @}
  */
  
/** @defgroup FSMC_AsynchronousWait  【译】常量分组：异步传输时是否检测等待信号
  * @{
  */
#define FSMC_AsynchronousWait_Disable                   ((uint32_t)0x00000000)	// 禁止异步等待功能，不必接外部器件的等待信号
#define FSMC_AsynchronousWait_Enable                    ((uint32_t)0x00008000)	// 使能异步等待功能，慢速器件可拉长访问周期再结束
#define IS_FSMC_ASYNWAIT(STATE) (((STATE) == FSMC_AsynchronousWait_Disable) || /* 参数合法性检查宏：判断异步等待设置是否合法 */ \
                                 ((STATE) == FSMC_AsynchronousWait_Enable))	// 等于异步等待禁止或使能时检查通过

/**
  * @}
  */
  
/** @defgroup FSMC_Wait_Signal_Polarity  【译】常量分组：等待信号的有效电平极性
  * @{
  */

#define FSMC_WaitSignalPolarity_Low                     ((uint32_t)0x00000000)	// 等待信号低电平有效，信号为低时表示器件尚未就绪
#define FSMC_WaitSignalPolarity_High                    ((uint32_t)0x00000200)	// 等待信号高电平有效，信号为高时表示器件尚未就绪
#define IS_FSMC_WAIT_POLARITY(POLARITY) (((POLARITY) == FSMC_WaitSignalPolarity_Low) || /* 参数合法性检查宏：判断等待信号极性是否合法 */ \
                                         ((POLARITY) == FSMC_WaitSignalPolarity_High))	// 等于低电平有效或高电平有效时检查通过

/**
  * @}
  */

/** @defgroup FSMC_Wrap_Mode  【译】常量分组：突发访问时的地址回卷模式
  * @{
  */

#define FSMC_WrapMode_Disable                           ((uint32_t)0x00000000)	// 禁止地址回卷，地址按顺序递增直到本次突发结束
#define FSMC_WrapMode_Enable                            ((uint32_t)0x00000400)	// 使能地址回卷，取指时可循环读取同一缓存行数据
#define IS_FSMC_WRAP_MODE(MODE) (((MODE) == FSMC_WrapMode_Disable) || /* 参数合法性检查宏：判断回卷模式取值是否合法 */ \
                                 ((MODE) == FSMC_WrapMode_Enable))	// 等于回卷禁止或回卷使能时检查通过

/**
  * @}
  */

/** @defgroup FSMC_Wait_Timing  【译】常量分组：等待信号在什么时刻被采样
  * @{
  */

#define FSMC_WaitSignalActive_BeforeWaitState           ((uint32_t)0x00000000)	// 等待信号在等待状态之前一个时钟就生效
#define FSMC_WaitSignalActive_DuringWaitState           ((uint32_t)0x00000800)	// 等待信号在等待状态期间生效，按外部器件手册选择
#define IS_FSMC_WAIT_SIGNAL_ACTIVE(ACTIVE) (((ACTIVE) == FSMC_WaitSignalActive_BeforeWaitState) || /* 参数合法性检查宏：判断等待信号生效时机是否合法 */ \
                                            ((ACTIVE) == FSMC_WaitSignalActive_DuringWaitState))	// 等于之前生效或其中生效两种取值时检查通过

/**
  * @}
  */

/** @defgroup FSMC_Write_Operation  【译】常量分组：是否允许控制器对该存储器体执行写操作
  * @{
  */

#define FSMC_WriteOperation_Disable                     ((uint32_t)0x00000000)	// 写操作使能位清零，禁止向该存储块执行写访问，读访问不受影响
#define FSMC_WriteOperation_Enable                      ((uint32_t)0x00001000)	// 把写操作使能位置1，允许对该存储块写入数据，初始化时通常使能
#define IS_FSMC_WRITE_OPERATION(OPERATION) (((OPERATION) == FSMC_WriteOperation_Disable) || /* 参数合法性检查：判断写操作配置只能是禁止或使能两个取值之一 */ \
                                            ((OPERATION) == FSMC_WriteOperation_Enable))	// 上一条检查宏的续行，完成与使能值的比较，保证传入值合法
                              
/**
  * @}
  */

/** @defgroup FSMC_Wait_Signal  【译】分组说明：FSMC 等待信号使能选项，用于需要外部等待引脚的器件
  * @{
  */

#define FSMC_WaitSignal_Disable                         ((uint32_t)0x00000000)	// 等待信号禁止，不使用外部等待引脚，适合速度确定无需握手的存储器
#define FSMC_WaitSignal_Enable                          ((uint32_t)0x00002000)	// 等待信号使能，插入等待引脚电平检测，慢速器件用它延长访问周期
#define IS_FSMC_WAITE_SIGNAL(SIGNAL) (((SIGNAL) == FSMC_WaitSignal_Disable) || /* 参数检查：等待信号配置只能是禁止或使能两种取值，防止误传 */ \
                                      ((SIGNAL) == FSMC_WaitSignal_Enable))	// 上一条检查宏的续行，完成使能取值比较，把参数限制在允许范围内
/**
  * @}
  */

/** @defgroup FSMC_Extended_Mode  【译】分组说明：FSMC 扩展模式选项，读写可以各用一套独立时序参数
  * @{
  */

#define FSMC_ExtendedMode_Disable                       ((uint32_t)0x00000000)	// 关闭扩展模式，读写共用同一组时序，时序要求相同的器件可省配置
#define FSMC_ExtendedMode_Enable                        ((uint32_t)0x00004000)	// 开启扩展模式，读和写各用一套时序寄存器，适合读写速度不同的器件

#define IS_FSMC_EXTENDED_MODE(MODE) (((MODE) == FSMC_ExtendedMode_Disable) || /* 参数检查：扩展模式只能是关闭或开启，其他取值会被断言拦下 */ \
                                     ((MODE) == FSMC_ExtendedMode_Enable))	// 上一条检查宏的续行，补充开启取值的比较，形成完整的合法性判断

/**
  * @}
  */

/** @defgroup FSMC_Write_Burst  【译】分组说明：FSMC 写突发模式选项，用于支持成组写入的存储器件
  * @{
  */

#define FSMC_WriteBurst_Disable                         ((uint32_t)0x00000000)	// 关闭写突发，每次只写一个数据单元，兼容性最好但写入效率较低
#define FSMC_WriteBurst_Enable                          ((uint32_t)0x00080000)	// 开启写突发，连续地址可成组写入，提高连续写入时的总线效率
#define IS_FSMC_WRITE_BURST(BURST) (((BURST) == FSMC_WriteBurst_Disable) || /* 参数检查：写突发配置只能是关闭或开启，避免写错控制寄存器位 */ \
                                    ((BURST) == FSMC_WriteBurst_Enable))	// 上一条检查宏的续行，完成开启取值的比较，使判断条件完整
/**
  * @}
  */

/** @defgroup FSMC_Address_Setup_Time  【译】分组说明：地址建立时间取值范围检查，单位是时钟周期个数
  * @{
  */

#define IS_FSMC_ADDRESS_SETUP_TIME(TIME) ((TIME) <= 0xF)	// 检查地址建立时间不超过15个周期，该字段只有4位，超限会溢出

/**
  * @}
  */

/** @defgroup FSMC_Address_Hold_Time  【译】分组说明：地址保持时间取值范围，单位是时钟周期个数
  * @{
  */

#define IS_FSMC_ADDRESS_HOLD_TIME(TIME) ((TIME) <= 0xF)	// 检查地址保持时间不超过15个周期，字段位宽4位，最大只能填15

/**
  * @}
  */

/** @defgroup FSMC_Data_Setup_Time  【译】分组说明：数据建立时间取值范围，单位是时钟周期个数
  * @{
  */

#define IS_FSMC_DATASETUP_TIME(TIME) (((TIME) > 0) && ((TIME) <= 0xFF))	// 检查数据建立时间在1到255之间，字段8位，不能填0否则时序非法

/**
  * @}
  */

/** @defgroup FSMC_Bus_Turn_around_Duration  【译】分组说明：总线周转时间取值范围，用于读写方向切换时的等待
  * @{
  */

#define IS_FSMC_TURNAROUND_TIME(TIME) ((TIME) <= 0xF)	// 检查总线周转时间不超过15个周期，字段4位，用于切换总线方向

/**
  * @}
  */

/** @defgroup FSMC_CLK_Division  【译】分组说明：时钟分频系数取值范围，用于同步突发访问的时钟分频
  * @{
  */

#define IS_FSMC_CLK_DIV(DIV) ((DIV) <= 0xF)	// 检查时钟分频系数不超过15，字段4位，数值越大分频比越高

/**
  * @}
  */

/** @defgroup FSMC_Data_Latency  【译】分组说明：同步访问数据延迟周期数取值范围检查
  * @{
  */

#define IS_FSMC_DATA_LATENCY(LATENCY) ((LATENCY) <= 0xF)	// 检查数据延迟不超过15个周期，字段4位，表示读数据前的等待拍数

/**
  * @}
  */

/** @defgroup FSMC_Access_Mode  【译】分组说明：异步访问模式选择，共四种模式，各自对应不同时序结构
  * @{
  */

#define FSMC_AccessMode_A                               ((uint32_t)0x00000000)	// 访问模式A，SRAM 和 PSRAM 常用，读写时序都用同一组参数控制
#define FSMC_AccessMode_B                               ((uint32_t)0x10000000)	// 访问模式B，常用于 NOR 闪存，读写时序各自独立，配置更灵活
#define FSMC_AccessMode_C                               ((uint32_t)0x20000000)	// 访问模式C，用于带异步等待的 NOR 闪存，可插入等待信号
#define FSMC_AccessMode_D                               ((uint32_t)0x30000000)	// 访问模式D，用于带异步等待的 SRAM，支持读写分别配置等待
#define IS_FSMC_ACCESS_MODE(MODE) (((MODE) == FSMC_AccessMode_A) || /* 参数检查：访问模式只能是A、B、C、D 四种之一，防止乱填 */ \
                                   ((MODE) == FSMC_AccessMode_B) || /* 续行：比较是否等于模式B，宏太长时换行便于阅读和维护 */ \
                                   ((MODE) == FSMC_AccessMode_C) || /* 续行：比较是否等于模式C，保证四种合法取值都被接受 */ \
                                   ((MODE) == FSMC_AccessMode_D))	// 续行：比较是否等于模式D，四条比较共同组成合法性检查

/**
  * @}
  */

/**
  * @}
  */
  
/** @defgroup NAND_PCCARD_Controller  【译】分组说明：NAND 闪存与 PC 卡控制器的相关配置参数
  * @{
  */

/** @defgroup FSMC_Wait_feature  【译】分组说明：等待特性选项，用于 NAND 闪存读取时的就绪检测
  * @{
  */

#define FSMC_Waitfeature_Disable                        ((uint32_t)0x00000000)	// 禁止等待特性，控制器不检测就绪引脚，访问节奏完全由软件控制
#define FSMC_Waitfeature_Enable                         ((uint32_t)0x00000002)	// 使能等待特性，用就绪引脚电平控制访问周期，慢速芯片必须开启
#define IS_FSMC_WAIT_FEATURE(FEATURE) (((FEATURE) == FSMC_Waitfeature_Disable) || /* 参数检查：等待特性只能是禁止或使能，保证写入的是合法取值 */ \
                                       ((FEATURE) == FSMC_Waitfeature_Enable))	// 上一条检查宏的续行，完成使能取值比较，非法值会被断言拦截

/**
  * @}
  */


/** @defgroup FSMC_ECC  【译】分组说明：ECC 硬件纠错校验功能开关，用于 NAND 数据校验
  * @{
  */

#define FSMC_ECC_Disable                                ((uint32_t)0x00000000)	// 关闭 ECC 校验，不产生校验码，访问普通 NAND 数据时节省时间
#define FSMC_ECC_Enable                                 ((uint32_t)0x00000040)	// 开启 ECC 校验，硬件自动计算校验码，可检错纠错提高可靠性
#define IS_FSMC_ECC_STATE(STATE) (((STATE) == FSMC_ECC_Disable) || /* 参数检查：ECC 状态只能是关闭或开启，避免误改控制寄存器的位 */ \
                                  ((STATE) == FSMC_ECC_Enable))	// 上一条检查宏的续行，完成开启取值比较，形成完整参数校验

/**
  * @}
  */

/** @defgroup FSMC_ECC_Page_Size  【译】分组说明：ECC 校验页大小选择，需与实际芯片页容量保持一致
  * @{
  */

#define FSMC_ECCPageSize_256Bytes                       ((uint32_t)0x00000000)	// ECC 页大小256字节，适用于页容量为256字节的小容量 NAND 芯片
#define FSMC_ECCPageSize_512Bytes                       ((uint32_t)0x00020000)	// ECC 页大小512字节，适用于页容量为512字节的 NAND 芯片
#define FSMC_ECCPageSize_1024Bytes                      ((uint32_t)0x00040000)	// ECC 页大小1024字节，页容量为1K字节的芯片选此项
#define FSMC_ECCPageSize_2048Bytes                      ((uint32_t)0x00060000)	// ECC 页大小2048字节，页容量为2K字节的芯片选此项
#define FSMC_ECCPageSize_4096Bytes                      ((uint32_t)0x00080000)	// ECC 页大小4096字节，页容量为4K字节的芯片选此项
#define FSMC_ECCPageSize_8192Bytes                      ((uint32_t)0x000A0000)	// ECC 页大小8192字节，页容量为8K字节的芯片选此项
#define IS_FSMC_ECCPAGE_SIZE(SIZE) (((SIZE) == FSMC_ECCPageSize_256Bytes) || /* 参数检查：页大小只能是上述六种取值之一，填错会让校验结果出错 */ \
                                    ((SIZE) == FSMC_ECCPageSize_512Bytes) || /* 续行：比较512字节选项，多行并列使六种合法值一目了然 */ \
                                    ((SIZE) == FSMC_ECCPageSize_1024Bytes) || /* 续行：比较1024字节选项，保证大页芯片的配置也能被接受 */ \
                                    ((SIZE) == FSMC_ECCPageSize_2048Bytes) || /* 续行：比较2048字节选项，页容量越大校验覆盖的数据越多 */ \
                                    ((SIZE) == FSMC_ECCPageSize_4096Bytes) || /* 续行：比较4096字节选项，应按实际芯片手册中的页大小填写 */ \
                                    ((SIZE) == FSMC_ECCPageSize_8192Bytes))	// 续行：比较8192字节选项，最后一条比较结束整个判断条件

/**
  * @}
  */

/** @defgroup FSMC_TCLR_Setup_Time  【译】分组说明：NAND 命令锁存建立时间取值范围检查
  * @{
  */

#define IS_FSMC_TCLR_TIME(TIME) ((TIME) <= 0xFF)	// 检查命令锁存建立时间不超过255个周期，字段8位，按芯片时序填写

/**
  * @}
  */

/** @defgroup FSMC_TAR_Setup_Time  【译】分组说明：NAND 地址锁存建立时间取值范围检查
  * @{
  */

#define IS_FSMC_TAR_TIME(TIME) ((TIME) <= 0xFF)	// 检查地址锁存建立时间不超过255个周期，通常与命令锁存时间接近

/**
  * @}
  */

/** @defgroup FSMC_Setup_Time  【译】分组说明：NAND 数据建立时间取值范围检查
  * @{
  */

#define IS_FSMC_SETUP_TIME(TIME) ((TIME) <= 0xFF)	// 检查数据建立时间不超过255个周期，影响数据保持的可靠性

/**
  * @}
  */

/** @defgroup FSMC_Wait_Setup_Time  【译】分组说明：NAND 等待信号建立时间取值范围检查
  * @{
  */

#define IS_FSMC_WAIT_TIME(TIME) ((TIME) <= 0xFF)	// 检查等待信号建立时间不超过255个周期，决定就绪引脚的采样时机

/**
  * @}
  */

/** @defgroup FSMC_Hold_Setup_Time  【译】分组说明：NAND 数据保持时间取值范围检查
  * @{
  */

#define IS_FSMC_HOLD_TIME(TIME) ((TIME) <= 0xFF)	// 检查保持时间不超过255个周期，字段8位，保证跳变前数据稳定

/**
  * @}
  */

/** @defgroup FSMC_HiZ_Setup_Time  【译】分组说明：高阻态建立时间取值范围检查
  * @{
  */

#define IS_FSMC_HIZ_TIME(TIME) ((TIME) <= 0xFF)	// 检查高阻时间不超过255个周期，字段8位，用于总线释放后的等待

/**
  * @}
  */

/** @defgroup FSMC_Interrupt_sources  【译】分组说明：FSMC 中断源选择，可组合表示多个触发条件
  * @{
  */

#define FSMC_IT_RisingEdge                              ((uint32_t)0x00000008)	// 上升沿中断，等待信号出现上升沿时置位标志并触发中断
#define FSMC_IT_Level                                   ((uint32_t)0x00000010)	// 电平中断，等待信号保持有效电平时触发，适合慢速器件
#define FSMC_IT_FallingEdge                             ((uint32_t)0x00000020)	// 下降沿中断，等待信号出现下降沿时触发，对应就绪状态变化
#define IS_FSMC_IT(IT) ((((IT) & (uint32_t)0xFFFFFFC7) == 0x00000000) && ((IT) != 0x00000000))	// 参数检查：中断源只能取上述几位组合且不能为0，其他位必须清零
#define IS_FSMC_GET_IT(IT) (((IT) == FSMC_IT_RisingEdge) || /* 参数检查：读取中断状态时只能选一个中断源，不能按位组合 */ \
                            ((IT) == FSMC_IT_Level) || /* 续行：比较电平中断选项，单值判断保证查询结果含义明确 */ \
                            ((IT) == FSMC_IT_FallingEdge))	// 续行：比较下降沿中断选项，最后一条比较完成整个判断
/**
  * @}
  */

/** @defgroup FSMC_Flags  【译】分组说明：FSMC 状态标志位定义，用于查询中断与控制状态
  * @{
  */

#define FSMC_FLAG_RisingEdge                            ((uint32_t)0x00000001)	// 上升沿标志，等待信号出现上升沿时由硬件置1，需软件手动清除
#define FSMC_FLAG_Level                                 ((uint32_t)0x00000002)	// 电平标志，等待信号处于有效电平时置1，反映当前引脚电平状态
#define FSMC_FLAG_FallingEdge                           ((uint32_t)0x00000004)	// 下降沿标志，等待信号出现下降沿时置1，常用于检测就绪
#define FSMC_FLAG_FEMPT                                 ((uint32_t)0x00000040)	// FIFO 空标志，表示命令队列已经为空，可继续写入新的命令
#define IS_FSMC_GET_FLAG(FLAG) (((FLAG) == FSMC_FLAG_RisingEdge) || /* 参数检查：查询标志时只能取四种已定义标志之一，避免读错位 */ \
                                ((FLAG) == FSMC_FLAG_Level) || /* 续行：比较电平标志选项，逐个枚举保证不漏掉任何合法值 */ \
                                ((FLAG) == FSMC_FLAG_FallingEdge) || /* 续行：比较下降沿标志选项，与前面的条件用逻辑或连接 */ \
                                ((FLAG) == FSMC_FLAG_FEMPT))	// 续行：比较 FIFO 空标志选项，四条比较共同完成合法性检查

#define IS_FSMC_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0xFFFFFFF8) == 0x00000000) && ((FLAG) != 0x00000000))	// 参数检查：清除标志可一次清多个位，但只允许低三位且不能全为0

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/** @defgroup FSMC_Exported_Macros  【译】分组说明：本头文件对外提供的宏定义区域，此处没有内容
  * @{
  */

/**
  * @}
  */

/** @defgroup FSMC_Exported_Functions  【译】分组说明：本头文件对外提供的函数声明区域，共十九个函数
  * @{
  */

void FSMC_NORSRAMDeInit(uint32_t FSMC_Bank);	// 函数声明：复位指定 NOR 闪存或 SRAM 存储块，参数是块号，无返回值
void FSMC_NANDDeInit(uint32_t FSMC_Bank);	// 函数声明：复位指定 NAND 存储块的控制寄存器，参数为块号
void FSMC_PCCARDDeInit(void);	// 函数声明：复位 PC 卡控制器全部配置，无参数，初始化前先调用
void FSMC_NORSRAMInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct);	// 函数声明：按结构体参数初始化 NOR 闪存或 SRAM 块，块号在结构体内
void FSMC_NANDInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct);	// 函数声明：按结构体参数初始化 NAND 存储块，含时序与 ECC 设置
void FSMC_PCCARDInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct);	// 函数声明：按结构体参数初始化 PC 卡控制器，一般用于早期存储卡
void FSMC_NORSRAMStructInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct);	// 函数声明：把 NOR 闪存初始化结构体各成员填默认值，防止随机值
void FSMC_NANDStructInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct);	// 函数声明：把 NAND 初始化结构体各成员填默认值，便于逐项修改
void FSMC_PCCARDStructInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct);	// 函数声明：把 PC 卡初始化结构体各成员填默认值，再做个性化设置
void FSMC_NORSRAMCmd(uint32_t FSMC_Bank, FunctionalState NewState);	// 函数声明：使能或禁用指定 NOR 存储块，参数为块号与新的开关状态
void FSMC_NANDCmd(uint32_t FSMC_Bank, FunctionalState NewState);	// 函数声明：使能或禁用指定 NAND 存储块，参数为块号与开关状态
void FSMC_PCCARDCmd(FunctionalState NewState);	// 函数声明：使能或禁用 PC 卡控制器，只有一个开关状态参数
void FSMC_NANDECCCmd(uint32_t FSMC_Bank, FunctionalState NewState);	// 函数声明：使能或关闭指定 NAND 块的硬件 ECC 计算功能
uint32_t FSMC_GetECC(uint32_t FSMC_Bank);	// 函数声明：读取指定 NAND 块最近一次 ECC 校验结果，返回32位校验值
void FSMC_ITConfig(uint32_t FSMC_Bank, uint32_t FSMC_IT, FunctionalState NewState);	// 函数声明：配置指定存储块的中断源，参数为块号、中断源和开关状态
FlagStatus FSMC_GetFlagStatus(uint32_t FSMC_Bank, uint32_t FSMC_FLAG);	// 函数声明：查询指定存储块的标志位状态，返回置位或复位
void FSMC_ClearFlag(uint32_t FSMC_Bank, uint32_t FSMC_FLAG);	// 函数声明：清除指定存储块的标志位，参数为块号和要清的标志
ITStatus FSMC_GetITStatus(uint32_t FSMC_Bank, uint32_t FSMC_IT);	// 函数声明：查询指定存储块的中断是否发生，返回中断状态
void FSMC_ClearITPendingBit(uint32_t FSMC_Bank, uint32_t FSMC_IT);	// 函数声明：清除中断挂起位，防止重复进入中断服务函数

#ifdef __cplusplus	// 条件编译：当前按 C++ 编译时，关闭上面的 C 语言名字修饰声明
}
#endif	// 条件编译结束标记，与上面的条件编译开头配对，C 语言下不生效

#endif /*__STM32F10x_FSMC_H */	// 头文件包含保护结束标记，防止同一文件被重复包含导致重定义
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */ 

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾的版权行，表示这里是 ST 官方头文件的最后一行
