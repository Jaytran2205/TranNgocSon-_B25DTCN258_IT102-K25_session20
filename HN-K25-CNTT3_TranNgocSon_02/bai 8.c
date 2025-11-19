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
    for (i = 0; i < count; i++) {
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
    int insertPosition; 
    

    struct Student initialData[5] = {
        {101, "Nguyen Van A", 20, "0901234567"},
        {102, "Tran Thi B", 21, "0902345678"},
        {103, "Le Van C", 19, "0903456789"},
        {104, "Pham Thi D", 22, "0904567890"},
        {105, "Hoang Van E", 20, "0905678901"}
    };

  int i;
    for (i = 0; i < currentCount; i++) {
        danhSachSinhVien[i] = initialData[i];
    }
    
    display_students(danhSachSinhVien, currentCount);

 
    if (currentCount >= 50) {
        printf("Loi: Mang da day, khong the them sinh vien moi.\n");
        return 0;
    }
    
    printf("\n--- CHEN SINH VIEN VAO VI TRI BAT KY ---\n");
    
   
    printf("Nhap vi tri can chen (tu 1 den %d): ", currentCount + 1);
    
    if (scanf("%d", &insertPosition) != 1) {
        printf("Loi nhap vi tri. Ket thuc.\n");
        return 1;
    }
    clear_input_buffer(); 

   
    if (insertPosition < 1 || insertPosition > currentCount + 1) {
        printf("Loi: Vi tri chen khong hop le. Vi tri phai nam trong khoang 1 den %d.\n", currentCount + 1);
        return 0;
    }
    
 
    
    struct Student newStudent;
    
  
    int maxId = danhSachSinhVien[currentCount - 1].id;
    newStudent.id = maxId + 1;
    
    printf("ID tu dong duoc gan: %d\n", newStudent.id);

    printf("Nhap Ten: ");
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    remove_newline(newStudent.name); 

    printf("Nhap Tuoi: ");
    if (scanf("%d", &newStudent.age) != 1) {
         printf("Loi nhap Tuoi. Sinh vien khong duoc them.\n");
         clear_input_buffer();
         return 0;
    }
    clear_input_buffer(); 

    printf("Nhap So Dien Thoai: ");
    fgets(newStudent.phoneNumber, sizeof(newStudent.phoneNumber), stdin);
    remove_newline(newStudent.phoneNumber);
    
  
    int targetIndex = insertPosition - 1;
    
    
    for ( i = currentCount; i > targetIndex; i--) {
        danhSachSinhVien[i] = danhSachSinhVien[i - 1];
    }
    
  
    danhSachSinhVien[targetIndex] = newStudent;
    currentCount++;
    
    printf("\n** Da chen sinh vien ID %d vao vi tri %d thanh cong! **\n", newStudent.id, insertPosition);

  
    display_students(danhSachSinhVien, currentCount);

    return 0;
}


