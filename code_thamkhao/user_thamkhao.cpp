// File tham khảo phần đăng ký & đăng nhập
// Chúng em tham khảo cấu trúc của phần này và kiểm tra ở phần đăng nhập
#include<iostream>
#include<fstream>
using namespace std;
class temp{
    string userName, Email, password;
    string searchName, searchPass, searchEmail;
    fstream file;
public:
    void login();
    void signUP();
    void forgot();
};
void temp::signUP(){
    cout<<"\nEnter Your User Name :: ";
    getline(cin,userName);
    cout<<"Enter Your Email Address :: ";
    getline(cin,Email);
    cout<<"Enter Your Password :: ";
    getline(cin,password);

    file.open("loginData.txt",ios :: out | ios :: app);
    file<<userName<<"*"<<Email<<"*"<<password<<endl;
    file.close();
}
void temp::login(){
    cout<<"----------LOGIN---------"<<endl;
    cout<<"Enter Your User Name :: "<<endl;
    getline(cin,searchName);
    cout<<"Enter Your Password :: "<<endl;
    getline(cin,searchPass);
    file.open("loginData.txt",ios :: in);
    while(getline(file,userName,'*') && getline(file,Email,'*') && getline(file,password,'\n')){
        if(userName == searchName){
            if(password == searchPass){
                cout<<"\nAccount Login Succesfull...!";
                cout<<"\nUsername :: "<<userName<<endl;
                cout<<"\nEmail :: "<<Email<<endl;
                return; // Thoát khỏi hàm sau khi tìm thấy tài khoản
            }else{
                cout<<"Password is Incorrect...!";
                return; // Thoát khỏi hàm sau khi xác nhận mật khẩu không chính xác
            }
        }
    }
    cout << "User not found...!" << endl;
    file.close();
}

void temp::forgot(){
    cout<<"\nEnter Your UserName :: ";
    getline(cin,searchName);
    cout<<"\nEnter Your Email Address :: ";
    getline(cin,searchEmail);

    file.open("loginData.txt",ios :: in);
    while(getline(file,userName,'*') && getline(file,Email,'*') && getline(file,password,'\n')){
        if(userName == searchName && Email == searchEmail){
            cout<<"\nAccount Found...!"<<endl;
            cout<<"Your Password :: "<<password<<endl;
            file.close();
            return; // Thoát khỏi hàm sau khi tìm thấy tài khoản và in mật khẩu
        }
    }
    cout << "User not found or incorrect email...!" << endl;
    file.close();
}

int main(){
    temp obj;
    char choice;
    do {
        cout<<"\n1- Login";
        cout<<"\n2- Sign-Up";
        cout<<"\n3- Forgot Password";
        cout<<"\n4- Exit";
        cout<<"\nEnter Your Choice :: ";
        cin>>choice;

        switch(choice){
            case '1':
                cin.ignore();
                obj.login();
                break;
            case '2':
                cin.ignore();
                obj.signUP();
                break;
            case '3':
                cin.ignore();
                obj.forgot();
                break;
            case '4':
                cout<<"Exiting program...";
                return 0;
                break;
            default:
                cout<<"Invalid Selection...!";
        }
    } while(choice != '4');

    return 0;
}
