#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <iomanip>
#include<conio.h>
#include <limits>

using namespace std ;
const string ClientsFileName = "Clients.txt";

void LoginScreen();
void ATMmainMenuScreen();
void NormalWithdrawScreen();
void QuickWithdrawScreen();
struct stClient
{
    string AccountNumber;
    string PINCode ;
    string Name;
    string PhoneNumber;
    double AccountBalance ;
    bool MarkForDelete = false;
    
};
enum enATMmainMenu {QuickWithdraw = 1 , NormalWithdraw = 2 ,Deposite = 3 , CheckBalance = 4 ,Exit = 5};
enum enQuickWithdraw {Twenty = 1 , Fifty = 2 ,Hundred = 3 , TwoHundred = 4 , FourHundred = 5 , SixHundred = 6 ,EightHundred = 7 ,Thousand = 8, eExit = 9};

stClient CurrentClient ;

short ReadOptionsNumbers(string Mesage, short From, short To)
{
    short Number ;

    while (true)
    {
        cout<<Mesage;

        if (cin>>Number && Number >= From && Number <=To)
        {
            return Number ;
        }
        cout << "Invalid input. Enter a number from "
             << From << " to " << To << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
    }
}

void GoBackToMainMenu()
{
    cout<<"Press any key to continue...";
    system("pause>0");
    system("cls");
    ATMmainMenuScreen();
}

vector <string> SplitString(string S1, string delim = " " )
{
    vector<string> vWords ;
    short pos = 0 ;
    string sWord = " ";
    while((pos = S1.find(delim)) != std::string::npos)
    {
        
        sWord = S1.substr(0 , pos);
        if(sWord != "")
        {
            vWords.push_back(sWord);
        }

        S1.erase(0 , pos + delim.length());

    }

    if(S1 != "")
    {
        vWords.push_back(S1);
    }

    return vWords;
}

stClient ConvertLineDataToRecord(string LineData , string Seperator= "#//#" )
{
    stClient Client;
    vector<string> vClientData ;

    vClientData = SplitString(LineData ,Seperator);
    Client.AccountNumber = vClientData.at(0);
    Client.PINCode = vClientData.at(1);
    Client.Name = vClientData.at(2);
    Client.PhoneNumber = vClientData.at(3);
    Client.AccountBalance = stod(vClientData.at(4));

    return Client;
    
}

vector <stClient> LoadDataFromFile(string FileName)
{
    vector <stClient> vClientData;
    fstream File(FileName , ios::in);
    
    if(File.is_open())
    {
        string Line ;
        while (getline(File,Line))
        {
            if (Line != "")
            {
               
                vClientData.push_back(ConvertLineDataToRecord(Line));
            }
        }
        File.close();
    }
    return vClientData ;
}

bool FindCLientByAccountNumberAndPINCode(string AccountNumber , string PINCode ,stClient &Client)
{
    vector<stClient> vClients = LoadDataFromFile(ClientsFileName);
    for(stClient C : vClients)
    {
        if ((C.AccountNumber == AccountNumber) && (C.PINCode == PINCode) )
        {
            Client = C ;
            return true ;
        }
        
    }
    return false ;
}

bool LoadClientInfo(string AccountNumber , string PINCode)
{
    if (FindCLientByAccountNumberAndPINCode(AccountNumber,PINCode , CurrentClient))
    {
        return true;
    }
    return false ;
    
}

void CheckClientBalance()
{
    system("cls");
    LoadClientInfo(CurrentClient.AccountNumber , CurrentClient.PINCode);
    cout<<"\n========================================== \n";
    cout<<"          Check Balance Screen        ";
    cout<<"\n==========================================  \n";
    cout<<"Your Balance is " + to_string(CurrentClient.AccountBalance) << endl << endl;
}
string ConvertClientRecordToLineData(stClient ClientData, string Separator= "#//#")
{
    string ClientRecord = "" ;

    ClientRecord = ClientData.AccountNumber + Separator +(ClientData.PINCode)  +Separator + ClientData.Name + Separator+(ClientData.PhoneNumber ) + Separator +to_string( ClientData.AccountBalance);

    return ClientRecord ;
}
void WriteCLientsDataOnFile(string FileName , vector<stClient> Clients)
{
    fstream File;
    File.open(FileName,ios::out);
    if(File.is_open())
    {
        for(stClient C : Clients)
        {
            if(C.MarkForDelete == false)
                File<<ConvertClientRecordToLineData(C)<<endl;
        }
        
        
        File.close();
    }
    
}
short MoneyInQuichWithdraw(enQuickWithdraw Option)
{
    switch (Option)
    {
    case enQuickWithdraw::Twenty :
        return 20 ;
    case enQuickWithdraw::Fifty :
        return 50 ;
    case enQuickWithdraw::Hundred :
        return 100 ;
    case enQuickWithdraw::TwoHundred :
        return 200 ;
    case enQuickWithdraw::FourHundred :
        return 400 ;
    case enQuickWithdraw::SixHundred :
        return 600 ;
    case enQuickWithdraw::EightHundred :
        return 800 ;
    case enQuickWithdraw::Thousand :
        return 1000 ;
    default:
        return 0 ; 
    }
}
bool SubstractAmountMoney(int AmountOfMoney)
{
    vector<stClient> vClients = LoadDataFromFile(ClientsFileName);
    char DoAction;
    cout<<"Are you sure you want to perform this transaction (Y/N): ";
    cin>> DoAction;

    if(toupper(DoAction)=='Y')
    {
        for (stClient &C :vClients)
        {
            if(C.AccountNumber== CurrentClient.AccountNumber)
                C.AccountBalance -= AmountOfMoney ;
        }

        WriteCLientsDataOnFile(ClientsFileName,vClients);
        CurrentClient.AccountBalance -= AmountOfMoney ;
        cout<<"\nDone Successfully! \n";
        cout<<"New balance : "<< CurrentClient.AccountBalance <<endl ;
    
    }else{
        cout<<"\nFail Operation!\n";
        return false;
    }
    return true ;
}
bool PerformQuickWithdrawOption(int Choice)
{
    if (Choice ==enQuickWithdraw::eExit )
    {
        return false;
    }
    short AmountOfMoney =  MoneyInQuichWithdraw((enQuickWithdraw)Choice);

    if (AmountOfMoney > CurrentClient.AccountBalance)
    {
        cout<<"\nThe amount exceeds your balance, make another choice.\n";
        cout<<"Press any key to continue...";
        system("pause>0");
        QuickWithdrawScreen();
        return false;
    }

    SubstractAmountMoney(AmountOfMoney);
    return true;
}
void QuickWithdrawScreen()
{
    system("cls");
       
    cout<<"\n=======================================\n";
    cout<<"          Quick withdraw         \n";
    cout<<"\n=======================================\n";
    cout<<"\t[1] 20\t\t [2] 50\n";
    cout<<"\t[3] 100\t\t[4] 200\n";
    cout<<"\t[5] 400\t\t[6] 600\n";
    cout<<"\t[7] 800\t\t[8] 1000\n";
    cout<<"\t[9] Exit";
    cout<<"\n=======================================\n";
    cout<<"Your balance is "<<CurrentClient.AccountBalance <<endl;

    short Choice =  ReadOptionsNumbers("\nChoose what to withdraw from[1] to [9] :",1,9);
    PerformQuickWithdrawOption(Choice);

}

bool IsMultipleOf5(int Number)
{
    return (Number % 5  == 0);
}

int ReadWithdrawAmount()
{
    int AmountOfMoney = 0;

    cout<<"\nEnter a right amount multiple of 5's ? ";
    cin>>AmountOfMoney;
    while (!IsMultipleOf5(AmountOfMoney))
    {
        cout<<"\nEnter a right amount multiple of 5's ? ";
        cin>>AmountOfMoney;
    }

    return AmountOfMoney ;
    
}
bool PerformNormalWithdrawOption()
{
    int AmountOfMoney = 0;
    AmountOfMoney = ReadWithdrawAmount();

    if ( (AmountOfMoney<= 0) || (AmountOfMoney > CurrentClient.AccountBalance))
    {
        cout<<"\nThe amount exceeds your balance, make another choice.\n";
        cout<<"Press any key to continue...";
        system("pause>0");
        NormalWithdrawScreen();
        return false;
    }
    SubstractAmountMoney(AmountOfMoney);
    return true;

}
void NormalWithdrawScreen()
{
    system("cls");
    cout<<"\n======================================= \n";
    cout<<"\tNormal Withdraw Screen        ";
    cout<<"\n======================================= \n";
    PerformNormalWithdrawOption();
    
}

void DepositeScreen()
{
    vector<stClient> vClients = LoadDataFromFile(ClientsFileName);
    int AmountOfMoney = 0;
    stClient Client ;
    system("cls");
    cout<<"\n========================================\n";
    cout<<"\tDeposite Screen        ";
    cout<<"\n======================================== \n";
    
    cout<<"\nEnter a positive Deposite Amount ? ";
    cin>>AmountOfMoney ;
    
    while (AmountOfMoney <= 0)
    {
        cout<<"\nEnter a positive Deposite Amount ? ";
        cin>>AmountOfMoney ;
    }
    SubstractAmountMoney(AmountOfMoney * -1);
}

void PerformeATMmainMenuOPtions(enATMmainMenu Option)
{
    switch (Option)
    {
    case enATMmainMenu::QuickWithdraw :
        QuickWithdrawScreen();
        GoBackToMainMenu();
        break;
    case enATMmainMenu::NormalWithdraw :
        NormalWithdrawScreen();
        GoBackToMainMenu();
        break;
    case enATMmainMenu::Deposite :
        DepositeScreen();
        GoBackToMainMenu();
        break;
    case enATMmainMenu::CheckBalance :
        CheckClientBalance();
        GoBackToMainMenu();
        break;
    default:
        LoginScreen();
        break;
    }
}

void ATMmainMenuScreen()
{
    system("cls");
    cout<<"\n=======================================\n";
    cout<<"          ATM Main Menu Screen         \n";
    cout<<"\n=======================================\n";
    cout<<"\t[1] Quick Withdraw.\n";
    cout<<"\t[2] Normal Withdraw.\n";
    cout<<"\t[3] Deposite.\n";
    cout<<"\t[4] Check Balance.\n";
    cout<<"\t[5] Logout.\n";
    cout<<"=======================================\n";

    PerformeATMmainMenuOPtions((enATMmainMenu) ReadOptionsNumbers("Choose what do you want to do? [1 to 5]? ",1,5));

}

void LoginScreen()
{
    bool LoginFailed = false ;
    string AccountNumber , PINCode ;
    do
    {
        system("cls");
        cout<<"\n- - - - - - - - - - - - - - - - - - - - - \n";
        cout<<"                Log In Screen        ";
        cout<<"\n- - - - - - - - - - - - - - - - - - - - - \n";

        if (LoginFailed)
        {
            cout<<"Invalid Account Number/PIN!\n";
        }
        
        cout<<"Enter Account Number :";
        getline(cin>> ws , AccountNumber);

        cout<<"Enter password :";
        getline(cin>> ws , PINCode);

        LoginFailed =! LoadClientInfo(AccountNumber , PINCode);

    } while (LoginFailed);

    ATMmainMenuScreen();
}

int main()
{
    LoginScreen();
    return 0;
}
