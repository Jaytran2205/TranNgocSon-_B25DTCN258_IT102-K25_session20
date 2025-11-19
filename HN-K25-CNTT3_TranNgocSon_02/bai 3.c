#include <stdio.h>
struct Student{
	char name[50];
	int age;
	char phoneNumber[12];
};
int main(){
	struct Student sv1={"Nguyen van a",18,"098765432"};
	struct Student sv2={"Tran thi b",36,"0965483121"};
	struct Student sv3={"le thi c",29,"02847165433"};
	struct Student sv4={"le thi d",30,"02847165433"};
	struct Student sv5={"le thi e",31,"02847165433"};
	printf("ten:%s\n",sv1.name);
	printf("tuoi:%d",sv1.age);
	printf("so dien thoai:%s\n",sv1.phoneNumber);
	printf("ten:%s\n",sv2.name);
	printf("tuoi:%d\n",sv2.age);
	printf("so dien thoai:%s\n",sv2.phoneNumber);
	printf("ten:%s\n",sv3.name);
	printf("tuoi:%d\n",sv3.age);
	printf("so dien thoai:%s\n",sv3.phoneNumber);
	printf("ten:%s\n",sv4.name);
	printf("tuoi:%d\n",sv4.age);
	printf("so dien thoai:%s\n",sv4.phoneNumber);
	printf("ten:%s\n",sv5.name);
	printf("tuoi:%d\n",sv5.age);
	printf("so dien thoai:%s\n",sv5.phoneNumber);
	
}

