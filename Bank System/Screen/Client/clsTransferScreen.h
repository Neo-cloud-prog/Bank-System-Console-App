#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsBankClient.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Global.h"

class clsTransferScreen : protected clsScreen
{
private:
    static float _ReadAmount() 
    {
        float Amount = clsInputValidate::ReadNumber<float>();
        return Amount;
    }
    
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance();
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber(string Message)
    {
        cout << Message;
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }
public:
    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\t  Transfer Screen");

        string AccountNumberToTransferFrom = _ReadAccountNumber("\nPlease Enter AccountNumber To Transfer From: ");
        clsBankClient SourceClient = clsBankClient::Find(AccountNumberToTransferFrom);
        _PrintClient(SourceClient);

        string AccountNumberToTransferTo = _ReadAccountNumber("\nPlease Enter AccountNumber To Transfer From: ");

        while (AccountNumberToTransferFrom == AccountNumberToTransferTo) 
        {
            cout << "\nYou cannot transfer to yourself!\n";
            AccountNumberToTransferTo = _ReadAccountNumber("\nPlease Enter Another AccountNumber To Transfer From: ");
        }

        clsBankClient DestinationClient = clsBankClient::Find(AccountNumberToTransferTo);
        _PrintClient(DestinationClient);

        cout << "\nEnter transfer amount? ";
        float Amount = _ReadAmount();
        bool Transfer = SourceClient.Transfer(Amount, DestinationClient);
        while (!Transfer)
        {
            cout << "Amount Exceeds the available balance, Enter another transfer amount: ";
            Amount = _ReadAmount();
        }

        cout << "\nAre you sure do you want to withdraw this amount y/n? ";

        if (clsInputValidate::ReadYesNo())
        {
            if(Transfer) 
            {
                cout << "\nTransfer done successfuly\n";
                _PrintClient(DestinationClient);
                _PrintClient(SourceClient);
                SourceClient.RegisterTransferLog(Amount, DestinationClient, Global::User.UserName());
            }
            else 
            {
                cout << "\nTransfer Faild \n";
            }
        } 
        else 
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};
