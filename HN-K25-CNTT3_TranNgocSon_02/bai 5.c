#include <stdio.h>
#include <string.h>


struct Student {
    int id;
    char name[50];
    int age;
    char phoneNumber[12];
};


void remove_newline(char *str) {
    if (str == NULL) return;
    str[strcspn(str, "\n")] = '\0';
}


void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void display_students(const struct Student arr[], int count) {
    printf("\n\n======================================================\n");
    printf("                  DANH SACH SINH VIEN                 \n");
    printf("======================================================\n");
    printf("| ID | %-20s | %-4s | %-12s |\n", "TEN", "TUOI", "SO DIEN THOAI");
    printf("------------------------------------------------------\n");
    int i;
    for ( i = 0; i < count; i++) {
        printf("| %-2d | %-20s | %-4d | %-12s |\n", 
               arr[i].id, 
               arr[i].name, 
               arr[i].age, 
               arr[i].phoneNumber);
    }
    printf("======================================================\n");
}

int main() {
   
    struct Student danhSachSinhVien[50];
    const int currentCount = 5; 
    int targetId; 
    int foundIndex = -1; 

   
    struct Student initialData[5] = {
        {1, "Nguyen Van A", 20, "0901234567"},
        {2, "Tran Thi B", 21, "0902345678"},
        {3, "Le Van C", 19, "0903456789"},
        {4, "Pham Thi D", 22, "0904567890"},
        {5, "Hoang Van E", 20, "0905678901"}
    };

 int i;
    for (i = 0; i < currentCount; i++) {
        danhSachSinhVien[i] = initialData[i];
    }
    
    display_students(danhSachSinhVien, currentCount);

    printf("\n--- CHUC NANG CHINH SUA THONG TIN ---\n");
    printf("Nhap ID sinh vien can chinh sua: ");
    
  
    if (scanf("%d", &targetId) != 1) {
        printf("Loi nhap ID. Ket thuc.\n");
        return 1;
    }
    clear_input_buffer(); 

    
    for (i = 0; i < currentCount; i++) {
        if (danhSachSinhVien[i].id == targetId) {
            foundIndex = i; 
            break;
        }
    }

   
    if (foundIndex == -1) {
       
        printf("Khong tim thay sinh vien voi ID %d.\n", targetId);
    } else {
      
        printf("\n=> Da tim thay sinh vien: ID %d, Ten: %s, Tuoi: %d\n", 
               danhSachSinhVien[foundIndex].id, 
               danhSachSinhVien[foundIndex].name, 
               danhSachSinhVien[foundIndex].age);
        
        printf("\n--- CHINH SUA THONG TIN ---\n");

      
        printf("Nhap Ten moi: ");
        fgets(danhSachSinhVien[foundIndex].name, sizeof(danhSachSinhVien[foundIndex].name), stdin);
        remove_newline(danhSachSinhVien[foundIndex].name);

     
        printf("Nhap Tuoi moi: ");
        if (scanf("%d", &danhSachSinhVien[foundIndex].age) != 1) {
             printf("Loi nhap Tuoi. Chi chinh sua Ten.\n");
        }
        clear_input_buffer(); 
        
        printf("\n** Chinh sua thong tin sinh vien ID %d thanh cong! **\n", targetId);
    }
    
   
    display_students(danhSachSinhVien, currentCount);

    return 0;
}

