#include <stdio.h>
#include <time.h>
#include "user.h"



void print_user_info(const user* us)
{
	printf("\n\n");
	printf("会员卡号:%s\n", us->card_num);
	printf("会员ID:%d\n", us->uid);
	printf("姓名:%s\n", us->name);
	printf("性别:%s\n", us->s ? "女":"男");
	printf("手机号:%s\n",  us->phone);
	printf("会员类型:");
	if(us->ut == cika)
	{
		printf("次卡\n剩余次数:%d\n", us->remain_cnt);
	}
	else if(us->ut == yueka)
	{
		printf("月卡\n");
	}
	else if(us->ut == nianka)
	{
		printf("年卡\n");
	}

	struct tm* dt;

	dt = localtime(&us->expire_time);

	printf("到期时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

	dt = localtime(&us->reg_time);

	printf("注册时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);
}
