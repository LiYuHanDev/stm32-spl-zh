/**  【译】文件头多行注释的起始标记，用斜杠加两个星号表示，编译器会整段忽略
  ******************************************************************************  【译】分隔用的装饰横线，只为排版好看，编译时不起任何作用
  * @file    stm32f10x_rtc.h  【译】声明文件名是实时时钟 RTC 的头文件，方便文档工具自动生成说明
  * @author  MCD Application Team  【译】标明作者是 ST 公司的 MCD 应用团队，说明代码由芯片厂商提供
  * @version V3.5.0  【译】标明库的版本号是 V3.5.0，本工程用的就是这一版标准库
  * @date    11-March-2011  【译】标明发布日期为 2011 年 3 月 11 日，属于较老的固件库版本
  * @brief   This file contains all the functions prototypes for the RTC firmware  【译】函数简介：本文件收录实时时钟 RTC 固件库全部函数的原型声明
  *          library.  【译】接上一行，说明这些函数原型都集中在本文档里，供用户程序调用
  ******************************************************************************  【译】分隔装饰线，只是把注释框画得整齐，不参与编译
  * @attention  【译】注意事项段落开始，提醒读者留意版权与免责条款
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS  【译】以下是 ST 公司的版权与免责声明（法律条款，与本工程无关，可跳过）
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************  【译】分隔装饰线，标记版权声明这一段的结束
  */	// 文件头注释到此结束，星号加斜杠是多行注释的收尾符号

/* Define to prevent recursive inclusion -------------------------------------*/	// 注释说明下面几行是防止头文件被重复包含的包含守卫
#ifndef __STM32F10x_RTC_H	// 如果这个宏还没被定义，说明头文件是第一次被包含进来
#define __STM32F10x_RTC_H	// 定义包含守卫宏，以后再包含时条件不成立，会直接跳过内容

#ifdef __cplusplus	// 如果是 C++ 编译器在编译，就按 C++ 的链接规则处理下面内容
 extern "C" {	// 用 C 语言的方式声明外部函数，使 C++ 程序也能正确调用
#endif	// 结束上面的 C++ 判断，纯 C 编译时看不到这里的代码

/* Includes ------------------------------------------------------------------*/	// 包含头文件段落，本文件要用到的类型都来自下面这个总头文件
#include "stm32f10x.h"	// 包含芯片总头文件，里面定义了寄存器地址和基本数据类型

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】文档分组开始，把本文件归入标准外设驱动这个大类
  * @{  【译】花括号标记该分组开始，只是给文档工具看的记号
  */	// 上面这段分组说明结束，星号加斜杠收尾

/** @addtogroup RTC  【译】文档子分组，本文件内容都属于实时时钟 RTC 模块
  * @{  【译】标记 RTC 分组的开始，同样只是文档记号，不影响编译
  */	// 注释结束标记，星号加斜杠表示这段说明写完

/** @defgroup RTC_Exported_Types  【译】导出类型分组开始，本版本 RTC 没有自定义结构体，所以是空的
  * @{  【译】花括号表示类型分组开始，仅供文档工具识别
  */	// 注释收尾，星号加斜杠结束这段分组说明

/**  【译】空的分组说明，用来给上面的导出类型分组补上结束标记
  * @}  【译】花括号表示导出类型分组到此结束
  */	// 注释收尾，星号加斜杠结束这段空说明

/** @defgroup RTC_Exported_Constants  【译】导出常量分组开始，下面列出中断位和标志位的位掩码
  * @{  【译】标记常量分组的开始，只是文档记号
  */	// 结束这段分组说明，星号加斜杠收尾

/** @defgroup RTC_interrupts_define  【译】中断定义子分组，定义 RTC 三个中断源对应的使能位
  * @{  【译】花括号表示该子分组开始，供文档工具识别
  */	// 本段注释结束标记，不参与任何编译

#define RTC_IT_OW            ((uint16_t)0x0004)  /*!< Overflow interrupt */	// 溢出中断位，值为 0x0004，对应中断使能寄存器的第三位
#define RTC_IT_ALR           ((uint16_t)0x0002)  /*!< Alarm interrupt */	// 闹钟中断位，计数值等于闹钟值时触发，值为 0x0002
#define RTC_IT_SEC           ((uint16_t)0x0001)  /*!< Second interrupt */	// 秒中断位，每过一秒触发一次，值为 0x0001，是最低位
#define IS_RTC_IT(IT) ((((IT) & (uint16_t)0xFFF8) == 0x00) && ((IT) != 0x00))	// 参数检查宏，高位必须清零且不能全零，防止传入非法中断位
#define IS_RTC_GET_IT(IT) (((IT) == RTC_IT_OW) || ((IT) == RTC_IT_ALR) || /* 判断传入的中断位是不是下面三个之一，合法才允许继续 */ \
                           ((IT) == RTC_IT_SEC))	// 接上一行，第三个可选值是秒中断位，凑齐三种合法取值
/**  【译】下面一段空注释，给中断定义分组做收尾
  * @}  【译】花括号表示中断定义子分组到此结束，收尾
  */	// 注释收尾标记，星号加斜杠表示到此为止

/** @defgroup RTC_interrupts_flags  【译】标志位子分组，列出状态寄存器里可以查询的事件标志
  * @{  【译】标志位子分组开始的文档记号，供文档工具识别
  */	// 这段注释到此为止，星号加斜杠收尾

#define RTC_FLAG_RTOFF       ((uint16_t)0x0020)  /*!< RTC Operation OFF flag */	// 操作完成标志，值为 0x0020，表示上一次写操作已经完成
#define RTC_FLAG_RSF         ((uint16_t)0x0008)  /*!< Registers Synchronized flag */	// 寄存器同步标志，值为 0x0008，表示寄存器已与时钟同步
#define RTC_FLAG_OW          ((uint16_t)0x0004)  /*!< Overflow flag */	// 溢出标志，值为 0x0004，表示计数器发生过溢出
#define RTC_FLAG_ALR         ((uint16_t)0x0002)  /*!< Alarm flag */	// 闹钟标志，值为 0x0002，表示计数已经到闹钟值
#define RTC_FLAG_SEC         ((uint16_t)0x0001)  /*!< Second flag */	// 秒标志，值为 0x0001，表示时间又走过了一秒
#define IS_RTC_CLEAR_FLAG(FLAG) ((((FLAG) & (uint16_t)0xFFF0) == 0x00) && ((FLAG) != 0x00))	// 清除标志的参数检查，高位须为零且不能传入全零
#define IS_RTC_GET_FLAG(FLAG) (((FLAG) == RTC_FLAG_RTOFF) || ((FLAG) == RTC_FLAG_RSF) || /* 读取标志的参数检查，取值只能是下面列出的五个之一 */ \
                               ((FLAG) == RTC_FLAG_OW) || ((FLAG) == RTC_FLAG_ALR) || /* 接着列出溢出与闹钟两个标志，都是合法查询对象 */ \
                               ((FLAG) == RTC_FLAG_SEC))	// 最后一个是秒标志，条件判断到此处收尾
#define IS_RTC_PRESCALER(PRESCALER) ((PRESCALER) <= 0xFFFFF)	// 预分频参数检查，最大值是二十位全一，即 0xFFFFF

/**  【译】常量分组收尾说明的开始，下面用花括号收口
  * @}  【译】花括号表示导出常量分组到此结束
  */	// 注释收尾，星号加斜杠结束这段说明

/**  【译】再收一层，结束 RTC 子分组，回到驱动大类
  * @}  【译】花括号标记实时时钟模块分组到此结束
  */	// 注释收尾标记，星号加斜杠结束这段说明

/** @defgroup RTC_Exported_Macros  【译】导出宏分组，本版本 RTC 没有额外宏，所以是空的
  * @{  【译】标记宏分组开始，同样只是文档记号
  */	// 宏分组的说明到此结束，用星号加斜杠收尾

/**  【译】空的分组说明，用来给导出宏分组补上结束标记
  * @}  【译】花括号表示导出宏分组到此结束，收口
  */	// 这段注释结尾，用星号加斜杠收尾标记

/** @defgroup RTC_Exported_Functions  【译】导出函数分组开始，下面是 RTC 库对外提供的全部函数
  * @{  【译】标记函数分组开始，供文档工具生成函数目录
  */	// 函数分组的说明到此结束，星号加斜杠收尾

void RTC_ITConfig(uint16_t RTC_IT, FunctionalState NewState);	// 配置 RTC 中断，RTC_IT 选中断源，NewState 选择开启或关闭
void RTC_EnterConfigMode(void);	// 进入配置模式，改计数器和预分频前必须先调用，否则改动无效
void RTC_ExitConfigMode(void);	// 退出配置模式，改完寄存器后调用，让 RTC 恢复正常计时
uint32_t  RTC_GetCounter(void);	// 读取计数器当前值，返回从起点到现在的秒数，三十二位无符号
void RTC_SetCounter(uint32_t CounterValue);	// 设置计数器值，CounterValue 是要写入的秒数，决定当前时间
void RTC_SetPrescaler(uint32_t PrescalerValue);	// 设置预分频值，PrescalerValue 取时钟频率减一，决定一秒长度
void RTC_SetAlarm(uint32_t AlarmValue);	// 设置闹钟值，AlarmValue 是触发闹钟的计数值，到点产生中断
uint32_t  RTC_GetDivider(void);	// 读取预分频余数，返回分频计数余量，可用来提高时间精度
void RTC_WaitForLastTask(void);	// 等待上次写操作完成，每次改寄存器后调用，避免写得太快出错
void RTC_WaitForSynchro(void);	// 等待寄存器同步完成，上电或复位后调用，保证读到的值有效
FlagStatus RTC_GetFlagStatus(uint16_t RTC_FLAG);	// 查询标志状态，RTC_FLAG 选要查的标志，返回置位或复位
void RTC_ClearFlag(uint16_t RTC_FLAG);	// 清除指定标志，RTC_FLAG 选要清的标志，通常在中断处理里调用
ITStatus RTC_GetITStatus(uint16_t RTC_IT);	// 查询中断挂起状态，RTC_IT 选中断源，与标志查询略有不同
void RTC_ClearITPendingBit(uint16_t RTC_IT);	// 清除中断挂起位，RTC_IT 选中断源，防止中断被反复进入

#ifdef __cplusplus	// 再次判断是否为 C++ 编译，准备结束前面的外部链接声明
}
#endif	// 结束 C++ 判断，纯 C 编译时夹在中间的内容被跳过

#endif /* __STM32F10x_RTC_H */	// 包含守卫结束，与开头条件配对，防止头文件被重复包含
/**  【译】开始写驱动大类分组的收尾说明，下面用花括号收口
  * @}  【译】花括号表示标准外设驱动这个大类到此结束
  */	// 注释收尾标记，用星号加斜杠结束这段说明

/**  【译】补一段说明，给 RTC 模块分组做最后的收尾
  * @}  【译】花括号标记实时时钟模块的分组结束
  */	// 这段注释结束，同样用星号加斜杠收尾

/**  【译】最后一段收尾说明，写的是文件末尾的分组标记
  * @}  【译】花括号收掉最外层的标准外设驱动分组
  */	// 最外层注释到此结束，星号加斜杠收尾

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾的版权与结束标记，星号加斜杠表示文件到此为止
