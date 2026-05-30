#pragma once
#include <iostream>
#include "clsBankClient.h"
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"


using namespace std;
class clsAddclient : protected clsScreen
{
protected:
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
    static void AddClients()
    {

        if(!CheckAccessRight(clsUser::enPermission::AddClient))
        {
            return;
        }

        _DrawScreenRecord("ADD Client Screen");
        string AccountNumber = "";
        cout << setw(37) << " " << "Please enter the Account Number for Client To Add : ";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << setw(37) << " " << "\nAccount Number is already Adding ,Choose another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::GetAddNewClient(AccountNumber);

        cout << setw(37) << " " << " Add Client INFO : \n";
        cout << setw(37) << " " << "  --------------------- \n";
        _ReadClintInfo(Client);

        clsBankClient::enSaveResult SaveResult;
        SaveResult = Client.Save();

        switch (SaveResult)
        {
        case clsBankClient::enSaveResult::SvFailedEmptyObject:
        {
            cout << setw(37) << " " << "\nError was not saved because it's Empty ";
            break;
        }
        case clsBankClient::enSaveResult::SvSucceeded:
        {
            cout << setw(37) << " " << "\n Account Add Successfully :-)";
            _PrintClient(Client);
            break;
        }
        case clsBankClient::enSaveResult::SvFailedBecIsExist:
        {
            cout << setw(37) << " " << "\nError was not saved because it's already exist\n";
            break;
        }
        }
    }
};