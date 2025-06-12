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
        int SoLuongDaBan = 0;
    public:
        void nhap();
        void xuat() const;
        void nhapSoLuongDaBan();
        string getMaSP() const{
            return maSP;
        }
        string getTenSP() const{
            return tenSP;
        }
        string getDonVi() const{
            return donVi;
        }
        double getGiaNhap() const{ 
            return giaNhap; 
        }
        double getGiaBan() const{ 
            return giaBan; 
        }
        int getSoLuong() const{ 
            return soLuong; 
        }
        string getNgayNhap() const{ 
            return ngayNhap; 
        }
        int getSoLuongDaBan() const {
             return SoLuongDaBan;
        }
        void setSoLuongDaBan(int sl) {
            SoLuongDaBan = sl;
        }
           void setMaSP(const string &ma) {
            maSP = ma;
        }
        void setTenSP(const string &ten) {
            tenSP = ten;
        }
        void setDonVi(const string &dv) {
            donVi = dv;
        }
        void setGiaNhap(double gn) {
            giaNhap = gn;
        }
        void setGiaBan(double gb) {
            giaBan = gb;
        }
        void setSoLuong(int sl) {
            soLuong = sl;
        }
        void setNgayNhap(const string &ngay) {
            ngayNhap = ngay;
        }
        void setThongTin(string &ma, string &ten, string &dv, double &gn, double &gb, int &sl, string &ngay){
            maSP = ma;
            tenSP = ten;
            donVi = dv;
            giaNhap = gn;
            giaBan = gb;
            soLuong = sl;
            ngayNhap = ngay;
        }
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
                << setw(15) << ngayNhap
                << setw(15) << SoLuongDaBan << endl;
}

void QuanLiSanPham::nhapSoLuongDaBan(){
    int sl;
    cout << "Nhap so luong da ban cua san pham [" << maSP << " - " << tenSP << "]: ";
    cin >> sl;
    if (sl <= soLuong) {
        SoLuongDaBan += sl;
        soLuong -= sl;
        cout << "Da cap nhat so luong da ban cho san pham " << endl;
    } else {
        cout << "So luong da ban khong hop le (lon hon so luong hien co)!\n";
    }
}

// LỚP SẢN PHẨM
class SanPham:public QuanLiSanPham {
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
        void nhapSoLuongDaBan();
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
    cout << "\n            === DANH SACH SAN PHAM ===  \n";
    cout << left << setw(10) << "MaSP"
                << setw(20) << "Ten hang"
                << setw(10) << "Don vi"
                << setw(10) << "Gia nhap"
                << setw(10) << "Gia ban"
                << setw(10) << "So luong"
                << setw(15) << "Ngay nhap"
                << setw(15) << "Da ban" << endl;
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
        cout << "Thong tin san pham truoc khi sua:\n";
        danhSach[i].xuat();
        cout <<"Chon thong tin can sua:\n";
        cout <<"1. Ma san pham\n";
        cout <<"2. Ten san pham\n";
        cout <<"3. Don vi\n";
        cout <<"4. Gia nhap\n";
        cout <<"5. Gia ban\n";
        cout <<"6. So luong\n";
        cout <<"7. Ngay nhap\n";
        cout <<"0. Thoat\n";
        int choice;
        do {
            cout << "Nhap lua chon: ";
            cin >> choice;
            switch (choice) {
                case 1: {
                    string maMoi;
                    cout << "Nhap ma san pham moi: ";
                    cin >> maMoi;
                    danhSach[i].setMaSP(maMoi);
                    break;
                }
                case 2: {
                    string tenMoi;
                    cout << "Nhap ten san pham moi: ";
                    cin.ignore();
                    getline(cin, tenMoi);
                    danhSach[i].setTenSP(tenMoi);
                    break;
                }
                case 3: {
                    string dvMoi;
                    cout << "Nhap don vi moi: ";
                    cin.ignore();
                    getline(cin, dvMoi);
                    danhSach[i].setDonVi(dvMoi);
                    break;
                }
                case 4: {
                    double gnMoi;
                    cout << "Nhap gia nhap moi: ";
                    cin >> gnMoi;
                    danhSach[i].setGiaNhap(gnMoi);
                    break;
                }
                case 5: {
                    double gbMoi;
                    cout << "Nhap gia ban moi: ";
                    cin >> gbMoi;
                    danhSach[i].setGiaBan(gbMoi);
                    break;
                }
                case 6: {
                    int slMoi;
                    cout << "Nhap so luong moi: ";
                    cin >> slMoi;
                    danhSach[i].setSoLuong(slMoi);
                    break;
                }
                case 7: {
                    string ngayMoi;
                    cout << "Nhap ngay nhap moi (dd/mm/yyyy): ";
                    cin.ignore();
                    getline(cin, ngayMoi);
                    danhSach[i].setNgayNhap(ngayMoi);
                    break;
                }
                case 0:
                    return; // Thoat
                default:
                    cout << "Lua chon khong hop le!\n";
                }
            } while (choice != 0);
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
void SanPham::nhapSoLuongDaBan(){
    string ma;
    cout << "Nhap ma san pham de nhap so luong da ban: ";
    cin >> ma;
    for (int i = 0; i < soLuongSP; i++) {
        if (danhSach[i].getMaSP() == ma) {
            danhSach[i].nhapSoLuongDaBan();
            luuFile(); // lưu lại
            return;
        }
    }
    cout << "Khong tim thay san pham!\n";
}

void SanPham::baoCaoDoanhThu() const {
    double tongDoanhThu = 0;
    for (int i = 0; i < soLuongSP; i++) {
        double doanhThuSP = danhSach[i].getGiaBan() * danhSach[i].getSoLuongDaBan();
        tongDoanhThu += doanhThuSP;
        cout <<"San pham da ban duoc: "<<danhSach[i].getTenSP()<<" - "<< danhSach[i].getSoLuongDaBan() <<" -"<<" Gia: "<<danhSach[i].getGiaBan()<<endl;
    }
    cout << "Tong doanh thu san pham da ban duoc: " << fixed << setprecision(2) << tongDoanhThu << " VND\n";
}

void SanPham::hangTonKho() const {
    cout << "\n=== DANH SACH SAN PHAM CON TON KHO ===\n";
    bool found = false;
    cout << left << setw(10) << "MaSP"
                << setw(20) << "Ten hang"
                << setw(10) << "Don vi"
                << setw(10) << "Gia nhap"
                << setw(10) << "Gia ban"
                << setw(10) << "So luong"
                << setw(15) << "Ngay nhap"
                << setw(15) << "Da ban" << endl;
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
                << danhSach[i].getNgayNhap() << '\t'
                << danhSach[i].getSoLuongDaBan() << '\n'; 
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
    int slDaBan;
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
        inFile >> slDaBan;
        inFile.ignore(1);
        QuanLiSanPham sp;
        sp.setThongTin(ma, ten, dv, gn, gb, sl, ngay);
        sp.setSoLuongDaBan(slDaBan);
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
    ofstream out("taikhoan.txt", ios::app);
    if (out.is_open()) {
    out << nguoidung.tendangnhap << '\t'
        << nguoidung.matkhau << '\t'
        << nguoidung.vaitro << '\t'
        << nguoidung.ten << '\n';
    out.close();
    } else {
        cout << "Khong the mo file de luu tai khoan!\n";
    }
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
void docTaiKhoan(){
    ifstream in("taikhoan.txt");
    if (!in) return;
    SoLuongTK = 0;
    while (!in.eof()) {
        User u;
        getline(in, u.tendangnhap, '\t');
        getline(in, u.matkhau, '\t');
        getline(in, u.vaitro, '\t');
        getline(in, u.ten);
        if (!u.tendangnhap.empty())
            taikhoan[SoLuongTK++] = u;
    }
    in.close();
}

// Hàm trang chủ của admin
void TrangChuAdmin(User &admin){
    cout <<"\nChao admin " << admin.ten << "!\n";
    cout <<"Ban dang dang nhao voi tu cach la Quan Tri Vien\n";
    SanPham SP;
    SP.docFile();
    int choice1;
    do{
        cout << "\n";
        cout << ".=============================================.\n";
        cout << "|      === TRANG CHU QUAN TRI VIEN ===        |\n";
        cout << "|---------------------------------------------|\n";
        cout << "|        1. Them San Pham                     |\n";
        cout << "|        2. Hien thi danh sach                |\n";
        cout << "|        3. Sua san pham                      |\n";
        cout << "|        4. Xoa san pham                      |\n";
        cout << "|        5. Tim san pham                      |\n";
        cout << "|        6. Nhap so hang da ban               |\n";
        cout << "|        7. Bao cao doanh thu                 |\n";
        cout << "|        8. Hang ton kho                      |\n";
        cout << "|        9. Hang sap het                      |\n";
        cout << "|        0. Quay lai                          |\n";
        cout << ".=============================================.\n";
        cout << "Chon tinh nang: ";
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
                SP.nhapSoLuongDaBan();
                break;
            case 7: 
                SP.baoCaoDoanhThu();
                break;
            case 8:
                SP.hangTonKho();
                break;
            case 9:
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
        cout << "\n";
        cout << "          .=======================================.\n";
        cout << "          |       === TRANG CHU NHAN VIEN ===     |\n";
        cout << "          |---------------------------------------|\n";
        cout << "          |       1. Them san pham                |\n";
        cout << "          |       2. Danh sach san pham           |\n";
        cout << "          |       3. Tim san pham                 |\n";
        cout << "          |       4. Nhap so luong da ban         |\n";
        cout << "          |       0. Quay lai                     |\n";
        cout << "          .=======================================.\n";
        cout <<"           Chon tinh nang:       ";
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
            case 4:
                SP.nhapSoLuongDaBan();
                break;
            case 0:
                cout <<"Thoat chuong trinh";
                break;
            default: cout <<"Lua chon khong hop le!\n";
        }
    }while(choice2 != 0);
}
void ThongTin(){
    cout << " -----------------------------------------------" << endl;
    cout << "|           THONG TIN QUAN LY HE THONG          |" << endl;
    cout << "|-----------------------------------------------|" << endl;
    cout << "| Thanh vien:                                   |" << endl;
    cout << "|     Tran Huu Hieu             24DT1           |" << endl;
    cout << "|     Nguyen Thien Nhan         24VDT           |" << endl;
    cout << "| ----------------------------------------------|" << endl;
    cout << "|  Giang vien: Nguyen Duy Nhat Vien             |" << endl;
    cout << " -----------------------------------------------" << endl;
    cout << endl;
}
// Hàm main chính  
int main(){
    docTaiKhoan();
    int choice;
    while (true) {
        cout << "\n";
        cout << "            .======================================.\n";
        cout << "            |  === HE THONG QUAN LY HANG HOA  ===  |\n";
        cout << "            |--------------------------------------| \n";
        cout << "            |       1. Dang ky                     |\n";
        cout << "            |       2. Dang nhap                   |\n";
        cout << "            |       3. Thong tin quan ly he thong  |\n";
        cout << "            |       0. Thoat                       |\n";
        cout << "            .======================================. \n";
        cout << "            Moi ban chon tinh nang: ";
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
        }else if(choice == 3){
            ThongTin();
        } else {
            break;
        }
    }
    return 0;
}