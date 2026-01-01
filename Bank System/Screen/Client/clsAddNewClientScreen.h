#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsBankClient.h"
#include "../../Lib/clsInputValidate.h"
#include <iomanip>
using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient &Client)
    {
        cout << "\nEnter FirstName: ";
        Client.FirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        Client.LastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        Client.Email(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        Client.Phone(clsInputValidate::ReadString());

        cout << "\nEnter PinCode: ";
        Client.PinCode(clsInputValidate::ReadString());

        cout << "\nEnter Account Balance: ";
        Client.AccountBalance(clsInputValidate::ReadNumber<float>());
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
        cout << "\nPinCode     : " << Client.PinCode();
        cout << "\nBalance     : " << Client.AccountBalance();
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber()
    {
        cout << "\nPlease enter AccountNumber? ";
        string AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is already exist, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }
public:
    static void ShowAddNewClientScreen()
    {
        _DrawScreenHeader("\t  Add New Client Screen");

        string AccountNumber = _ReadAccountNumber();

        clsBankClient NewClient = clsBankClient::CreateNewClient(AccountNumber);

        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResult SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
            case clsBankClient::enSaveResult::svSuccessful:
            {
                cout << "\nAccount Addeded Successfully :-)\n";
                _PrintClient(NewClient);
                break;
            }
            case clsBankClient::enSaveResult::svNullObject:
            {
                cout << "\nError account was not saved because it's Empty";
                break;
            }
            case clsBankClient::enSaveResult::svExistingAccountNumber:
            {
                cout << "\nError account was not saved because account number is used!\n";
                break;
            }
        }
    }
};
