#include <stdio.h>

#define MAX_STUDENTS 5
#define MAX_NAME_LENGTH 50

// Cấu trúc sinh viên
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

// Hàm nhập thông tin sinh viên
int nhapSinhVien(Student *sv) {
    return scanf("%d %s %d %f", &sv->id, sv->name, &sv->age, &sv->gpa);
}

// Hàm in thông tin sinh viên
void inSinhVien(Student sv) {
    printf("%d %s %d %.1f\n", sv.id, sv.name, sv.age, sv.gpa);
}

// Hàm in tiêu đề bảng
void inTieuDe() {
    printf("ID Name Age GPA\n");
}

int main() {
    Student danhSach[MAX_STUDENTS];
    int soLuong = 0;
    
    // Nhập thông tin các sinh viên (tối đa 5)
    for (int i = 0; i < MAX_STUDENTS; i++) {
        if (nhapSinhVien(&danhSach[soLuong]) == 4) {
            soLuong++;
        } else {
            break; // Dừng nếu không đọc được dữ liệu hợp lệ
        }
    }
    
    // In tiêu đề và danh sách sinh viên
    inTieuDe();
    for (int i = 0; i < soLuong; i++) {
        inSinhVien(danhSach[i]);
    }
    
    return 0;
}
