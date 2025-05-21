#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;
#define MAX 1000
#define MAX_KH 100

// Phan dang ky, dang nhap tai khoan dung bang class
class User{
    private:
        string tendangnhap, matkhau, ten, vaitro;
    public:
        void DangKy();
        void DangNhap();
};
User khachhang[MAX_KH];
int SoLuongKH = 0;
void User::DangKy(){
    if(SoLuongKH > MAX_KH){
        cout << "He thong da day tai khoan !" << endl;
    }
    cout <<"Dang ky tai khoan moi: \n";
    cout <<"Ten dang nhap: ";
    cin >>tendangnhap;
    cout <<"Mat khau: ";
    cin >> matkhau;
    cout <<"Vai tro: ";
    cin >> vaitro;
    cout <<"Ten nguoi dung: ";
    cin >> ten;
    cin.ignore();
    getline(cin,ten);
    khachhang[SoLuongKH++] = *this;
    ofstream file("DuLieuTaiKhoan.txt", ios :: out | ios :: app);
    file << tendangnhap <<" " <<matkhau<<" "<<vaitro<<" "<<ten<<endl;
    file.close();
    cout <<"Dang ky tai khoan thanh cong !\n";
}
int main(){
    User kh;
    int choice;
    do{
        cout <<"\n1. Dang ky";
        cout <<"\n2. Dang nhap";
        cout <<"\n0. Thoat";
        cin >> choice;
        switch(choice){
            case 1:  
                kh.DangKy();
                break;
            case 2:
                cout <<"Chua update";
                break;
            case 0:
                break;
            default:
                cout <<"Errol";
        }
    } while (choice != 0);
    return 0;
}