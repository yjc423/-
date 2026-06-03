#include<stdio.h>
#include<string.h>
#define N 10
struct goods{
	int ID;
	char name[100];
	char pinpai[100];
	char leibie[100];
	float money;
	int account;

};
void deleteElement(struct goods goods[], int *num, int index) {   //***************************************删除的函数    index是
	   
	// 将后面的元素依次往前移
	for (int i = index; i < *num - 1; i++) {
		goods[i] = goods[i + 1];
	}
	(*num)--;
}

void printfallas2w(struct goods goods[], int num) {    //***************************************打印全部信息
	printf("******************\n");//表头
		for(int i=0;i<num;i++){
			printf("|  序号  |  编号  |  名称  |  品牌  |  类别  |  单价  |  库存  |");
		printf("|  %d  |  %d  |  %s  |  %s  |  %s  |  %f  |  %d  |\n",
			i+1,
			goods[i].ID,
			goods[i].name,
			goods[i].pinpai,
			goods[i].leibie,
			goods[i].money,
			goods[i].account);
		}
}
void writeItemsToFile(struct goods items[], int num, FILE* fp) {  //********************  把新增商品存入文件中
	rewind(fp); // 回到文件开头，准备写入
	for (int i = 0; i < num; i++) {
		fprintf(fp, "%d,%s,%s,%s,%.2f,%d\n",
			items[i].ID,
			items[i].name,
			items[i].pinpai,
			items[i].leibie,
			items[i].money,
			items[i].account);
	}
	fflush(fp);  // 刷新文件流，确保数据写入
	printf("商品信息已成功保存到文件中。\n");
}

void readandtake(struct goods goods[],int *num) //*************************从文件中读取
{
	FILE* fp;
	fp = fopen("text.txt", "r");
	if (fp == NULL) {
		printf("无法打开文件\n");
		return ;
	}
	//从文件中录入
	*num = 0;

	while (*num < N && fscanf(fp, "%d,%49[^,],%d,%49[^,],%f,%d\n",
		&goods[*num].ID,   //指向id的指针，方便后续的调用与修改          我之前用了一个和结构体数组一一对应的指针数组，但数组的内存不太好改，换用一个指向序号的指针
		goods[*num].name,
		goods[*num].pinpai,  
		goods[*num].leibie,
		&goods[*num].money,
		&goods[*num].account) == 6) {
		//利用简单的线性搜索算法 
		int exists = 0;
		for (int i = 0; i < *num; i++) {
			if (goods[i].ID == goods[*num].ID) {
				exists = 1; // 找到重复编号
				break;
			}
		}
		//查找是否有重复的商品编号，并排除错误 
		if (exists) {
			printf("商品序号 %d 已存在，跳过此商品。\n", goods[*num].ID);
			continue; // 跳过当前商品
		}
		(*num)++;
	}
	fclose(fp);
}




int main()
{
	
	struct goods goods[N];
	int num = 0;
	
	/*选择操作*/
	printf("1.录入商品信息\n2.总览\n3.查询\n4.增加\n5.删除\n6.修改\n7.按类别统计数量\n8.按单价排序\n9.总值\n10.退出");
	int choice;
	FILE* fp=NULL;
	
	
	
		//1录入   
		//                                           
	
/*		for (int i = 0; i < N; i++) {
			int a100;
			scanf("%d%s%s%s%f%d", &goods[i].ID, &goods[i].name, &goods[i].pinpai, &goods[i].leibie, &goods[i].money, &goods[i].account);
			a100 = goods[i].ID;
			for (int j = 0; j < i; j++) {
				if (goods[j].ID = a100) {
					printf("商品序号%d已存在,跳过此商品\n", a100);
					//删除此重复数据
				}
			}
		}
	*/


		
	do {
		printf("请选择操作：");
		scanf("%d", &choice);

		switch (choice)
		{
		case'1':
			readandtake(goods, &num); // 读取商品信息
			break;
		case'2': {
			//2浏览全局
			printfallas2w(goods, num); // 显示商品信息
			break;
		}



		case'3':
		{//3查询
			printf("********请输入查询方式*********\n1.商品编号\n2.商品名称\n3.品牌\n4.类别\n输入1~4\n");

			int a;
			scanf("%d", &a);
			switch (a) {
			case'1'://编号
			{
				int b;
				scanf("%d", &b);
				for (int i = 0; i < N; i++) {
					if (goods[i].ID == b) {
						printf("编号：%d\n", goods[i].ID);
						printf("名称：%s\n", goods[i].name);
						printf("品牌：%s\n", goods[i].pinpai);
						printf("类别：%s\n", goods[i].leibie);
						printf("单价：%f\n", goods[i].money);
						printf("库存：%d\n", goods[i].account);
						printf("************************\n");
					}
				}
				break;
			}
			case'2'://名称
			{
				char name1[100];
				printf("plesae input name:\n");
				fgets(name1, 100, stdin);//stdin为标准输入
				for (int i = 0; i < N; i++) {
					if (strcmp(goods[i].name, name1)==0) {//我也不知道字符串数组可不可以这么相等strcmp(goods[i].name == name1)
						printf("编号：%d\n", goods[i].ID);
						printf("名称：%s\n", goods[i].name);
						printf("品牌：%s\n", goods[i].pinpai);
						printf("类别：%s\n", goods[i].leibie);
						printf("单价：%f\n", goods[i].money);
						printf("库存：%d\n", goods[i].account);
						printf("************************\n");
					}
				}
				break;
			}
			case'3'://品牌
			{
				char name2[100];
				printf("plesae input pinpai:\n");
				fgets(name2, 100, stdin);//stdin为标准输入
				for (int i = 0; i < N; i++) {
					if (strcmp(goods[i].name, name2)==0) {//我也不知道字符串数组可不可以这么相等
						printf("编号：%d\n", goods[i].ID);
						printf("名称：%s\n", goods[i].name);
						printf("品牌：%s\n", goods[i].pinpai);
						printf("类别：%s\n", goods[i].leibie);
						printf("单价：%f\n", goods[i].money);
						printf("库存：%d\n", goods[i].account);
						printf("************************\n");
					}
				}
				break;
			}

			case'4'://类别
			{
				char name3[100];
				printf("plesae input 类别:\n");
				fgets(name3, 100, stdin);//stdin为标准输入
				for (int i = 0; i < N; i++) {
					if (strcmp(goods[i].name, name3)==0) {//我也不知道字符串数组可不可以这么相等
						printf("编号：%d\n", goods[i].ID);
						printf("名称：%s\n", goods[i].name);
						printf("品牌：%s\n", goods[i].pinpai);
						printf("类别：%s\n", goods[i].leibie);
						printf("单价：%f\n", goods[i].money);
						printf("库存：%d\n", goods[i].account);
						printf("************************\n");
					}
				}
				break;
			}

			default: { printf("ERROR\n"); break; }
			}
			break;
		}

		case'4':

		/* {//4增加
			struct goods newgoods;

			int exists;  //标记 

			do {
				exists = 0;
				printf("请输入商品编号：");
				scanf("%d", &newgoods.ID);  //读入结构体newTtem中的成员变量id的地址 

				// 查重 ，错误处理 
				for (int i = 0; i < N; i++) {
					if (goods[i].ID == newgoods.ID) {
						exists = 1;
						printf("编号已存在，请重新输入。\n");
						break;
					}
				}
			} while (exists); // 直到输入有效的编号

			printf("请输入新增加商品信息\n");
			printf("请输入编号：\n");
			scanf("%d", &newgoods.ID);

			printf("请输入名称：\n");
			fgets(newgoods.name, 100, stdin);//stdin为标准输入//-***********************************************

			printf("请输入品牌：\n");
			fgets(newgoods.pinpai, 100, stdin);

			printf("请输入类别：\n");
			fgets(newgoods.leibie, 100, stdin);

			printf("请输入单价：\n");
			scanf("%f", &newgoods.money);

			printf("请输入库存：\n");
			scanf("%d", &newgoods.account);

			goods[*num] = newgoods;//******************************************如何处理num指针****************************************
			(*num)++;                    //？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？？

			writeItemsToFile(goods,*num,fp);                  //此处需把新增加的商品也存入

			break;
		}
		*/

		case'5':
		{//删除

			int size = 5;
			printf("请选择删除方法\n1.输入编号\n2.输入名称\n请输入（1or2):\n");
			int a1;
			scanf("%d", &a1);
			switch (a1)
			{
			case'1': {
				int num2, i, yanzhen;
				scanf("%d", &num2);
				for (i = 0; i < N; i++) {
					if (goods[i].ID == num2) {
						printf("编号：%d\n名称：%s\n品牌：%s\n类别：%s\n单价：%f\n库存：%d\n", goods[i].ID, goods[i].name, goods[i].pinpai, goods[i].leibie, goods[i].money, goods[i].account);
						printf("**************************************************\n");
						yanzhen = goods[i].ID;
						break;
					}
				}printf("是否确认删除?(Y/N)\n");
				char choice;
				//	int size = 5;
				scanf("%s", &choice);
				switch (choice) {

				case'Y': {
					deleteElement(goods, &num, i);
					for (int j = 0; j < size; j++) {
						if (goods[i].ID == yanzhen) { printf("删除失败\n"); }
					}
					printf("删除成功\n");
					break;
				}
				case'N': {
					//然后呢？怎么返回？
					break;
				}
				default: { printf("ERROR\n"); break; }
				}
			}

			case'2': {
				char name[100];
				int g[5], j = 0;
				printf("plesae input name:\n");
				fgets(name, 100, stdin);//stdin为标准输入
				for (int i = 0; i < N; i++) {
					if (strcmp(goods[i].name, name)==0) {//我也不知道字符串数组可不可以这么相等
						printf("编号：%d\n名称：%s\n品牌：%s\n类别：%s\n单价：%f\n库存：%d\n", goods[i].ID, goods[i].name, goods[i].pinpai, goods[i].leibie, goods[i].money, goods[i].account);
						printf("**************************************************\n");
						g[j] = i; j++;
					}
				}
				printf("是否确认删除?(Y/N)\n");
				char choice1;
				scanf("%s", &choice1);
				switch (choice1) {                                              //循环用于删除同名的商品
				case'Y': {
					for (j = 0; j < 5; j++) {
						int size = 5;
						deleteElement(goods, &num, g[j]);
					}
					printf("删除成功\n");
					break;
				}
				case'N': {
					//So?咋返回
						break;
				}

				default: {
					printf("ERROR\n");
					break;
				}
				}

			}

			default: {
				printf("ERROR\n");
				break;
			}
			}

			break;
		}

		case'6':
		{//6修改
			printf("请输入要修改的商品编号：\n");

			int num3, i;
			scanf("%d", &num3);
			for (i = 0; i < N; i++) {
				if (goods[i].ID == num3)
					printf("编号：%d\n名称：%s\n品牌：%s\n类别：%s\n单价：%f\n库存：%d\n", goods[i].ID, goods[i].name, goods[i].pinpai, goods[i].leibie, goods[i].money, goods[i].account);
				printf("***************************\n");
				break;
			}
			printf("选择要修改什么：\n1名称\n2品牌\n3类别\n4单价\n5库存\n");
			int choice;
			scanf("%d", &choice);
			switch (choice)
			{
			case'1': {
				printf("请输入新的名称：\n");
				fgets(goods[i].name, 100, stdin);//stdin为标准输入//
				break;
			}
			case'2': {
				printf("请输入新的品牌：\n");
				fgets(goods[i].pinpai, 100, stdin);//stdin为标准输入//
				break;
			}
			case'3': {
				printf("请输入新的类别：\n");
				fgets(goods[i].leibie, 100, stdin);//stdin为标准输入//
				break;
			}
			case'4': {
				printf("请输入新的单价：\n");
				scanf("%f", &goods[i].money);
				break;
			}
			case'5': {
				printf("请输入新的库存：\n");
				scanf("%d", &goods[i].account);
				break;
			}


			default: {
				printf("ERROR\n");
				break;
			}
			}
		
			break;
		}

		case'7': {
			//按类别统计商品数量
			printf("请选择类别：\n1.笔\n2.本子\n3.颜料\n4.其他\n请输入：\n");
			int choice2;
			int num1;
			scanf("%d", &choice2);
			switch (choice2) {

			case'1':
				num1 = 0;
				for (int i = 0; i < 5; i++) {
					if (strcmp(goods[i].leibie, "笔") == 0) {
						num1++;
					}
				}
				printf("商品类别'笔'有%d种商品\n", num1);
				break;

			case'2':
				num1 = 0;
				for (int i = 0; i < 5; i++) {
					if (strcmp(goods[i].leibie, "本") == 0) {
						num1++;
					}
				}
				printf("商品类别'本'有%d种商品\n", num1);
				break;

			case'3':
				num1 = 0;
				for (int i = 0; i < 5; i++) {
					if (strcmp(goods[i].leibie, "颜料") == 0) {
						num1++;
					}
				}
				printf("商品类别'颜料'有%d种商品\n", num1);
				break;

			case'4':
				num1 = 0;
				for (int i = 0; i < 5; i++) {
					if (strcmp(goods[i].pinpai, "其它") == 0) {
						num1++;
					}
				}
				printf("商品类别'其他'有%d种商品\n", num1);
				break;


			default:printf("ERROR\n");
				break;
			}

			break;
		}


		case'8':
		{//按单价排序
			struct goods tmp;
			int i;
			int j;
			for (i = 0; i < 5; i++) {
				for (j = i + 1; j < 5; j++) {
					if (goods[i].money > goods[j].money) {
						tmp = goods[i];
						goods[i] = goods[j];
						goods[j] = tmp;
					}
					if (goods[i].money == goods[j].money) {
						if (goods[i].ID > goods[j].ID) {
							tmp = goods[i];
							goods[i] = goods[j];
							goods[j] = tmp;
						}
					}

				}

			}

			for (int i = 0; i < 5; i++) {
				//输出单个商品信息
				printf("**************************\n");
				printf("编号：%d\n名称:%s\n品牌:%s\n类别:%s\n单价:%f\n库存:%d\n", goods[i].ID, goods[i].name, goods[i].pinpai, goods[i].leibie, goods[i].money, goods[i].account);
				printf("**************************\n");
			}

			break;
		}




		case'9':
		{	//计算总值
			float sum = 0;
			for (int i = 0; i < N; i++) {
				sum = sum + (goods[i].money) * (goods[i].account);
			}
			printf("商品总价值为：%f", sum);

			break;
		}

		case'10':
		{
			break;
			//退出
		}
		default: {
			printf("ERROR\n");
			break;
		}

		}
	}while (choice != 10);
			return 0;
}
