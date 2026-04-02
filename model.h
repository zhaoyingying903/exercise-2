#pragma once
#ifndef MODEL_H
#define MODEL_H
#include<time.h>

typedef struct Card
{
	char aName[10];//卡号
	char aPwd[8];//密码

	int nStutas;//卡状态
	float fAmount;//累计使用
	int nUseCount;//使用次数
	float fBalance;//余额
	int  nDel;//删除标记
	float fTotaluse;//累计金额

	time_t tStart;//开卡时间
	time_t tEnd;//结束时间
	time_t tLastuse;//最后使用时间

}Card;

typedef struct CardNode
{
	Card data;
	struct CardNode* next;
}CardNode,*IpCardNode;

#endif