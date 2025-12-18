#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cấu trúc dữ liệu để lưu thông tin sinh viên
struct SinhVien {
    int id;           // Mã số sinh viên
    char ten[50];     // Tên sinh viên
    int tuoi;         // Tuổi
    float diem;       // Điểm số
};

// Hàm đọc dữ liệu từ file và hiển thị danh sách sinh viên
void docFileSinhVien(const char* tenFile) {
    FILE *file;
    struct SinhVien sv;
    int dem = 0;  // Đếm số lượng sinh viên đã đọc
    
    // Bước 1: Mở file để đọc dữ liệu
    // Sử dụng chế độ "r" (read) để đọc file văn bản
    file = fopen(tenFile, "r");
    
    // Bước 2: Kiểm tra xem file có mở thành công không
    // Nếu file không tồn tại hoặc không thể mở, hiển thị thông báo lỗi
    if (file == NULL) {
        printf("Lỗi: Không thể mở file '%s'!\n", tenFile);
        printf("Vui lòng kiểm tra lại tên file hoặc đường dẫn.\n");
        return;
    }
    
    // Bước 3: Xác định tên lớp từ tên file để hiển thị tiêu đề phù hợp
    // Tìm vị trí của ký tự '.' để tách phần tên file (bỏ phần mở rộng .txt)
    char tenLop[50];
    strcpy(tenLop, tenFile);
    char *dauCham = strchr(tenLop, '.');
    if (dauCham != NULL) {
        *dauCham = '\0';  // Cắt bỏ phần mở rộng .txt
    }
    
    // Bước 4: Hiển thị tiêu đề danh sách sinh viên
    // Lấy ký tự cuối cùng của tên lớp (A, B, hoặc C) để hiển thị
    char kyTuLop = tenLop[strlen(tenLop) - 1];
    printf("Danh sách sinh viên lớp %c:\n", kyTuLop);
    
    // Bước 5: Đọc dữ liệu từ file theo từng dòng
    // Mỗi dòng trong file chứa thông tin của một sinh viên
    // Định dạng: ID Tên Tuổi Điểm (các trường cách nhau bởi khoảng trắng)
    while (fscanf(file, "%d %s %d %f", &sv.id, sv.ten, &sv.tuoi, &sv.diem) == 4) {
        // Bước 6: Hiển thị thông tin sinh viên đã đọc được
        // In ra màn hình theo định dạng: ID Tên Tuổi Điểm
        printf("%d %s %d %.1f\n", sv.id, sv.ten, sv.tuoi, sv.diem);
        dem++;  // Tăng biến đếm sau mỗi lần đọc thành công
    }
    
    // Bước 7: Kiểm tra xem có đọc được dữ liệu nào không
    if (dem == 0) {
        printf("File rỗng hoặc không có dữ liệu hợp lệ!\n");
    } else {
        printf("\nTổng số sinh viên: %d\n", dem);
    }
    
    // Bước 8: Đóng file sau khi đọc xong
    // Luôn nhớ đóng file để giải phóng tài nguyên và đảm bảo dữ liệu được lưu
    fclose(file);
}

int main() {
    char tenFile[100];  // Mảng ký tự để lưu tên file do người dùng nhập
    
    // Bước 1: Hiển thị lời nhắc và yêu cầu người dùng nhập tên file
    // Người dùng sẽ nhập tên file (ví dụ: classA.txt, classB.txt, classC.txt)
    printf("Nhập tên file: ");
    
    // Bước 2: Đọc tên file từ bàn phím
    // Sử dụng fgets để đọc cả dòng, sau đó loại bỏ ký tự xuống dòng nếu có
    fgets(tenFile, sizeof(tenFile), stdin);
    
    // Bước 3: Loại bỏ ký tự xuống dòng (\n) ở cuối chuỗi nếu có
    // Ký tự xuống dòng được thêm vào khi người dùng nhấn Enter
    int doDai = strlen(tenFile);
    if (doDai > 0 && tenFile[doDai - 1] == '\n') {
        tenFile[doDai - 1] = '\0';
    }
    
    // Bước 4: Gọi hàm đọc và hiển thị dữ liệu từ file
    // Hàm này sẽ xử lý việc mở file, đọc dữ liệu, và hiển thị kết quả
    docFileSinhVien(tenFile);
    
    return 0;
}

