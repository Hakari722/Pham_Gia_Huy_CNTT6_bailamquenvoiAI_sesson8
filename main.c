#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 100
#define MAX_ID_LENGTH 20

// Cấu trúc sinh viên
typedef struct {
    char id[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    float score;
} Student;

// Mảng lưu danh sách sinh viên
Student students[MAX_STUDENTS];
int studentCount = 0;

// Hàm thêm sinh viên vào danh sách (ví dụ)
void addStudent(const char* id, const char* name, float score) {
    if (studentCount < MAX_STUDENTS) {
        strcpy(students[studentCount].id, id);
        strcpy(students[studentCount].name, name);
        students[studentCount].score = score;
        studentCount++;
    }
}

// Hàm hiển thị danh sách sinh viên lên màn hình
void displayStudents() {
    if (studentCount == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }
    
    printf("\n========== DANH SACH SINH VIEN ==========\n");
    printf("STT\tMa SV\t\tHo Ten\t\t\tDiem\n");
    printf("--------------------------------------------\n");
    
    for (int i = 0; i < studentCount; i++) {
        printf("%d\t%s\t\t%s\t\t%.2f\n", 
                i + 1, 
                students[i].id, 
                students[i].name, 
                students[i].score);
    }
    
    printf("--------------------------------------------\n");
    printf("Tong so sinh vien: %d\n", studentCount);
    printf("==========================================\n\n");
}

// Hàm lưu danh sách sinh viên vào file students.txt
int saveToFile(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Khong the mo file de ghi!\n");
        return 0; // Lỗi
    }
    
    // Ghi tiêu đề (header)
    fprintf(file, "STT\tMa SV\t\tHo Ten\t\t\tDiem\n");
    fprintf(file, "--------------------------------------------\n");
    
    // Ghi từng sinh viên vào file
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%d\t%s\t\t%s\t\t%.2f\n", 
                i + 1, 
                students[i].id, 
                students[i].name, 
                students[i].score);
    }
    
    // Ghi tổng số sinh viên
    fprintf(file, "--------------------------------------------\n");
    fprintf(file, "Tong so sinh vien: %d\n", studentCount);
    
    fclose(file);
    printf("Da luu %d sinh vien vao file %s thanh cong!\n", studentCount, filename);
    return 1; // Thành công
}

int main() {
    // Thêm một số sinh viên mẫu
    addStudent("SV001", "Nguyen Van A", 8.5);
    addStudent("SV002", "Tran Thi B", 9.0);
    addStudent("SV003", "Le Van C", 7.5);
    addStudent("SV004", "Pham Thi D", 8.0);
    addStudent("SV005", "Hoang Van E", 9.5);
    
    // Hiển thị danh sách sinh viên lên màn hình
    displayStudents();
    
    // Lưu danh sách vào file
    if (saveToFile("students.txt")) {
        printf("File students.txt da duoc tao thanh cong!\n");
    } else {
        printf("Co loi xay ra khi luu file!\n");
        return 1;
    }
    
    return 0;
}


