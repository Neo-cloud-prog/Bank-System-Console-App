#pragma once
#include <iostream>
#include <iomanip>
#include "../../Lib/clsInputValidate.h"
#include "../clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"
using namespace std;

class clsTransactionsScreen : protected clsScreen
{
private:
    enum enTransactionMenuOption
    {
        eDeposit = 1,
        eWithdraw = 2,
        eTotalBalances= 3,
        eTransfer = 4,
        eTransferLog = 5,
        eMainMenu = 6
    };

    static short _ReadTransactionMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = clsInputValidate::ReadNumberBetween<short>(1, 6, "Enter Number between 1 to 6? ");
        return Choice;
    }

    static void _DepoitScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _WithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _TotalBalancesScreen()
    {
        clsTotalBalancesScreen::ShowTotalBalances();
    }

    static void _TransferScreen() {
        clsTransferScreen::ShowTransferScreen();
    }
    
    static void _TransferLogScreen()
    {
        clsTransferLogScreen::ShowTransferLogScreen();
    }

    static void _PerformTransactionMenueOption(enTransactionMenuOption TransactionMenuOption)
    {
        switch (TransactionMenuOption)
        {
            case enTransactionMenuOption::eDeposit:
            {
                _Show(_DepoitScreen);
                _GoBackTo(TransactionsMenu);
                break;
            }
            case enTransactionMenuOption::eWithdraw:
            {
                _Show(_WithdrawScreen);
                _GoBackTo(TransactionsMenu);
                break;
            }
            case enTransactionMenuOption::eTotalBalances:
            {
                _Show(_TotalBalancesScreen);
                _GoBackTo(TransactionsMenu);
                break;
            }
            case enTransactionMenuOption::eTransfer:
            {
                _Show(_TransferScreen);
                _GoBackTo(TransactionsMenu);
                break;
            }
            case enTransactionMenuOption::eTransferLog:
            {
                _Show(_TransferLogScreen);
                _GoBackTo(TransactionsMenu);
                break;
            }
            case enTransactionMenuOption::eMainMenu: { }
        }
    }
public:
    static void TransactionsMenu()
    {
        _ResetScreen();
        _DrawScreenHeader("\tTransactions Menue Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tTransactions Menue Screen\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Depoit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformTransactionMenueOption((enTransactionMenuOption)_ReadTransactionMenueOption());
    }
};