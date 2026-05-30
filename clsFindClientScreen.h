#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsAddClientScreen.h"

using namespace std;

class ShowFindClientScreen : protected clsScreen
{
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

public:
    static void FindClientScreen()
    {

        if (!CheckAccessRight(clsUser::enPermission::FindClient))
        {
            return;
        }

        _DrawScreenRecord("Find Client Screen");
        vector<clsBankClient> vClient = clsBankClient::GetClientInfo();
        string AccountNumber = "";
        cout << "Please enter the Account Number for Client To Find : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is not found ,Choose another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);

        cout << "\n Find Client INFO : \n";
        cout << "  --------------------- \n";
        if (Client.IsEmpty())
        {
            cout << "I Can not Found Client \n";
        }
        else
        {
            cout << "\n Find Client INFO : \n";
            cout << "  --------------------- \n";
            _PrintClient(Client);
        }
    }
};