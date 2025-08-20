#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hong.h"
#include "user.h"
#include "press_any_key.h"
#include "admin_menu.h"
#include "print_user_info.h"


void show(void)
{
    char card_num[11];
	user us;

    system("clear");
    system("stty -echo");

    printf("\n会员请刷卡\n");
    scanf("%s", card_num);
	getchar();

    system("clear");
    system("stty echo");


	FILE* fp = fopen(USER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		fprintf(stderr, "用户文件打开失败，请联系工作人员\n");
		return;
	}

	if(strcmp(card_num, "admin") == 0)
	{
		admin_menu();
	}
	else
	{	// 循环读取用户信息 读完文件跳出
		while(fread(&us, sizeof(us), 1, fp) == 1)
		{// 卡号匹配跳出
			if(strcmp(us.card_num, card_num) == 0)
				break;
		}
		// 读完文件未找到
		if(feof(fp))
		{
			printf("用户未注册，请联系工作人员注册\n");
		}
		// 找到用户
		else
		{	//是否删除
			if(us.delete_state)
			{
				printf("用户已注销，重新注册请联系工作人员\n");
			}
			else
			{
				printf("您的信息如下\n");
				print_user_info(&us);
			}
		}
	}
	fclose(fp);

	press_any_key();
}
