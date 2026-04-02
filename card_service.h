#pragma once
#ifndef CARD_SEVICE_H
#define CARD_SEVICE_H
#include"model.h"

extern IpCardNode cardList;

int initCardList();
void realeaseCardList();
int addCard(Card card);
Card* queryCard(const char* pName);//精确查询
Card* queryCards(const char* pName,int* pIndex);//模糊查询
#endif