#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user.h"
#include "hong.h"
#include "print_user_info.h"


int user_find()
{
	FILE* fp = fopen(USER_INFO_FILE, "r+");
	if(fp == NULL)
	{
		fprintf(stderr, "查询时文件读取失败");
		return 1;
	}

	user us;

	short s = 0;
	while(fread(&us, sizeof(us), 1, fp) == 1)
	{
		printf("\n");
		print_user_info(&us);

		if(us.delete_state)
			printf("==此会员已注销==\n");

		s++;
	}
	printf("当前系统内存在以上会员信息，共计%hd位\n", s);

	char num[50];

	printf("请输入要查询的会员的卡号/会员ID/手机号：");
	scanf("%s", num);
	getchar();

	fseek(fp, 0, SEEK_SET);

	while(fread(&us, sizeof(us), 1, fp) == 1)
	{
		if(strcmp(num, us.card_num) == 0 || strcmp(num, us.phone) == 0 || atol(num) == us.uid)
		{
			break;
		}
	}

	if(feof(fp))
	{
		printf("\n不存在此会员！\n");
	}
	else
	{
		printf("\n要查询的会员信息如下：\n");
		print_user_info(&us);
	}

	fclose(fp);

	return 0;
}
