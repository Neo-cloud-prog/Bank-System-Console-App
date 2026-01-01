#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "../Lib/clsString.h"
#include "../Lib/clsDate.h"
#include "../Lib/clsTime.h"
#include "../Lib/clsUtil.h"
using namespace std;

class clsUser : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    enMode _Mode;
    string _UserName;
    string _Password;
    short _Permissions;
    bool _MarkedForDelete = false;

    static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
    {
        vector<string> vUserData;
        vUserData = clsString::Split(Line, Seperator);
        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2], vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5]), stoi(vUserData[6]));
    }

    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
    {
        string UserRecord = "";
        UserRecord += User.FirstName() + Seperator;
        UserRecord += User.LastName() + Seperator;
        UserRecord += User.Email() + Seperator;
        UserRecord += User.Phone() + Seperator;
        UserRecord += User.UserName() + Seperator;
        UserRecord += clsUtil::EncryptText(User.Password()) + Seperator;
        UserRecord += to_string(User.Permissions());
        return UserRecord;
    }

    static vector<clsUser> _LoadUsersDataFromFile()
    {
        vector<clsUser> vUsers;

        fstream MyFile;
        MyFile.open("Data/Users.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {

            string Line;

            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                vUsers.push_back(User);
            }

            MyFile.close();
        }

        return vUsers;
    }

    static void _SaveUsersDataToFile(vector<clsUser> vUsers)
    {
        fstream MyFile;
        MyFile.open("Data/Users.txt", ios::out); // overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsUser U : vUsers)
            {
                if (U.MarkedForDeleted() == false)
                {
                    // we only write records that are not marked for delete.
                    DataLine = _ConverUserObjectToLine(U);
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser &U : _vUsers)
        {
            if (U.UserName() == UserName())
            {
                U = *this;
                break;
            }
        }

        _SaveUsersDataToFile(_vUsers);
    }

    void _AddNew()
    {
        _AddDataLineToFile("Data/Users.txt", _ConverUserObjectToLine(*this));
    }

    static void _AddDataLineToFile(string FileName, string stDataLine)
    {
        fstream MyFile;
        MyFile.open(FileName, ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }
    }

    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
public:
    enum enPermissions
    {
        eAll = -1, 
        pListClients = 1, 
        pAddNewClient = 2, 
        pDeleteClient = 4,
        pUpdateClients = 8, 
        pFindClient = 16, 
        pTranactions = 32,
        pManageUsers = 64,
        pRegisterLogin = 128,
        pCurrencyExchange = 256
    };

    clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permissions) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    }

    class clsRegisterLogin
    {
    private:
        string _LoginDateTime = clsDate().ToString() + " - " + clsTime().ToString();
        string _LogedUserName = "";
        string _LogedPassword = "";
        short _LogedPermissions = 0;

        static string _ConverRegisterLoginObjectToLine(clsRegisterLogin RegisterLogin, string Seperator = "#//#")
        {
            string RegisterLoginRecord = "";
            RegisterLoginRecord += RegisterLogin._LoginDateTime + Seperator;
            RegisterLoginRecord += RegisterLogin._LogedUserName + Seperator;
            RegisterLoginRecord += clsUtil::EncryptText(RegisterLogin._LogedPassword) + Seperator;
            RegisterLoginRecord += to_string(RegisterLogin._LogedPermissions);
            return RegisterLoginRecord;
        }
        
        static clsRegisterLogin _ConvertLinetoRegisterLoginObject(string Line, string Seperator = "#//#")
        {
            vector<string> vRegisterLoginData;
            vRegisterLoginData = clsString::Split(Line, Seperator);
            clsRegisterLogin RegisterLogin;
            RegisterLogin._LoginDateTime = vRegisterLoginData[0];
            RegisterLogin._LogedUserName = vRegisterLoginData[1];
            RegisterLogin._LogedPassword = clsUtil::DecryptText(vRegisterLoginData[2]);
            RegisterLogin._LogedPermissions = stoi(vRegisterLoginData[3]);
            return RegisterLogin;
        }
        
        static vector<clsRegisterLogin> _LoadRegisterLoginsDataFromFile()
        {
            vector<clsRegisterLogin> vRegisterLogins;

            fstream MyFile;
            MyFile.open("Data/RegisterLogins.txt", ios::in); // read Mode

            if (MyFile.is_open())
            {
                string Line;

                while (getline(MyFile, Line))
                {
                    clsRegisterLogin RegisterLogin = _ConvertLinetoRegisterLoginObject(Line);
                    vRegisterLogins.push_back(RegisterLogin);
                }
                MyFile.close();
            }
            return vRegisterLogins;
        }
    public:
        clsRegisterLogin() {}

        clsRegisterLogin(string LogedUserName, string LogedPassword, short LogedPermissions) 
        {
            _LogedUserName = LogedUserName;
            _LogedPassword = LogedPassword;
            _LogedPermissions = LogedPermissions;
        }

        string LoginDateTime() 
        {
            return _LoginDateTime;
        }

        string LogedUserName()
        {
            return _LogedUserName;
        }

        string LogedPassword()
        {
            return _LogedPassword;
        }

        short LogedPermissions()
        {
            return _LogedPermissions;
        }
        
        void Save()
        {
            _AddDataLineToFile("Data/RegisterLogins.txt", _ConverRegisterLoginObjectToLine(*this));
        }
        
        static vector<clsRegisterLogin> List()
        {
            return _LoadRegisterLoginsDataFromFile();
        }
    };
    
    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }

    string UserName()
    {
        return _UserName;
    }

    void UserName(string UserName)
    {
        _UserName = UserName;
    }

    void Password(string Password)
    {
        _Password = Password;
    }

    string Password()
    {
        return _Password;
    }

    void Permissions(int Permissions)
    {
        _Permissions = Permissions;
    }

    short Permissions()
    {
        return _Permissions;
    }

    static clsUser Find(string UserName)
    {
        fstream MyFile;
        MyFile.open("Data/Users.txt", ios::in); // read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.UserName() == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password)
    {
        clsUser User = Find(UserName);
        return User.Password() == Password ? User : _GetEmptyUserObject();
    }

    static bool IsUserExist(string UserName)
    {
        return !Find(UserName).IsEmpty();
    }

    static bool IsUserExist(string UserName, string Password)
    {
        return !Find(UserName, Password).IsEmpty();
    }

    static vector<clsUser> GetUsersList()
    {
        return _LoadUsersDataFromFile();
    }

    static clsUser CreateNewUser(string UserName) 
    {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    enum enSaveResult
    {
        svNullObject = 0,
        svSuccessful = 1,
        svExistingUser = 2
    };

    enSaveResult Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
            return enSaveResult::svNullObject;

        case enMode::UpdateMode:
            _Update();
            return enSaveResult::svSuccessful;
        case enMode::AddNewMode:
            if (IsUserExist(_UserName))
            {
                return svExistingUser;
            }
            _AddNew();
            _Mode = enMode::UpdateMode;
            return enSaveResult::svSuccessful;
        }
        return enSaveResult::svNullObject;
    }

    enum enDeleteResult 
    {
        Successful = 0,
        FailedDeleteAdmin = 1,
        FailedDeleteNullObject = 2
    };

    enDeleteResult Delete()
    {
        vector<clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser &User : _vUsers)
        {
            if (User.UserName() == _UserName)
            {
                if(_UserName == "Admin") {
                    return enDeleteResult::FailedDeleteAdmin;
                }
                User._MarkedForDelete = true;
                _SaveUsersDataToFile(_vUsers);
                this->Reinitialize();
                return enDeleteResult::Successful;;
            }
        }
        return enDeleteResult::FailedDeleteNullObject;
    }

    static clsUser CreateUninitializedUser()
    {
        return _GetEmptyUserObject();
    }

    void Reinitialize() 
    {
        *this = _GetEmptyUserObject();
    } 

    bool AuthorisedTo(enPermissions Permission)
    {
        return (_Permissions & Permission) == Permission;
    }

    void Log() 
    {
        clsRegisterLogin UserRegisterLogin(this->_UserName, this->_Password, this->_Permissions);
        UserRegisterLogin.Save();
    }
};