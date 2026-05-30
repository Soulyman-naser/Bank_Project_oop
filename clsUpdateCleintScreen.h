#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsAddClientScreen.h"


using namespace std;

class clsUpdateClient :  protected clsScreen
{
    static void _ReadClintInfo(clsBankClient &Client)
    {

        cout << "Enter the First Name : ";
        Client.SetFirstName(clsInputValidate::ReadString());
        cout << "Enter the Last Name : ";
        Client.SetLastName(clsInputValidate::ReadString());
        cout << "Enter the Email : ";
        Client.SetEmail(clsInputValidate::ReadString());
        cout << "Enter the Phone : ";
        Client.SetPhone(clsInputValidate::ReadString());
        cout << "Enter the NewPassword : ";
        Client.SetPinCode(clsInputValidate::ReadString());
        cout << "Enter the Balance : ";
        Client.SetAccountBalance(clsInputValidate::ReadDoubleNumber(""));
    }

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
    static void ShowUpdateClientScreen()
    {

        if(!CheckAccessRight(clsUser::enPermission::UpdateClient))
        {
            return;
        }
        _DrawScreenRecord("Update Client Screen");
        string AccountNumber = "";
        cout << "Please enter the Account Number for Client To Update : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is not found ,Choose another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\n Update Client INFO : \n";
        cout << "  --------------------- \n";
        _ReadClintInfo(Client);

        clsBankClient::enSaveResult SaveResult;
        SaveResult = Client.Save();

        switch (SaveResult)
        {
        case clsBankClient::enSaveResult::SvFailedEmptyObject:
        {
            cout << "\nError was not saved because it's Empty ";
            break;
        }
        case clsBankClient::enSaveResult::SvSucceeded:
        {
            cout << "\n Account Updated Successfully :-)";
            _PrintClient(Client);
            break;
        }
        }
    }
};