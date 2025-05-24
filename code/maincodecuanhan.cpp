#include<bits/stdc++.h>
using namespace std;
class Sanpham{
    protected:
        string MaHang, TenHang, DVT, NgaynhapGannhat;
        double GiaNhap, GiaBan;
        int SoluongTon;
    public:
        void NhapSP(){
            cin.ignore();
            cout <<"Nhap ma san pham : ";
            getline(cin, MaHang);
            cout <<"Nhap ten san pham : ";
            getline(cin, TenHang);
            cout <<"Nhap don vi tinh : ";
            getline(cin, DVT);
            cout <<"Gia nhap san pham : ";
            cin >> GiaNhap;
            cout <<"Gia ban san pham : ";
            cin >> GiaBan;
            cout <<"So luong ton : ";
            cin >> SoluongTon;
            cin.ignore();
            cout <<"Ngay nhap gan nhat : ";
            getline(cin, NgaynhapGannhat);
        }
        void HienthiSP() const {
            cout << left << setw(10) << MaHang << setw(20) << TenHang << setw(15) << DVT
            << setw(15) << GiaNhap << setw(15) << GiaBan << setw(15) << SoluongTon
            << setw(15) << NgaynhapGannhat << endl;
        }
        void ghiFile(ofstream &fout){
            fout << MaHang << "|" << TenHang <<"|"<< DVT <<"|" << GiaNhap <<"|"
                 << GiaBan <<"|"<< SoluongTon <<"|"<<NgaynhapGannhat << endl;
        }
        void docFile(ifstream &fin){
            getline(fin, MaHang,'|');
            getline(fin, TenHang,'|');
            getline(fin, DVT,'|');
            fin >> GiaNhap; 
            fin.ignore();
            fin >> GiaBan; 
            fin.ignore();
            fin >> SoluongTon;
            fin.ignore();
            getline(fin, NgaynhapGannhat);
        }
        string GetMahang() const {
            return MaHang;
        }
        int Getsoluong() const {
            return SoluongTon;
        }
        string GetTenhang()const {
            return TenHang;
        }
        void setMaHang(const string &ma) { MaHang = ma; }
        void setTenHang(const string &ten) { TenHang = ten; }
        void setDonViTinh(const string &dvt) { DVT = dvt; }
        void setGiaNhap(double gia) { GiaNhap = gia; }
        void setGiaBan(double gia) { GiaBan = gia; }
        void setSoLuongTon(int sl) { SoluongTon = sl; }
        void setNgayNhapGanNhat(const string &ngay) { NgaynhapGannhat = ngay; }

};
class QuanliSP : public Sanpham {
    private:
        vector<Sanpham> Danhsach;
    public:
        void GhiDanhsach(){
            ofstream fout("Sanpham.txt");
            for(auto &sp : Danhsach){
                sp.ghiFile(fout);
            }
            fout.close();
        }
        void DocDanhsach(){
            Danhsach.clear();
            ifstream fin("Sanpham.txt");
             while (!fin.eof()) {
            Sanpham sp;
            sp.docFile(fin);
            if (fin) Danhsach.push_back(sp);
        }
        fin.close();
    }
    void ThemSP(){
        Sanpham sp;
        cin.ignore();
        cout <<"Nhap ma san pham : ";
        string ma;
        getline(cin, ma);
        for (auto &item : Danhsach) {
            if (item.GetMahang() == ma) {
            cout << "Ma san pham da ton tai! Khong the them." << endl;
            return;
            }
        }
        sp = Sanpham(); 
        sp.setMaHang(ma); 
        cout <<"Nhap ten san pham : ";
        string ten;
        getline(cin, ten);
        sp.setTenHang(ten);

        cout <<"Nhap don vi tinh : ";
        string dvt;
        getline(cin, dvt);
        sp.setDonViTinh(dvt);

        double gianhap, giaban;
        int soluong;
        string ngay;
        cout <<"Gia nhap san pham : ";
        cin >> gianhap;
        sp.setGiaNhap(gianhap);
        cout <<"Gia ban san pham : ";
        cin >> giaban;
        sp.setGiaBan(giaban);

        cout <<"So luong ton : ";
        cin >> soluong;
        sp.setSoLuongTon(soluong);

        cin.ignore();
        cout <<"Ngay nhap gan nhat : ";
        getline(cin, ngay);
        sp.setNgayNhapGanNhat(ngay);
        
        Danhsach.push_back(sp);
        ofstream fout("Sanpham.txt", ios::app);
        sp.ghiFile(fout);
        fout.close();
}

    void HienthiDS(){
        cout << left << setw(10) << "MA" << setw(20) << "TEN SAN PHAM" << setw(15) << "DON VI TINH" 
             << setw(15) << "GIA NHAP" << setw(15) << "GIA BAN" << setw(15) << "SO LUONG TON" << setw(15) <<"NGAY NHAP GAN NHAT" << endl;
        for(auto &sp : Danhsach){
            sp.HienthiSP();
        }
    }
    void TimSP(){
        string spcantim;
        cout <<"Nhap ma hoac ten cua san pham can tim : ";
        cin.ignore();
        getline(cin, spcantim);
        for(auto &sp : Danhsach){
            if(sp.GetMahang() == spcantim || sp.GetTenhang() == spcantim){
                sp.HienthiSP();
                return;
            }
        }
        cout << "Khong tim thay san pham!";
    }
    void XoaSP(){
        string spcanxoa;
        cout <<"Nhap ma hoac ten san pham can xoa : ";
        cin.ignore();
        getline(cin, spcanxoa);
        for(auto i = Danhsach.begin(); i != Danhsach.end(); ++i){
            if(i->GetMahang() == spcanxoa || i->GetTenhang() == spcanxoa){
                Danhsach.erase(i);
                GhiDanhsach();
                cout <<"Da xoa!" << endl;
                return;
            }
        }
        cout <<"Khong tim thay san pham";
    }
    void SuaSP(){
        string spcansua;
        cout <<"Nhap ma hoac ten san pham can sua thong tin : ";
        cin.ignore();
        getline(cin, spcansua);
        for(auto &sp : Danhsach){
            if(sp.GetMahang() == spcansua || sp.GetTenhang() == spcansua){
            int choice;
            do{
            cout <<"Chon thong tin can sua" << endl;
            cout <<"1. Ten" << endl;
            cout <<"2. Don vi tinh" << endl;
            cout <<"3. Gia nhap" << endl;
            cout <<"4. Gia ban" << endl;
            cout <<"5. So luong ton" << endl;
            cout <<"6. Ngay nhap gan nhat" << endl;
            cout <<"0. Thoat" << endl;
            cout <<"Nhap lua chon : ";
            cin >> choice;
            cin.ignore();
            switch(choice){
                case 1: {
                    string ten;
                    cout <<"Nhap ten san pham : ";
                    getline(cin, ten);
                    sp.setTenHang(ten);
                    break;
                }
                case 2: {
                    string dvt;
                    cout <<"Nhap don vi tinh : ";
                    getline(cin, dvt);
                    sp.setDonViTinh(dvt);
                    break;
                }
                case 3: {
                    double gia;
                    cout <<"Nhap gia nhap : ";
                    cin >> gia;
                    sp.setGiaNhap(gia);
                    break;
                }
                case 4: {
                    double gia;
                    cout <<"Nhap gia ban : ";
                    cin >> gia;
                    sp.setGiaBan(gia);
                    break;
                }
                case 5: {
                    int sl;
                    cout <<"Nhap so luong ton : ";
                    cin >> sl;
                    sp.setSoLuongTon(sl);
                    break;
                }
                case 6: {
                    string ngay;
                    cout <<"Nhap ngay nhap gan nhat : ";
                    getline(cin, ngay);
                    sp.setNgayNhapGanNhat(ngay);
                    break;
                }
                
            }
        } while(choice != 0);
        GhiDanhsach();
        return;
        }
        }
          cout <<"Khong tim thay san pham!";
    }
    void ThongkehangSaphet(){
        cout <<"Cac san pham sap het hang :" << endl;
        for(auto &sp : Danhsach){
            if(sp.Getsoluong() <= 10) 
            sp.HienthiSP();
        }
    }
    void ThongkehangConnhieu(){
        cout <<"Cac san pham con nhieu : " << endl;
        for(auto &sp : Danhsach){
            if(sp.Getsoluong() >= 100)
            sp.HienthiSP();
        }
    }
};
int main(){
    QuanliSP ql;
    int choice;
    do{
        cout <<"1. Them san pham" << endl;
        cout <<"2. Hien thi danh sach san pham" << endl;
        cout <<"3. Tim san pham" << endl;
        cout <<"4. Xoa san pham" << endl;
        cout <<"5. Sua thong tin san pham" << endl;
        cout <<"6. Thong ke san pham sap het" << endl;
        cout <<"7. Thong ke san pham con nhieu" << endl;
        cout <<"0. Thoat" << endl;
        cout <<"Nhap lua chon : ";
        cin >> choice;
        switch(choice){
            case 1: 
                ql.DocDanhsach();
                ql.ThemSP();
                break;
            case 2:
                ql.DocDanhsach();
                ql.HienthiDS();
                break;
            case 3:
                ql.DocDanhsach();
                ql.TimSP();
                break;
            case 4:
                ql.DocDanhsach();
                ql.XoaSP();
                break;
            case 5:
                ql.DocDanhsach();
                ql.SuaSP();
                break;
            case 6:
                ql.DocDanhsach();
                ql.ThongkehangSaphet();
                break;
            case 7:
                ql.DocDanhsach();
                ql.ThongkehangConnhieu();
                break;
        }
    } while(choice != 0);
    return 0;
}
