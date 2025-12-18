#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

// Cấu trúc dữ liệu sinh viên
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float score;
} Student;

// Mảng lưu trữ danh sách sinh viên
Student students[MAX_STUDENTS];
int studentCount = 0;

/**
 * Thêm một sinh viên mới vào danh sách
 * 
 * @param id Mã số sinh viên (phải là số nguyên dương)
 * @param name Tên sinh viên (chuỗi ký tự)
 * @param age Tuổi sinh viên (phải là số nguyên dương)
 * @param score Điểm số sinh viên (số thực từ 0.0 đến 10.0)
 * @return 0 nếu thêm thành công, -1 nếu ID đã tồn tại, -2 nếu danh sách đầy
 * 
 * Hàm này kiểm tra:
 * - ID có trùng với sinh viên đã có trong danh sách không
 * - Danh sách có còn chỗ trống không
 * Nếu tất cả điều kiện hợp lệ, sinh viên mới sẽ được thêm vào cuối danh sách.
 */
int addStudent(int id, const char* name, int age, float score) {
    // Kiểm tra danh sách đã đầy chưa
    if (studentCount >= MAX_STUDENTS) {
        return -2; // Danh sách đầy
    }
    
    // Kiểm tra ID có trùng không
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            return -1; // ID đã tồn tại
        }
    }
    
    // Thêm sinh viên mới
    students[studentCount].id = id;
    strncpy(students[studentCount].name, name, MAX_NAME_LENGTH - 1);
    students[studentCount].name[MAX_NAME_LENGTH - 1] = '\0';
    students[studentCount].age = age;
    students[studentCount].score = score;
    studentCount++;
    
    return 0; // Thành công
}

/**
 * Xóa một sinh viên khỏi danh sách theo ID
 * 
 * @param id Mã số sinh viên cần xóa
 * @return 0 nếu xóa thành công, -1 nếu không tìm thấy sinh viên với ID này
 * 
 * Hàm này tìm kiếm sinh viên có ID trùng khớp trong danh sách.
 * Nếu tìm thấy, sinh viên sẽ bị xóa và các sinh viên phía sau sẽ được
 * dịch chuyển lên để lấp đầy khoảng trống.
 */
int deleteStudent(int id) {
    // Tìm sinh viên có ID trùng khớp
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            // Dịch chuyển các sinh viên phía sau lên
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            return 0; // Xóa thành công
        }
    }
    
    return -1; // Không tìm thấy
}

// Hàm in danh sách sinh viên
void printStudents() {
    printf("Danh sách sau khi chỉnh sửa:\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].score);
    }
}

int main() {
    // Khởi tạo danh sách ban đầu
    addStudent(1, "An", 20, 8.0);
    addStudent(2, "Binh", 21, 7.5);
    addStudent(3, "Chi", 19, 9.0);
    
    printf("=== TEST CASE 1: Thêm sinh viên mới ===\n");
    int result1 = addStudent(4, "Dũng", 22, 6.5);
    if (result1 == 0) {
        printf("Thêm sinh viên ID=4 thành công\n");
    } else if (result1 == -1) {
        printf("Lỗi: ID=4 đã tồn tại\n");
    } else {
        printf("Lỗi: Danh sách đầy\n");
    }
    
    printf("\n=== TEST CASE 2: Xóa sinh viên ===\n");
    int result2 = deleteStudent(2);
    if (result2 == 0) {
        printf("Xóa sinh viên ID=2 thành công\n");
    } else {
        printf("Lỗi: Không tìm thấy sinh viên ID=2\n");
    }
    
    printf("\n=== TEST CASE 3: Thêm trùng ID ===\n");
    int result3 = addStudent(1, "An Khac", 25, 8.5);
    if (result3 == 0) {
        printf("Thêm sinh viên ID=1 thành công\n");
    } else if (result3 == -1) {
        printf("Lỗi: ID=1 đã tồn tại (đúng như mong đợi)\n");
    } else {
        printf("Lỗi: Danh sách đầy\n");
    }
    
    printf("\n=== TEST CASE 4: Xóa không tồn tại ===\n");
    int result4 = deleteStudent(99);
    if (result4 == 0) {
        printf("Xóa sinh viên ID=99 thành công\n");
    } else {
        printf("Lỗi: Không tìm thấy sinh viên ID=99 (đúng như mong đợi)\n");
    }
    
    printf("\n");
    printStudents();
    
    return 0;
}

