#include <stdio.h> 

struct Student {
    char name[50];
    int age;
    char phoneNumber[12];
};

int main() {
	struct Student sv1={"ngaolon",69,"098765432"};
	
 
 
 
    printf("Ho ten: %s\n", sv1.name);
    printf("Tuoi: %d\n", sv1.age);
    printf("So dien thoai: %s\n", sv1.phoneNumber);

    return 0;
}


