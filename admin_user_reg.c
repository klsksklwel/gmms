#include <stdio.h>
#include <string.h>
#include "hong.h"
#include "user.h"
#include "press_any_key.h"


static unsigned int get_new_uid(void)
{
	user us;
	unsigned int uid;

	FILE* fp = fopen(USER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		return USER_ID_BASE;
	}

	fseek(fp, -sizeof(us), SEEK_END);
	
	if(fread(&us, sizeof(us), 1, fp) == 1)
	{
		uid = us.uid + 1;
	}
	else
	{
		uid = USER_ID_BASE;
	}

	fclose(fp);

	return uid;
}


void user_reg()
{
	user us;

	printf("请按照提示进行操作\n\n");
	printf("请刷卡:");
	scanf("%s", us.card_num);

	printf("请输入姓名:");
	scanf("%s", us.name);

	char p1[12];
ph:	printf("请输入手机号:");
	scanf("%s", us.phone);
	printf("请再次输入手机号");
	scanf("%s", p1);
	if(strcmp(us.phone, p1) != 0)
	{
		printf("两次输入手机号不一致\n");
		goto ph;
	}

	printf("请选择性别(0-男,1-女):");
	scanf("%d", (int*)&us.s);

	printf("请选择会员类型(0-次卡,1-月卡,2-年卡):");
	scanf("%d", (int*)&us.ut);
	
	if(us.ut == cika)
	{
		printf("请输入此卡充值次数:");
		scanf("%d", &us.remain_cnt);
	}

	us.reg_time = time(NULL);

	if(us.ut == cika)
	{
		us.expire_time = us.reg_time + 60 * 60 * 24 * 15;
	}
	else if(us.ut == yueka)
	{
		us.expire_time = us.reg_time + 60 * 60 * 24 * 30;
	}
	else if(us.ut == nianka)
	{
		us.expire_time = us.reg_time + 60 * 60 * 24 * 30 * 12;
	}

	us.delete_state = 0;

	FILE* fp = fopen(USER_INFO_FILE, "a");
	
	if(fp == NULL)
		printf("注册失败,用户文件未找到");

	// 自动获取一个会员ID
	us.uid = get_new_uid();

	fwrite(&us, sizeof(us), 1, fp);

	printf("\n\n注册成功\n\n");

	fclose(fp);

	getchar();
	press_any_key();
}
