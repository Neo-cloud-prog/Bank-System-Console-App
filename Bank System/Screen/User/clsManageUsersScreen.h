#pragma once
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
using namespace std;

class clsManageUsersScreen : protected clsScreen
{
private:
    enum enManageUsersMenueOptions
    {
        eListUsers = 1,
        eAddNewUser = 2,
        eDeleteUser = 3,
        eUpdateUser = 4,
        eFindUser = 5,
        eMainMenue = 6
    };

    static short _ReadManageUsersMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = clsInputValidate::ReadNumberBetween<short>(1, 6, "Enter Number between 1 to 6? ");
        return Choice;
    }

    static void _ListUsersScreen()
    {
        clsListUsersScreen::ShowUsersList();
    }

    static void _AddNewUserScreen()
    {
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }

    static void _DeleteUserScreen()
    {
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _UpdateUserScreen()
    {
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _FindUserScreen()
    {
        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {
        switch (ManageUsersMenueOption)
        {
            case enManageUsersMenueOptions::eListUsers:
            {
                _Show(_ListUsersScreen);
                _GoBackTo(ManageUsersMenue);
                break;
            }

            case enManageUsersMenueOptions::eAddNewUser:
            {
                _Show(_AddNewUserScreen);
                _GoBackTo(ManageUsersMenue);
                break;
            }

            case enManageUsersMenueOptions::eDeleteUser:
            {
                _Show(_DeleteUserScreen);
                _GoBackTo(ManageUsersMenue);
                break;
            }

            case enManageUsersMenueOptions::eUpdateUser:
            {
                _Show(_UpdateUserScreen);
                _GoBackTo(ManageUsersMenue);
                break;
            }

            case enManageUsersMenueOptions::eFindUser:
            {
                _Show(_FindUserScreen);
                _GoBackTo(ManageUsersMenue);
                break;
            }

            case enManageUsersMenueOptions::eMainMenue:
            {
                // do nothing here the main screen will handle it :-) ;
            }
        }
    }
public:
    static void ManageUsersMenue()
    {
        _ResetScreen();
        _DrawScreenHeader("\t Manage Users Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Manage Users Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformManageUsersMenueOption((enManageUsersMenueOptions)_ReadManageUsersMenueOption());
    }
};