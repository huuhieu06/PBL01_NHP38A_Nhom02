#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;
#define MAX 1000
#define MAX_TK 100
 class QuanLiNhapXuat{

};










class QuanLiSanPham{
    private:

    public:
        void ThemSanPham();
        void HienThiDanhSach();
        void TimSanPham();
        void XoaSanPham();
        void SuaSanPham();
        void ThongKeHnagSapHet();
        void ThongKeHangTon();
};
void
class SanPham{
    private:
        string MaHang;
        string TenHang;
        string DVT;
        string NgayNhapHang;
        int SoLuong;
    public:
        void ThemSanPham(); // chua lam
        void HienThiSanPham();
        void ghiFile(const string &tenFile);
        void xuatFile(const string &tenFile);
};
// Hàm để hiện thị file danh sách hàng hóa đã nhập từ file txttxt
void SanPham::xuatFile(const string &tenFile){
    ofstream fout(tenFile, ios::app);
    if(!fout){
        cout <<"Khong mo duoc file :((";
        return;
    }
    fout << MaHang <<" ";
    fout << TenHang <<" ";
    fout << DVT <<" ";
    fout << SoLuong <<" ";
    fout << NgayNhapHang <<endl;
    fout.close();
}
// Hàm lưu lại thông tin hàng hóa vào file txttxt
void SanPham::ghiFile(const string &tenFile){
    ifstream fin(tenFile);
    if (!fin) {
       cout << "Khong the mo file de doc." << endl;
       return;
    }   
    getline(fin, MaHang, ' ');
    getline(fin, TenHang, ' ');
    getline(fin, DVT, ' ');
    fin >> SoLuong;
    fin.ignore();
    getline(fin, NgayNhapHang);
    fin.close();
}
// Hàm hiển thị sản phẩm  
void SanPham::HienThiSanPham() {
    cout << "Ma san pham: " << MaHang <<" ";
    cout << "Ten san pham: " << TenHang <<" ";
    cout << "Don vi tinh: " << DVT <<" ";
    cout << "So luong: " << SoLuong <<" ";
    cout << "Ngay nhap hang: " << NgayNhapHang << endl;
}


// DANG KI & DANG NHAP (HuuHieu)
struct User{
    string tendangnhap;
    string matkhau;
    string ten;
    string vaitro;
};
User taikhoan[MAX_TK];
int SoLuongTK = 0;
// Hàm đăng ký tài khoản 
void DangKy(){
    if(SoLuongTK > MAX_TK){
        cout << "He thong da day tai khoan !" << endl;
    }
    User nguoidung;
    cout <<"Dang ky tai khoan moi: \n";
    cout <<"Ten dang nhap: ";
    cin >> nguoidung.tendangnhap;
    cout <<"Mat khau: ";
    cin >> nguoidung.matkhau;
    cout <<"Vai tro ( admin/nhanvien ): ";
    cin >> nguoidung.vaitro;
    cout <<"Ten nguoi dung: ";
    cin.ignore();
    getline(cin,nguoidung.ten);
    taikhoan[SoLuongTK++] = nguoidung;
    cout <<"Dang ky tai khoan thanh cong !\n";
}
// Hàm đăng nhập tài khoản sử dụng kiểu dữ liệu int 
int DangNhap(){
    string tendangnhap, matkhau;
    cout << "Dang nhap:\n";
    cout << "Ten dang nhap: ";
    cin >> tendangnhap;
    cout << "Mat khau: ";
    cin >> matkhau;
    for(int i=0; i < SoLuongTK; i++){
        if(taikhoan[i].tendangnhap == tendangnhap && taikhoan[i].matkhau == matkhau){
            cout << "Dang nhap thanh cong !\n";
            return i;
        }
    }
    cout <<"Dang nhap that bai !\n";
    return -1;
}
// Hàm trang chủ của admin
void TrangChuAdmin(User &admin){
    cout <<"\nChao admin " << admin.ten << "!\n";
    cout <<"Ban dang dang nhao voi tu cach la Quan Tri Vien\n";
    SanPham SP;
    QuanLiNhapXuat QLNX;
    int choice1;
    do{
        cout <<"\n=== TRANG CHU QUAN TRI VIEN ===\n";
        cout <<"1. Quan Ly San Pham\n";
        cout <<"2. Quan Ly Nhap Hang \n";
        cout <<"3. Quan Ly Xuat Hang\n";
        cout <<"4. Tim kiem va thong ke\n";
        cout <<"5. Bao cao hang hoa\n";
        cout <<"0. Quay lai\n";
        cout <<"Chon tinh nang: \n";
        cin >> choice1;
        switch (choice1){
            case 1: break;
            case 2: break;
            case 3: break;
            case 4: break; 
            case 5: break;
            case 0: break;
            default: cout <<"Lua chon khong hop le!\n";
        }
    }while(choice1 != 0);
}
// Hàm trang chủ của nhân viên 
void TrangChuNhanVien(const User &nhanvien){
    cout <<"\nChao nhan vien " << nhanvien.ten << "!\n";
    cout <<"Ban dang dang nhap voi tu cach la Nhan Vien\n";
    SanPham SP;
    int choice2;
    do{
        cout <<"\n=== TRANG CHU NHAN VIEN ===\n";
        cout << "1. Them san pham\n";
        cout << "2. Danh sach san pham\n";
        cout << "3. Xoa san pham\n";
        cout << "0. Quay lai\n";
        cin >> choice2;
        switch(choice2){
            case 1: 
                SP.ThemSanPham();
                SP.ghiFile("danhsachSP.txt");
                break;
            case 2:
                SP.xuatFile("danhsachSp.txt");
                SP.HienThiSanPham();
                break;
            case 3: break;
            case 0: break;
            default: cout <<"Lua chon khong hop le!\n";
        }
    }while(choice2 != 0);
}
// Hàm main chính  
int main(){
    int choice;
    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Dang ky\n2. Dang nhap\n0. Thoat\nChon: ";
        cin >> choice;
        if (choice == 1){
            DangKy();
        } else if (choice == 2){
            int index = DangNhap();
            if (index != -1){
                if (taikhoan[index].vaitro == "admin"){
                    TrangChuAdmin(taikhoan[index]);
                } else {
                    TrangChuNhanVien(taikhoan[index]);
                }
            }
        } else {
            break;
        }
    }
    return 0;
}