#include "stm32f10x.h"	

int16_t Encoder_count;

void Encoder_Init1(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	//stm32的标准库函数，用于打开APB1/APB2总线所连接外设的时钟
	//括号前者是宏定义，代表寄存器写入值，ENABLE也是宏代表1，表示写入
	//此段代码说明打开GPIOB和AFIO的时钟
	//GPIOB和AFIO所连接的外设是APB1 or 2？（数据手册查找）
	//APBx外设时钟使能寄存器
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode =  GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	//使用结构体是为了：代码美观（不用结构体参数长度数量多）和维护方便（若改变传入自变量的数量，接口处不用再更改）
	//1.定义结构变量。什么不直接使用TypeDef？缺乏复用特性，可能存在不同外设进行同一配置。
	//所以有结构变量这么一个概念。
	//2.GPIO引脚io模式、GPIO引脚结构（数据手册）
	//3.4.选择要配置的pin和最高翻转速度
	//将结构体指针传入Init函数完成配置。
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource0);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);
	//1.2.选择外部中断引脚先选择端口，在选择端口（A or B）下具体pin编号
	//写入外部中断寄存器（1-4（AFIO_EXTICR2））这几个全部等效，只是对应不同通道范围
	//这段实际是AFIO的作用
	
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line1|EXTI_Line0;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStructure);
	//1.同样使用结构体，2.告诉结构体所传函数该配置参数是配给哪两个线
	//（其实当确定pin时，EXTI使用线也确定，没有自动读取该到下方结构体功能，要自己再写一次）
	//Line0-15对应对应端口下不同编号的io口
	//3.使能中断线
	//4.设置模式模式为中断模式
	//（还可以是事件模式（不是去执行函数，而是开启外设如触发定时器或者启动ADC））
	//5.操作写入对应触发选择寄存器（这里选择下降，EXTI_FTSR（下降沿出发选择触发寄存器））
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	//选择中断优先级第二组模式分析信息（内核手册查找中断组信息）
	//（第二组是2位抢占优先级、2位响应优先级）
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	//依然结构体
	//1.选择配置EXTI0中断通道下方信息将用于设置中断相关寄存器
	//（interrupt set-enable register、priority registers...）
	//2.通道使能
	//3.抢占优先级（数值越低越优先）
	//4.响应优先级
	
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	//另一个通道（通道1）
}

int16_t Encoder_Get(void)//Encoder_count不能供直接使用（不能设置成全局变量吗？），要通过函数传参
{
	return Encoder_count;
}
//设置成全局变量会容易导致意外篡改，且若应用的其他头文件对应的
//.c中包含该头文件会导致重复定义错误若只是写 int a（这是定义不是声明！）
//写exter a即可。声明可以重复，但是定义只能有一次。

void EXTI0_IRQHandler(void)//固定的0通道中断程序函数名
{
	if(EXTI_GetITStatus(EXTI_Line0) == SET)
	{
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0)
		{
			Encoder_count --;
		}
		EXTI_ClearITPendingBit(EXTI_Line0);
	}
}

void EXTI1_IRQHandler(void)//通道1
{
	if(EXTI_GetITStatus(EXTI_Line1) == SET)
	{
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0) == 0)
		{
			Encoder_count ++;
		}
		EXTI_ClearITPendingBit(EXTI_Line1);
	}
}
