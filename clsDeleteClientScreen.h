#pragma once
#include <iostream>
#include "clsScreen.h"
#include"clsAddClientScreen.h"


using namespace std;

class clsDeleteCleint : protected clsScreen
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
    static void ShowDeleteCleintsScreen()
    {

        if(!CheckAccessRight(clsUser::enPermission::DeleteClient))
        {
            return;
        }

        _DrawScreenRecord("Delete Client Screen");
        string AccountNumber = "";
        cout << "Please enter the Account Number for Client To Delete : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is not found ,Choose anathor one : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
        char Answer;
        cout << "Are You Sure you want Delete this Account ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            if (Client.DeleteClient())
            {
                cout << "\nAccount Delete Successfullly :-)\n";
                _PrintClient(Client);
            }
            else
            {
                cout << "\n ERROR , Account NOT delete :-(\n";
            }
        }
    }
};