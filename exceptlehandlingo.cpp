#include <iostream>
#include <string>

using namespace std;

class Account
{
public:
    int id;
    string username;
    string password;
    string fullname;

    Account() {}

    Account(int id, string username, string password, string fullname)
    {
        this->id = id;
        this->username = username;
        this->password = password;
        this->fullname = fullname;
    }
};

class MyException
{
protected:
    string text;

public:
    MyException(string text)
    {
        this->text = text;
    }

    virtual void Show()
    {
        cout << text << endl;
    }
};

class StorageException : public MyException
{
public:
    StorageException(string text)
        : MyException(text)
    {
    }
};

class Storage
{
private:
    Account* accounts = nullptr;
    int count = 0;

public:
    void Add(Account account)
    {
        Account* temp = new Account[count + 1];

        for (int i = 0; i < count; i++)
            temp[i] = accounts[i];

        temp[count] = account;

        delete[] accounts;
        accounts = temp;

        count++;
    }

    void EncryptUser(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (accounts[i].id == id)
            {
                for (char& c : accounts[i].password)
                    c += 1;

                return;
            }
        }

        throw StorageException("User tapilmadi");
    }

    void ShowAll()
    {
        for (int i = 0; i < count; i++)
        {
            cout << accounts[i].id << " "
                << accounts[i].username << " "
                << accounts[i].fullname << endl;
        }
    }

    int GetCount()
    {
        return count;
    }
};

class Auth
{
private:
    Storage& storage;

public:
    Auth(Storage& storage)
        : storage(storage)
    {
    }

    void Register(string username,
        string password,
        string fullname)
    {
        if (username.length() < 6)
            throw StorageException("Username cox qisadir");

        if (password.length() < 4)
            throw StorageException("Password cox qisadir");

        Account account(
            storage.GetCount() + 1,
            username,
            password,
            fullname);

        storage.Add(account);
    }
};

int main()
{
    Storage storage;
    Auth auth(storage);

    try
    {
        auth.Register(
            "abbas123",
            "12345",
            "Abbas Guliyev");

        storage.EncryptUser(1);

        storage.ShowAll();

        cout << "\nEmeliyyat ugurla bitdi\n";
    }
    catch (MyException& ex)
    {
        ex.Show();
    }

    return 0;
}