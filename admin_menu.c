#include <stdio.h>
#include <stdlib.h>
#include "show.h"
#include "admin_user_reg.h"
#include "admin_user_del.h"
#include "admin_user_find.h"
#include "admin_user_set.h"

static void menu();


void admin_menu()
{
	int op;

	menu();

	while(1)
	{
		printf("\n\n清屏请按6\n");
		printf(":>");

		if(scanf("%d", &op) != 1)
		{
			while(getchar() != '\n');
			op = -1;
		}

		switch(op)
		{
			case 0:
				{
					show();
				}
				break;
			case 1:
				{
					user_reg();
					//不能实现自动跳回初始页面
					//show();
				}
				break;
			case 2:
				{
					user_del();
				}
				break;
			case 3:
				{
					user_find();
				}
				break;
			case 4:
				{
					user_set();
				}
			case 6:
				{
					system("clear");

					menu();
				}
				break;
			default:
				{
					printf("输入错误，请重新输入！\n");
				}
		}

		system("");
	}

	return;
}


static void menu()
{
	printf("\n\n管理员后台\n");
	printf("菜单选项\n");
	printf("1.会员注册\n");
	printf("2.会员注销\n");
	printf("3.会员查询\n");
	printf("4.会员信息修改\n");
	printf("0.退出系统\n\n");
}
