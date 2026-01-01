#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "../Global.h"
#include "../Core/clsUser.h"
#include "../Lib/clsInputValidate.h"
#include "Client/clsClientListScreen.h"
#include "Client/clsAddNewClientScreen.h"
#include "Client/clsDeleteClientScreen.h"
#include "Client/clsUpdateClientScreen.h"
#include "Client/clsFindClientScreen.h"
#include "Client/clsTransactionsScreen.h"
#include "User/clsManageUsersScreen.h"
#include "User/clsRegisterLoginScreen.h"
#include "Currencies/clsCurrencyExchangeScreen.h"
using namespace std;

class clsMainScreen : protected clsScreen
{
private:
    enum enMainMenueOption
    {
        eListClients = 1,
        eAddNewClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eTransaction = 6,
        eManageUsers = 7,
        eRegisterLogin = 8,
        eCurrncyExchange = 9,
        eLogout = 10
    };

    static short _ReadMainMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 10]? ";
        short Choice = clsInputValidate::ReadNumberBetween<short>(1, 10, "\nEnter Number between 1 to 10? ");
        return Choice;
    }

    static void _AllClientsScreen()
    {
        clsClientListScreen::ShowClientsList();
    }

    static void _AddNewClientsScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _DeleteClientScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _UpdateClientScreen()
    {
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _FindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _TransactionsMenue()
    {
        clsTransactionsScreen::TransactionsMenu();
    }

    static void _ManageUsersMenue()
    {
        clsManageUsersScreen::ManageUsersMenue();
    }

    static void _RegisterLoginScreen()
    {
        clsRegisterLoginScreen::ShowRegisterLoginsList();
    }

    static void _CurrencyExchangeScreen()
    {
        clsCurrencyExchangeScreen::CurrencyExchangeMenu();
    }

    static void _Logout()
    {
        Global::User.Reinitialize();
    }
   
    static void _PerformMainMenueOption(enMainMenueOption MainMenueOption)
    {
        switch (MainMenueOption)
        {
            case enMainMenueOption::eListClients:
                _GuardedRun(_AllClientsScreen, clsUser::enPermissions::pListClients);
                _GoBackTo(MainMenue);
                break;
            case enMainMenueOption::eAddNewClient:
                _GuardedRun(_AddNewClientsScreen, clsUser::enPermissions::pAddNewClient);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eDeleteClient:
                _GuardedRun(_DeleteClientScreen, clsUser::enPermissions::pDeleteClient);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eUpdateClient:
                _GuardedRun(_UpdateClientScreen, clsUser::enPermissions::pUpdateClients);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eFindClient:
                _GuardedRun(_FindClientScreen, clsUser::enPermissions::pFindClient);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eTransaction:
                _GuardedRun(_TransactionsMenue, clsUser::enPermissions::pTranactions);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eManageUsers:
                _GuardedRun(_ManageUsersMenue, clsUser::enPermissions::pManageUsers);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eRegisterLogin:
                _GuardedRun(_RegisterLoginScreen, clsUser::enPermissions::pRegisterLogin);
                _GoBackTo(MainMenue);
                break;

            case enMainMenueOption::eCurrncyExchange:
                _GuardedRun(_CurrencyExchangeScreen, clsUser::enPermissions::pCurrencyExchange);
                _GoBackTo(MainMenue);
                break;
            case enMainMenueOption::eLogout:
                _Logout();
                break;
        }
    }
public:
    static void MainMenue()
    {
        _ResetScreen();
        _DrawScreenHeader("\t\tMain Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Register Login.\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
        cout << setw(37) << left << "" << "\t[10] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformMainMenueOption((enMainMenueOption)_ReadMainMenueOption());
    }
};
