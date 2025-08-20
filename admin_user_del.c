#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hong.h"
#include "user.h"
#include "print_user_info.h"


void user_del()
{
	char num[50];
	user us;

	printf("请输入要注销的会员的卡号/会员ID/手机号：");
	scanf("%s", num);
	getchar();

	FILE* fp = fopen(USER_INFO_FILE, "r+");

	while(fread(&us, sizeof(us), 1, fp) == 1)
	{
		if(strcmp(num, us.card_num) == 0 || strcmp(num, us.phone) == 0 || atol(num) == us.uid)
		{
			break;
		}
	}

	if(feof(fp))
	{
		printf("\n不存在此会员，注销失败！\n");
	}
	else
	{
		char select;

		printf("\n要注销的会员信息如下：\n");
		print_user_info(&us);
		
		printf("\n是否确定要注销此会员(Y/N):");
		
		select = getchar();

		if(select == 'Y' || select == 'y')
		{
			us.delete_state = 1;
			
			fseek(fp, -sizeof(us), SEEK_CUR);

			fwrite(&us, sizeof(us), 1, fp);

			printf("\n会员已注销！\n");
		}
	}

	fclose(fp);
}
