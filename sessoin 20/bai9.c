#include <stdio.h>
#include <string.h>

struct Dish {
    int id;
    char name[50];
    float price;
};

void printMenu(struct Dish menu[], int n) {
    printf("\n===== DANH SÁCH MÓN AN =====\n");
    for (int i = 0; i < n; i++) {
        printf("%d. id: %d | name: %s | price: %.2f\n",
               i + 1, menu[i].id, menu[i].name, menu[i].price);
    }
}

void addDish(struct Dish menu[], int *n, int pos) {
    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    struct Dish newDish;

    printf("Nhap id: ");
    scanf("%d", &newDish.id);
    getchar();

    printf("Nhap name: ");
    fgets(newDish.name, sizeof(newDish.name), stdin);
    newDish.name[strcspn(newDish.name, "\n")] = '\0';

    printf("Nhap price: ");
    scanf("%f", &newDish.price);

    for (int i = *n; i > pos; i--) {
        menu[i] = menu[i - 1];
    }
    menu[pos] = newDish;

    (*n)++;
    printf("Them thanh cong!\n");
}

void deleteDish(struct Dish menu[], int *n, int pos) {
    if (pos < 0 || pos >= *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        menu[i] = menu[i + 1];
    }
    (*n)--;

    printf("Xoa thanh cong!\n");
}

void editDish(struct Dish menu[], int pos) {
    printf("Nhap id moi: ");
    scanf("%d", &menu[pos].id);
    getchar();

    printf("Nhap name moi: ");
    fgets(menu[pos].name, sizeof(menu[pos].name), stdin);
    menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';

    printf("Nhap price moi: ");
    scanf("%f", &menu[pos].price);

    printf("Sua thanh cong!\n");
}

void sortPriceAsc(struct Dish menu[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (menu[i].price > menu[j].price) {
                struct Dish temp = menu[i];
                menu[i] = menu[j];
                menu[j] = temp;
            }
        }
    }
}

void sortPriceDesc(struct Dish menu[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (menu[i].price < menu[j].price) {
                struct Dish temp = menu[i];
                menu[i] = menu[j];
                menu[j] = temp;
            }
        }
    }
}

void searchLinear(struct Dish menu[], int n, char key[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcasecmp(menu[i].name, key) == 0) {
            printf("Tim thay: id=%d | name=%s | price=%.2f\n",
                   menu[i].id, menu[i].name, menu[i].price);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay!\n");
}

int binarySearch(struct Dish menu[], int n, char key[]) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = strcasecmp(menu[mid].name, key);

        if (cmp == 0) return mid;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main() {
    struct Dish menu[100] = {
        {1, "Pho", 30000},
        {2, "Com tam", 35000},
        {3, "Bun bo", 40000},
        {4, "Banh mi", 20000},
        {5, "Tra sua", 25000}
    };

    int n = 5, choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. In danh sach mon an\n");
        printf("2. Them phan tu vao vi tri chi dinh\n");
        printf("3. Xoa phan tu theo vi tri\n");
        printf("4. Sua phan tu theo vi tri\n");
        printf("5. Sap xep theo price\n");
        printf("6. Tim kiem theo name\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printMenu(menu, n);
        } 
        else if (choice == 2) {
            int pos;
            printf("Nhap vi tri muon chen (0-%d): ", n);
            scanf("%d", &pos);
            getchar();
            addDish(menu, &n, pos);
        }
        else if (choice == 3) {
            int pos;
            printf("Nhap vi tri muon xoa (0-%d): ", n - 1);
            scanf("%d", &pos);
            deleteDish(menu, &n, pos);
        }
        else if (choice == 4) {
            int pos;
            printf("Nhap vi tri muon sua (0-%d): ", n - 1);
            scanf("%d", &pos);
            getchar();
            editDish(menu, pos);
        }
        else if (choice == 5) {
            int sub;
            printf("1. Giam dan theo price\n");
            printf("2. Tang dan theo price\n");
            printf("Chon muc sap xep: ");
            scanf("%d", &sub);

            if (sub == 1) sortPriceDesc(menu, n);
            else if (sub == 2) sortPriceAsc(menu, n);
        }
        else if (choice == 6) {
            getchar();
            char key[50];
            int sub;

            printf("Nhap name can tim: ");
            fgets(key, sizeof(key), stdin);
            key[strcspn(key, "\n")] = '\0';

            printf("1. Tim kiem tuyen tinh\n");
            printf("2. Tim kiem nhi phan\n");
            printf("Chon kieu tim: ");
            scanf("%d", &sub);

            if (sub == 1) searchLinear(menu, n, key);
            else if (sub == 2) {
                sortPriceAsc(menu, n); 
                int index = binarySearch(menu, n, key);
                if (index != -1)
                    printf("Tim thay (nhi phan): id=%d | name=%s | price=%.2f\n",
                           menu[index].id, menu[index].name, menu[index].price);
                else
                    printf("Khong tim thay!\n");
            }
        }

    } while (choice != 7);

    return 0;
}

