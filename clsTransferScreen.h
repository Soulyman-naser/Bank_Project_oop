#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

using namespace std;

class clsTransfer : protected clsScreen
{

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance();
        cout << "\n___________________\n";
    }

public:
    static void ShowTransferScreen()
    {
        _DrawScreenRecord("Transfer Screen");
        string AccountNumber;
        cout << "Please enter Account Number to transfer From : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is not found ,Choose another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        string AccountNumber1;
        cout << "Please enter the Account Number to transfer To : ";
        AccountNumber1 = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber1))
        {
            cout << "\nAccount Number is not found ,Choose another one : ";
            AccountNumber1 = clsInputValidate::ReadString();
        }
        clsBankClient Client1 = clsBankClient::Find(AccountNumber1);
        _PrintClient(Client1);
        string Message = "Please Enter Withdraw Amount low of " + to_string(Client.AccountBalance()) + " : ";
        cout << "Enter Tranfer Amount : ";
        float Amount = clsInputValidate::ReadDoubleNumberBetween(1, Client.AccountBalance(), Message);

        char Answer = 'n';
        cout << "Are you sure you want to do this transaction : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
        {
            if (Client.Transfer(Amount, Client1,CurrentUser.AccountName()))
            {
                cout << "Transfer done Successffully .\n";
                _PrintClient(Client);
                _PrintClient(Client1);
            }
            else 
            {
                cout << "something rong please do this operation in another time.\n";
            }
        }
        else
        {
            cout << "\nOperation was Cancalled .\n";
        }
    }
};