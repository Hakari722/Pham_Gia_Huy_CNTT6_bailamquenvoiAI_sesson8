#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define FILENAME "students.txt"

// Cấu trúc dữ liệu sinh viên
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float score;
} Student;

// Mảng lưu trữ danh sách sinh viên
Student students[MAX_STUDENTS];
int studentCount = 0;

// Hàm hiển thị menu
void displayMenu() {
    printf("\n===== Student Manager =====\n");
    printf("1. Nhap sinh vien\n");
    printf("2. In danh sach\n");
    printf("3. Ghi file\n");
    printf("4. Doc file\n");
    printf("5. Tim kiem\n");
    printf("6. Sap xep\n");
    printf("7. Them sinh vien\n");
    printf("8. Xoa sinh vien\n");
    printf("0. Thoat\n");
    printf("===========================\n");
    printf("Chon chuc nang: ");
}

// Chức năng 1: Nhập sinh viên
void inputStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Danh sach da day! Khong the them sinh vien.\n");
        return;
    }
    
    printf("\n--- Nhap thong tin sinh vien ---\n");
    printf("Nhap ID: ");
    scanf("%d", &students[studentCount].id);
    
    // Kiểm tra ID trùng lặp
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == students[studentCount].id) {
            printf("ID da ton tai! Vui long nhap ID khac.\n");
            return;
        }
    }
    
    printf("Nhap ten: ");
    fflush(stdin);
    fgets(students[studentCount].name, MAX_NAME_LENGTH, stdin);
    // Xóa ký tự xuống dòng
    students[studentCount].name[strcspn(students[studentCount].name, "\n")] = 0;
    
    printf("Nhap diem: ");
    scanf("%f", &students[studentCount].score);
    
    studentCount++;
    printf("Da them sinh vien thanh cong!\n");
}

// Chức năng 2: In danh sách sinh viên
void printList() {
    if (studentCount == 0) {
        printf("\nDanh sach trong!\n");
        return;
    }
    
    printf("\n--- Danh sach sinh vien ---\n");
    printf("%-10s %-30s %-10s\n", "ID", "Ten", "Diem");
    printf("--------------------------------------------------------\n");
    
    for (int i = 0; i < studentCount; i++) {
        printf("%-10d %-30s %-10.2f\n", 
               students[i].id, 
               students[i].name, 
               students[i].score);
    }
    printf("Tong so sinh vien: %d\n", studentCount);
}

// Chức năng 3: Ghi file
void writeToFile() {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi số lượng sinh viên
    fprintf(file, "%d\n", studentCount);
    
    // Ghi thông tin từng sinh viên
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%d\n%s\n%.2f\n", 
                students[i].id, 
                students[i].name, 
                students[i].score);
    }
    
    fclose(file);
    printf("Da ghi %d sinh vien vao file %s thanh cong!\n", studentCount, FILENAME);
}

// Chức năng 4: Đọc file
void readFromFile() {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Khong the mo file de doc! File co the chua ton tai.\n");
        return;
    }
    
    int count;
    fscanf(file, "%d", &count);
    
    if (count > MAX_STUDENTS) {
        printf("So luong sinh vien trong file vuot qua gioi han!\n");
        fclose(file);
        return;
    }
    
    studentCount = 0;
    for (int i = 0; i < count; i++) {
        fscanf(file, "%d", &students[studentCount].id);
        fgetc(file); // Đọc ký tự xuống dòng
        fgets(students[studentCount].name, MAX_NAME_LENGTH, file);
        students[studentCount].name[strcspn(students[studentCount].name, "\n")] = 0;
        fscanf(file, "%f", &students[studentCount].score);
        studentCount++;
    }
    
    fclose(file);
    printf("Da doc %d sinh vien tu file %s thanh cong!\n", studentCount, FILENAME);
}

// Chức năng 5: Tìm kiếm
void searchStudent() {
    if (studentCount == 0) {
        printf("\nDanh sach trong! Khong the tim kiem.\n");
        return;
    }
    
    int choice;
    printf("\n--- Tim kiem sinh vien ---\n");
    printf("1. Tim theo ID\n");
    printf("2. Tim theo ten\n");
    printf("Chon cach tim kiem: ");
    scanf("%d", &choice);
    
    if (choice == 1) {
        int searchId;
        printf("Nhap ID can tim: ");
        scanf("%d", &searchId);
        
        int found = 0;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].id == searchId) {
                printf("\nTim thay sinh vien:\n");
                printf("%-10s %-30s %-10s\n", "ID", "Ten", "Diem");
                printf("--------------------------------------------------------\n");
                printf("%-10d %-30s %-10.2f\n", 
                       students[i].id, 
                       students[i].name, 
                       students[i].score);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Khong tim thay sinh vien co ID = %d\n", searchId);
        }
    }
    else if (choice == 2) {
        char searchName[MAX_NAME_LENGTH];
        printf("Nhap ten can tim: ");
        fflush(stdin);
        fgets(searchName, MAX_NAME_LENGTH, stdin);
        searchName[strcspn(searchName, "\n")] = 0;
        
        int found = 0;
        printf("\nKet qua tim kiem:\n");
        printf("%-10s %-30s %-10s\n", "ID", "Ten", "Diem");
        printf("--------------------------------------------------------\n");
        
        for (int i = 0; i < studentCount; i++) {
            if (strstr(students[i].name, searchName) != NULL) {
                printf("%-10d %-30s %-10.2f\n", 
                       students[i].id, 
                       students[i].name, 
                       students[i].score);
                found = 1;
            }
        }
        if (!found) {
            printf("Khong tim thay sinh vien co ten chua \"%s\"\n", searchName);
        }
    }
    else {
        printf("Lua chon khong hop le!\n");
    }
}

// Chức năng 6: Sắp xếp
void sortStudents() {
    if (studentCount == 0) {
        printf("\nDanh sach trong! Khong the sap xep.\n");
        return;
    }
    
    int choice;
    printf("\n--- Sap xep sinh vien ---\n");
    printf("1. Sap xep theo ID (tang dan)\n");
    printf("2. Sap xep theo ID (giam dan)\n");
    printf("3. Sap xep theo diem (tang dan)\n");
    printf("4. Sap xep theo diem (giam dan)\n");
    printf("Chon cach sap xep: ");
    scanf("%d", &choice);
    
    Student temp;
    
    switch (choice) {
        case 1: // Sắp xếp theo ID tăng dần
            for (int i = 0; i < studentCount - 1; i++) {
                for (int j = i + 1; j < studentCount; j++) {
                    if (students[i].id > students[j].id) {
                        temp = students[i];
                        students[i] = students[j];
                        students[j] = temp;
                    }
                }
            }
            printf("Da sap xep theo ID tang dan!\n");
            break;
            
        case 2: // Sắp xếp theo ID giảm dần
            for (int i = 0; i < studentCount - 1; i++) {
                for (int j = i + 1; j < studentCount; j++) {
                    if (students[i].id < students[j].id) {
                        temp = students[i];
                        students[i] = students[j];
                        students[j] = temp;
                    }
                }
            }
            printf("Da sap xep theo ID giam dan!\n");
            break;
            
        case 3: // Sắp xếp theo điểm tăng dần
            for (int i = 0; i < studentCount - 1; i++) {
                for (int j = i + 1; j < studentCount; j++) {
                    if (students[i].score > students[j].score) {
                        temp = students[i];
                        students[i] = students[j];
                        students[j] = temp;
                    }
                }
            }
            printf("Da sap xep theo diem tang dan!\n");
            break;
            
        case 4: // Sắp xếp theo điểm giảm dần
            for (int i = 0; i < studentCount - 1; i++) {
                for (int j = i + 1; j < studentCount; j++) {
                    if (students[i].score < students[j].score) {
                        temp = students[i];
                        students[i] = students[j];
                        students[j] = temp;
                    }
                }
            }
            printf("Da sap xep theo diem giam dan!\n");
            break;
            
        default:
            printf("Lua chon khong hop le!\n");
            return;
    }
}

// Chức năng 7: Thêm sinh viên (tương tự nhập sinh viên)
void addStudent() {
    inputStudent(); // Sử dụng lại hàm nhập sinh viên
}

// Chức năng 8: Xóa sinh viên
void deleteStudent() {
    if (studentCount == 0) {
        printf("\nDanh sach trong! Khong co sinh vien de xoa.\n");
        return;
    }
    
    int deleteId;
    printf("\n--- Xoa sinh vien ---\n");
    printf("Nhap ID sinh vien can xoa: ");
    scanf("%d", &deleteId);
    
    int found = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == deleteId) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Khong tim thay sinh vien co ID = %d\n", deleteId);
        return;
    }
    
    // Xác nhận xóa
    printf("Ban co chac muon xoa sinh vien:\n");
    printf("ID: %d, Ten: %s, Diem: %.2f\n", 
           students[found].id, 
           students[found].name, 
           students[found].score);
    printf("Nhan 1 de xac nhan, 0 de huy: ");
    int confirm;
    scanf("%d", &confirm);
    
    if (confirm == 1) {
        // Dịch chuyển các phần tử lên để lấp chỗ trống
        for (int i = found; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        printf("Da xoa sinh vien thanh cong!\n");
    }
    else {
        printf("Da huy thao tac xoa.\n");
    }
}

// Hàm sinh dữ liệu giả lập 10 sinh viên để test
void generateSampleData() {
    // Danh sách tên mẫu
    char sampleNames[10][MAX_NAME_LENGTH] = {
        "Nguyen Van An",
        "Tran Thi Binh",
        "Le Van Cuong",
        "Pham Thi Dung",
        "Hoang Van Em",
        "Vu Thi Phuong",
        "Do Van Giang",
        "Bui Thi Hoa",
        "Dang Van Khoa",
        "Ngo Thi Lan"
    };
    
    // Điểm mẫu
    float sampleScores[10] = {8.5, 7.2, 9.0, 6.8, 8.9, 7.5, 9.2, 6.5, 8.0, 7.8};
    
    studentCount = 0;
    for (int i = 0; i < 10; i++) {
        students[i].id = 1000 + i; // ID từ 1000 đến 1009
        strcpy(students[i].name, sampleNames[i]);
        students[i].score = sampleScores[i];
        studentCount++;
    }
    
    printf("Da sinh 10 sinh vien mau de test!\n");
}

// Hàm main - luồng chạy chương trình
int main() {
    int choice;
    
    // Khởi tạo chương trình
    printf("Chuong trinh quan ly sinh vien\n");
    printf("Ban co muon sinh du lieu mau (10 sinh vien)? (1: Co, 0: Khong): ");
    int generateData;
    scanf("%d", &generateData);
    
    if (generateData == 1) {
        generateSampleData();
    }
    
    // Vòng lặp menu chính - lặp lại cho đến khi chọn thoát
    while (1) {
        displayMenu(); // Hiển thị menu
        scanf("%d", &choice); // Nhập lựa chọn từ người dùng
        
        // Xử lý các chức năng dựa trên lựa chọn
        switch (choice) {
            case 1:
                inputStudent();
                break;
            case 2:
                printList();
                break;
            case 3:
                writeToFile();
                break;
            case 4:
                readFromFile();
                break;
            case 5:
                searchStudent();
                break;
            case 6:
                sortStudents();
                break;
            case 7:
                addStudent();
                break;
            case 8:
                deleteStudent();
                break;
            case 0:
                printf("\nCam on ban da su dung chuong trinh! Tam biet!\n");
                return 0; // Thoát chương trình
            default:
                printf("Lua chon khong hop le! Vui long chon lai.\n");
                break;
        }
    }
    
    return 0;
}

/*
 * GIAI THICH LUONG CHAY CHUONG TRINH:
 * 
 * 1. KHOI TAO:
 *    - Chương trình bắt đầu từ hàm main()
 *    - Hỏi người dùng có muốn sinh dữ liệu mẫu không
 *    - Nếu có, gọi hàm generateSampleData() để tạo 10 sinh viên giả lập
 * 
 * 2. VONG LAP MENU CHINH:
 *    - Vòng lặp while(1) chạy vô hạn cho đến khi người dùng chọn 0 (Thoát)
 *    - Mỗi lần lặp:
 *      a. Gọi displayMenu() để hiển thị menu các chức năng
 *      b. Đọc lựa chọn của người dùng bằng scanf()
 *      c. Sử dụng switch-case để xử lý từng chức năng:
 *         - Case 1: Nhập sinh viên mới
 *         - Case 2: In danh sách tất cả sinh viên
 *         - Case 3: Ghi danh sách vào file
 *         - Case 4: Đọc danh sách từ file
 *         - Case 5: Tìm kiếm sinh viên (theo ID hoặc tên)
 *         - Case 6: Sắp xếp danh sách (theo ID hoặc điểm)
 *         - Case 7: Thêm sinh viên (gọi lại hàm nhập)
 *         - Case 8: Xóa sinh viên khỏi danh sách
 *         - Case 0: Thoát chương trình (return 0)
 *         - Default: Báo lỗi nếu lựa chọn không hợp lệ
 * 
 * 3. LUU TRU DU LIEU:
 *    - Dữ liệu được lưu trong mảng students[] và biến studentCount
 *    - Mảng có tối đa MAX_STUDENTS (100) phần tử
 *    - Mỗi phần tử là một cấu trúc Student chứa: id, name, score
 * 
 * 4. XU LY FILE:
 *    - Khi ghi file: Ghi số lượng sinh viên, sau đó ghi từng sinh viên
 *    - Khi đọc file: Đọc số lượng, sau đó đọc từng sinh viên vào mảng
 * 
 * 5. KET THUC:
 *    - Khi người dùng chọn 0, chương trình in thông báo và return 0
 *    - Vòng lặp kết thúc, chương trình đóng
 */

