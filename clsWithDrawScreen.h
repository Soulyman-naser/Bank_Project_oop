#pragma once 
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsScreen.h"


using namespace std;

class clsWhithDraw : protected clsScreen
{
protected:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nInfo:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName();
        cout << "\nLastName    : " << Client.LastName();
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email();
        cout << "\nPhone       : " << Client.Phone();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode();
        cout << "\nBalance     : " << Client.AccountBalance();
        cout << "\n___________________\n";
    }

    static void _WithDrawOfClient()
    {

        string AccountNumber;
        cout << "Please enter the Account Number for : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is not found ,Choose another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
        string Message="Please Enter Withdraw Amount low of "+to_string(Client.AccountBalance())+" : ";
        cout <<Message;
        float Amount = clsInputValidate::ReadDoubleNumberBetween(1,Client.AccountBalance(),Message);

        char Answer = 'n';
        cout << "Are you sure you want to do this transaction : ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            Client.WithDraw(Amount);
            cout << "Amount Withdraw Successfully .\n";
            cout << "Your Balance is " << Client.AccountBalance() << endl;
        }
        else
        {
            cout<<"\nOperation was Cancalled .\n";
        }
    }

public:
    static void ShowWithDrawClientScreen()
    {
        _DrawScreenRecord("Deposit Screen");
        _WithDrawOfClient();
    }
};