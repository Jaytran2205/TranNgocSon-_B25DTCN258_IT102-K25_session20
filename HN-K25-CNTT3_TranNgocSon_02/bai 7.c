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
    printf("\n\n========================================================\n");
    printf("                  DANH SACH SINH VIEN (%d)               \n", count);
    printf("========================================================\n");
    printf("| ID | %-20s | %-4s | %-12s |\n", "TEN", "TUOI", "SO DIEN THOAI");
    printf("--------------------------------------------------------\n");
    if (count == 0) {
        printf("|                        KHONG CO SINH VIEN NAO                        |\n");
        printf("--------------------------------------------------------\n");
        return;
    }
    int i;
    for ( i = 0; i < count; i++) {
        printf("| %-2d | %-20s | %-4d | %-12s |\n", 
               arr[i].id, 
               arr[i].name, 
               arr[i].age, 
               arr[i].phoneNumber);
    }
    printf("========================================================\n");
}

int main() {
   
    struct Student danhSachSinhVien[50];
    
    int currentCount = 5; 
    int targetId; 
    int foundIndex = -1; 
    
   
    struct Student initialData[5] = {
        {101, "Nguyen Van An", 20, "0901234567"},
        {102, "Tran Thi Binh", 21, "0902345678"},
        {103, "Le Van Chinh", 19, "0903456789"},
        {104, "Pham Thi Dao", 22, "0904567890"},
        {105, "Hoang Van Hai", 20, "0905678901"}
    };

  int i;
    for (i = 0; i < currentCount; i++) {
        danhSachSinhVien[i] = initialData[i];
    }
    
    display_students(danhSachSinhVien, currentCount);

 
    printf("\n--- CHUC NANG XOA SINH VIEN ---\n");
    printf("Nhap ID sinh vien can xoa: ");
    
 
    if (scanf("%d", &targetId) != 1) {
        printf("Loi nhap ID. Ket thuc.\n");
        return 1;
    }
    clear_input_buffer(); 

  
    for ( i = 0; i < currentCount; i++) {
        if (danhSachSinhVien[i].id == targetId) {
            foundIndex = i; 
            break;
        }
    }

   
    if (foundIndex == -1) {
       
        printf("\n** Khong tim thay sinh vien voi ID %d de xoa. **\n", targetId);
    } else {
    
        printf("\n=> Da tim thay sinh vien ID %d (Ten: %s). Tien hanh xoa...\n", 
               danhSachSinhVien[foundIndex].id, 
               danhSachSinhVien[foundIndex].name);
        
    
        for (i = foundIndex; i < currentCount - 1; i++) {
            danhSachSinhVien[i] = danhSachSinhVien[i + 1];
        }
        
    
        currentCount--; 
        
        printf("** Xoa sinh vien ID %d thanh cong! **\n", targetId);
    }
    
    
    display_students(danhSachSinhVien, currentCount);

    return 0;
}


