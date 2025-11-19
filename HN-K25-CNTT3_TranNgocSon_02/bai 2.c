#include <stdio.h>
#include <string.h>
struct Student{
	char name[50];
	int age;
	char phoneNumber[12];
};
int main(){
	struct Student sv1;
	printf("nhap ho va ten:");
	scanf("%d", &sv1.age);
    getchar();
	printf("nhap tuoi:");
	scanf("%d",&sv1.age);
	getchar();
	
	printf("nhap so dien thoai:");
	scanf("%d", &sv1.phoneNumber);
    getchar();
	
	printf("ten:%s\n",sv1.name);
	printf("tuoi:%d\n",sv1.age);
	printf("so dien thoai:%s\n",sv1.phoneNumber);
}
