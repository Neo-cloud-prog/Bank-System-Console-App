#pragma once
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"
using namespace std;

class clsCurrencyExchangeScreen : protected clsScreen
{
private:
    enum enCurrencyExchangeOption 
    {
        eCurrenciesList = 1, eFindCurrency = 2, eUpdateCurrencyRate = 3,
        eCurrencyCalculator = 4, eMainMenue = 5
    };

    static short _ReadCurrencyExchangeOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadNumberBetween<short>(1, 5, "\nEnter Number between 1 to 5? ");
        return Choice;
    }

    static void _CurrenciesListScreen()
    {
        clsCurrenciesListScreen::ShowCurrenciesListScreen();
    }

    static void _FindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _UpdateCurrencyRateScreen()
    {
        clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
    }

    static void _CurrencyCalculatorScreen()
    {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _PerformCurrenciesMainMenueOptions(enCurrencyExchangeOption CurrencyExchangeOption)
    {
        switch (CurrencyExchangeOption)
        {
            case enCurrencyExchangeOption::eCurrenciesList:
            {
                _Show(_CurrenciesListScreen);
                _GoBackTo(CurrencyExchangeMenu);
                break;
            }
            case enCurrencyExchangeOption::eFindCurrency:
            {
                _Show(_FindCurrencyScreen);
                _GoBackTo(CurrencyExchangeMenu);
                break;
            }
            case enCurrencyExchangeOption::eUpdateCurrencyRate:
            {
                _Show(_UpdateCurrencyRateScreen);
                _GoBackTo(CurrencyExchangeMenu);
                break;
            }
            case enCurrencyExchangeOption::eCurrencyCalculator:
            {
                _Show(_CurrencyCalculatorScreen);
                _GoBackTo(CurrencyExchangeMenu);
                break;
            }
            case enCurrencyExchangeOption::eMainMenue:{ /* do nothing here the main screen will handle it :-) */ }
        }
    }
public:
    static void CurrencyExchangeMenu()
    {
        _ResetScreen();
        _DrawScreenHeader("    Currancy Exhange Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Currency Exhange Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Currencies List.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformCurrenciesMainMenueOptions((enCurrencyExchangeOption)_ReadCurrencyExchangeOption());
    }
};