#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsBankClient.h"
#include "../../Lib/clsInputValidate.h"

class clsDepositScreen : public clsScreen
{
private:
    static float _ReadAmount()
    {
        cout << "\nPlease enter deposit amount? ";
        float Amount = clsInputValidate::ReadNumber<float>();
        return Amount;
    }
    
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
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

    static string _ReadAccountNumber()
    {
        cout << "\nPlease enter AccountNumber? ";
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }
public:
    static void ShowDepositScreen()
    {
        _DrawScreenHeader("\t Deposit Screen");

        string AccountNumber = _ReadAccountNumber();

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        float Amount = _ReadAmount();

        cout << "\nAre you sure do you want to deposit this amount y/n? ";

        if (clsInputValidate::ReadYesNo())
        {
            if (Client.Deposit(Amount))
            {
                cout << "\nAmount Deposit Successfully :-)\n";
                cout << "\nNew Balance Is: " << Client.AccountBalance();
            }
            else
            {
                cout << "\nError In Depositing The Amount\n";
            }
        } 
        else 
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};