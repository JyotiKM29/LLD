#include <iostream>
#include <vector>
#include <string>

using namespace std;

class PaymentMethod
{
public:
    virtual ~PaymentMethod() = default;
    virtual bool pay(long long amount) = 0;
};

class Wallet : public PaymentMethod
{
private:
    long long balance = 0;
    mutable mutex mtx;

public:
    Wallet(long long _balance)
    {
        if (balance < 0)
            throw invalid_argument("Invalid initial balance");
            
        this->balance = _balance;
    }

    bool pay(long long ammount) override
    {
        if (ammount <= 0)
            throw invalid_argument("Enter valid amount");

        lock_guard<mutex> lock(mtx);

        if (balance < ammount)
            throw invalid_argument("Insufficient amount");

        balance -= ammount;

        return true;
    }
};

class Bank
{
private:
    long long Balance = 0;
    mutable mutex mtx;

public:
    Bank(long long amount)
    {
        this->Balance = amount;
    }

    long long getBalance()
    {
        lock_guard<mutex> lock(mtx);
        return Balance;
    }

    bool debit(long long amount)
    {
        if(amount <= 0)
            throw invalid_argument("Enter valid amount");

        lock_guard<mutex> lock(mtx);

        if (Balance <amount)
            throw invalid_argument("Insuficient");

        Balance -= amount;

        return true;
    }
};

class UPI : public PaymentMethod
{
private:
    Bank *bank;

public:
    UPI(Bank *b)
    {
        this->bank = b;
    }

    bool pay(long long ammount) override
    {
        return bank->debit(ammount);
    }
};

class Credit : public PaymentMethod
{
private:
    long long limit;
    long long spent = 0;
    mutable mutex mtx;

public:
    Credit(long long amount)
    {
        this->limit = amount;
    }

    bool pay(long long ammount) override
    {
        if (ammount <= 0)
            throw invalid_argument("Enter valid amount");

        lock_guard<mutex> lock(mtx);

        if (limit - spent < ammount)
            throw invalid_argument("Insufficient amount");

        
        spent += ammount;

        return true;
    }
};

class Payment
{
private:
    PaymentMethod *pytm;

public:
    Payment(PaymentMethod *p)
    {
        this->pytm = p;
    }

    void setPaymentMethod(PaymentMethod *p)
    {
        this->pytm = p;
    }

    bool pay(long long amount)
    {
        if (pytm == nullptr)
        {
            throw invalid_argument("payment Method is not defined");
        }
        return pytm->pay(amount);
    }
};

int main()
{
    Bank bank(60000);
    Wallet wallet(3000);
    UPI upi(&bank);
    Credit credit(7000);

    Payment payment(&upi);

    cout << payment.pay(300) << endl;

    payment.setPaymentMethod(&wallet);

    cout << payment.pay(3000) << endl;

    return 0;
}