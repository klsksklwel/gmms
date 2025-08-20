#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "user.h"
#include "hong.h"
#include "print_user_info.h"
#include "press_any_key.h"


void user_set()
{
	user us;
	char num[12];

	while(1)
	{
		printf("\n请输入您想修改的会员ID|卡号|手机号");
		scanf("%s", num);
		getchar();

		FILE* fp = fopen(USER_INFO_FILE, "rb");

		while(fread(&us, sizeof(us), 1, fp))
		{
			if(strcmp(us.card_num, num) == 0 || strcmp(us.phone, num) == 0 || atol(num) == us.uid)
				break;
		}

		if(feof(fp))
		{
			printf("\n该用户不存在\n");
		}
		else
		{
			fseek(fp, -sizeof(us), SEEK_CUR);

			printf("\n您要修改的会员信息如下\n");
			print_user_info(&us);
			if(us.delete_state)
				printf("该用户已注销\n");

			while(1)
			{
				int op;

				printf("请输入您想修改的选项\n");
				printf("1-卡号,2-姓名,3-手机号\n4-类型,5-次数,6-状态");

				if(scanf("%d", &op) != 1)
				{
					while(getchar() != '\n');
				}
				switch(op)
				{
					case 1:
						{
							printf("请输入新卡号:");
							scanf("%d", &us.uid);
						}
						break;
					case 2:
						{
							char tmp[31];
							printf("请输入新姓名");
							scanf("%s", tmp);
							strcpy(us.name ,tmp);
						}
						break;
					case 3:
						{
							char tmp[12];
							printf("请输入新手机号");
							scanf("%s", tmp);
							strcpy(us.phone, tmp);
						}
						break;
					case 4:
						{
							printf("请输入新类型\n0-次卡,1-月卡,2-年卡");
							scanf("%d", (int*)&us.ut);
						}
						break;
					case 5:
						{
							printf("请输入新次数");
							scanf("%d", &us.remain_cnt);
						}
						break;
					case 6:
						{
							printf("请输入新状态\n0-未注销,1-已注销");
							scanf("%d", &us.delete_state);
						}
						break;
					default:
						{
							printf("输入错误\n");
						}
						break;

				}

				printf("修改后信息如下\n");
				print_user_info(&us);

				printf("\n");

				getchar();

				printf("您想继续修改吗(Y/N)");
				char c;
				scanf("%c", &c);
				if(c != 'y' || c != 'Y')
				{
					fwrite(&us, sizeof(us), 1, fp);
					fclose(fp);

					printf("\n修改信息已保存\n");

					break;
				}
			}
		}

		printf("您要继续修改吗(Y/N)");
		char c;
		scanf("%c", &c);
		if(c != 'y' || c != 'Y')
			break;

	 }

	press_any_key();
}
