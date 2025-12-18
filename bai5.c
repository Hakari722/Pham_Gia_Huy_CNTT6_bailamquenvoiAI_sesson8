#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

// Cấu trúc sinh viên
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

// Cấu trúc quản lý sinh viên
typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentManager;

// Khởi tạo Student Manager
void initStudentManager(StudentManager *sm) {
    sm->count = 0;
}

// Thêm sinh viên vào danh sách
void addStudent(StudentManager *sm, int id, const char *name, int age, float gpa) {
    if (sm->count < MAX_STUDENTS) {
        sm->students[sm->count].id = id;
        strcpy(sm->students[sm->count].name, name);
        sm->students[sm->count].age = age;
        sm->students[sm->count].gpa = gpa;
        sm->count++;
    }
}

/**
 * Tìm kiếm sinh viên theo ID
 * 
 * Hàm này thực hiện tìm kiếm sinh viên trong danh sách dựa trên ID được cung cấp.
 * Nếu tìm thấy, hàm sẽ in thông tin chi tiết của sinh viên.
 * Nếu không tìm thấy, hàm sẽ thông báo "Không tìm thấy".
 * 
 * @param sm Con trỏ đến StudentManager chứa danh sách sinh viên
 * @param id ID của sinh viên cần tìm kiếm
 * @return 1 nếu tìm thấy sinh viên, 0 nếu không tìm thấy
 */
int searchStudentByID(StudentManager *sm, int id) {
    // Kiểm tra ID hợp lệ (không âm)
    if (id < 0) {
        printf("Không tìm thấy\n");
        return 0;
    }
    
    // Duyệt qua danh sách sinh viên để tìm ID khớp
    for (int i = 0; i < sm->count; i++) {
        if (sm->students[i].id == id) {
            printf("Kết quả tìm kiếm:\n");
            printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
                   sm->students[i].id,
                   sm->students[i].name,
                   sm->students[i].age,
                   sm->students[i].gpa);
            return 1;
        }
    }
    
    // Không tìm thấy sinh viên
    printf("Không tìm thấy\n");
    return 0;
}

// Hàm nhập ID cần tìm
int inputSearchID() {
    int id;
    printf("Nhập ID cần tìm: ");
    scanf("%d", &id);
    return id;
}

// Test case 1: ID tồn tại
void testCase1_ExistingID(StudentManager *sm) {
    printf("\n=== Test Case 1: ID tồn tại ===\n");
    int id = 2;
    printf("Nhập ID cần tìm: %d\n", id);
    searchStudentByID(sm, id);
}

// Test case 2: ID không tồn tại
void testCase2_NonExistingID(StudentManager *sm) {
    printf("\n=== Test Case 2: ID không tồn tại ===\n");
    int id = 999;
    printf("Nhập ID cần tìm: %d\n", id);
    searchStudentByID(sm, id);
}

// Test case 3: ID âm
void testCase3_NegativeID(StudentManager *sm) {
    printf("\n=== Test Case 3: ID âm ===\n");
    int id = -1;
    printf("Nhập ID cần tìm: %d\n", id);
    searchStudentByID(sm, id);
}

int main() {
    // Khởi tạo Student Manager
    StudentManager sm;
    initStudentManager(&sm);
    
    // Thêm một số sinh viên mẫu
    addStudent(&sm, 1, "An", 20, 8.5);
    addStudent(&sm, 2, "Bình", 21, 7.5);
    addStudent(&sm, 3, "Chi", 19, 9.0);
    addStudent(&sm, 4, "Dũng", 22, 8.0);
    
    // Chế độ tương tác: Nhập ID từ người dùng
    printf("=== Chế độ tương tác ===\n");
    int searchID = inputSearchID();
    searchStudentByID(&sm, searchID);
    
    // Chạy các test case
    printf("\n=== Chạy các test case ===\n");
    testCase1_ExistingID(&sm);
    testCase2_NonExistingID(&sm);
    testCase3_NegativeID(&sm);
    
    return 0;
}

