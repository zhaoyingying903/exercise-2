#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"menu.h"
#include"golbal.h"

#include"model.h"
#include<time.h>
#include"tool.h"

#include"card_service.h"

void outputmenu() {
	printf("--------菜单---------\n");
	printf("1.添加卡\n");
	printf("2.查询卡\n");
	printf("3.上机\n");
	printf("4.下机\n");
	printf("5.充值\n");
	printf("6.退费\n");
	printf("7.查询统计\n");
	printf("8.注销卡\n");
	printf("0.退出\n");
	printf("请选择菜单序号（0-8）：");
}
void add() {
	Card card;//结构体
	char aName[32] = { 0 };
	char aPwd[20] = { 0 };

	printf("----------添加卡----------\n");
	printf("请输入卡号(长度为1-10）：");
	scanf("%s", aName);
	while (getchar() != '\n');//清除输入流缓存

	printf("请输入密码（长度为1-8）：");
	scanf("%s", aPwd);
	while (getchar() != '\n');//清理输入输出流
	printf("请输入开卡金额<RHB>：");

	scanf("%f", &card.fBalance);


	int nNameSize = getSize(aName);
	int nPwdSize = getSize(aPwd);//计算名字和密码的长度，确保符合规定
	if (nNameSize > 10 || nPwdSize > 8) {
		printf("卡号或密码超过规定值！！");
		return ;
	}

	strcpy(card.aPwd, aPwd);
	strcpy(card.aName, aName);//将合法数据写入结构体

	card.fTotaluse = card.fBalance;//累计金额等于余额
	card.nUseCount = 0;//使用次数为0
	card.nStutas = 0;//卡状态（0为未上机，1为上机）
	card.nDel = 0;//0为未删除

	card.tStart = card.tEnd = card.tLastuse = time(NULL);

	int ret = addCard(card);
	if (ret == 0) {
		printf("未添加成功");
		return;
	}

	printf("添加的卡信息如下：\n");
	printf("卡号\t密码\t卡状态\t余额\n");
	printf("%s\t%s\t%d\t%.1f\n", card.aName, card.aPwd, card.nStutas, card.fBalance);
}
int getSize(const char* pInfo) {


	int nSize = 0;
	while (*(pInfo + nSize) != '\0') {
		nSize++;
	}
	return nSize;
}

void exitApp()
{
	realeaseCardList();

}

void query() {
	char aName[10] = { 0 };
	char aTime[20] = { 0 };
	Card* pCard = NULL;
	int nIndex = 0;
	int i = 0;
	int queryType = 0;//查找类型（精确查询，模糊查询）

	printf("----------查询卡----------\n");
	printf("请选择查询类型：\n");
	printf("1. 精确查询（完全匹配）\n");
	printf("2. 模糊查询（包含关键字）\n");
	printf("请输入选择（1/2）：");

	while (scanf("%d", &queryType) != 1 || (queryType != 1 && queryType != 2))//输入的是整数且为1或2
	{
		printf("输入错误，请选择1或2：");
		while (getchar() != '\n'); // 清空错误输入
	}
	while (getchar() != '\n'); // 清空输入缓冲区

	printf("请输入查询关键词：");
	scanf("%s", aName);
	while (getchar() != '\n'); // 清空缓冲区

	// 精确查询
	if (queryType == 1) {
		Card* pCard = queryCard(aName);
		if (pCard == NULL) {
			printf("未找到【%s】对应的卡片！\n", aName);
			return;
		}
		// 格式化时间
		timeToString(pCard->tLastuse, aTime);
		// 展示结果
		printf("----------精确查询结果----------\n");
		printf("姓名\t状态\t余额\t累计使用\t使用次数\t最后使用时间\n");
		printf("%s\t%d\t%.1f\t%.1f\t\t%d\t\t%s\n", pCard->aName, pCard->nStutas, pCard->fBalance, pCard->fTotaluse, pCard->nUseCount, aTime);
	}
	// 模糊查询
	else if (queryType == 2) {
		Card* matchCards = queryCards(aName, &nIndex);
		if (matchCards == NULL || nIndex == 0) {
			printf("δ????????\n");
			return;
		}
		// 展示所有匹配结果
		printf("----------模糊查询结果----------\n");
		printf("姓名\t状态\t余额\t累计使用\t使用次数\t最后使用时间\n");
		for (int i = 0; i < nIndex; i++) {
			timeToString(matchCards[i].tLastuse, aTime);
			printf("%s\t%d\t%.1f\t%.1f\t\t%d\t\t%s\n",
				matchCards[i].aName, matchCards[i].nStutas,
				matchCards[i].fBalance, matchCards[i].fTotaluse,
				matchCards[i].nUseCount, aTime);
		}
		free(matchCards);
	}
}
