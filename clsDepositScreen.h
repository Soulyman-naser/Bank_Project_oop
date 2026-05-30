#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsTransactionClient.h"


using namespace std;

class clsDeposit : protected clsScreen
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

    static void _DepositOfClient()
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
        cout <<"Please Enter deposit Amount : ";
        float Amount = clsInputValidate::ReadDoubleNumber("Enter A positive number please : ");

        char Answer = 'n';
        cout << "Are you sure you want to do this transaction : ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            Client.Deposit(Amount);
            cout << "Amount Deposited Successfully .\n";
            cout << "Your Balance is " << Client.AccountBalance() << endl;
        }
        else
        {
            cout<<"\nOperation was Cancalled .\n";
        }
    }

public:
    static void ShowDepositClientScreen()
    {
        _DrawScreenRecord("Deposit Screen");
        _DepositOfClient();
    }
};