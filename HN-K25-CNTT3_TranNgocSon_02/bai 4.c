#include <stdio.h>
#include <string.h>


struct Student {
    int id;
    char name[50];
    int age;
    char phoneNumber[12];
};


void remove_newline(char *str) {
  
    str[strcspn(str, "\n")] = '\0';
}


void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    struct Student danhSachSinhVien[50];
    int i;
    const int soLuongNhap = 5; 

    printf("--- NHAP THONG TIN CUA %d SINH VIEN ---\n", soLuongNhap);

  
    for (i = 0; i < soLuongNhap; i++) {
        
        danhSachSinhVien[i].id = i + 1;
        printf("\n--- Nhap Sinh Vien thu %d (ID: %d) ---\n", i + 1, danhSachSinhVien[i].id);

      
        printf("Nhap ten: ");
        
        fgets(danhSachSinhVien[i].name, sizeof(danhSachSinhVien[i].name), stdin);
        remove_newline(danhSachSinhVien[i].name);

        printf("Nhap tuoi: ");
    
        if (scanf("%d", &danhSachSinhVien[i].age) != 1) {
             printf("Loi nhap so. Ket thuc.\n");
             return 1;
        }
        clear_input_buffer(); 

       
        printf("Nhap so dien thoai: ");
     
        fgets(danhSachSinhVien[i].phoneNumber, sizeof(danhSachSinhVien[i].phoneNumber), stdin);
        remove_newline(danhSachSinhVien[i].phoneNumber);
    }
    
 
    printf("\n\n--- THONG TIN SINH VIEN DA NHAP ---\n");
    for (i = 0; i < soLuongNhap; i++) {
        printf("ID: %d, Ten: %s, Tuoi: %d, SÐT: %s\n", 
               danhSachSinhVien[i].id, 
               danhSachSinhVien[i].name, 
               danhSachSinhVien[i].age, 
               danhSachSinhVien[i].phoneNumber);
    }

    return 0;
}
