#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Cho hàm qsort

#define MAX_SIZE 100 // Ð? dài c? d?nh c?a m?ng
#define INITIAL_COUNT 5 // S? lu?ng ph?n t? có s?n

// Ð?nh nghia c?u trúc Dish
struct Dish {
    int id;
    char name[50];
    float price;
};

// Bi?n toàn c?c d? theo dõi s? lu?ng ph?n t? hi?n t?i
int currentCount = INITIAL_COUNT;

// --- CÁC HÀM TI?N ÍCH ---

// Lo?i b? ký t? xu?ng dòng ('\n') sau khi dùng fgets
void remove_newline(char *str) {
    if (str == NULL) return;
    str[strcspn(str, "\n")] = '\0';
}

// D?n d?p b? d?m d?u vào sau scanf
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Hàm so sánh cho qsort (Gi?m d?n theo giá)
int compare_price_desc(const void *a, const void *b) {
    struct Dish *dishA = (struct Dish *)a;
    struct Dish *dishB = (struct Dish *)b;
    if (dishA->price < dishB->price) return 1;
    if (dishA->price > dishB->price) return -1;
    return 0;
}

// Hàm so sánh cho qsort (Tang d?n theo giá)
int compare_price_asc(const void *a, const void *b) {
    struct Dish *dishA = (struct Dish *)a;
    struct Dish *dishB = (struct Dish *)b;
    if (dishA->price < dishB->price) return -1;
    if (dishA->price > dishB->price) return 1;
    return 0;
}

// --- CÁC CH?C NANG CHÍNH ---

// Ch?c nang 1: In ra giá tr? các ph?n t?
void print_menu_details(const struct Dish menu[]) {
    if (currentCount == 0) {
        printf("\n=> Menu hien tai rong.\n");
        return;
    }
    printf("\n--- CHI TIET MENU MON AN (%d phan tu) ---\n", currentCount);
    int i;
    for ( i = 0; i < currentCount; i++) {
        printf("%d. id: %d, name: %s, price: %.2f\n", 
               i + 1, menu[i].id, menu[i].name, menu[i].price);
    }
    printf("----------------------------------------\n");
}

// Ch?c nang 2: Thêm m?t ph?n t? vào v? trí ch? d?nh
void add_dish(struct Dish menu[]) {
    if (currentCount >= MAX_SIZE) {
        printf("\n=> Loi: Menu da day, khong the them mon moi.\n");
        return;
    }

    int pos;
    printf("Nhap vi tri muon chen (tu 1 den %d): ", currentCount + 1);
    if (scanf("%d", &pos) != 1) {
        printf("Loi nhap vi tri.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (pos < 1 || pos > currentCount + 1) {
        printf("=> Loi: Vi tri chen khong hop le.\n");
        return;
    }

    struct Dish newDish;
    printf("\n--- Nhap thong tin mon an moi ---\n");
    printf("Nhap ID: ");
    if (scanf("%d", &newDish.id) != 1) {
        printf("Loi nhap ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    printf("Nhap Ten mon: ");
    fgets(newDish.name, sizeof(newDish.name), stdin);
    remove_newline(newDish.name);

    printf("Nhap Gia (price): ");
    if (scanf("%f", &newDish.price) != 1) {
        printf("Loi nhap Gia.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    // D?ch chuy?n các ph?n t?
    int targetIndex = pos - 1;
    int i;
    for ( i = currentCount; i > targetIndex; i--) {
        menu[i] = menu[i - 1];
    }

    // Chèn ph?n t? m?i
    menu[targetIndex] = newDish;
    currentCount++;
    printf("\n** Da them mon '%s' vao vi tri %d thanh cong! **\n", newDish.name, pos);
}

// Ch?c nang 3: S?a m?t ph?n t? ? v? trí ch? d?nh
void edit_dish(struct Dish menu[]) {
    if (currentCount == 0) {
        printf("\n=> Menu rong, khong co gi de sua.\n");
        return;
    }

    int pos;
    printf("Nhap vi tri mon an can sua (tu 1 den %d): ", currentCount);
    if (scanf("%d", &pos) != 1) {
        printf("Loi nhap vi tri.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (pos < 1 || pos > currentCount) {
        printf("=> Loi: Vi tri sua khong hop le.\n");
        return;
    }

    int targetIndex = pos - 1;
    printf("\n=> Mon an hien tai: %s (ID: %d, Gia: %.2f)\n", 
           menu[targetIndex].name, menu[targetIndex].id, menu[targetIndex].price);

    // Ch?nh s?a Name
    printf("Nhap Ten mon moi (Enter de bo qua): ");
    char newName[50];
    fgets(newName, sizeof(newName), stdin);
    remove_newline(newName);
    if (strlen(newName) > 0) {
        strcpy(menu[targetIndex].name, newName);
    }

    // Ch?nh s?a Price
    printf("Nhap Gia moi (0 de bo qua): ");
    float newPrice;
    if (scanf("%f", &newPrice) == 1) {
        if (newPrice > 0) {
            menu[targetIndex].price = newPrice;
        }
    }
    clear_input_buffer();
    
    printf("\n** Sua thong tin mon an vi tri %d thanh cong! **\n", pos);
}

// Ch?c nang 4: Xóa m?t ph?n t? ? v? trí ch? d?nh
void delete_dish(struct Dish menu[]) {
    if (currentCount == 0) {
        printf("\n=> Menu rong, khong co gi de xoa.\n");
        return;
    }

    int pos;
    printf("Nhap vi tri mon an can xoa (tu 1 den %d): ", currentCount);
    if (scanf("%d", &pos) != 1) {
        printf("Loi nhap vi tri.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (pos < 1 || pos > currentCount) {
        printf("=> Loi: Vi tri xoa khong hop le.\n");
        return;
    }

    int targetIndex = pos - 1;
    printf("\n=> Mon an chuan bi xoa: %s (ID: %d)\n", menu[targetIndex].name, menu[targetIndex].id);

    // D?ch chuy?n các ph?n t?
    int i;
    for (i = targetIndex; i < currentCount - 1; i++) {
        menu[i] = menu[i + 1];
    }

    currentCount--;
    printf("\n** Xoa mon an o vi tri %d thanh cong! **\n", pos);
}

// Ch?c nang 5: S?p x?p
void sort_menu(struct Dish menu[]) {
    char sub_choice;
    printf("\n--- SAP XEP THEO GIA (PRICE) ---\n");
    printf("a. Giam dan theo price\n");
    printf("b. Tang dan theo price\n");
    printf("Nhap lua chon (a/b): ");
    if (scanf(" %c", &sub_choice) != 1) {
        printf("Loi nhap lua chon.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    switch (sub_choice) {
        case 'a':
        case 'A':
            qsort(menu, currentCount, sizeof(struct Dish), compare_price_desc);
            printf("\n** Da sap xep Giam dan theo Price. **\n");
            break;
        case 'b':
        case 'B':
            qsort(menu, currentCount, sizeof(struct Dish), compare_price_asc);
            printf("\n** Da sap xep Tang dan theo Price. **\n");
            break;
        default:
            printf("Lua chon khong hop le.\n");
    }
}

// Ch?c nang 6: Tìm ki?m
void search_menu(const struct Dish menu[]) {
    if (currentCount == 0) {
        printf("\n=> Menu rong, khong the tim kiem.\n");
        return;
    }

    char sub_choice;
    printf("\n--- TIM KIEM THEO TEN (NAME) ---\n");
    printf("a. Tim kiem tuyen tinh (Linear Search)\n");
    printf("b. Tim kiem nhi phan (Binary Search)\n");
    printf("Nhap lua chon (a/b): ");
    if (scanf(" %c", &sub_choice) != 1) {
        printf("Loi nhap lua chon.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    char searchName[50];
    printf("Nhap Ten mon can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    remove_newline(searchName);

    int i,foundIndex = -1;

    switch (sub_choice) {
        case 'a': // Tìm ki?m tuy?n tính
        case 'A':
        	
            for (i = 0; i < currentCount; i++) {
                // strcmp tra ve 0 neu hai chuoi giong nhau
                if (strcmp(menu[i].name, searchName) == 0) {
                    foundIndex = i;
                    break;
                }
            }
            break;

        case 'b': // Tìm ki?m nh? phân
        case 'B':
            // Tim kiem nhi phan chi hoat dong TREN MANG DA SAP XEP
            // Do ham qsort chi sap xep theo price, nen Tim kiem nhi phan theo name la KHONG PHU HOP
            printf("\n=> ** CANH BAO ** Tim kiem nhi phan theo TEN (NAME) khong hieu qua vi mang KHONG duoc sap xep theo TEN.\n");
            printf("Chi ap dung tim kiem tuyen tinh.\n");
            
            // Van chay tim kiem tuyen tinh vi mang khong sap xep theo Name
            for (i = 0; i < currentCount; i++) {
                if (strcmp(menu[i].name, searchName) == 0) {
                    foundIndex = i;
                    break;
                }
            }
            break;

        default:
            printf("Lua chon khong hop le.\n");
            return;
    }

    if (foundIndex != -1) {
        printf("\n** TIM THAY MON AN **\n");
        printf("ID: %d, Ten: %s, Gia: %.2f, Vi tri: %d\n", 
               menu[foundIndex].id, menu[foundIndex].name, menu[foundIndex].price, foundIndex + 1);
    } else {
        printf("\n=> Khong tim thay mon an '%s' trong menu.\n", searchName);
    }
}


// Hàm chính
int main() {
    // Khai báo m?ng c?u trúc Dish
    struct Dish menu[MAX_SIZE];
    
    // Kh?i t?o 5 ph?n t? có s?n
    struct Dish initialData[INITIAL_COUNT] = {
        {101, "Pho Bo", 40000.00, "0901234567"},
        {102, "Bun Cha", 35000.00, "0902345678"},
        {103, "Banh Mi", 20000.00, "0903456789"},
        {104, "Com Tam", 45000.00, "0904567890"},
        {105, "Mien Ga", 50000.00, "0905678901"}
    };

    // Sao chép d? li?u kh?i t?o vào m?ng chính
    int i;
    for (i = 0; i < INITIAL_COUNT; i++) {
        menu[i] = initialData[i];
    }
    
    int choice;
    do {
        printf("\n=========================\n");
        printf("          MENU         \n");
        printf("=========================\n");
        printf("1. In ra chi tiet menu\n");
        printf("2. Them mot phan tu vao vi tri chi dinh\n");
        printf("3. Sua mot phan tu o vi tri chi dinh\n");
        printf("4. Xoa mot phan tu o vi tri chi dinh\n");
        printf("5. Sap xep cac phan tu (theo price)\n");
        printf("6. Tim kiem phan tu theo name\n");
        printf("7. Thoat\n");
        printf("-------------------------\n");
        printf("Nhap lua chon: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Loi nhap lua chon. Vui long nhap so.\n");
            clear_input_buffer();
            choice = 0; // Ð? l?p l?i vòng l?p
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                print_menu_details(menu);
                break;
            case 2:
                add_dish(menu);
                break;
            case 3:
                edit_dish(menu);
                break;
            case 4:
                delete_dish(menu);
                break;
            case 5:
                sort_menu(menu);
                break;
            case 6:
                search_menu(menu);
                break;
            case 7:
                printf("\n--- Chuong trinh ket thuc. Tam biet! ---\n");
                break;
            default:
                printf("Lua chon khong hop le. Vui long chon lai.\n");
        }
    } while (choice != 7);

    return 0;
}


