#pragma once
#include <iostream>
#include "../clsScreen.h"
#include "../../Core/clsUser.h"
#include "../../Lib/clsInputValidate.h"

class clsDeleteUserScreen : protected clsScreen
{
private:
    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName();
        cout << "\nLastName    : " << User.LastName();
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email();
        cout << "\nPhone       : " << User.Phone();
        cout << "\nUser Name   : " << User.UserName();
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
    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\tDelete User Screen");

        string UserName = _ReadUserName();

        clsUser User1 = clsUser::Find(UserName);
        _PrintUser(User1);

        cout << "\nAre you sure you want to delete this User y/n? ";

        if (clsInputValidate::ReadYesNo())
        {
            clsUser::enDeleteResult DeleteResult = User1.Delete();
            if (DeleteResult == clsUser::enDeleteResult::Successful)
            {
                cout << "\nUser Deleted Successfully :-)\n";
                _PrintUser(User1);
            }
            else if(DeleteResult == clsUser::enDeleteResult::FailedDeleteAdmin) 
            {
                cout << "You cannot delete the admin\n";
            }
            else
            {
                cout << "\nError User Was not Deleted\n";
            }
        }
    }
};
