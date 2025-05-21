#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;
#define MAX 1000
#define MAX_KH 100

// Phan dang ky, dang nhap tai khoan dung bang class
struct User{
    string tendangnhap;
    string matkhau;
    string ten;
    string vaitro;
};
User khachhang[MAX_KH];
int SoLuongKH = 0;
void DangKy(){
    if(SoLuongKH > MAX_KH){
        cout << "He thong da day tai khoan !" << endl;
    }
    User nguoidung;
    cout <<"Dang ky tai khoan moi: \n";
    cout <<"Ten dang nhap: ";
    cin >> nguoidung.tendangnhap;
    cout <<"Mat khau: ";
    cin >> nguoidung.matkhau;
    cout <<"Vai tro: ";
    cin >> nguoidung.vaitro;
    cout <<"Ten nguoi dung: ";
    cin >> nguoidung.ten;
    cin.ignore();
    getline(cin,nguoidung.ten);
    khachhang[SoLuongKH++] = nguoidung;
    ofstream file("DuLieuTaiKhoan.txt", ios :: out | ios :: app);
    file << nguoidung.tendangnhap <<" " <<nguoidung.matkhau<<" "<<nguoidung.vaitro<<" "<<nguoidung.ten<<endl;
    file.close();
    cout <<"Dang ky tai khoan thanh cong !\n";
}
int main(){
    int choice;
    do{
        cout <<"\n1. Dang ky";
        cout <<"\n2. Dang nhap";
        cout <<"\n0. Thoat" << endl;
        cin >> choice;
        switch(choice){
            case 1:  
                DangKy();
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