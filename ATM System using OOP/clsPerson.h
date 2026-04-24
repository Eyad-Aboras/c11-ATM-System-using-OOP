#pragma once
#include <iostream>
using namespace std;

class clsPerson
{

private:

    string _FirstName;
    string _LastName;
    string _Email;
    string _Phone;

public:
    
    clsPerson(string FirstName, string LastName, string Email, string Phone)
    {

        _FirstName = FirstName;
        _LastName = LastName;
        _Email = Email;
        _Phone = Phone;

    }


    // property Set
    void setFirstName(string FirstName)
    {
        _FirstName = FirstName;
    }

    // Property Get
    string GetFirstName()
    {
        return _FirstName;
    }

    __declspec(property(get = GetFirstName, put = setFirstName)) string FirstName;

    // property Set
    void setLastName(string LastName)
    {
        _LastName = LastName;
    }

    // Property Get
    string GetLastName()
    {
        return _LastName;
    }

    __declspec(property(get = GetLastName, put = setLastName)) string LastName;

    string FullName()
    {
        return _FirstName + " " + _LastName;
    }

    // property Set
    void setEmail(string Email)
    {
        _Email = Email;
    }

    // Property Get
    string GetEmail()
    {
        return _Email;
    }

    __declspec(property(get = GetEmail, put = setEmail)) string Email;

    // property Set
    void SetPhone(string Phone)
    {
        _Phone = Phone;
    }

    // Property Get
    string GetPhone()
    {
        return _Phone;
    }

    __declspec(property(get = GetPhone, put = SetPhone)) string Phone;


    void SendEmail(string Subject, string Body)
    {
        cout << "\nThe following message sent successfully to email : " << _Email;
        cout << "\nSubject : " << Subject;
        cout << "\nBody    : " << Body << endl;

    }

    void SendSMS(string TextMessage)
    {
        cout << "\nThe following SMS sent successfully to Phone : " << _Phone << endl;
        cout << TextMessage << endl;

    }

    //void Print()
    //{
    //    cout << "\nInfo:";
    //    cout << "\n___________________";
    //    cout << "\nFirstName: " << _FirstName;
    //    cout << "\nLastName : " << _LastName;
    //    cout << "\nFull Name: " << FullName();
    //    cout << "\nEmail    : " << _Email;
    //    cout << "\nPhone    : " << _Phone;
    //    cout << "\n___________________\n";

    //}

};
