#include <stdio.h>
#include <string.h>

struct Product {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
};

struct Transaction {
    char transId[20];
    char productId[10];
    char type[5];
    int amount;
    char date[15];
};

struct Product productList[100] = {
    {"P001", "Banh Mi", "Cai", 50, 1},
    {"P002", "Nuoc Ngot", "Chai", 20, 1},
    {"P003", "My Tom", "Goi", 100, 1}
};

int productCount = 3;

struct Transaction transactionList[500];
int transactionCount = 0;

int containsDigit(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= '0' && str[i] <= '9');
		return 1;
    }
    return 0;
}

void toLowerCase(char *dest, const char *src) {
    int len = strlen(src);
    for (int i = 0; i < len; i++) {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32;
        } else {
            dest[i] = src[i];
        }
    }
    dest[len] = '\0';
}

void toUpperCase(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 32;
        }
    }
}

void f01_AddProduct() {
    if (productCount >= 100) {
        printf("Kho hang da day!\n");
        return;
    }
    
    struct Product p;
    char numStr[50]; 
    
    sprintf(p.productId, "P%03d", productCount + 1);
    printf("\n--- THEM MOI (Ma: %s) ---\n", p.productId);
    
    while (1) {
        printf("Nhap ten san pham: ");
        fflush(stdin);
        fgets(p.name, sizeof(p.name), stdin);
        p.name[strcspn(p.name, "\n")] = '\0';

        if (strlen(p.name) == 0) {
            printf("=> LOI: Ten khong duoc de trong!\n");
        } else if (p.name[0] == ' ') {
            printf("=> LOI: Ten khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }
    
    while (1) {
        printf("Nhap don vi tinh: ");
        fgets(p.unit, sizeof(p.unit), stdin);
        p.unit[strcspn(p.unit, "\n")] = '\0';

        if (strlen(p.unit) == 0) {
            printf("=> LOI: Don vi khong duoc de trong!\n");
        } else if (p.unit[0] == ' ') {
            printf("=> LOI: Don vi khong duoc bat dau bang dau cach!\n");
        } else if (containsDigit(p.unit) == 1) {
            printf("=> LOI: Don vi tinh khong duoc chua so!\n");
        } else {
            break;
        }
    }
    
    while (1) {
        printf("Nhap so luong ton kho (>0): ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int temp = 0;
        int check = sscanf(numStr, "%d", &temp);

        if (check != 1) {
            printf("=> LOI: Vui long nhap so hop le!\n");
        } else if (temp <= 0) {
            printf("=> LOI: So luong phai > 0!\n");
        } else {
            p.qty = temp;
            break;
        }
    }
    
    p.status = 1;
    productList[productCount] = p;
    productCount++;
    printf("=> THEM THANH CONG!\n");
}

void f02_UpdateProduct() {
    char idSearch[10];
    char numStr[50];
    
    printf("\n--- CAP NHAT THONG TIN ---\n");
    
    while (1) {
        printf("Nhap Ma SP muon sua: ");
        fflush(stdin);
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (idSearch[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: Khong tim thay ma san pham nay!\n");
    } else {
        printf("Dang sua thong tin cho san pham: %s\n", productList[foundIndex].name);
        
        while (1) {
            printf("Nhap Ten moi: ");
            fflush(stdin); 
            fgets(productList[foundIndex].name, 50, stdin);
            productList[foundIndex].name[strcspn(productList[foundIndex].name, "\n")] = '\0';

            if (strlen(productList[foundIndex].name) == 0) {
                printf("=> LOI: Ten khong duoc de trong!\n");
            } else if (productList[foundIndex].name[0] == ' ') {
                printf("=> LOI: Ten khong duoc bat dau bang dau cach!\n");
            } else {
                break;
            }
        }

        while (1) {
            printf("Nhap Don vi moi: ");
            fgets(productList[foundIndex].unit, 10, stdin);
            productList[foundIndex].unit[strcspn(productList[foundIndex].unit, "\n")] = '\0';

            if (strlen(productList[foundIndex].unit) == 0) {
                printf("=> LOI: Don vi khong duoc de trong!\n");
            } else if (productList[foundIndex].unit[0] == ' ') {
                printf("=> LOI: Don vi khong duoc bat dau bang dau cach!\n");
            } else if (containsDigit(productList[foundIndex].unit) == 1) {
                printf("=> LOI: Don vi tinh khong duoc chua so!\n");
            } else {
                break;
            }
        }

        while (1) {
            printf("Nhap So luong moi (>=0): ");
            fgets(numStr, sizeof(numStr), stdin);
            numStr[strcspn(numStr, "\n")] = '\0';

            int temp = 0;
            int check = sscanf(numStr, "%d", &temp);

            if (check != 1) {
                printf("=> LOI: Vui long nhap so hop le!\n");
            } else if (temp < 0) {
                printf("=> LOI: So luong phai >= 0!\n");
            } else {
                productList[foundIndex].qty = temp;
                break;
            }
        }
        printf("=> CAP NHAT XONG!\n");
    }
}

void f03_SoftDelete() {
    char idSearch[10];
    printf("\n--- KHOA SP ---\n");

    while (1) {
        printf("Nhap Ma SP can khoa: ");
        fflush(stdin);
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (idSearch[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: Khong tim thay ma san pham nay!\n");
    } else {
        if (productList[foundIndex].status == 0) {
            printf("Thong bao: San pham nay da bi khoa roi!\n");
        } else {
            productList[foundIndex].status = 0;
            printf("=> THANH CONG! Da khoa san pham '%s'.\n", productList[foundIndex].name);
        }
    }
}

void f04_SearchProduct() {
    char keyword[50];
    char keywordLower[50];
    char nameLower[50];
    char idLower[20];
    
    printf("\n--- TIM KIEM SAN PHAM ---\n");

    while (1) {
        printf("Nhap ID hoac Ten can tim: ");
        fflush(stdin);
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        if (strlen(keyword) == 0) {
            printf("=> LOI: Tu khoa khong duoc de trong!\n");
        } else if (keyword[0] == ' ') {
            printf("=> LOI: Tu khoa khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    toLowerCase(keywordLower, keyword);

    printf("\nKET QUA TIM KIEM:\n");
    printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
    printf("---------------------------------------------------------------------\n");

    int countFound = 0;
    for (int i = 0; i < productCount; i++) {
        toLowerCase(nameLower, productList[i].name);
        toLowerCase(idLower, productList[i].productId);

        if (strstr(nameLower, keywordLower) != NULL || strstr(idLower, keywordLower) != NULL) {
            char statusStr[20];
            if (productList[i].status == 1) strcpy(statusStr, "Dang ban");
            else strcpy(statusStr, "Ngung ban");

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   statusStr);
            countFound++;
        }
    }

    if (countFound == 0) printf("Khong tim thay ket qua nao!\n");
}

void f05_ShowProductList() {
    if (productCount == 0) {
        printf("\nKho hang dang trong!\n");
        return;
    }

    int currentPage = 1;
    int itemsPerPage = 3;
    int totalPages;
    
    if (productCount % itemsPerPage == 0) {
        totalPages = productCount / itemsPerPage;
    } else {
        totalPages = (productCount / itemsPerPage) + 1;
    }

    char navChoice[10];

    while (1) {
        int startIndex = (currentPage - 1) * itemsPerPage;
        int endIndex = startIndex + itemsPerPage;
        if (endIndex > productCount) {
            endIndex = productCount;
        }

        printf("\n=== DANH SACH HANG HOA (Trang %d / %d) ===\n", currentPage, totalPages);
        printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
        printf("---------------------------------------------------------------------\n");

        for (int i = startIndex; i < endIndex; i++) {
            char statusStr[20];
            if (productList[i].status == 1) {
                strcpy(statusStr, "Dang ban");
            } else {
                strcpy(statusStr, "Ngung ban");
            }

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   statusStr);
        }
        
        printf("---------------------------------------------------------------------\n");
        printf("Dieu khien: [n] Trang sau | [p] Trang truoc | [0] Thoat\n");
        
        while (1) {
            printf("Nhap lua chon: ");
            fflush(stdin);
            fgets(navChoice, sizeof(navChoice), stdin);
            navChoice[strcspn(navChoice, "\n")] = '\0';

            if (strlen(navChoice) == 0 || navChoice[0] == ' ') {
                printf("=> LOI: Lua chon khong hop le!\n");
            } else {
                break;
            }
        }

        if (strcmp(navChoice, "n") == 0 || strcmp(navChoice, "N") == 0) {
            if (currentPage < totalPages) currentPage++;
            else printf("=> Day la trang cuoi cung roi!\n");
        } 
        else if (strcmp(navChoice, "p") == 0 || strcmp(navChoice, "P") == 0) {
            if (currentPage > 1) currentPage--;
            else printf("=> Day la trang dau tien roi!\n");
        } 
        else if (strcmp(navChoice, "0") == 0) {
            break;
        }
        else {
            printf("=> LOI: Lua chon khong hop le! (n, p, 0)\n");
        }
    }
}

void f06_SortProducts() {
    if (productCount == 0) {
        printf("\nKho hang trong!\n");
        return;
    }

    int sortOption;
    char numStr[50];

    printf("\n--- CHON KIEU SAP XEP ---\n");
    printf("1. Sap xep theo TEN (A-Z)\n");
    printf("2. Sap xep theo SO LUONG (Tang dan)\n");
    
    while (1) {
        printf("Chon (1 hoac 2): ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int check = sscanf(numStr, "%d", &sortOption);
        if (check != 1) {
            printf("=> LOI: Vui long nhap so!\n");
        } else if (sortOption != 1 && sortOption != 2) {
            printf("=> LOI: Chi chon 1 hoac 2!\n");
        } else {
            break;
        }
    }

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = i + 1; j < productCount; j++) {
            int shouldSwap = 0; 

            if (sortOption == 1) {
                if (strcmp(productList[i].name, productList[j].name) > 0) shouldSwap = 1;
            } else if (sortOption == 2) {
                if (productList[i].qty > productList[j].qty) shouldSwap = 1;
            }

            if (shouldSwap == 1) {
                struct Product temp = productList[i]; 
                productList[i] = productList[j];     
                productList[j] = temp;                
            }
        }
    }
    printf("=> DA SAP XEP XONG! Hay chon Hien thi (5) de xem.\n");
}

void f07_Transaction() {
    char id[10], transType[5];
    char numStr[50];
    int amountInput;

    printf("\n--- GIAO DICH NHAP/XUAT ---\n");
    
    while (1) {
        printf("Nhap Ma SP giao dich: ");
        fflush(stdin);
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strlen(id) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (id[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    int idx = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, id) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Loi: Khong tim thay ma san pham!\n");
        return;
    }
    if (productList[idx].status == 0) {
        printf("Loi: San pham nay da Ngung ban!\n");
        return;
    }

    while (1) {
        printf("Loai giao dich (IN = Nhap, OUT = Xuat): ");
        fgets(transType, sizeof(transType), stdin);
        transType[strcspn(transType, "\n")] = '\0';

        toUpperCase(transType);

        if (strcmp(transType, "IN") != 0 && strcmp(transType, "OUT") != 0) {
            printf("=> LOI: Chi duoc nhap IN hoac OUT!\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap so luong: ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int temp = 0;
        int check = sscanf(numStr, "%d", &temp);

        if (check != 1) {
            printf("=> LOI: Vui long nhap so hop le!\n");
        } else if (temp <= 0) {
            printf("=> LOI: So luong phai > 0!\n");
        } else {
            amountInput = temp;
            break;
        }
    }

    if (strcmp(transType, "IN") == 0) {
        productList[idx].qty += amountInput; 
        printf("=> NHAP HANG THANH CONG! Ton kho moi: %d\n", productList[idx].qty);
    } 
    else if (strcmp(transType, "OUT") == 0) {
        if (amountInput > productList[idx].qty) {
            printf("Loi: So luong xuat (%d) lon hon so luong ton kho (%d)!\n", amountInput, productList[idx].qty);
            return;
        }
        productList[idx].qty -= amountInput; 
        printf("=> XUAT HANG THANH CONG! Ton kho con lai: %d\n", productList[idx].qty);
    } 

    struct Transaction t;
    sprintf(t.transId, "T%04d", transactionCount + 1); 
    strcpy(t.productId, id);
    strcpy(t.type, transType);
    t.amount = amountInput;
    strcpy(t.date, "02/12/2025"); 

    transactionList[transactionCount] = t;
    transactionCount++;
}

void f08_ViewHistory() {
    char id[10];
    
    printf("\n--- XEM LICH SU GIAO DICH ---\n");
    
    while (1) {
        printf("Nhap Ma SP can xem: ");
        fflush(stdin);
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strlen(id) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (id[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    printf("\nLich su cua san pham %s:\n", id);
    printf("%-10s %-10s %-10s %-15s\n", "MA GD", "LOAI", "SO LUONG", "NGAY");
    printf("----------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactionList[i].productId, id) == 0) {
            printf("%-10s %-10s %-10d %-15s\n",
                   transactionList[i].transId,
                   transactionList[i].type,
                   transactionList[i].amount,
                   transactionList[i].date);
            found++;
        }
    }

    if (found == 0) printf("Chua co giao dich nao phat sinh cho san pham nay.\n");
}

int main() {
    int choice;
    char choiceStr[20];

    while (1) {
        printf("\n\t==========================================\n");
        printf("\t||   HE THONG QUAN LY CUA HANG          ||\n");
        printf("\t==========================================\n");
        printf("\t||                                      ||\n");
        printf("\t||  [1] Them moi san pham               ||\n");
        printf("\t||  [2] Cap nhat thong tin              ||\n");
        printf("\t||  [3] Xoa mem (Khoa san pham)         ||\n");
        printf("\t||  [4] Tim kiem san pham               ||\n");
        printf("\t||  [5] Hien thi danh sach              ||\n");
        printf("\t||  [6] Sap xep danh sach               ||\n");
        printf("\t||  [7] Giao dich Nhap/Xuat             ||\n");
        printf("\t||  [8] Xem lich su giao dich           ||\n");
        printf("\t||  [0] Thoat chuong trinh              ||\n");
        printf("\t||                                      ||\n");
        printf("\t==========================================\n");
        printf("\t    Moi ban chon chuc nang (0-8): ");
        
        fflush(stdin);
        fgets(choiceStr, sizeof(choiceStr), stdin);
        choiceStr[strcspn(choiceStr, "\n")] = '\0';

        if (strlen(choiceStr) == 0) {
            printf("=> LOI: Khong duoc de trong!\n");
            continue;
        }
        if (choiceStr[0] == ' ') {
            printf("=> LOI: Khong duoc bat dau bang dau cach!\n");
            continue;
        }

        int check = sscanf(choiceStr, "%d", &choice);
        
        if (check == 0) { 
            printf("=> LOI: Vui long nhap SO hop le!\n");
            choice = -1;
        }
        
        switch (choice) {
            case 1: f01_AddProduct();
				break;
            case 2: f02_UpdateProduct();
				break;
            case 3: f03_SoftDelete();
				break;
            case 4: f04_SearchProduct();
				break;
            case 5: f05_ShowProductList();
				break;
            case 6: f06_SortProducts();
				break;
            case 7: f07_Transaction();
				break;
            case 8: f08_ViewHistory();
				break;
            case 0: printf("Tam biet!\n");
				return 0;
            default:
				printf("Chuc nang khong hop le!\n");
        }
    }
    return 0;
}
