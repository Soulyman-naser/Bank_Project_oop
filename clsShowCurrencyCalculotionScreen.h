#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include "clsScreen.h"

using namespace std;

class clsShowCurrencyCalculote : protected clsScreen
{
    static void _PrintCard(clsCurrency Currency, string Title = "Currency Card")
    {
        cout << Title << endl;
        cout << "______________________________\n";
        cout << "Country : " << Currency.GetCountry() << endl;
        cout << "Code    : " << Currency.GetCurrencyCode() << endl;
        cout << "Name    : " << Currency.GetCurrencyName() << endl;
        cout << "Rate    : " << Currency.GetRate() << endl;
        cout << "______________________________\n";
    }

    static clsCurrency _GetCurrency(string Message)
    {
        string CurrencyCode1;
        cout << Message << endl;
        CurrencyCode1 = clsInputValidate::ReadString();
        while (!clsCurrency::IsCurrencyExist(CurrencyCode1))
        {
            cout << "\nCurrency Code is not found ,Choose another one : ";
            CurrencyCode1 = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode1);

        return Currency;
    }

    static void _PrintCalculationResult(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        _PrintCard(Currency1, "Convert From : ");

        float AmountInUSD = Currency1.ConvertToUSD(Amount);
        cout << Amount << " " << Currency1.GetCurrencyCode() << " = " << AmountInUSD << " USD\n";

        if (Currency2.GetCurrencyCode() == "USD")
        {
            return;
        }

        cout << "\nConverting from USD to:\n";
        _PrintCard(Currency2, "Convert To : ");
        float AmountInOther = Currency1.ConvertToOtherCurrency(Amount, Currency2);
        cout << Amount << " " << Currency1.GetCurrencyCode() << " = " << AmountInOther << " " << Currency2.GetCurrencyCode() << endl;
    }

public:
    static void ShowCurrencyCalculote()
    {

        char Answer = 'y';
        while (toupper(Answer) == 'Y')
        {
            system("cls");
            _DrawScreenRecord("\tExchange Currency Screen");

            clsCurrency Currency1 = _GetCurrency("Please enter Currency Code 1 :");
            clsCurrency Currency2 = _GetCurrency("Please enter Currency Code 2 :");

            cout << "Enter Amount to Exchange : ";
            float Amount = clsInputValidate::ReadDoubleNumberBetween(0, 1000000, "Enter Invalid Amount :");
        
            _PrintCalculationResult(Amount,Currency1,Currency2);
            cout << "\n\nDo you want to perform another calculation ? [y/n] : ";
            cin>>Answer;
        }
    }
};