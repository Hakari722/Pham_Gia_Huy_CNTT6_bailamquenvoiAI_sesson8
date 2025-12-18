#include <stdio.h>
#include <string.h>

// Cấu trúc lưu thông tin sinh viên
struct SinhVien {
    int id;
    char ten[50];
    int tuoi;
    float gpa;
};

// Hàm in danh sách sinh viên
void inDanhSach(struct SinhVien sv[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", sv[i].id, sv[i].ten, sv[i].tuoi, sv[i].gpa);
    }
}

// Hàm sắp xếp theo GPA giảm dần sử dụng Selection Sort
// THUẬT TOÁN SELECTION SORT:
// 1. Duyệt qua mảng từ đầu đến cuối
// 2. Tại mỗi vị trí i, tìm phần tử có GPA lớn nhất trong phần còn lại (từ i đến n-1)
// 3. Hoán đổi phần tử tại vị trí i với phần tử có GPA lớn nhất vừa tìm được
// 4. Lặp lại cho đến khi duyệt hết mảng
// Độ phức tạp: O(n²) - với n là số lượng phần tử
void sapXepTheoGPA(struct SinhVien sv[], int n) {
    int i, j;
    int max_idx;
    struct SinhVien temp;
    
    for (i = 0; i < n - 1; i++) {
        // Tìm vị trí của sinh viên có GPA lớn nhất trong đoạn [i, n-1]
        max_idx = i;
        for (j = i + 1; j < n; j++) {
            if (sv[j].gpa > sv[max_idx].gpa) {
                max_idx = j;
            }
        }
        
        // Hoán đổi phần tử tại vị trí i với phần tử có GPA lớn nhất
        if (max_idx != i) {
            temp = sv[i];
            sv[i] = sv[max_idx];
            sv[max_idx] = temp;
        }
    }
}

int main() {
    struct SinhVien danhSach[100];
    int n;
    
    printf("Nhap so luong sinh vien: ");
    scanf("%d", &n);
    
    // Nhập thông tin sinh viên
    for (int i = 0; i < n; i++) {
        printf("Nhap thong tin sinh vien thu %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &danhSach[i].id);
        printf("Ten: ");
        scanf("%s", danhSach[i].ten);
        printf("Tuoi: ");
        scanf("%d", &danhSach[i].tuoi);
        printf("GPA: ");
        scanf("%f", &danhSach[i].gpa);
    }
    
    // Sắp xếp theo GPA giảm dần
    sapXepTheoGPA(danhSach, n);
    
    // In danh sách sau khi sắp xếp
    printf("\nDanh sach sau khi sap xep:\n");
    inDanhSach(danhSach, n);
    
    return 0;
}

/* 
 * TEST CASE 1: GPA bằng nhau
 * Input: 
 *   1 An 20 8.0
 *   2 Binh 21 8.0
 *   3 Chi 19 8.0
 * Output: Giữ nguyên thứ tự ban đầu (hoặc bất kỳ thứ tự nào vì GPA bằng nhau)
 * 
 * TEST CASE 2: GPA tăng dần sẵn (cần sắp xếp ngược lại)
 * Input:
 *   1 An 20 7.5
 *   2 Binh 21 8.0
 *   3 Chi 19 9.0
 * Output:
 *   3 Chi 19 9.0
 *   2 Binh 21 8.0
 *   1 An 20 7.5
 * 
 * TEST CASE 3: GPA ngẫu nhiên
 * Input:
 *   1 An 20 8.0
 *   2 Binh 21 7.5
 *   3 Chi 19 9.0
 * Output:
 *   3 Chi 19 9.0
 *   1 An 20 8.0
 *   2 Binh 21 7.5
 */

