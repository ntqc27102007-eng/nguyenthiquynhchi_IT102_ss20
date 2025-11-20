#include<stdio.h>

struct student {
    char name[50];
    int age;
    char phoneNumber[20]; 
};

int main() {
    int n;
    printf("Nhap so sinh vien: ");
    scanf("%d", &n);
    getchar();

    struct student student01[n];
    for (int i = 0; i < n; i++) {
        printf("Nhap thong tin sinh vien %d:\n", i + 1);

        printf("Nhap ten sinh vien: ");
        fgets(student01[i].name, sizeof(student01[i].name), stdin);

        printf("Nhap tuoi sinh vien: ");
        scanf("%d", &student01[i].age);
        getchar();

        printf("Nhap so dien thoai sinh vien: ");
        fgets(student01[i].phoneNumber, sizeof(student01[i].phoneNumber), stdin);
    }

    printf("\n===== danh sach sinh vien =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        printf("Ten: %s", student01[i].name);
        printf("Tuoi: %d\n", student01[i].age);
        printf("So dien thoai: %s", student01[i].phoneNumber);
    }

    return 0;
}

