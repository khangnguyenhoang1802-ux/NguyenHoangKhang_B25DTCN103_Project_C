#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EMP 100
#define MAX_TS 1000

typedef struct {
    char empId[20];
    char name[50];
    char position[15];
    double baseSalary;
    int workDay;
} employee;

typedef struct {
    char logId[20];
    char empId[20];
    char date[20];
    char status[10];
} timeSheet;

employee employees[MAX_EMP];
timeSheet timeSheets[MAX_TS];
int empCount = 0;
int tsCount  = 0;

int page = 1;
int itemsPerPage = 3;

void addEmployee();
void updateEmployee();
void deleteEmployee();
void printEmployees();
void searchEmployee();
void sortEmployees();
void clockIn();
void viewTimeSheet();

void removeNewline(char str[]);
int  findEmployeeIndex(char id[]);

int main() {
    employee s1  = {"01","Nguyen Hoang Khang","Chu tich",10000,10};
    employee s2  = {"02","Nguyen Cao Nguyen","Lao cong",100,30};
    employee s3  = {"03","Tran Tuan Anh","Pho chu tich",9000,15};
    employee s4  = {"04","Bui Huu Nhan","Osin",200,29};
    employee s5  = {"05","Tran Ngoc Son","Ve si",500,30};
    employee s6  = {"06","Nguyen Le Quoc Khanh","Lai xe",300,25};
    employee s7  = {"07","Chu Doan Nguyen","Thu ki",5000,20};
    employee s8  = {"08","Pham Trung Hieu","Nhan vien",2000,27};
    employee s9  = {"09","Nguyen Thi Khanh Huyen","Truong phong",6000,20};
    employee s10 = {"10","Nguyen Ngoc Phuc","Pho phong",5999,20};

    employees[0] = s1;
    employees[1] = s2;
    employees[2] = s3;
    employees[3] = s4;
    employees[4] = s5;
    employees[5] = s6;
    employees[6] = s7;
    employees[7] = s8;
    employees[8] = s9;
    employees[9] = s10;
    empCount = 10;

    int choice;

    do {
        printf("\n====================== MENU ======================");
        printf("\n|1. Them nhan vien moi                           |");
        printf("\n|2. Cap nhat ho so nhan vien                     |");
        printf("\n|3. Sa thai nhan vien                            |");
        printf("\n|4. Hien thi danh sach nhan vien                 |");
        printf("\n|5. Tra cuu nhan vien                            |");
        printf("\n|6. Sap xep danh sach nhan vien theo luong co ban|");
        printf("\n|7. Cham cong ngay                               |");
        printf("\n|8. Xem bang cong                                |");
        printf("\n|9. Thoat                                        |");
        printf("\n==================================================");

        char input[10];
        int onlyDigits;

        while (1) {
            printf("\nMoi ban chon chuc nang: ");
            fgets(input, 10, stdin);
            input[strcspn(input, "\n")] = '\0';

            if (strlen(input) == 0) {
                printf("Khong duoc nhap rong!\n");
                continue;
            }

            onlyDigits = 1;
            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] < '1' || input[i] > '9') {
                    onlyDigits = 0;
                    break;
                }
            }
            if (!onlyDigits) {
                printf("Chi duoc nhap so tu 1 den 9!\n");
                continue;
            }

            choice = atoi(input);
            break;
        }

        switch (choice) {
            case 1:{
                addEmployee();
                break;
            }
            case 2:{ 
                updateEmployee(); 
                break;
            }
            case 3:{ 
                deleteEmployee(); 
                break;
            }
            case 4:{ 
                printEmployees(); 
                break;
            }
            case 5:{ 
                searchEmployee(); 
                break;
            }
            case 6:{ 
                sortEmployees();  
                break;
            }
            case 7:{ 
                clockIn();        
                break;
            }
            case 8:{ 
                viewTimeSheet();  
                break;
            }
            case 9:{
                printf("Cam on vi da den! hihi\n");
                return 0;
            }
            default:{
                printf("\nLoi - Ban chi duoc nhap tu 1 den 9");
            }
        }
    } while (1);
}

void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}

int findEmployeeIndex(char id[]) {
    for (int i = 0; i < empCount; i++) {
        if (strcmp(employees[i].empId, id) == 0)
            return i;
    }
    return -1;
}

void addEmployee() {
    if (empCount >= MAX_EMP) {
        printf("Danh sach nhan vien da day!\n");
        return;
    }

    employee e;
    printf("\n===THEM NHAN VIEN MOI===\n");

    while (1) {
        printf("Nhap ID: ");
        fgets(e.empId, 20, stdin);
        removeNewline(e.empId);

        if (strlen(e.empId) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        if (findEmployeeIndex(e.empId) != -1) {
            printf("ID da ton tai, vui long nhap lai.\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap ten: ");
        fgets(e.name, 50, stdin);
        removeNewline(e.name);

        if (strlen(e.name) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap chuc vu: ");
        fgets(e.position, 15, stdin);
        removeNewline(e.position);

        if (strlen(e.position) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        break;
    }

    char tempSalary[50];
    while (1) {
        printf("Nhap luong co ban: ");
        fgets(tempSalary, 50, stdin);
        tempSalary[strcspn(tempSalary, "\n")] = 0;

        if (strlen(tempSalary) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        if (sscanf(tempSalary, "%lf", &e.baseSalary) != 1 || e.baseSalary <= 0) {
            printf("Luong phai lon hon 0, vui long nhap lai!\n");
            continue;
        }
        break;
    }

    e.workDay = 0;

    employees[empCount++] = e;
    printf("Them nhan vien moi thanh cong!\n");
    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void updateEmployee() {
    char id[50];
    int idx;

    if (empCount == 0) {
        printf("Khong co nhan vien nao trong danh sach\n");
        return;
    }

    while (1) {
        printf("\n===CAP NHAT HO SO NHAN VIEN===\n");
        printf("Nhap id nhan vien can cap nhat: ");
        fgets(id, 50, stdin);
        removeNewline(id);

        if (strlen(id) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        idx = findEmployeeIndex(id);
        if (idx == -1) {
            printf("Khong tim thay nhan vien!\n");
            return;
        }
        break;
    }

    while (1) {
        printf("Nhap chuc vu moi: ");
        fgets(employees[idx].position, 15, stdin);
        removeNewline(employees[idx].position);

        if (strlen(employees[idx].position) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        break;
    }

    char tempSalary[50];
    while (1) {
        printf("Nhap luong co ban moi: ");
        fgets(tempSalary, 50, stdin);
        tempSalary[strcspn(tempSalary, "\n")] = 0;

        if (strlen(tempSalary) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        if (sscanf(tempSalary, "%lf", &employees[idx].baseSalary) != 1 || employees[idx].baseSalary <= 0) {
            printf("Luong phai lon hon 0, vui long nhap lai!\n");
            continue;
        }
        break;
    }

    printf("Cap nhat thanh cong!\n");
    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void deleteEmployee() {
    char id[50];
    int idx;
    char confirm;

    if (empCount == 0) {
        printf("Khong co nhan vien nao trong danh sach\n");
        return;
    }

    while (1) {
        printf("\n=== XOA HO SO NHAN VIEN ===\n");
        printf("Nhap id nhan vien can xoa: ");
        fgets(id, 50, stdin);
        removeNewline(id);

        if (strlen(id) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        idx = findEmployeeIndex(id);
        if (idx == -1) {
            printf("Khong tim thay nhan vien!\n");
            return;
        }
        break;
    }

    char tempConfirm[10];
    while (1) {
        printf("Ban co chac muon xoa %s? (y/n): ", id);
        fgets(tempConfirm, 10, stdin);
        removeNewline(tempConfirm);

        if (strlen(tempConfirm) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        confirm = tempConfirm[0];

        if (confirm == 'y' || confirm == 'Y' || confirm == 'n' || confirm == 'N') {
            break;
        } else {
            printf("Chi duoc nhap 'y' hoac 'n'!\n");
        }
    }

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = idx; i < empCount - 1; i++) {
            employees[i] = employees[i + 1];
        }
        empCount--;
        printf("Da xoa thanh cong!\n");
    } else {
        printf("Da huy xoa.\n");
    }
    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void printEmployees() {
    if (empCount == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }

    int noBack = 1;

    while (noBack) {
        system("cls");
        int totalPages = (empCount + itemsPerPage - 1) / itemsPerPage;

        printf("\nTong so trang: %d, thong tin nhan vien trang thu %d:\n", totalPages, page);

        for (int i = 1; i <= 81; i++) {
            printf("=");
        }
        printf("\n|%-10s|%-25s|%-15s|%-15s|%-10s|\n", "ID", "Ten", "Chuc vu", "Luong CB", "Ngay cong");
        for (int i = 1; i <= 81; i++) {
            printf("-");
        }
        for (int i = (page - 1) * itemsPerPage; i < page * itemsPerPage && i < empCount; i++) {
            employee e = employees[i];
            printf("\n|%-10s|%-25s|%-15s|%-15.0f|%-10d|\n", e.empId, e.name, e.position, e.baseSalary, e.workDay);
            for (int k = 1; k <= 81; k++) {
                printf("-");
            }
        }

        int continueDisplay = 1;
        while (continueDisplay) {
            char tempDisplay[10];
            char answer;

            printf("\nBan muon hien thi tiep (y/n)?: ");
            fgets(tempDisplay, sizeof(tempDisplay), stdin);
            tempDisplay[strcspn(tempDisplay, "\n")] = '\0';

            if (strlen(tempDisplay) == 0) {
                printf("Khong duoc nhap rong!\n");
                continue;
            }

            answer = tempDisplay[0];

            switch (answer) {
                case 'y': {
                    char pageInput[10];

                    while (1) {
                        printf("\nNhap so trang hien thi: ");
                        fgets(pageInput, sizeof(pageInput), stdin);
                        pageInput[strcspn(pageInput, "\n")] = '\0';

                        if (strlen(pageInput) == 0) {
                            printf("Khong duoc nhap rong!\n");
                            continue;
                        }

                        int onlyDigit = 1;
                        for (int i = 0; pageInput[i] != '\0'; i++) {
                            if (pageInput[i] < '0' || pageInput[i] > '9') {
                                onlyDigit = 0;
                                break;
                            }
                        }
                        if (!onlyDigit) {
                            printf("Chi duoc nhap so!\n");
                            continue;
                        }

                        int pageNum = atoi(pageInput);
                        if (pageNum < 1 || pageNum > totalPages) {
                            printf("Ban chi duoc nhap so trang tu 1 den %d\n",
                                   totalPages);
                            continue;
                        }
                        page = pageNum;
                        break;
                    }

                    continueDisplay = 0;
                    break;
                }
                case 'n':{
                    noBack = 0;
                    continueDisplay = 0;
                    break;
                                }
                default:{
                    printf("Ban chon khong dung! Chi nhap y hoac n.\n");
                }
            }
        }
    }
    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void toLowerStr(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;   
        }
    }
}

void searchEmployee() {
    char searchName[50];
    int found = 0;

    if (empCount == 0) {
        printf("\nDanh sach nhan vien dang trong!\n");
        return;
    }

    while (1) {
        printf("\n===TRA CUU NHAN VIEN THEO TEN===\n");
        printf("Nhap ten (hoac mot phan ten) can tim: ");
        fgets(searchName, 50, stdin);
        removeNewline(searchName);

        if (strlen(searchName) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        break;
    }

    char lowerSearch[50];
    strcpy(lowerSearch, searchName);
    toLowerStr(lowerSearch);

    printf("\nKet qua tim kiem cho \"%s\":\n", searchName);
    for (int i = 0; i < 81; i++) printf("-");
    printf("\n|%-10s|%-25s|%-15s|%-15s|%-10s|\n", "ID", "Ten", "Chuc vu", "Luong CB", "Ngay cong");
    for (int i = 0; i < 81; i++) printf("-");
    printf("\n");

    for (int i = 0; i < empCount; i++) {
        char lowerName[50];
        strcpy(lowerName, employees[i].name);
        toLowerStr(lowerName);

        if (strstr(lowerName, lowerSearch) != NULL) {
            printf("|%-10s|%-25s|%-15s|%-15.0f|%-10d|\n", employees[i].empId, employees[i].name, employees[i].position, employees[i].baseSalary, employees[i].workDay);
            for (int i = 0; i < 81; i++) printf("-");
            printf("\n");
            found = 1;
        }
    }
    if (!found) {
        printf("Khong tim thay nhan vien nao co ten chua \"%s\"!\n", searchName);
    }
        printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void sortEmployees() {
    char input[10];
    int choice;

    if (empCount == 0) {
        printf("\nDanh sach nhan vien dang trong!\n");
        return;
    }
    while(1) {
        printf("\n===SAP XEP DANH SACH THEO LUONG CO BAN===\n");
        printf("1. Sap xep TANG dan\n");
        printf("2. Sap xep GIAM dan\n");
        printf("Moi ban chon (1/2): ");

        fgets(input, 10, stdin);
        removeNewline(input);

        if (strlen(input) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }
        if (input[1] != '\0' || (input[0] != '1' && input[0] != '2')) {
            printf("Chi duoc nhap 1 hoac 2!\n");
            continue;
        }

        choice = input[0] - '0';
        break;
    }

    int asc = (choice == 1);
    for (int i = 0; i < empCount - 1; i++) {
        for (int j = i + 1; j < empCount; j++) {
            int needSwap = 0;

            if (asc) {
                if (employees[i].baseSalary > employees[j].baseSalary) {
                    needSwap = 1;
                }
            } 
            else {
                if (employees[i].baseSalary < employees[j].baseSalary) {
                    needSwap = 1;
                }
            }
            if (needSwap) { 
                employee tmp = employees[i];
                employees[i] = employees[j];
                employees[j] = tmp;
            }
        }
    }
    printf("\nDanh sach sau khi sap xep (%s dan):\n", asc ? "tang" : "giam"); //toan tu 3 ngoi neu asc == 1 thi tra ve tang va nguoc lai
    printf("---------------------------------------------------------------------------------\n");
    printf("|%-10s|%-25s|%-15s|%-15s|%-10s|\n", "ID", "Ten", "Chuc vu", "Luong CB", "Ngay cong");
    printf("---------------------------------------------------------------------------------\n");

    for (int i = 0; i < empCount; i++) {
        printf("|%-10s|%-25s|%-15s|%-15.0f|%-10d|\n", employees[i].empId, employees[i].name, employees[i].position, employees[i].baseSalary, employees[i].workDay);
        printf("---------------------------------------------------------------------------------\n");
    }

    printf("\nSap xep thanh cong!\n");
    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void clockIn() {
    if (empCount == 0) {
        printf("\nDanh sach nhan vien dang trong, khong the cham cong!\n");
        return;
    }

    char empId[20];
    char date[20];
    int idx;

    while (1) {
        printf("\n=== CHAM CONG NGAY ===\n");
        printf("Nhap ma nhan vien: ");
        fgets(empId, 20, stdin);
        removeNewline(empId);

        if (strlen(empId) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        idx = findEmployeeIndex(empId);
        if (idx == -1) {
            printf("Khong tim thay nhan vien co ma [%s]!\n", empId);
            return;
        }
        break;
    }

    while (1) {
        printf("Nhap ngay cham cong (dd/mm/yyyy): ");
        fgets(date, 20, stdin);
        removeNewline(date);

        if (strlen(date) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        int d, m, y;
        if (sscanf(date, "%d/%d/%d", &d, &m, &y) != 3) {
            printf("Dinh dang ngay khong hop le! (dd/mm/yyyy)\n");
            continue;
        }

        if (m < 1 || m > 12 || d < 1 || d > 31 || y < 1900) {
            printf("Ngay thang nam khong hop le, vui long nhap lai!\n");
            continue;
        }

        int maxDay;
        if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12)
            maxDay = 31;
        else if (m == 4 || m == 6 || m == 9 || m == 11)
            maxDay = 30;
        else { 
            int leap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
            maxDay = leap ? 29 : 28;
        }
        if (d > maxDay) {
            printf("Ngay khong ton tai trong thang, vui long nhap lai!\n");
            continue;
        }

        for (int i = 0; i < tsCount; i++) {
            if (strcmp(timeSheets[i].empId, empId) == 0 &&
                strcmp(timeSheets[i].date,  date)  == 0) {
                printf("Nhan vien [%s] da duoc cham cong ngay %s roi!\n",
                       empId, date);
                return;
            }
        }

        break;
    }

    if (tsCount >= MAX_TS) {
        printf("Bang cham cong day, khong the luu them!\n");
        return;
    }

    timeSheet ts;
    sprintf(ts.logId, "%03d", tsCount + 1);
    strcpy(ts.empId,  empId);
    strcpy(ts.date,   date);
    strcpy(ts.status, "Di lam");

    timeSheets[tsCount++] = ts;
    employees[idx].workDay++;

    printf("\nCham cong ngay %s cho nhan vien [%s] thanh cong.\n",
           ts.date, ts.empId);
    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}

void viewTimeSheet() {
    if (empCount == 0) {
        printf("\nDanh sach nhan vien dang trong!\n");
        return;
    }

    char empId[20];
    int idx;

    while (1) {
        printf("\n=== XEM BANG CONG THEO THANG ===\n");
        printf("Nhap ma nhan vien: ");
        fgets(empId, 20, stdin);
        removeNewline(empId);

        if (strlen(empId) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        idx = findEmployeeIndex(empId);
        if (idx == -1) {
            printf("Khong tim thay nhan vien co ma [%s]!\n", empId);
            return;
        }
        break;
    }

    char monthInput[10];
    int m, y;

    while (1) {
        printf("Nhap thang/nam can xem (mm/yyyy): ");
        fgets(monthInput, 10, stdin);
        removeNewline(monthInput);

        if (strlen(monthInput) == 0) {
            printf("Khong duoc nhap rong!\n");
            continue;
        }

        if (sscanf(monthInput, "%d/%d", &m, &y) != 2) {
            printf("Dinh dang khong hop le! Vui long nhap (mm/yyyy)\n");
            continue;
        }

        if (m < 1 || m > 12 || y < 1900 || y > 2100) {
            printf("Thang/nam khong hop le!\n");
            continue;
        }
        break;
    }
    
    int daysInMonth;
    if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12) {
    	daysInMonth = 31;
	}
    else if (m == 4 || m == 6 || m == 9 || m == 11) {
    	daysInMonth = 30;
	}
    else { 
        int leap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
        daysInMonth = leap ? 29 : 28;
    }

    printf("\nBang cham cong thang %02d/%04d - Nhan vien %s - %s\n", m, y, employees[idx].empId, employees[idx].name);
    printf("-------------------------------------\n");
    printf("|%-6s|%-12s|%-15s|\n", "Ngay", "Ngay cham", "Trang thai");
    printf("-------------------------------------\n");

    for (int d = 1; d <= daysInMonth; d++) {
        char dateStr[20];
        sprintf(dateStr, "%02d/%02d/%04d", d, m, y);

        const char *statusStr = "Nghi lam";

        for (int i = 0; i < tsCount; i++) {
            if (strcmp(timeSheets[i].empId, empId) == 0 &&
                strcmp(timeSheets[i].date,  dateStr) == 0) {
                statusStr = timeSheets[i].status;
                break;
            }
        }

        printf("|%6d|%-12s|%-15s|\n", d, dateStr, statusStr);
    }
    printf("-------------------------------------\n");

    printf("\nNhan enter 1 lan nua de tiep tuc");
    getchar();
}
