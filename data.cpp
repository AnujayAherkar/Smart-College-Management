#include <iostream>
#include <fstream>
using namespace std;
class temp
{   
    private: 

    string userName,Email,Password;
    string searchName,searchPass,searchEmail;
    fstream file;
    public:
    void login();
    void signup();
    void forgot();

}obj;
int main()
{
    char choice;
    cout<<"\n1- Login";
    cout<<"\n2- Sign-Up";
    cout<<"\n3- Forgot Password";
    cout<<"\n4- Exit";
    cout<<"\nEnter The Choice :: ";
    cin>>choice;

    switch(choice)
    {
        case '1':
             obj.login();
            cout<<"\nLogin";
            break;
        case '2':
             obj.signup();
            cout<<"\nSign-Up";
            break;
        case '3':
             obj.forgot();
            cout<<"\nForgot Password";
            break;
        case '4':
            return 0;
            cout<<"\nExit";
            break;
        default:
            cout<<"\nInvalid Choice";
    }
}
void temp :: signup()
{
    cout<<"\nEnter The User Name :: ";
    cin>>userName;
    cout<<"\nEnter The Email :: ";
    cin>>Email;
    cout<<"\nEnter The Password :: ";
    cin>>Password;

    file.open("data.txt",ios::out | ios::app);
    file<<userName<<" "<<Email<<" "<<Password<<endl;
    file.close();
    cout<<"\n\nAccount Created Successfully";
}
void temp :: login()
{
    
    cout<<"------------LOGIN------------"<<endl;
    cout<<"\nEnter Your Username :: "<<endl;
    cin>>searchName;
    cout<<"\nEnter The Password :: "<<endl;
    cin>>searchPass;

    file.open("data.txt",ios :: in);
    getline(file,userName,'*');
    getline(file,Email,'*');
    getline(file,Password,'\n');

    while(!file.eof())
    {
      if(userName == searchName)
      {
        if(Password == searchPass)
        {
            cout<<"\nAccount Login Successfully....!";
            cout<<"\nUsername :: "<<userName<<endl;
            cout<<"\nEmail :: "<<Email<<endl;
        }else{
            cout<<"Password is Incorrect.....!";
        }
     }
    getline(file,userName,'*');
    getline(file,Email,'*');
    getline(file,Password,'\n'); 
    }
    file.close(); 
}
void temp :: forgot()
{
 cout<<"\nEnter Your Username :: ";
 getline(cin,userName);
 cout<<"\nEnter Your Email Address :: ";
 getline(cin,Email);
 
file.open("LoginData.txt",ios :: in);
getline(file,userName,'*');
getline(file,Email,'*');
getline(file,Password,'\n');

while(!file.eof())
{
    if(userName == searchName)
    {
        if(Email == searchEmail)
        {
            cout<<"\nAccount Found....!"<<endl;
            cout<<"\nYour Password :: "<<Password<<endl;
        }else{
            cout<<"\nNot Found.....!\n";
        }
        }else{
            cout<<"\nNot Found......!\n";
        }
    }
    file.close();
  }
