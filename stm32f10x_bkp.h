/**  【译】文件头部注释开始，用于说明本文件的用途与版本信息
  ******************************************************************************
  * @file    stm32f10x_bkp.h  【译】文件声明：本文件名为 stm32f10x_bkp.h，是 BKP 备份寄存器驱动的头文件
  * @author  MCD Application Team  【译】作者声明：本文件由 ST 公司的 MCD 应用团队编写维护
  * @version V3.5.0  【译】版本声明：本文件属于标准外设库 V3.5.0 版本
  * @date    11-March-2011  【译】日期声明：本版本文件的发布日期是 2011 年 3 月 11 日
  * @brief   This file contains all the functions prototypes for the BKP firmware  【译】内容简介：本文件包含 BKP 备份寄存器固件库的全部函数声明
  *          library.  【译】承接上一行，说明这些函数原型都写在本头文件里供用户调用
  ******************************************************************************
  * @attention  【译】注意事项：下面强调使用本固件库时必须了解的重要提示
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
  */	// 文件头部注释结束，下面开始真正的代码内容

/* Define to prevent recursive inclusion -------------------------------------*/	// 本行说明：下面用宏定义防止本头文件被重复包含
#ifndef __STM32F10x_BKP_H	// 条件编译判断：若尚未定义该宏，才继续编译下面内容，避免重复包含
#define __STM32F10x_BKP_H	// 定义上述宏作为包含标记，第二次包含时条件不成立即被跳过

#ifdef __cplusplus	// 判断当前编译器是否为 C 语言加加，若是则按 C 语言方式链接
 extern "C" {	// 告诉编译器以下函数按 C 语言规则命名，防止链接时名字被改写
#endif	// 结束上面的编译环境判断，这段只对 C 语言加加 环境有效

/* Includes ------------------------------------------------------------------*/	// 包含区：下面引入本驱动所依赖的其他头文件
#include "stm32f10x.h"	// 包含芯片总头文件，取得寄存器地址、数据类型和参数合法性检查宏

/** @addtogroup STM32F10x_StdPeriph_Driver  【译】分组开始：以下内容属于标准外设驱动库这一大分组
  * @{  【译】该分组的花括号标记，与文件末尾第 192 行的结束标记配对
  */	// 分组说明注释到此结束，后面接着写 BKP 模块内容

/** @addtogroup BKP  【译】分组开始：以下是 BKP 备份寄存器驱动模块的全部内容
  * @{  【译】展开 BKP 分组的开始标记，方便文档工具生成目录
  */	// 模块分支的说明注释到此结束，下面介绍类型分组

/** @defgroup BKP_Exported_Types  【译】子分组开始：本驱动对外提供的类型定义都放在这里
  * @{  【译】展开类型子分组的标记，目前下面没有实际类型定义
  */	// 类型分组的说明注释到此结束，下面进入常量分组

/**  【译】开始一个空注释块，说明本驱动没有需要导出的自定义类型
  * @}  【译】结束类型子分组的标记，表示此处不再列出类型
  */	// 空注释块结束，与前面的开始注释对应

/** @defgroup BKP_Exported_Constants  【译】子分组开始：本驱动对外提供的常量与宏定义都在这里
  * @{  【译】展开常量子分组的开始标记，方便文档工具归类
  */	// 常量分组的说明注释到此结束，下面开始取值定义

/** @defgroup Tamper_Pin_active_level  【译】子分组开始：入侵检测引脚有效电平的取值定义
  * @{  【译】展开该取值子分组的开始标记，供文档工具识别
  */	// 有效电平分组说明到此结束，下面给出两个电平宏

#define BKP_TamperPinLevel_High           ((uint16_t)0x0000)	// 定义入侵检测引脚高电平有效，对应控制寄存器该位取零，供配置函数使用
#define BKP_TamperPinLevel_Low            ((uint16_t)0x0001)	// 定义入侵检测引脚低电平有效，对应控制寄存器该位取一，供配置函数使用
#define IS_BKP_TAMPER_PIN_LEVEL(LEVEL) (((LEVEL) == BKP_TamperPinLevel_High) || /* 参数检查宏：判断传入的有效电平只能是高电平或低电平两种 */ \
                                        ((LEVEL) == BKP_TamperPinLevel_Low))	// 校验逻辑的第二行，用逻辑或把两种合法取值并列判断
/**  【译】以下三行是有效电平这个子分组的注释收尾
  * @}  【译】结束有效电平取值子分组的标记，回到常量分组
  */	// 注释块到此结束，回到外层的常量分组继续介绍

/** @defgroup RTC_output_source_to_output_on_the_Tamper_pin  【译】子分组开始：RTC 输出信号送到入侵检测引脚上的来源选择
  * @{  【译】展开该来源选择子分组的开始标记，方便文档归类
  */	// 输出源分组说明到此结束，下面列出四个来源宏

#define BKP_RTCOutputSource_None          ((uint16_t)0x0000)	// 定义不向入侵检测引脚输出任何信号，保持该引脚原有功能
#define BKP_RTCOutputSource_CalibClock    ((uint16_t)0x0080)	// 选择输出 RTC 校准时钟，即六十四分频后的时钟脉冲
#define BKP_RTCOutputSource_Alarm         ((uint16_t)0x0100)	// 选择输出 RTC 闹钟信号，闹钟事件发生时引脚产生脉冲
#define BKP_RTCOutputSource_Second        ((uint16_t)0x0300)	// 选择输出 RTC 秒脉冲，每过一秒引脚翻转一次，可用于校时
#define IS_BKP_RTC_OUTPUT_SOURCE(SOURCE) (((SOURCE) == BKP_RTCOutputSource_None) || /* 参数检查宏：判断输出来源是否属于上面四种合法取值之一 */ \
                                          ((SOURCE) == BKP_RTCOutputSource_CalibClock) || /* 校验的第二行，列出校准时钟与闹钟这两种合法取值 */ \
                                          ((SOURCE) == BKP_RTCOutputSource_Alarm) || /* 校验的第三行，列出秒脉冲这一种合法取值 */ \
                                          ((SOURCE) == BKP_RTCOutputSource_Second))	// 校验的最后一行，补上右括号收尾整个判断表达式
/**  【译】以下三行是输出来源子分组的注释收尾
  * @}  【译】结束 RTC 输出来源子分组的标记，回到常量分组
  */	// 该注释块结束，回到常量分组的外层继续说明

/** @defgroup Data_Backup_Register  【译】子分组开始：BKP 备份数据寄存器的编号定义
  * @{  【译】展开备份寄存器子分组的开始标记，供文档工具识别
  */	// 寄存器分组说明到此结束，下面开始四十二个寄存器编号

#define BKP_DR1                           ((uint16_t)0x0004)	// 定义备份寄存器 1 的地址偏移为四字节，基地址加四即得它的实际地址
#define BKP_DR2                           ((uint16_t)0x0008)	// 定义备份寄存器 2 的地址偏移为八字节，编号越大偏移越大
#define BKP_DR3                           ((uint16_t)0x000C)	// 定义备份寄存器 3 的地址偏移为十二字节，供写入函数选择寄存器
#define BKP_DR4                           ((uint16_t)0x0010)	// 定义备份寄存器 4 的地址偏移为十六字节，每个寄存器占两个字节
#define BKP_DR5                           ((uint16_t)0x0014)	// 定义备份寄存器 5 的地址偏移为二十字节，掉电后数据靠备用电池保持
#define BKP_DR6                           ((uint16_t)0x0018)	// 定义备份寄存器 6 的地址偏移为二十四字节，常用于保存标志或计数值
#define BKP_DR7                           ((uint16_t)0x001C)	// 定义备份寄存器 7 的地址偏移为二十八字节，用户可自由存放少量数据
#define BKP_DR8                           ((uint16_t)0x0020)	// 定义备份寄存器 8 的地址偏移为三十二字节，读写前要先打开备份时钟
#define BKP_DR9                           ((uint16_t)0x0024)	// 定义备份寄存器 9 的地址偏移为三十六字节，每个数据宽度为十六位
#define BKP_DR10                          ((uint16_t)0x0028)	// 定义备份寄存器 10 的地址偏移为四十字节，小容量芯片通常只到这一个
#define BKP_DR11                          ((uint16_t)0x0040)	// 定义备份寄存器 11 的地址偏移为六十四字节，注意此处偏移有跳跃
#define BKP_DR12                          ((uint16_t)0x0044)	// 定义备份寄存器 12 的地址偏移为六十八字节，与上一个相差四字节
#define BKP_DR13                          ((uint16_t)0x0048)	// 定义备份寄存器 13 的偏移为七十二字节，大容量芯片才有这个寄存器
#define BKP_DR14                          ((uint16_t)0x004C)	// 定义备份寄存器 14 的偏移为七十六字节，需确认芯片型号是否支持
#define BKP_DR15                          ((uint16_t)0x0050)	// 定义备份寄存器 15 的偏移为八十字节，可用作多字节数据的存储区
#define BKP_DR16                          ((uint16_t)0x0054)	// 定义备份寄存器 16 的偏移为八十四字节，属于大容量产品的扩展部分
#define BKP_DR17                          ((uint16_t)0x0058)	// 定义备份寄存器 17 的偏移为八十八字节，读写在电源控制模块中完成
#define BKP_DR18                          ((uint16_t)0x005C)	// 定义备份寄存器 18 的偏移为九十二字节，写前要先允许访问备份域
#define BKP_DR19                          ((uint16_t)0x0060)	// 定义备份寄存器 19 的偏移为九十六字节，数据写入后立即生效
#define BKP_DR20                          ((uint16_t)0x0064)	// 定义备份寄存器 20 的偏移为一百字节，可保存掉电前需要记住的参数
#define BKP_DR21                          ((uint16_t)0x0068)	// 定义备份寄存器 21 的偏移为一百零四字节，使用前检查容量是否足够
#define BKP_DR22                          ((uint16_t)0x006C)	// 定义备份寄存器 22 的偏移为一百零八字节，常用来做多页数据轮换
#define BKP_DR23                          ((uint16_t)0x0070)	// 定义备份寄存器 23 的偏移为一百一十二字节，写操作需打开备份写使能
#define BKP_DR24                          ((uint16_t)0x0074)	// 定义备份寄存器 24 的偏移为一百一十六字节，读操作不受写保护限制
#define BKP_DR25                          ((uint16_t)0x0078)	// 定义备份寄存器 25 的偏移为一百二十字节，互联型产品也支持它
#define BKP_DR26                          ((uint16_t)0x007C)	// 定义备份寄存器 26 的偏移为一百二十四字节，编号继续递增
#define BKP_DR27                          ((uint16_t)0x0080)	// 定义备份寄存器 27 的偏移为一百二十八字节，用于保存较长的用户数据
#define BKP_DR28                          ((uint16_t)0x0084)	// 定义备份寄存器 28 的偏移为一百三十二字节，读出的值为十六位无符号数
#define BKP_DR29                          ((uint16_t)0x0088)	// 定义备份寄存器 29 的偏移为一百三十六字节，写入函数会做参数检查
#define BKP_DR30                          ((uint16_t)0x008C)	// 定义备份寄存器 30 的偏移为一百四十字节，可作为掉电记录的时间戳
#define BKP_DR31                          ((uint16_t)0x0090)	// 定义备份寄存器 31 的偏移为一百四十四字节，小容量芯片没有这么多
#define BKP_DR32                          ((uint16_t)0x0094)	// 定义备份寄存器 32 的偏移为一百四十八字节，使用时要对照芯片数据手册
#define BKP_DR33                          ((uint16_t)0x0098)	// 定义备份寄存器 33 的偏移为一百五十二字节，注意不要超出实际寄存器范围
#define BKP_DR34                          ((uint16_t)0x009C)	// 定义备份寄存器 34 的偏移为一百五十六字节，适合存放少量配置参数
#define BKP_DR35                          ((uint16_t)0x00A0)	// 定义备份寄存器 35 的偏移为一百六十字节，越界访问会被参数检查拦下
#define BKP_DR36                          ((uint16_t)0x00A4)	// 定义备份寄存器 36 的偏移为一百六十四字节，只有大容量型号才具备
#define BKP_DR37                          ((uint16_t)0x00A8)	// 定义备份寄存器 37 的偏移为一百六十八字节，写满后建议读回验证
#define BKP_DR38                          ((uint16_t)0x00AC)	// 定义备份寄存器 38 的偏移为一百七十二字节，可用作版本信息的标记
#define BKP_DR39                          ((uint16_t)0x00B0)	// 定义备份寄存器 39 的偏移为一百七十六字节，配合秒计数实现长时间计时
#define BKP_DR40                          ((uint16_t)0x00B4)	// 定义备份寄存器 40 的偏移为一百八十字节，属于最后几个备份单元
#define BKP_DR41                          ((uint16_t)0x00B8)	// 定义备份寄存器 41 的偏移为一百八十四字节，数据靠纽扣电池保持
#define BKP_DR42                          ((uint16_t)0x00BC)	// 定义备份寄存器 42 的偏移为一百八十八字节，是数量最多型号的最后一个

#define IS_BKP_DR(DR) (((DR) == BKP_DR1)  || ((DR) == BKP_DR2)  || ((DR) == BKP_DR3)  || /* 参数检查宏开始，判断传入的寄存器编号是否为四十二个合法值之一 */ \
                       ((DR) == BKP_DR4)  || ((DR) == BKP_DR5)  || ((DR) == BKP_DR6)  || /* 校验的第二行，列出寄存器四到六这三个合法编号 */ \
                       ((DR) == BKP_DR7)  || ((DR) == BKP_DR8)  || ((DR) == BKP_DR9)  || /* 校验的第三行，列出寄存器七到九这三个合法编号 */ \
                       ((DR) == BKP_DR10) || ((DR) == BKP_DR11) || ((DR) == BKP_DR12) || /* 校验的第四行，列出寄存器十到十二这三个合法编号 */ \
                       ((DR) == BKP_DR13) || ((DR) == BKP_DR14) || ((DR) == BKP_DR15) || /* 校验的第五行，列出寄存器十三到十五这三个合法编号 */ \
                       ((DR) == BKP_DR16) || ((DR) == BKP_DR17) || ((DR) == BKP_DR18) || /* 校验的第六行，列出寄存器十六到十八这三个合法编号 */ \
                       ((DR) == BKP_DR19) || ((DR) == BKP_DR20) || ((DR) == BKP_DR21) || /* 校验的第七行，列出寄存器十九到二十一这三个合法编号 */ \
                       ((DR) == BKP_DR22) || ((DR) == BKP_DR23) || ((DR) == BKP_DR24) || /* 校验的第八行，列出寄存器二十二到二十四这三个合法编号 */ \
                       ((DR) == BKP_DR25) || ((DR) == BKP_DR26) || ((DR) == BKP_DR27) || /* 校验的第九行，列出寄存器二十五到二十七这三个合法编号 */ \
                       ((DR) == BKP_DR28) || ((DR) == BKP_DR29) || ((DR) == BKP_DR30) || /* 校验的第十行，列出寄存器二十八到三十这三个合法编号 */ \
                       ((DR) == BKP_DR31) || ((DR) == BKP_DR32) || ((DR) == BKP_DR33) || /* 校验的第十一行，列出寄存器三十一到三十三这三个合法编号 */ \
                       ((DR) == BKP_DR34) || ((DR) == BKP_DR35) || ((DR) == BKP_DR36) || /* 校验的第十二行，列出寄存器三十四到三十六这三个合法编号 */ \
                       ((DR) == BKP_DR37) || ((DR) == BKP_DR38) || ((DR) == BKP_DR39) || /* 校验的第十三行，列出寄存器三十七到三十九这三个合法编号 */ \
                       ((DR) == BKP_DR40) || ((DR) == BKP_DR41) || ((DR) == BKP_DR42))	// 校验的最后一行，列出寄存器四十到四十二并补齐右括号

#define IS_BKP_CALIBRATION_VALUE(VALUE) ((VALUE) <= 0x7F)	// 校验 RTC 校准值：取值范围为零到一百二十七，超出即为非法参数
/**  【译】以下三行是常量分组的收尾注释，不参与编译
  * @}  【译】结束数据备份寄存器子分组的标记，回到常量分组
  */	// 注释块到此结束，回到常量分组的上一层

/**  【译】常量分组的收尾注释开始，不参与实际编译
  * @}  【译】结束常量分组的标记，说明常量定义到此结束
  */	// 该注释块结束，与上面的收尾说明对应

/** @defgroup BKP_Exported_Macros  【译】子分组开始：本驱动对外提供的宏定义说明
  * @{  【译】展开宏定义子分组的开始标记，方便文档归类
  */	// 宏定义子分组的开头注释到此结束，下面不再有宏

/**  【译】空注释块开始，本驱动没有提供额外的宏
  * @}  【译】结束宏定义子分组的标记，表示宏部分已介绍完
  */	// 注释块结束，宏定义子分组到此介绍完毕

/** @defgroup BKP_Exported_Functions  【译】子分组开始：本驱动对外提供的函数声明都放在这里
  * @{  【译】展开函数子分组开始标记，方便文档工具归类
  */	// 函数子分组的开头注释到此结束，下面开始逐个声明函数

void BKP_DeInit(void);	// 函数声明：把 BKP 备份寄存器相关配置恢复为复位后的默认状态，无参数
void BKP_TamperPinLevelConfig(uint16_t BKP_TamperPinLevel);	// 函数声明：设置入侵检测引脚的有效电平，参数取高电平或低电平两个宏
void BKP_TamperPinCmd(FunctionalState NewState);	// 函数声明：打开或关闭入侵检测功能，参数取使能或失能两个枚举值
void BKP_ITConfig(FunctionalState NewState);	// 函数声明：打开或关闭入侵检测中断，使能后触发时进入中断服务函数
void BKP_RTCOutputConfig(uint16_t BKP_RTCOutputSource);	// 函数声明：选择送往入侵检测引脚的 RTC 输出信号来源，参数为来源宏之一
void BKP_SetRTCCalibrationValue(uint8_t CalibrationValue);	// 函数声明：写入 RTC 校准值，参数取值范围零到一百二十七，用于微调走时精度
void BKP_WriteBackupRegister(uint16_t BKP_DR, uint16_t Data);	// 函数声明：向指定备份寄存器写入十六位数据，参数为寄存器编号和待写数据
uint16_t BKP_ReadBackupRegister(uint16_t BKP_DR);	// 函数声明：读取指定备份寄存器中的十六位数据，参数为编号，返回读到的值
FlagStatus BKP_GetFlagStatus(void);	// 函数声明：查询入侵检测标志是否置位，返回置位或复位状态，无参数
void BKP_ClearFlag(void);	// 函数声明：清除入侵检测标志，避免下一次检测被旧标志影响
ITStatus BKP_GetITStatus(void);	// 函数声明：查询入侵检测中断是否发生，返回中断状态供中断服务函数判断
void BKP_ClearITPendingBit(void);	// 函数声明：清除入侵检测中断挂起位，处理完中断后必须调用

#ifdef __cplusplus	// 再次判断是否为 C 语言加加 编译环境，若是则结束链接声明
}	// 结束外部的 C 语言链接块，与前面的开始大括号配对
#endif	// 结束上面的编译环境判断条件，代码恢复正常编译

#endif /* __STM32F10x_BKP_H */	// 结束最外层的包含判断，与文件开头的条件编译指令配对
/**  【译】开始本文件结尾处的分组收尾注释，不参与编译
  * @}  【译】结束函数子分组的标记，表示函数声明部分已列完
  */	// 函数子分组的收尾注释到此结束，不参与编译

/**  【译】开始一段用于结束 BKP 模块分组的说明注释
  * @}  【译】结束 BKP 模块分组的标记，表示整个驱动模块介绍完毕
  */	// 模块分组的收尾注释到此结束，代码部分已全部列出

/**  【译】开始结束整个外设驱动库分组的注释
  * @}  【译】结束标准外设驱动库这个大分组的标记
  */	// 大分组注释结束，本文件主体内容到此结束

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/	// 文件结尾标记，说明本头文件内容到此全部结束
