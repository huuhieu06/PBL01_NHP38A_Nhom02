#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <vector>
#include <iomanip>
using namespace std;
#define MAX 1000
#define MAX_TK 100

class SanPham{
    protected:
        string MaHang;
        string TenHang;
        string DVT;
        string NgayNhapHang;
        int SoLuong;
    public:
        void NhapSanPham(); 
        void HienThiSanPham() const;
        void ghiFile(ofstream &fout) const;  // ghi vào file stream
        void docFile(ifstream &fin);          // đọc từ file stream
        string GetMahang() const { return MaHang; }
        string GetTenhang() const { return TenHang; }
        int Getsoluong() const { return SoLuong; }
        void SetTenhang(const string &ten) { TenHang = ten; }
        void SetDVT(const string &dvt) { DVT = dvt; }
        void SetSoLuong(int sl) { SoLuong = sl; }
};

void SanPham::NhapSanPham(){
    cin.ignore();
    cout <<"Nhap ma san pham : ";
    getline(cin, MaHang);
    cout <<"Nhap ten san pham : ";
    getline(cin, TenHang);
    cout <<"Nhap don vi tinh : ";
    getline(cin, DVT);
    cout <<"So luong san pham : ";
    cin >> SoLuong;
    cin.ignore();
    cout <<"Ngay nhap gan nhat : ";
    getline(cin, NgayNhapHang);
}

void SanPham::ghiFile(ofstream &fout) const {
    if (fout.is_open()) {
        fout << MaHang << "|" << TenHang <<"|"<< DVT <<"|" << SoLuong <<"|"<< NgayNhapHang << endl;
    }
}

void SanPham::docFile(ifstream &fin){
    if(fin.eof()) return;
    getline(fin, MaHang,'|');
    getline(fin, TenHang,'|');
    getline(fin, DVT,'|');
    fin >> SoLuong;
    fin.ignore();
    getline(fin, NgayNhapHang);
}

void SanPham::HienThiSanPham() const {
    cout << left << setw(10) << MaHang << setw(20) << TenHang << setw(15) << DVT << setw(15) << SoLuong
         << setw(15) << NgayNhapHang << endl;
}

class QuanLiNhapXuat : public SanPham{
    private:
        vector<SanPham> Danhsach;
        string MaGiaoDich;
    public:
        void ThemSanPham();
        void NhapHang();
        void XuatHang();
        void BaoCaoLichSu();
        void DoanhThuNgay();
        void GhiDanhSach();
        void DocDanhSach();
};

void QuanLiNhapXuat::GhiDanhSach() {
    ofstream fout("danhsachNX.txt");
    for (const auto &sp : Danhsach) {
        sp.ghiFile(fout);
    }
    fout.close();
}

void QuanLiNhapXuat::DocDanhSach() {
    Danhsach.clear();
    ifstream fin("danhsachNX.txt");
    while (true) {
        SanPham sp;
        sp.docFile(fin);
        if (!fin) break;
        Danhsach.push_back(sp);
    }
    fin.close();
}

void QuanLiNhapXuat::ThemSanPham() {
    SanPham sp;
    sp.NhapSanPham();
    Danhsach.push_back(sp);
    GhiDanhSach();
}
void QuanLiNhapXuat::NhapHang() {
    DocDanhSach();  // Đọc danh sách hiện tại từ file
    cout << "Nhap ma giao dich nhap hang: ";
    cin.ignore();
    getline(cin, MaGiaoDich);

    string maHangNhap;
    int soLuongNhap;
    cout << "Nhap ma san pham can nhap: ";
    getline(cin, maHangNhap);

    bool timThay = false;
    for (auto &sp : Danhsach) {
        if (sp.GetMahang() == maHangNhap) {
            cout << "Nhap so luong can nhap: ";
            cin >> soLuongNhap;
            sp.SetSoLuong(sp.Getsoluong() + soLuongNhap);
            GhiDanhSach();
            cout << "Cap nhat so luong thanh cong!\n";
            timThay = true;
            ofstream ls("lichsu.txt", ios::app);
            if (ls.is_open()) {
                ls << MaGiaoDich << " | " << sp.GetMahang() << " | " << sp.GetTenhang() << " | " << soLuongNhap << " | Nhap" << endl;
                ls.close();
            }
            break;
        }
    }

    if (!timThay) {
        cout << "Khong tim thay san pham voi ma: " << maHangNhap << endl;
    }
}

void QuanLiNhapXuat::XuatHang() {
    DocDanhSach();
    cout << "Nhap ma giao dich: ";
    cin >> MaGiaoDich;
    string maHang;
    int soLuong;
    cout << "Nhap ma hang can xuat: ";
    cin >> maHang;
    cout << "Nhap so luong: ";
    cin >> soLuong;

    bool found = false;
    for (auto &sp : Danhsach) {
        if (sp.GetMahang() == maHang) {
            if (sp.Getsoluong() >= soLuong) {
                sp.SetSoLuong(sp.Getsoluong() - soLuong);
                GhiDanhSach();
                found = true;
                cout << "Xuat hang thanh cong!\n";
                ofstream ls("lichsu.txt", ios::app);
                if (ls.is_open()) {
                    ls << MaGiaoDich << " | " << sp.GetMahang() << " | " << sp.GetTenhang() << " | " << soLuong << " | Xuat" << endl;
                    ls.close();
                }
            } else {
                cout << "Khong du so luong de xuat!\n";
                return;
            }
            break;
        }
    }
    if (!found) {
        cout << "Khong tim thay ma hang!\n";
    }
    GhiDanhSach();
}

void QuanLiNhapXuat::BaoCaoLichSu() {
    ifstream fin("lichsu.txt");
    if (!fin.is_open()) {
        cout << "Khong the mo file lichsu.txt\n";
        return;
    }
    cout << left << setw(15) << "Ma Giao Dich" 
         << setw(15) << "Ma Hang" 
         << setw(25) << "Ten Hang" 
         << setw(10) << "So Luong" 
         << setw(10) << "Loai" << endl;
    cout << string(75, '-') << endl;

    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    fin.close();
}

class QuanLiSanPham : public SanPham {
    private:
        vector<SanPham> DanhSachSP;
    public:
        void HienThiDanhSach();
        void TimSanPham();
        void XoaSanPham();
        void SuaSanPham();
        void ThongKeHangSapHet();
        void ThongKeHangTon();
        void GhiDanhSach();
        void DocDanhSach();
};

void QuanLiSanPham::GhiDanhSach() {
    ofstream fout("danhsachSP.txt");
    for (const auto &sp : DanhSachSP) {
        sp.ghiFile(fout);
    }
    fout.close();
}

void QuanLiSanPham::DocDanhSach() {
    DanhSachSP.clear();
    ifstream fin("danhsachSP.txt");
    while (true) {
        SanPham sp;
        sp.docFile(fin);
        if (!fin) break;
        DanhSachSP.push_back(sp);
    }
    fin.close();
}

void QuanLiSanPham::HienThiDanhSach() {
    cout << left << setw(10) << "MaHang" << setw(20) << "TenHang" << setw(15) << "DVT"
         << setw(15) << "SoLuong" << setw(15) << "NgayNhapHang" << endl;
    for (const auto &sp : DanhSachSP) {
        sp.HienThiSanPham();
    }
}

void QuanLiSanPham::TimSanPham() {
    string Ma_Ten;
    cout << "Nhap ma hoac ten san pham can tim: ";
    cin.ignore();
    getline(cin, Ma_Ten);
    for (const auto &sp : DanhSachSP) {
        if (sp.GetMahang() == Ma_Ten || sp.GetTenhang() == Ma_Ten) {
            cout << "San pham tim thay:\n";
            sp.HienThiSanPham();
            return;
        }
    }
    cout << "Khong tim thay san pham!" << endl;
}

void QuanLiSanPham::XoaSanPham() {
    string Ma_Ten;
    cout << "Nhap ma hoac ten san pham can xoa: ";
    cin.ignore();
    getline(cin, Ma_Ten);
    for (auto it = DanhSachSP.begin(); it != DanhSachSP.end(); ++it) {
        if (it->GetMahang() == Ma_Ten || it->GetTenhang() == Ma_Ten) {
            DanhSachSP.erase(it);
            GhiDanhSach();
            cout << "Da xoa san pham!" << endl;
            return;
        }
    }
    cout << "Khong tim thay san pham!" << endl;
}

void QuanLiSanPham::SuaSanPham() {
    string Ma_Ten;
    cout << "Nhap ma hoac ten san pham can sua: ";
    cin.ignore();
    getline(cin, Ma_Ten);
    for (auto &sp : DanhSachSP) {
        if (sp.GetMahang() == Ma_Ten || sp.GetTenhang() == Ma_Ten) {
            int choice;
            do {
                cout << "Chon thong tin can sua:\n";
                cout << "1. Ten\n2. DVT\n3. So luong\n0. Quay lai\n";
                cin >> choice;
                cin.ignore();
                switch (choice) {
                    case 1: {
                        string ten;
                        cout << "Nhap ten moi: ";
                        getline(cin, ten);
                        sp.SetTenhang(ten);
                        break;
                    }
                    case 2: {
                        string dvt;
                        cout << "Nhap DVT moi: ";
                        getline(cin, dvt);
                        sp.SetDVT(dvt);
                        break;
                    }
                    case 3: {
                        int sl;
                        cout << "Nhap so luong moi: ";
                        cin >> sl;
                        sp.SetSoLuong(sl);
                        cin.ignore();
                        break;
                    }
                    case 0:
                        return;
                    default:
                        cout << "Lua chon khong hop le!" << endl;
                }
            } while (choice != 0);
            GhiDanhSach();
            return;
        }
    }
    cout << "Khong tim thay san pham!" << endl;
}

void QuanLiSanPham::ThongKeHangSapHet() {
    DocDanhSach();
    cout << "Cac san pham sap het hang (so luong <= 10):\n";
    cout << left << setw(10) << "MaHang" << setw(20) << "TenHang" << setw(15) << "DVT"
         << setw(15) << "SoLuong" << setw(15) << "NgayNhapHang" << endl;
    for (const auto &sp : DanhSachSP) {
        if (sp.Getsoluong() <= 10) {
            sp.HienThiSanPham();
        }
    }
}

void QuanLiSanPham::ThongKeHangTon() {
    DocDanhSach();
    cout << "Cac san pham con nhieu (so luong >= 100):\n";
    cout << left << setw(10) << "MaHang" << setw(20) << "TenHang" << setw(15) << "DVT"
         << setw(15) << "SoLuong" << setw(15) << "NgayNhapHang" << endl;
    for (const auto &sp : DanhSachSP) {
        if (sp.Getsoluong() >= 100) {
            sp.HienThiSanPham();
        }
    }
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
    if(SoLuongTK >= MAX_TK){
        cout << "He thong da day tai khoan !" << endl;
        return;
    }
    User nguoidung;
    cout <<"Dang ky tai khoan moi: \n";
    cout <<"Ten dang nhap: ";
    cin >> nguoidung.tendangnhap;
    cout <<"Mat khau: ";
    cin >> nguoidung.matkhau;
    cout <<"Vai tro (admin/nhanvien): ";
    cin >> nguoidung.vaitro;
    cout <<"Ten nguoi dung: ";
    cin.ignore();
    getline(cin,nguoidung.ten);
    taikhoan[SoLuongTK++] = nguoidung;
    cout <<"Dang ky tai khoan thanh cong !\n";
}

// Hàm đăng nhập tài khoản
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
            return i; // trả về index user
        }
    }
    cout << "Dang nhap that bai!\n";
    return -1;
}

// Menu cho admin
void TrangChuAdmin(QuanLiSanPham &SP, QuanLiNhapXuat &NX){
    int chon;
    do {
        cout << "\n--- Menu Admin ---\n";
        cout << "1. Quan ly san pham\n";
        cout << "2. Quan ly nhap xuat\n";
        cout << "0. Dang xuat\n";
        cout << "Lua chon cua ban: ";
        cin >> chon;
        switch(chon){
            case 1: {
                int chonSP;
                do {
                    cout << "\n--- Quan ly san pham ---\n";
                    cout << "1. Them san pham\n";
                    cout << "2. Xoa san pham\n";
                    cout << "3. Sua san pham\n";
                    cout << "4. Tim san pham\n";
                    cout << "5. Hien thi danh sach san pham\n";
                    cout << "6. Thong ke hang sap het\n";
                    cout << "7. Thong ke hang con nhieu\n";
                    cout << "0. Quay lai\n";
                    cout << "Lua chon: ";
                    cin >> chonSP;
                    switch(chonSP){
                        case 1: SP.DocDanhSach(); SP.NhapSanPham(); SP.GhiDanhSach(); break;
                        case 2: SP.DocDanhSach(); SP.XoaSanPham(); break;
                        case 3: SP.DocDanhSach(); SP.SuaSanPham(); break;
                        case 4: SP.DocDanhSach(); SP.TimSanPham(); break;
                        case 5: SP.DocDanhSach(); SP.HienThiDanhSach(); break;
                        case 6: SP.ThongKeHangSapHet(); break;
                        case 7: SP.ThongKeHangTon(); break;
                        case 0: break;
                        default: cout << "Lua chon khong hop le.\n";
                    }
                } while(chonSP != 0);
                break;
            }
            case 2: {
                int chonNX;
                do {
                    cout << "\n--- Quan ly nhap xuat ---\n";
                    cout << "1. Them san pham\n";
                    cout << "2. Nhap hang\n";
                    cout << "3. Xuat hang\n";
                    cout << "4. Bao cao lich su\n";
                    cout << "0. Quay lai\n";
                    cout << "Lua chon: ";
                    cin >> chonNX;
                    switch(chonNX){
                        case 1: NX.DocDanhSach(); NX.ThemSanPham(); break;
                        case 2: NX.NhapHang(); break;
                        case 3: NX.XuatHang(); break;
                        case 4: NX.BaoCaoLichSu(); break;
                        case 0: break;
                        default: cout << "Lua chon khong hop le.\n";
                    }
                } while(chonNX != 0);
                break;
            }
            case 0:
                cout << "Dang xuat...\n";
                break;
            default:
                cout << "Lua chon khong hop le.\n";
        }
    } while(chon != 0);
}

// Menu cho nhân viên
void TrangChuNhanVien(QuanLiSanPham &SP, QuanLiNhapXuat &NX){
    int chon;
    do {
        cout << "\n--- Menu Nhan Vien ---\n";
        cout << "1. Quan ly san pham\n";
        cout << "2. Quan ly nhap xuat\n";
        cout << "0. Dang xuat\n";
        cout << "Lua chon cua ban: ";
        cin >> chon;
        switch(chon){
            case 1: {
                int chonSP;
                do {
                    cout << "\n--- Quan ly san pham ---\n";
                    cout << "1. Tim san pham\n";
                    cout << "2. Hien thi danh sach san pham\n";
                    cout << "3. Thong ke hang sap het\n";
                    cout << "4. Thong ke hang con nhieu\n";
                    cout << "0. Quay lai\n";
                    cout << "Lua chon: ";
                    cin >> chonSP;
                    switch(chonSP){
                        case 1: SP.DocDanhSach(); SP.TimSanPham(); break;
                        case 2: SP.DocDanhSach(); SP.HienThiDanhSach(); break;
                        case 3: SP.ThongKeHangSapHet(); break;
                        case 4: SP.ThongKeHangTon(); break;
                        case 0: break;
                        default: cout << "Lua chon khong hop le.\n";
                    }
                } while(chonSP != 0);
                break;
            }
            case 2: {
                int chonNX;
                do {
                    cout << "\n--- Quan ly nhap xuat ---\n";
                    cout << "1. Nhap hang\n";
                    cout << "2. Xuat hang\n";
                    cout << "3. Bao cao lich su\n";
                    cout << "0. Quay lai\n";
                    cout << "Lua chon: ";
                    cin >> chonNX;
                    switch(chonNX){
                        case 1: NX.NhapHang(); break;
                        case 2: NX.XuatHang(); break;
                        case 3: NX.BaoCaoLichSu(); break;
                        case 0: break;
                        default: cout << "Lua chon khong hop le.\n";
                    }
                } while(chonNX != 0);
                break;
            }
            case 0:
                cout << "Dang xuat...\n";
                break;
            default:
                cout << "Lua chon khong hop le.\n";
        }
    } while(chon != 0);
}

int main() {
    QuanLiSanPham QLSP;
    QuanLiNhapXuat QLNX;

    // Ví dụ khởi tạo: đọc dữ liệu từ file để thao tác
    QLSP.DocDanhSach();
    QLNX.DocDanhSach();

    while (true) {
        int chon;
        cout << "\n1. Dang ky\n2. Dang nhap\n0. Thoat\nLua chon: ";
        cin >> chon;
        if (chon == 1) {
            DangKy();
        } else if (chon == 2) {
            int idx = DangNhap();
            if (idx != -1) {
                if (taikhoan[idx].vaitro == "admin") {
                    TrangChuAdmin(QLSP, QLNX);
                } else {
                    TrangChuNhanVien(QLSP, QLNX);
                }
            }
        } else if (chon == 0) {
            cout << "Thoat chuong trinh.\n";
            break;
        } else {
            cout << "Lua chon khong hop le.\n";
        }
    }
    return 0;
}
