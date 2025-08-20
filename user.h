#ifndef USER_H
#define USER_H

#include <time.h>

typedef enum
{
	man,
	woman,
	unknow
} sex;


typedef enum
{
	cika,     // 次卡
	yueka,    // 月卡
	nianka    // 年卡

} user_type;


// 声明会员信息结构体类型
typedef struct
{
	unsigned int uid;	// 会员 ID
	char card_num[11];	// 卡号
	char name[31];		// 姓名
	char phone[12];		// 手机号
	sex s;			// 性别
	user_type ut;		// 会员类型
	time_t reg_time;	// 注册时间
	int remain_cnt;		// 次卡剩余次数
	time_t expire_time;	// 到期时间
	int delete_state;	// 删除状态，0 表示未删除，1 表示已删除

} user;


#endif


