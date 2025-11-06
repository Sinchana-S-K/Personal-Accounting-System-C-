#include<iostream>
#include<string.h>
using namespace std;

class inventory
{
    protected:
    string exp;
    string inc;
    public:
    string get_exp()
    {
        cout<<"\nEnter reason for expense: ";
        cin.clear();
        cin.ignore();
        getline(cin, exp);
        return exp;
    }
    string get_inc()
    {
        cout<<"\nEnter reason for income: ";
        cin.clear();
        cin.ignore();
        getline(cin, inc);
        return inc;
    }
};
class contactinfo
{
    protected:
    string phone;
    string email;
    public:
    void get_contact()
    {
        cout<<"Enter your phone number: ";
        cin.clear();
        cin.ignore();
        getline(cin, phone);
        if(phone.length()!=10)
        {
            cout<<"Invalid phone number. Please enter a valid 10 digit phone number: ";
            cin.clear();
            cin.ignore();
            getline(cin, phone);
        }
        cout<<"Enter your email: ";
        cin.clear();
        cin.ignore();
        getline(cin, email);
    }
    void display_contact()
    {
        cout<<"\n--------------------------------"<<endl;
        cout<<"Phone number: "<<phone<<endl;
        cout<<"Email: "<<email<<endl;
        cout<<"--------------------------------"<<endl;
    }
};

class transactionhistory: public inventory
{
    protected:
    string transactions;
    public:
    void add_transaction(float income)
    {
        inc=get_inc();
        transactions += "Income: \t+" + to_string(income) + "\t" + inc + "\n";
    }
    void add_transaction_exp(float expense)
    {
        exp=get_exp();
        transactions += "Expense: \t-" + to_string(expense) + "\t" + exp + "\n";
    }
    void add_transaction_sal(float salary)
    {
        transactions += "Income: \t+" + to_string(salary) + "\t Salary \n";
    }
    void display_transactions()
    {
        cout<<transactions;
    }
};

class account: public contactinfo, public transactionhistory
{
    float salary;
    char name[20];
    int id;
    float balance;
    float bonus;
    public:
        float get_acc_info(void);
        char* get_name(void);
        int get_id(void);
        void display(void);
        void add();
        void sub();
        void add_bonus(float bonusamt = 100.0); 
        void add_bonus(float bonusamt, string reason);
        static void display_all_acc(account acc[], int count)
        {
            cout << "\nAll the created accounts are: \n";
            if (count == 0)
            {
                cout << "No accounts have been created";
                return;
            }
             for (int i = 0; i < count; i++)
            {
                cout << acc[i].id << " - " << acc[i].name << endl;
            }
        }

        account()
        {
            id=0;
            balance=0.0;
            salary=0.0;
            bonus=0.0;
            strcpy(name, "dummy");
        }
        account(int acc_id, float acc_balance, float acc_salary, float acc_bonus, char acc_name[20])
        {
            id=acc_id;
            balance=acc_balance;
            salary=acc_salary;
            bonus=acc_bonus;
            strcpy(name, acc_name);

        }
        friend int find(account acc[], int count, int acc_num)
        {
            while(true)
            {
                for(int i=0; i<count; i++)
                {
                    if(acc[i].get_id() == acc_num)
                    {
                        return i; //return the index of the account
                    }
                }
                cout<<"Account not found. Please enter a valid account number: ";
                cout<<"The existing accounts are: \n";
                cout<<"+-----+\n"; 
                for(int i=0; i<count; i++)
                {
                    int accid=acc[i].get_id();
                    cout<<"| "<<accid<<" |\n";
                }
                cout<<"+-----+\n";
                cin>>acc_num;
                while(cin.fail())
                {
                    cout<<"Please enter a numeric value: ";
                    cin.clear();
                    cin.ignore();
                    cin>>acc_num;
                }
            }
        }
        friend void combine_acc(account acc[], int count)
        {
            int acc_id1, acc_id2;
            cout<<"\nEnter account ids of the accounts you want to combine\n";
            cout<<"Id of first number: ";
            cin>>acc_id1;
            while(cin.fail())
            {
                cout<<"Please enter a numeric value: ";
                cin.clear();
                cin.ignore();
                cin>>acc_id1;
            }
            while(acc_id1>1000 || acc_id1<100)
            {
                cout<<"\nInvalid account number. Enter again: ";
                cin>>acc_id1;
                 while(cin.fail())
                {
                    cout<<"Please enter a numeric value: ";
                    cin.clear();
                    cin.ignore();
                    cin>>acc_id1;
                }
            }
            acc_id1 = find(acc, count, acc_id1);
            cout<<"Id of second number: ";
            cin>>acc_id2;
            while(cin.fail())
            {
                cout<<"Please enter a numeric value: ";
                cin.clear();
                cin.ignore();
                cin>>acc_id2;
            }
            while(acc_id2>1000 || acc_id2<100)
            {
                cout<<"\nInvalid account number. Enter again: ";
                cin>>acc_id2;
                 while(cin.fail())
                {
                    cout<<"Please enter a numeric value: ";
                    cin.clear();
                    cin.ignore();
                    cin>>acc_id2;
                }
            }
            acc_id2 = find(acc, count, acc_id2);
            int sum = acc[acc_id1] + acc[acc_id2];
            cout<<"Combined balance is: ";
            cout<<sum<<endl;

        }
        float operator+(account a)
        {
            return (balance + a.balance);
        }
        void operator ++ ()
        {
            balance+=salary;
            cout<<"New balance: "<<balance;
            add_transaction_sal(salary);
        }
};


//to get input of each account 
float account::get_acc_info(void)
{
    cout<<"\nEnter your name: ";
    cin.getline(name, 20);
    cout<<"Enter your id(Enter in the format of xxx i.e. three digit number): ";
    cin>>id;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>id;
    }
    while(id<100 || id>999)
    {
        cout<<"Invalid id. Please enter a valid id in the format of xxx: ";
        cin>>id;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>id;
        }
    }
    cout<<"Enter your current balance: ";
    cin>>balance;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>balance;
    }
    while(balance<0)
    {
        cout<<"Balance cannot be a negative number, please enter a valid balance: ";
        cin>>balance;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>balance;
        }
    }
    cout<<"Enter your salary: ";
    cin>>salary;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>salary;
    }
    while(salary<0)
    {
        cout<<"Salary cannot be a negavtive number, please enter a valid salary: ";
        cin>>salary;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>salary;
        }
    }
    
    return balance;
}

//to get name 
char* account::get_name(void)
{
    return name;
}
int account::get_id(void)
{
    return id;
}

//displays account information
void account::display(void)
{
    cout<<"-------------------------------\n";
    cout<<"Name: "<<name;
    cout<<"\nId: "<<id;
    cout<<"\nCurrent balance: "<<balance;
    cout<<"\nSalary: "<<salary;
    cout<<"\n-------------------------------";
}

//to deposit
void account::add()
{
    float amt;
    cout<<"\nEnter amount to deposit: ";
    cin>>amt;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>amt;
    }
    balance=balance+amt;
    cout<<"Current balance: "<<balance;
    add_transaction(amt);
}

//to withdraw
void account::sub()
{
    float amt;
    cout<<"\nEnter amount to withdraw: ";
    cin>>amt;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>id;
    }
    while(amt>balance)
    {
        cout<<"There is not enough money in your account. Please enter another amount: ";
        cin>>amt;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>amt;
        }
    }
    balance=balance-amt;
    cout<<"Current balance: "<<balance;
    add_transaction_exp(amt);
}
void account::add_bonus(float bonusamt) 
{
    salary=salary+bonusamt;
    cout <<"Current salary: "<< salary;
}
void account::add_bonus(float bonusamt, string reason)
{
    salary=salary+bonusamt;
    cout<<"Current salary: "<< salary<<endl;
    cout<<"Reason: "<<reason<<endl;
    
}
bool alphabet(char* str) 
{
    for (int i = 0; str[i] != '\0'; i++) 
    {
        if ((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a' && str[i] <= 'z')) 
        {
            return true; 
        }
    }
    return false;
}


int main()
{
    account obj[100]; 
    account dummy(101, 1000.0, 1000.0, 500.0,"dummy"); //paramterized constructor
    account dummy2(dummy); //copy constructor 
    int choice; // choice of what function to perform within the account
    int acc_choice; //choice to add a new account or work with an existing one
    int acc_num; //account number user wants to work with
    int obj_arr=-1; //object array number that user wants to work with
    int count=0; //to count number of accounts created
    char reason[500]; //reason for bonus
    float bonus;

    cout<<"------------------------------------------------------\n";
    cout<<"     Welcome to the personal accounting system! \n";
    cout<<"------------------------------------------------------\n";
    cout<<"You can create up to 100 accounts. \n";
    cout<<"You can start creating accounts and identify them with their respective account ids. \n";
    cout<<"Choose the function you want to perform \n";
    beg:
    for(int i=0; i<100; i++)
    {
        cout<<"\nEnter 1 if you want to add an account. \nEnter 2 if you want to work with an account\nEnter 3 to display all existing accounts\nEnter 4 to combine balance of two accounts \nEnter -1 to exit program: \n";
        cin>>acc_choice;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>acc_choice;
        }
        while(acc_choice!=1 && acc_choice!=2 && acc_choice!=-1 && acc_choice!=3 && acc_choice!=4)
        {
            cout<<"Invalid input. Enter again: ";
            cin>>acc_choice;
            while(cin.fail())
            {
                cout<<"Please enter a numeric value: ";
                cin.clear();
                cin.ignore();
                cin>>acc_choice;
            }
        }
        if(acc_choice==1)
        {
            cin.ignore();
            obj[count].get_acc_info();
            obj[count].get_contact();
            for (int j=0; j<count; j++)
            {
                while(obj[count].get_id()==obj[j].get_id())
                {
                    if(count!=j)
                    {
                        cout<<"Account id already exists. Please enter a different id: ";
                        cin.ignore();
                        obj[i].get_acc_info();
                        j=0; //reset j to check all accounts again
                    }
                    else
                    {
                        break; //id is unique, break the loop
                    }
                }
            }
                cout<<"Account created successfully. \n";
                count++;
                continue;
        }
        else if(acc_choice==2) 
        {
            if(count==0)
            {
                dummy.display();
                continue;
            }
            else
            break;
        }
        
        else if(acc_choice==-1)
        {
            cout<<"Exiting program. \n";
            return 0;
        }
        else if(acc_choice==3)
        {
            if (count>0)
            account::display_all_acc(obj, count);
            else
            dummy2.display();
        }
        else if (acc_choice==4)
        {
            if (count==0)
            cout<<"No accounts have been created yet";
            else
            combine_acc(obj, count);
        }
        else
        {
            cout<<"";
        }
        
    }
    char name[20];
    cout<<"\nEnter the account number you want to work with: ";
    cin>>acc_num;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>acc_num;
    }
    while(acc_num<100 || acc_num>999)
    {
        cout<<"Invalid account number, please enter a valid account number in the format of xxx: ";
        cin>>acc_num;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>acc_choice;
        }
    }
    obj_arr = find(obj, count, acc_num);

    strcpy(name, obj[obj_arr].get_name());
    cout<<"\nWelcome to your personal accounting system, "<<name<<"! \nEnter a valid number to perform the corresponding function\n";
    cout<<"+-------------------------------+";
    cout<<"\n|1. Display your information    |";
    cout<<"\n|2. Record income               |";
    cout<<"\n|3. Record expense              |";
    cout<<"\n|4. Record salary               |";
    cout<<"\n|5. Add bonus                   |";
    cout<<"\n|6. Display transaction history |\n";
    cout<<"+-------------------------------+\n";
    cin>>choice;
    while(cin.fail())
    {
        cout<<"Please enter a numeric value: ";
        cin.clear();
        cin.ignore();
        cin>>choice;
    }
    
    while(choice!=0)
    {
        switch(choice)
        {
            case 1: obj[obj_arr].display(); obj[obj_arr].display_contact(); 
            break;
            case 2: obj[obj_arr].add();
            break;
            case 3: obj[obj_arr].sub();
            break;
            case 4: ++obj[obj_arr];
            break;
            case 5: 
            {
                int bonuschoice;
                cout << "\nEnter 1 to add custom bonus, else default will be 100: ";
                cin >> bonuschoice;
                while(cin.fail())
                {
                    cout<<"Please enter a numeric value: ";
                    cin.clear();
                    cin.ignore();
                    cin>>bonuschoice;
                }
                if (bonuschoice == 1) 
                {
                    cout << "Enter bonus amount: ";
                    cin >> bonus;
                    while(cin.fail())
                    {
                        cout<<"Please enter a numeric value: ";
                        cin.clear();
                        cin.ignore();
                        cin>>bonus;
                    }
                    cout<<"Enter reason for bonus: ";
                    cin.clear();
                    cin.ignore();
                    cin.getline(reason, 500);
                    if (alphabet(reason))
                        obj[obj_arr].add_bonus(bonus, reason); 
                    else 
                        obj[obj_arr].add_bonus(bonus); 
                } 
                else 
                {
                    cout<<"Enter reason for bonus: ";
                    cin.clear();
                    cin.ignore();
                    cin.getline(reason, 500);
                    if (alphabet(reason))
                        obj[obj_arr].add_bonus(100.0, reason); 
                    else 
                        obj[obj_arr].add_bonus(); 
                }
                
                break;
            }
            case 6: 
            {
                cout<<"\nYour transaction history is: \n";
                obj[obj_arr].display_transactions();
                break;
            }
            default: cout<<"\nInvalid input";
            break;
        }
    
        cout<<"\nEnter your choice (0 to exit program and -1 to exit account): ";
        cin>>choice;
        while(cin.fail())
        {
            cout<<"Please enter a numeric value: ";
            cin.clear();
            cin.ignore();
            cin>>choice;
        }
        if (choice==-1)
        {
            cout<<"Exiting account for "<<name<<". \n";
            goto beg;
        }
    }

    return 0;
}
