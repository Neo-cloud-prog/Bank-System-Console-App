#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsCurrency.h"
#include "../../Lib/clsInputValidate.h"

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:
    static float _ReadAmount()
    {
        cout << "\nEnter Amount to Exchange: ";
        float Amount = 0;
        Amount = clsInputValidate::ReadNumber<float>();
        return Amount;
    }

    static clsCurrency _GetCurrency(string Message)
    {
        string CurrencyCode;
        cout << Message << endl;

        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency is not found, choose another one: ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;
    }

    static  void _PrintCurrency(clsCurrency Currency, string Title = "Currency Card:")
    {
        cout << "\n" << Title << "\n";
        cout << "_____________________________\n";
        cout << "\nCountry       : " << Currency.Country();
        cout << "\nCode          : " << Currency.Code();
        cout << "\nName          : " << Currency.Name();
        cout << "\nRate(1$) =    : " << Currency.Rate();
        cout << "\n_____________________________\n\n";
    }
   
    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        _PrintCurrency(Currency1, "Convert From:");

        float AmountInUSD = Currency1.ConvertToUSD(Amount);

        cout << Amount << " " << Currency1.Code() << " = " << AmountInUSD << " USD\n";

        if (Currency2.Code() == "USD")
        {
            return;
        }

        cout << "\nConverting from USD to:\n";

        _PrintCurrency(Currency2, "To:");

        float AmountInOtherCurrrency = Currency1.ConvertTo(Currency2, Amount);

        cout << Amount << " " << Currency1.Code() << " = " << AmountInOtherCurrrency << " " << Currency2.Code();
    }
public:
    static void ShowCurrencyCalculatorScreen()
    {
        do
        {
            _ResetScreen();
            _DrawScreenHeader("\tCurrency Calculator Screen");

            clsCurrency CurrencyFrom = _GetCurrency("\nPlease Enter Currency1 Code: ");
            clsCurrency CurrencyTo = _GetCurrency("\nPlease Enter Currency2 Code: ");
            float Amount = _ReadAmount();

            _PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);
            
            cout << "\n\nDo you want to perform another calculation? y/n ? ";
        } while(clsInputValidate::ReadYesNo());
    }
};