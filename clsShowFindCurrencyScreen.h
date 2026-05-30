#pragma once
#include <iostream>
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsShowFindScreen
{
    static void _PrintCard(clsCurrency Currency)
    {
        cout << "Currency Card:\n";
        cout << "______________________________\n";
        cout << "Country : " << Currency.GetCountry()<<endl;
        cout << "Code    : " << Currency.GetCurrencyCode()<<endl;
        cout << "Name    : " << Currency.GetCurrencyName()<<endl;
        cout << "Rate    : " << Currency.GetRate()<<endl;
        cout << "______________________________\n";
    }

public:
    static void ShowFindCurrencyScreen()
    {
        short Number = 0;
        cout << "Find By:[1] Code or [2] Country ? ";
        Number = clsInputValidate::ReadIntNumberBetween(1, 2, "Please Enter a Number betwwen[1->2]");
        clsCurrency Currency = clsCurrency::GetCurrencyObjectEmpty();
        switch (Number)
        {
        case 1:
        {
            string Code;
            cout << "PLease Enter a Currency Code : ";
            Code = clsInputValidate::ReadString();
            Currency = clsCurrency::FindByCode(Code);

            break;
        }
        case 2:
        {
            string Country;
            cout << "PLease Enter a Country : ";
            Country = clsInputValidate::ReadString();
            Currency = clsCurrency::FindByCountry(Country);

            break;
        }
        }

        if (Currency.IsEmpty())
        {
            cout << "Currency was Not Found :-(\n";
        }
        else
        {
            cout << "Currency was Found :-)\n";
            _PrintCard(Currency);
        }
    }
};