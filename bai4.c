#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    float score;
} Student;

// Hàm đọc dữ liệu từ file students.txt và lưu vào mảng Student
int readStudentsFromFile(Student students[], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Khong the mo file %s\n", filename);
        return 0;
    }
    
    int count = 0;
    while (count < MAX_STUDENTS && fscanf(file, "%d %s %d %f", 
                                           &students[count].id,
                                           students[count].name,
                                           &students[count].age,
                                           &students[count].score) == 4) {
        count++;
    }
    
    fclose(file);
    return count;
}

// Hàm in danh sách sinh viên ra màn hình
void printStudents(Student students[], int count) {
    printf("Danh sach doc tu file:\n");
    for (int i = 0; i < count; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].score);
    }
}

int main() {
    Student students[MAX_STUDENTS];
    int count;
    
    // Đọc dữ liệu từ file
    count = readStudentsFromFile(students, "students.txt");
    
    // In danh sách ra màn hình
    if (count > 0) {
        printStudents(students, count);
    } else {
        printf("Khong co du lieu de hien thi.\n");
    }
    
    return 0;
}

