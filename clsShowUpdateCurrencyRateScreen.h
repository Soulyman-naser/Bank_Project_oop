#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

using namespace std;

class clsShowUpdateCurrencyRate : protected clsScreen
{
    static void _PrintCard(clsCurrency Currency)
    {
        cout << "Currency Card:\n";
        cout << "______________________________\n";
        cout << "Country : " << Currency.GetCountry() << endl;
        cout << "Code    : " << Currency.GetCurrencyCode() << endl;
        cout << "Name    : " << Currency.GetCurrencyName() << endl;
        cout << "Rate    : " << Currency.GetRate() << endl;
        cout << "______________________________\n";
    }

    static void _UpdateRate(clsCurrency &Currency)
    {
        cout << "Update Currency :\n";
        cout << "_________________\n";
        float Rate;
        cout << "Enter a New Rate : ";
        Rate = clsInputValidate::ReadDoubleNumberBetween(0, 1000000, "please Enter Invalid Rate .");
        Currency.UpdateRate(Rate);
    }

public:
    static void ShowUpdateRate()
    {
        _DrawScreenRecord("Update Currency Screen");
        string Code;
        cout << "Please enter Currency Code : ";
        Code = clsInputValidate::ReadString();
        while (!clsCurrency::IsCurrencyExist(Code))
        {
            cout << "\nCurrency Code is not found ,Choose another one : ";
            Code = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(Code);
        _PrintCard(Currency);

        char Answer = 'n';
        cout << "Are you sure you want to update the rate of this currency [y/n]: ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            _UpdateRate(Currency);
            _PrintCard(Currency);
            cout << "Currency Rate Updated Successfully\n";
        }
        else
        {
            cout << "this operation is Cancel\n";
        }
    }
};