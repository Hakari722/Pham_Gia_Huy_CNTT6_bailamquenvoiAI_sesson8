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

// Mảng lưu trữ sinh viên
Student students[MAX_STUDENTS];
int studentCount = 0;

/**
 * Hàm tìm kiếm sinh viên theo ID
 * 
 * @param id ID của sinh viên cần tìm kiếm
 * @return Con trỏ đến sinh viên nếu tìm thấy, NULL nếu không tìm thấy
 * 
 * Hàm này duyệt qua mảng students để tìm sinh viên có ID khớp với id được truyền vào.
 * Nếu tìm thấy, hàm trả về con trỏ đến sinh viên đó. Nếu không tìm thấy, hàm trả về NULL.
 */
Student* searchStudentByID(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL;
}

/**
 * Hàm nhập ID cần tìm và hiển thị kết quả
 * 
 * Hàm này yêu cầu người dùng nhập ID cần tìm kiếm, sau đó gọi hàm searchStudentByID
 * để tìm kiếm sinh viên. Nếu tìm thấy, hàm in ra thông tin sinh viên (ID, Name, Age, GPA).
 * Nếu không tìm thấy, hàm in ra thông báo "Không tìm thấy".
 */
void inputAndSearchStudent() {
    int searchID;
    printf("Nhập ID cần tìm: ");
    scanf("%d", &searchID);
    
    Student* found = searchStudentByID(searchID);
    
    printf("Kết quả tìm kiếm: ");
    if (found != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("Không tìm thấy\n");
    }
}

/**
 * Hàm thêm sinh viên vào danh sách (để test)
 */
void addStudent(int id, const char* name, int age, float gpa) {
    if (studentCount < MAX_STUDENTS) {
        students[studentCount].id = id;
        strcpy(students[studentCount].name, name);
        students[studentCount].age = age;
        students[studentCount].gpa = gpa;
        studentCount++;
    }
}

/**
 * Test case 1: Tìm kiếm ID tồn tại
 */
void testCase1_ExistingID() {
    printf("\n=== Test Case 1: ID tồn tại ===\n");
    studentCount = 0; // Reset danh sách
    
    // Thêm một số sinh viên mẫu
    addStudent(1, "An", 20, 8.5);
    addStudent(2, "Bình", 21, 7.5);
    addStudent(3, "Chi", 19, 9.0);
    
    int searchID = 2;
    Student* found = searchStudentByID(searchID);
    
    if (found != NULL && found->id == 2) {
        printf("✓ PASS: Tìm thấy sinh viên ID %d - Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("✗ FAIL: Không tìm thấy sinh viên ID %d\n", searchID);
    }
}

/**
 * Test case 2: Tìm kiếm ID không tồn tại
 */
void testCase2_NonExistingID() {
    printf("\n=== Test Case 2: ID không tồn tại ===\n");
    studentCount = 0; // Reset danh sách
    
    // Thêm một số sinh viên mẫu
    addStudent(1, "An", 20, 8.5);
    addStudent(2, "Bình", 21, 7.5);
    addStudent(3, "Chi", 19, 9.0);
    
    int searchID = 5;
    Student* found = searchStudentByID(searchID);
    
    if (found == NULL) {
        printf("✓ PASS: Không tìm thấy sinh viên ID %d (đúng như mong đợi)\n", searchID);
    } else {
        printf("✗ FAIL: Tìm thấy sinh viên không mong muốn với ID %d\n", searchID);
    }
}

/**
 * Test case 3: Tìm kiếm ID âm
 */
void testCase3_NegativeID() {
    printf("\n=== Test Case 3: ID âm ===\n");
    studentCount = 0; // Reset danh sách
    
    // Thêm một số sinh viên mẫu
    addStudent(1, "An", 20, 8.5);
    addStudent(2, "Bình", 21, 7.5);
    addStudent(3, "Chi", 19, 9.0);
    
    int searchID = -1;
    Student* found = searchStudentByID(searchID);
    
    if (found == NULL) {
        printf("✓ PASS: Không tìm thấy sinh viên với ID âm (%d) (đúng như mong đợi)\n", searchID);
    } else {
        printf("✗ FAIL: Tìm thấy sinh viên với ID âm (%d) - không mong muốn\n", searchID);
    }
}

int main() {
    // Khởi tạo dữ liệu mẫu
    addStudent(1, "An", 20, 8.5);
    addStudent(2, "Bình", 21, 7.5);
    addStudent(3, "Chi", 19, 9.0);
    addStudent(4, "Dũng", 22, 8.0);
    
    printf("=== Chương trình quản lý sinh viên ===\n");
    printf("Danh sách sinh viên hiện có:\n");
    for (int i = 0; i < studentCount; i++) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    
    // Chạy các test cases
    testCase1_ExistingID();
    testCase2_NonExistingID();
    testCase3_NegativeID();
    
    // Chức năng tìm kiếm tương tác
    printf("\n=== Chức năng tìm kiếm ===\n");
    inputAndSearchStudent();
    
    return 0;
}


