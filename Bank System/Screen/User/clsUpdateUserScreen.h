#pragma once
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../Core/clsUser.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsUpdateUserScreen : protected clsScreen
{
private:
    static short _ReadPermissionsToSet()
    {
        short Permissions = 0;

        cout << "\nDo you want to give full access? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n ";

        cout << "\nShow Client List? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << "\nAdd New Client? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << "\nDelete Client? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << "\nUpdate Client? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\nFind Client? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << "\nTransactions? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << "\nManage Users? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }

        cout << "\nShow Register Login List? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pRegisterLogin;
        }

        cout << "\nCurrency Exchange? y/n? ";
        if (clsInputValidate::ReadYesNo())
        {
            Permissions += clsUser::enPermissions::pCurrencyExchange;
        }
        
        return Permissions;
    }

    static void _ReadUserInfo(clsUser &User)
    {
        cout << "\nEnter FirstName: ";
        User.FirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        User.LastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        User.Email(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        User.Phone(clsInputValidate::ReadString());

        cout << "\nEnter Password: ";
        User.Password(clsInputValidate::ReadString());

        cout << "\nEnter Permission: ";
        User.Permissions(_ReadPermissionsToSet());
    }

    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName();
        cout << "\nLastName    : " << User.LastName();
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email();
        cout << "\nPhone       : " << User.Phone();
        cout << "\nUserName    : " << User.UserName();
        cout << "\nPassword    : " << User.Password();
        cout << "\nPermissions : " << User.Permissions();
        cout << "\n___________________\n";
    }

    static string _ReadUserName()
    {
        cout << "\nPlease enter UserName? ";
        string UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUser is not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
        }
        return UserName;
    }
public:
    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("\t Update User Screen");

        string UserName = _ReadUserName();

        clsUser User = clsUser::Find(UserName);

        _PrintUser(User);

        cout << "\nAre you sure you want to update this User y/n? ";

        if (clsInputValidate::ReadYesNo())
        {
            cout << "\n\nUpdate User Info:";
            cout << "\n____________________\n";

            _ReadUserInfo(User);

            clsUser::enSaveResult SaveResult;

            SaveResult = User.Save();

            switch (SaveResult)
            {
                case  clsUser::enSaveResult::svSuccessful:
                {
                    cout << "\nUser Updated Successfully :-)\n";
                    _PrintUser(User);
                    break;
                }
                case clsUser::enSaveResult::svNullObject:
                {
                    cout << "\nError User was not saved because it's Empty";
                    break;
                }
            }
        }
    }
};
