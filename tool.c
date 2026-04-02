#define _CRT_SECURE_NO_WARNINGS
#include"tool.h"
#include<time.h>
#include<string.h>

//将time_t类转化为字符串，且格式为“年-月-日 时：分”
void timeToString(time_t t, char* pBuf) {

	struct tm* pTimeInfo;
	pTimeInfo = localtime(&t);//本地时间
	strftime(pBuf, 20, "%Y-%m-%d %H:%M", pTimeInfo);//将结构体中的数组结构化为指定格式，存入pBut中
}