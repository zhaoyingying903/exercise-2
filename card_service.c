#define _CRT_SECURE_NO_WARNINGS
#include "card_service.h" // 包含头文件
#include "model.h"

#include<string.h>
#include<stdlib.h>
#include"golbal.h"



Card aCard[50];//存放已存入的卡
int nCount = 0;//以存入的卡数量

 IpCardNode cardList = NULL;//定义全局卡链表

 


 int initCardList() {
	 IpCardNode head = (IpCardNode)malloc(sizeof(CardNode));
	 if (head != NULL) {
		 head->next = NULL;
		 cardList = head;
		 return TRUE;
	 }//头结点分配成功，将定义卡信息的链表指向头节点
	 return FALSE;
 }
int addCard(Card card) {
	IpCardNode cur = NULL;

	if (cardList == NULL) {
		initCardList();
	}
	//将数据保存到结点中
	cur = (IpCardNode)malloc(sizeof(CardNode));
	if (cur != NULL) {
		cur->data = card;
		cur->next = NULL;
		//遍历找到最后一个节点
		IpCardNode p = cardList;
		while (p->next != NULL) {
			p = p->next;
		}
		p->next = cur;
		return TRUE;
	}
	return FALSE;
}



void realeaseCardList() {
	if (cardList == NULL) return;

	IpCardNode cur = cardList;
	while (cur != NULL) {
		IpCardNode temp = cur;
		cur = cur->next;
		free(temp);
	}
	cardList = NULL;
	
}

	//精确查询
Card* queryCard(const char* pName) {
	IpCardNode cur = NULL;
	if(cardList != NULL) {
		cur = cardList->next;
		while (cur != NULL) {
			if (strcmp(cur->data.aName, pName) == 0) {
				return &cur->data;

			}
			cur = cur->next;
		}
	}

	return NULL;
}
// 模糊查询：包含子串即可

Card* queryCards(const char* pName,int* pIndex) {
	if (pIndex == NULL) return NULL;

	*pIndex = 0;
	Card* pCard = NULL;
	IpCardNode cur = cardList->next;
	if (cardList == NULL) return NULL;
		while (cur != NULL) {
			if (strstr(cur->data.aName, pName) != 0) {
				
				Card* temp = (Card*)realloc(pCard, ((*pIndex) + 1) * sizeof(Card));
				if (temp != NULL)
				{
					
					pCard = temp;
				    pCard[*pIndex] = cur->data;
					(*pIndex)++;
				}
			}
			cur = cur->next;
		}
		
		return pCard;
}