#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsCurrency.h"
#include "../../Lib/clsInputValidate.h"

class clsFindCurrencyScreen : protected clsScreen
{
private:
    enum enSearchOption { Code = 1, Country = 2 };

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\nCurrency Card:";
        cout << "\n___________________";
        cout << "\nCountry       : " << Currency.Country();
        cout << "\nCode          : " << Currency.Code();
        cout << "\nName          : " << Currency.Name();
        cout << "\nRate(1$)      : " << Currency.Rate();
        cout << "\n___________________\n";
    }

    static enSearchOption _ReadSearchOption()
    {
        cout << "Find By: [1] Code or [2] Country ? ";
        short Choice = clsInputValidate::ReadNumberBetween<short>(1, 2, "Enter Number between 1 to 2? ");
        return (enSearchOption)Choice;
    }

    static clsCurrency _SearchForCurrency(enSearchOption SearchOption) {
        clsCurrency Currency = clsCurrency::FindByCode("");
        if(SearchOption == Code)
        {
            cout << "\nPlease enter CurrencyCode: ";
            Currency = clsCurrency::FindByCode(clsInputValidate::ReadString());
        } 
        else 
        {
            cout << "\nPlease enter Country: ";
            Currency = clsCurrency::FindByCountry(clsInputValidate::ReadString());
        }
        return Currency;
    }
    
    static void _ShowResults(clsCurrency Currency)
    {
        if(Currency.IsEmpty()) 
        {
            cout << "\nCurrency Was Not Found :-(\n";
        } 
        else 
        {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrency(Currency);
        }
    }
public:
    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("\tFind Currency Screen");
        _ShowResults(_SearchForCurrency(_ReadSearchOption()));
    }
};
