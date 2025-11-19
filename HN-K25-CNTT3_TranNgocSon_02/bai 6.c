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
  
    int i,currentCount = 5; 
    
   
    struct Student initialData[5] = {
        {101, "Nguyen Van An", 20, "0901234567"},
        {102, "Tran Thi Binh", 21, "0902345678"},
        {103, "Le Van Chinh", 19, "0903456789"},
        {104, "Pham Thi Dao", 22, "0904567890"},
        {105, "Hoang Van Hai", 20, "0905678901"}
    };

    for (i = 0; i < currentCount; i++) {
        danhSachSinhVien[i] = initialData[i];
    }
    
    display_students(danhSachSinhVien, currentCount);


    if (currentCount >= 50) {
        printf("Loi: Mang da day, khong the them sinh vien moi.\n");
        return 0;
    }
    
    printf("\n--- THEM SINH VIEN MOI VAO CUOI MANG ---\n");
    
  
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
    

    danhSachSinhVien[currentCount] = newStudent;
    currentCount++; 
    
    printf("\n** Da them sinh vien ID %d vao cuoi danh sach thanh cong! **\n", newStudent.id);

    
    display_students(danhSachSinhVien, currentCount);

    return 0;
}


