#include <iostream>
#include <fstream>
#include <string.h>
using namespace std;

class ERP
{
    public:
    int count;
    string userID, Password, ID, PASS;
    string ruserID, rPassword, rID, rPASS;
    

    public:
       void login()
       {
        system("cls");
        cout<<"\t\t\t Please Enter The Username and Password : "<<endl;
        cout<<"\t\t\t USERNAME: ";
        cin>>userID;
        cout<<"\t\t\t PASSWORD: ";
        cin>>Password;
    
        ifstream input("records.txt");
    
        while(input>>ID>>PASS)
        {
            if(ID==userID && PASS==Password)
            {
                count=1;
                system("cls");
            }
        }input.close();
    
        if(count==1)
        {
            cout<<userID<<"\n YOUR LOGIN IS SUCCESSFUL \n THANKS FOR LOGGING IN !!! \n";
            main();
        }
        else{
            cout<<"\n LOGIN ERROR \n PLEASE CHECK YOUR USERNAME AND PASSWORD\n";
            main();
        }
       }
        void registration()
        {
            system("cls");
            cout<<"\t\t\t Enter The Username : ";
            cin>>ruserID;
            cout<<"\t\t\t Enter The Password : ";
            cin>>rPassword;
        
            ofstream f1("records.txt", ios::app);
            f1<<ruserID<<' '<<rPassword<<endl;
            system("cls");
            cout<<"\t\t\t REGISTRATION IS SUCCESSFUL \n";
            main();
        }
          void forgot()
          {
            int option;
            system("cls");
            cout<<"\t\t\t  FORGOT THE PASSWORD? DON'T PANIC \n" ;
            cout<<"PRESS 1 to search your ID by USERNAME"<<endl;
            cout<<"PRESS 2 to go back to the main "<<endl;
            cout<<"\t\t\t Enter Your Choice : ";
            cin>>option;

            switch(option)
           {
        case 1:
        {
            int count=0;
            string suserID,sID,sPASS;
            cout<<"\n\t\tENTER THE USERBNAME WHICH YOU REMEMBERED : ";
            cin>>suserID;

            ifstream f2("records.txt");
            while(f2>>sID>>sPASS)
            {
                if(sID==suserID)
                {
                  count=1;
                }
            }
            f2.close();
            if(count==1)
            {
                cout<<"\n\n YOUR ACCOUNT IS FOUND !!! \n";
                cout<<"\n\n YOUR PASSWORD IS :"<<sPASS;
                main();
            }else{
                cout<<"\n\t SORRY !! YOUR ACCOUNT IS NOT FOUND !!! \n";
                main();
            }
            break;
        }
        case 2:
        {
           main();
        }
        default:
        cout<<"\t\t\t WRONG CHOICE !!! PLEASE TRY AGAIN "<<endl;
        forgot();
        }
    }};

int main()
{    
    ERP e;
    e.login();
    e.registration();
    e.forgot();

    int c;
    cout<<"\t\t\t_______________________________________________________________________________\n\n\n";
    cout<<"\t\t\t                                  Welcome To The Login Page                     \n\n\n";
    cout<<"\t\t\t________________________________          MENU              _____________________\n\n";
    cout<<"                                                                                       \n\n";
    cout<<"\t| Press  1  to  LOGIN                               |"<<endl;  
    cout<<"\t| Press  2  to  REGISTER                            |"<<endl;
    cout<<"\t| Press  3  if  you forgot your password            |"<<endl;  
    cout<<"\t| Press  4  to Exit                                 |"<<endl;
    cout<<"\n\t\t\t Please Enter Your Choice : ";
    cin>>c;
    cout<<endl;
    
    switch(c)
    {
        case 1:
              e.login();
              break;

        case 2:
               e.registration();
               break;

        case 3:
           e.forgot();
            break;
            
        case 4:
             cout<<"\t\t\t Thank You !!  \n\n";
             break;
        
        default:
               system("cls");
               cout<<"\t\t\t Please Select From The Option Given Above  \n"<<endl;
               main();
    }            
     

     
} 



    
 