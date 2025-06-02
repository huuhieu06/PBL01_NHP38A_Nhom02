#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;
#define MAX 1000
#define MAX_TK 100

class QuanLiSanPham {
    private:
        string maSP, tenSP, donVi, ngayNhap;
        double giaNhap, giaBan;
        int soLuong;
    public:
        void nhap();
        void xuat() const;
        void sua();
        string getMaSP() const { return maSP; }
        string getTenSP() const { return tenSP; }
        string getDonVi() const { return donVi; }
        double getGiaNhap() const { return giaNhap; }
        double getGiaBan() const { return giaBan; }
        int getSoLuong() const { return soLuong; }
        string getNgayNhap() const { return ngayNhap; }
        void setThongTin(string &ma, string &ten, string &dv, double &gn, double &gb, int &sl, string &ngay);
    };
void QuanLiSanPham::nhap(){
    cout << "Nhap ma hang: ";
    cin >> maSP;
    cin.ignore();
    cout << "Nhap ten hang: ";
    getline(cin, tenSP);
    cout << "Nhap don vi tinh (cai/hop/kg...): ";
    getline(cin, donVi);
    cout << "Nhap gia nhap: ";
    cin >> giaNhap;
    cout << "Nhap gia ban: ";
    cin >> giaBan;
    cout << "Nhap so luong ton kho: ";
    cin >> soLuong;
    cin.ignore();
    cout << "Nhap ngay nhap gan nhat (dd/mm/yyyy): ";
    getline(cin, ngayNhap);
}
void QuanLiSanPham::xuat() const {
    cout << left << setw(10) << maSP
                << setw(20) << tenSP
                << setw(10) << donVi
                << setw(10) << fixed << setprecision(2) << giaNhap
                << setw(10) << fixed << setprecision(2) << giaBan
                << setw(10) << soLuong
                << setw(15) << ngayNhap << endl;
}
void QuanLiSanPham::sua(){
     cout << "[SUA] San pham " << maSP << ":\n";
            nhap();
}
void QuanLiSanPham::setThongTin(string &ma, string &ten, string &dv, double &gn, double &gb, int &sl, string &ngay){
        maSP = ma;
        tenSP = ten;
        donVi = dv;
        giaNhap = gn;
        giaBan = gb;
        soLuong = sl;
        ngayNhap = ngay;
}

// LỚP SẢN PHẨMPHẨM
class SanPham{
    private:
        QuanLiSanPham danhSach[MAX];
        int soLuongSP;
    public:
        SanPham() {
            soLuongSP = 0;
        }
        void themSanPham();
        void hienThiDanhSach() const;
        void suaSanPham();
        void xoaSanPham();
        void timSanPham() const;
        void baoCaoDoanhThu() const ;
        void hangTonKho() const;
        void hangSapHet() const;
        void luuFile() const;
        void docFile();
};
void SanPham::themSanPham(){
    if (soLuongSP >= MAX){
        cout << "Danh sach day!\n";
        return;
    }
    cout << "\n=== Them san pham thu " << soLuongSP + 1 << " ===\n";
    danhSach[soLuongSP].nhap();
    soLuongSP++;
    luuFile(); // lưu lại sau khi thêm
}
void SanPham::hienThiDanhSach() const{
    cout << "\n       === DANH SACH SAN PHAM ===\n";
    cout << left << setw(10) << "MaSP"
                << setw(20) << "Ten hang"
                << setw(10) << "Don vi"
                << setw(10) << "Gia nhap"
                << setw(10) << "Gia ban"
                << setw(10) << "So luong"
                << setw(15) << "Ngay nhap" << endl;
        for (int i = 0; i < soLuongSP; i++) {
            danhSach[i].xuat();
        }
}
void SanPham::suaSanPham(){
    string ma;
    cout << "Nhap ma san pham can sua: ";
    cin >> ma;
    for (int i = 0; i < soLuongSP; i++) {
        if (danhSach[i].getMaSP() == ma) {
            danhSach[i].sua();
            luuFile();
            return;
        }
    }
    cout << "Khong tim thay san pham!\n";
}
void SanPham::xoaSanPham(){
    string ma;
    cout << "Nhap ma san pham can xoa: ";
    cin >> ma;
    for (int i = 0; i < soLuongSP; i++) {
        if (danhSach[i].getMaSP() == ma) {
            for (int j = i; j < soLuongSP - 1; j++) {
                danhSach[j] = danhSach[j + 1];
            }
            soLuongSP--;
            cout << "Da xoa san pham!\n";
            luuFile();
            return;
        }
    }
    cout << "Khong tim thay san pham!\n";
}

void SanPham::timSanPham() const {
    string key;
    cout << "Nhap ma hoac ten san pham can tim: ";
    cin.ignore();
    getline(cin, key);
    bool found = false;
    cout << left << setw(10) << "MaSP"
                << setw(20) << "Ten hang"
                << setw(10) << "Don vi"
                << setw(10) << "Gia nhap"
                << setw(10) << "Gia ban"
                << setw(10) << "So luong"
                << setw(15) << "Ngay nhap" << endl;
    for (int i = 0; i < soLuongSP; i++) {
        if (danhSach[i].getMaSP() == key || danhSach[i].getTenSP().find(key) != string::npos) {
            danhSach[i].xuat();
            found = true;
        }
    }
    if (!found) cout << "Khong tim thay san pham!\n";
}

void SanPham::baoCaoDoanhThu() const {
    double tongDoanhThu = 0;
    for (int i = 0; i < soLuongSP; i++) {
        double doanhThuSP = danhSach[i].getGiaBan() * danhSach[i].getSoLuong();
        tongDoanhThu += doanhThuSP;
    }
    cout << "Tong doanh thu (theo so luong hien co): " << fixed << setprecision(2) << tongDoanhThu << " VND\n";
}

void SanPham::hangTonKho() const {
    cout << "\n=== DANH SACH SAN PHAM CON TON KHO ===\n";
    bool found = false;
    for (int i = 0; i < soLuongSP; i++) {
        if (danhSach[i].getSoLuong() > 0) {
            danhSach[i].xuat();
            found = true;
        }
    }
    if (!found) cout << "Khong co san pham nao ton kho.\n";
}

void SanPham::hangSapHet() const {
    cout << "\n=== DANH SACH SAN PHAM SAP HET ===\n";
    bool found = false;
    for (int i = 0; i < soLuongSP; i++) {
        if (danhSach[i].getSoLuong() > 0 && danhSach[i].getSoLuong() < 5) {
            danhSach[i].xuat();
            found = true;
        }
    }
    if (!found) cout << "Khong co san pham nao sap het.\n";
}


void SanPham::luuFile() const { 
    ofstream outFile("sanpham.txt");
    if (!outFile) {
        cout << "Khong the mo file de ghi!\n";
        return;
    }

    for (int i = 0; i < soLuongSP; i++){
        outFile << danhSach[i].getMaSP() << '\t'
                << danhSach[i].getTenSP() << '\t'
                << danhSach[i].getDonVi() << '\t'
                << danhSach[i].getGiaNhap() << '\t'
                << danhSach[i].getGiaBan() << '\t'
                << danhSach[i].getSoLuong() << '\t'
                << danhSach[i].getNgayNhap() << '\n';
    }
    outFile.close();
    cout << "Da luu danh sach vao file sanpham.txt\n";
}

void SanPham::docFile() {
    ifstream inFile("sanpham.txt");
    if (!inFile) {
        cout << "Chua co file sanpham.txt de doc!\n";
        return;
    }
    soLuongSP = 0;
    string ma, ten, dv, ngay;
    double gn, gb;
    int sl;

    while (getline(inFile, ma, '\t')) {
        if (ma.empty()) break;
        getline(inFile, ten, '\t');
        getline(inFile, dv, '\t');
        inFile >> gn;
        inFile.ignore(1); // skip tab
        inFile >> gb;
        inFile.ignore(1); // skip tab
        inFile >> sl;
        inFile.ignore(1); // skip tab
        getline(inFile, ngay);

        QuanLiSanPham sp;
        sp.setThongTin(ma, ten, dv, gn, gb, sl, ngay);
        danhSach[soLuongSP++] = sp;
    }
    inFile.close();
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
    int choice1;
    do{
        cout <<"\n=== TRANG CHU QUAN TRI VIEN ===\n";
        cout <<"1. Them San Pham\n";
        cout <<"2. Hien thi danh sach\n";
        cout <<"3. Sua san pham \n";
        cout <<"4. Xoa san pham\n";
        cout <<"5. Tim san pham\n";
        cout <<"6. Bao cao doanh thu\n";
        cout <<"7. Hang ton kho\n";
        cout <<"8. Hang sap het\n";
        cout <<"0. Quay lai\n";
        cout <<"Chon tinh nang: \n";
        cin >> choice1;
        switch (choice1){
            case 1: 
                SP.themSanPham();
                break;
            case 2:
                SP.hienThiDanhSach();
                break;
            case 3:
                SP.suaSanPham();
                break;
            case 4: 
                SP.xoaSanPham();
                break; 
            case 5: 
                SP.timSanPham();
                break;
            case 6:
                SP.baoCaoDoanhThu();
                break;
            case 7: 
                SP.hangTonKho();
                break;
            case 8:
                SP.hangSapHet();
                break;
            case 0:
                cout <<"Thoat chuong trinh";
                break;
            default: cout <<"Lua chon khong hop le!\n";
        }
    }while(choice1 != 0);
}
// Hàm trang chủ của nhân viên 
void TrangChuNhanVien(const User &nhanvien){
    cout <<"\nChao nhan vien " << nhanvien.ten << "!\n";
    cout <<"Ban dang dang nhap voi tu cach la Nhan Vien\n";
    SanPham SP;
    SP.docFile();
    int choice2;
    do{
        cout <<"\n=== TRANG CHU NHAN VIEN ===\n";
        cout << "1. Them san pham\n";
        cout << "2. Danh sach san pham\n";
        cout << "3. Tim san pham\n";
        cout << "0. Quay lai\n";
        cin >> choice2;
        switch(choice2){
            case 1: 
                SP.themSanPham();
                break;
            case 2:
                SP.hienThiDanhSach();
                break;
            case 3: 
                SP.timSanPham();
                break;
            case 0:
                cout <<"Thoat chuong trinh";
                break;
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