#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<cstdio>
using namespace std;
class household
{
    private:
    string id,head,address,contact,status;
    int members;
    public:
    household()
    {
        id=" ";
        head=" ";
        address=" ";
        members=0;
        contact=" ";
        status="active";
    }
    bool isIdExists(string checkId)
    {
        ifstream file("registerhouse.txt");
        string line;
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==checkId)
            {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }
    void registerhousehold()
    {
        cout<<"Enter the Household ID: ";
        cin>>id;
        cin.ignore(10000,'\n');
        if(isIdExists(id))
        {
            cout<<"\nHousehold ID already registered! Cannot register duplicate ID.";
            return;
        }
        cout<<"Enter the headname: ";
        getline(cin,head);
        cout<<"Enter the address/Block Number: ";
        getline(cin,address);
        cout<<"Enter the number of members: ";
        cin>>members;
        cin.ignore(10000,'\n');
        cout<<"Enter contact Number: ";
        getline(cin,contact);
        status="active";
        ofstream file("registerhouse.txt",ios::app);
        file<<id<<"|"<<head<<"|"<<address<<"|"<<members<<"|"<<contact<<"|"<<status<<endl;
        file.close();
        cout<<"\nHousehold register successfully";
    }
    void display()
    {
        ifstream file("registerhouse.txt");
        string line;
        while(getline(file,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            size_t p4=line.find("|",p3+1);
            size_t p5=line.find("|",p4+1);
            if(p1==string::npos||p5==string::npos) continue;
            string h_id=line.substr(0,p1);
            string h_head=line.substr(p1+1,p2-p1-1);
            string h_addr=line.substr(p2+1,p3-p2-1);
            string h_mem=line.substr(p3+1,p4-p3-1);
            string h_con=line.substr(p4+1,p5-p4-1);
            string h_st=line.substr(p5+1);
            cout<<"\nHousehold ID : "<<h_id<<" | Head : "<<h_head<<" | Address : "<<h_addr<<" | Members : "<<h_mem<<" | Contact : "<<h_con<<" | Status : "<<h_st<<endl;
        }
        file.close();
    }
    void search()
    {
        string key,line;
        bool found=false;
        cout<<"\nEnter the household id to search: ";
        getline(cin,key);
        ifstream file("registerhouse.txt");
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==key)
            {
                size_t p1=line.find("|");
                size_t p2=line.find("|",p1+1);
                size_t p3=line.find("|",p2+1);
                size_t p4=line.find("|",p3+1);
                size_t p5=line.find("|",p4+1);
                string h_id=line.substr(0,p1);
                string h_head=line.substr(p1+1,p2-p1-1);
                string h_addr=line.substr(p2+1,p3-p2-1);
                string h_mem=line.substr(p3+1,p4-p3-1);
                string h_con=line.substr(p4+1,p5-p4-1);
                string h_st=line.substr(p5+1);
                cout<<"\nHousehold ID : "<<h_id<<" | Head : "<<h_head<<" | Address : "<<h_addr<<" | Members : "<<h_mem<<" | Contact : "<<h_con<<" | Status : "<<h_st<<endl;
                found=true;
                break;
            }
        }
        file.close();
        if(!found)
        cout<<"\nHousehold id is not found";
    }
    void modify()
    {
        string key,line;
        bool found=false;
        cout<<"Enter the Household id to modify: ";
        getline(cin,key);
        ifstream file("registerhouse.txt");
        ofstream temp("temp.txt");
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==key)
            {
                string st=line.substr(line.rfind("|")+1);
                cout<<"\nEnter the New Head Name: ";
                getline(cin,head);
                cout<<"\nEnter the New address: ";
                getline(cin,address);
                cout<<"\nEnter the New Number of members: ";
                cin>>members;
                cin.ignore(10000,'\n');
                cout<<"\nEnter the New Contact number: ";
                getline(cin,contact);
                temp<<key<<"|"<<head<<"|"<<address<<"|"<<members<<"|"<<contact<<"|"<<st<<endl;
                found=true;
            }
            else
            temp<<line<<endl;
        }
        file.close();
        temp.close();
        remove("registerhouse.txt");
        rename("temp.txt","registerhouse.txt");
        if(found)
        cout<<"\nHousehold is updated";
        else
        cout<<"\nHousehold not found";
    }
    void deletehouse()
    {
        string key,line;
        cout<<"Enter the Household id to delete: ";
        getline(cin,key);
        bool found=false;
        ifstream file("registerhouse.txt");
        ofstream temp("temp.txt");
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==key)
            found=true;
            else
            temp<<line<<endl;
        }
        file.close();
        temp.close();
        remove("registerhouse.txt");
        rename("temp.txt","registerhouse.txt");
        if(found)
        cout<<"\nHousehold is deleted!";
        else
        cout<<"\nHousehold is not found";
    }
    void changestatus(string s)
    {
        string key,line;
        bool found=false;
        cout<<"Enter Household ID: ";
        getline(cin,key);
        ifstream file("registerhouse.txt");
        ofstream temp("temp.txt");
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==key)
            {
                size_t pos=line.rfind("|");
                line=line.substr(0,pos+1)+s;
                found=true;
            }
            temp<<line<<endl;
        }
        file.close();
        temp.close();
        remove("registerhouse.txt");
        rename("temp.txt","registerhouse.txt");
        if(found)
        cout<<"\nStatus updated successfully";
        else
        cout<<"\nHousehold not found";
    }
    void menu()
    {
        int choice;
        do
        {
            cout<<"\n-----------SMART WATER MANAGEMENT--------------";
            cout<<"\n1.Register";
            cout<<"\n2.Display all households";
            cout<<"\n3.Search Households";
            cout<<"\n4.Modify Households";
            cout<<"\n5.Delete households";
            cout<<"\n6.Activate connection";
            cout<<"\n7.Deactivate connection";
            cout<<"\n8.Exit";
            cout<<"\nEnter your choice: ";
            cin>>choice;
            cin.ignore(10000,'\n');
            switch(choice)
            {
                case 1:registerhousehold();break;
                case 2:display();break;
                case 3:search();break;
                case 4:modify();break;
                case 5:deletehouse();break;
                case 6:changestatus("active");break;
                case 7:changestatus("Inactive");break;
                case 8:cout<<"Exit";break;
                default:cout<<"\nInvalid choice";break;
            }
        }while(choice!=8);
    }
};
class Tank
{
    public:
    string id,refilldate;
    int capacity,available,minimum;
    bool isTankExists(string checkId)
    {
        ifstream file("tank.txt");
        string line;
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==checkId)
            {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }
    void addtank()
    {
        cout<<"Enter Tank ID: ";
        getline(cin,id);
        if(isTankExists(id))
        {
            cout<<"Tank ID already registered! Cannot register duplicate ID.";
            return;
        }
        cout<<"Enter Capacity: ";
        cin>>capacity;
        cout<<"Enter Available Water: ";
        cin>>available;
        cout<<"Enter Minimum Level: ";
        cin>>minimum;
        cin.ignore(10000,'\n');
        if(capacity<=0||available<0||available>capacity||minimum<0||minimum>capacity)
        {
            cout<<"Invalid Input";
            return;
        }
        cout<<"Enter Refill Date: ";
        getline(cin,refilldate);
        ofstream file("tank.txt",ios::app);
        file<<id<<"|"<<capacity<<"|"<<available<<"|"<<minimum<<"|"<<refilldate<<endl;
        file.close();
        cout<<"Tank added successfully";
    }
    void display()
    {
        ifstream file("tank.txt");
        string line;
        while(getline(file,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            size_t p4=line.find("|",p3+1);
            if(p1==string::npos||p4==string::npos) continue;
            string t_id=line.substr(0,p1);
            string t_cap=line.substr(p1+1,p2-p1-1);
            string t_avail=line.substr(p2+1,p3-p2-1);
            string t_min=line.substr(p3+1,p4-p3-1);
            string t_date=line.substr(p4+1);
            cout<<"\nTank ID : "<<t_id<<" | Capacity : "<<t_cap<<" | Available Water : "<<t_avail<<" | Minimum Level : "<<t_min<<" | Refill Date : "<<t_date<<endl;
        }
        file.close();
    }
    void replenish()
    {
        string key,line;
        bool found=false;
        cout<<"Enter Tank ID: ";
        getline(cin,key);
        ifstream file("tank.txt");
        ofstream temp("temp.txt");
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==key)
            {
                int c,a,m;
                string date;
                size_t p1=line.find("|");
                size_t p2=line.find("|",p1+1);
                size_t p3=line.find("|",p2+1);
                size_t p4=line.find("|",p3+1);
                c=stoi(line.substr(p1+1,p2-p1-1));
                a=stoi(line.substr(p2+1,p3-p2-1));
                m=stoi(line.substr(p3+1,p4-p3-1));
                date=line.substr(p4+1);
                int amount;
                cout<<"Enter Replenish Amount: ";
                cin>>amount;
                cin.ignore(10000,'\n');
                if(amount>0&&a+amount<=c)
                {
                    a+=amount;
                    found=true;
                }
                else
                cout<<"Invalid amount or capacity exceeded";
                temp<<key<<"|"<<c<<"|"<<a<<"|"<<m<<"|"<<date<<endl;
            }
            else
            temp<<line<<endl;
        }
        file.close();
        temp.close();
        remove("tank.txt");
        rename("temp.txt","tank.txt");
        if(found)
        cout<<"Tank replenished successfully";
    }
    void checklevel()
    {
        ifstream file("tank.txt");
        string line,key;
        bool found=false;
        cout<<"Enter Tank ID: ";
        getline(cin,key);
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==key)
            {
                size_t p0=line.find("|");
                size_t p1=line.find("|",p0+1);
                size_t p2=line.find("|",p1+1);
                size_t p3=line.find("|",p2+1);
                int available=stoi(line.substr(p1+1,p2-p1-1));
                int minimum=stoi(line.substr(p2+1,p3-p2-1));
                if(available<=minimum)
                cout<<"Low storage alert!";
                else
                cout<<"Water level is enough";
                found=true;
                break;
            }
        }
        file.close();
        if(!found)
        cout<<"Tank not found";
    }
    void menu()
    {
        int choice;
        do
        {
            cout<<"\n1.Add Tank";
            cout<<"\n2.Replenish Tank";
            cout<<"\n3.Display Tank";
            cout<<"\n4.Check low storage";
            cout<<"\n5.Exit";
            cout<<"\nEnter your choice: ";
            cin>>choice;
            cin.ignore(10000,'\n');
            switch(choice)
            {
                case 1:addtank();break;
                case 2:replenish();break;
                case 3:display();break;
                case 4:checklevel();break;
                case 5:cout<<"Exiting";break;
                default:cout<<"Invalid choice";
            }
        }while(choice!=5);
    }
};
class WaterDistribution
{
    public:
    bool exists(string id)
    {
        ifstream file("distribution.txt");
        string line;
        while(getline(file,line))
        if(line.substr(0,line.find("|"))==id)
        return true;
        return false;
    }
    void allocate()
    {
        string did,hid,tid,date,line;
        int members=0,available=0;
        bool householdFound=false,tankFound=false;
        cout<<"Enter distribution ID: ";
        getline(cin,did);
        if(exists(did))
        {
            cout<<"Duplicate distribution ID";
            return;
        }
        cout<<"Enter household ID: ";
        getline(cin,hid);
        ifstream hf("registerhouse.txt");
        while(getline(hf,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            size_t p4=line.find("|",p3+1);
            size_t p5=line.find("|",p4+1);
            if(p1!=string::npos&&p5!=string::npos&&line.substr(0,p1)==hid)
            {
                members=stoi(line.substr(p3+1,p4-p3-1));
                string status=line.substr(p5+1);
                if(status!="active"&&status!="Active")
                {
                    cout<<"Household connection is inactive";
                    hf.close();
                    return;
                }
                householdFound=true;
                break;
            }
        }
        hf.close();
        if(!householdFound)
        {
            cout<<"Household not found";
            return;
        }
        cout<<"Enter tank ID: ";
        getline(cin,tid);
        ifstream tf("tank.txt");
        while(getline(tf,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            if(p1!=string::npos&&p3!=string::npos&&line.substr(0,p1)==tid)
            {
                available=stoi(line.substr(p2+1,p3-p2-1));
                tankFound=true;
                break;
            }
        }
        tf.close();
        if(!tankFound)
        {
            cout<<"Tank not found";
            return;
        }
        int eligible=members*125;
        cout<<"Eligible allocation: "<<eligible<<" litres\n";
        cout<<"Available tank water: "<<available<<" litres\n";
        cout<<"Enter distribution date: ";
        getline(cin,date);
        int quantity;
        cout<<"Enter requested quantity: ";
        cin>>quantity;
        cin.ignore(10000,'\n');
        if(quantity<=0||quantity>eligible||quantity>available)
        {
            cout<<"Invalid quantity or insufficient water";
            return;
        }
        ifstream input("tank.txt");
        ofstream temp("temp.txt");
        while(getline(input,line))
        {
            size_t p1=line.find("|");
            if(p1!=string::npos&&line.substr(0,p1)==tid)
            {
                size_t p2=line.find("|",p1+1);
                size_t p3=line.find("|",p2+1);
                temp<<line.substr(0,p2+1)<<available-quantity<<line.substr(p3);
            }
            else
            temp<<line;
            temp<<endl;
        }
        input.close();
        temp.close();
        remove("tank.txt");
        rename("temp.txt","tank.txt");
        ofstream df("distribution.txt",ios::app);
        df<<did<<"|"<<hid<<"|"<<tid<<"|"<<date<<"|"<<quantity<<"|Completed"<<endl;
        df.close();
        cout<<"Water distributed successfully\n";
        cout<<"Remaining Tank Water: "<<available-quantity<<" litres";
    }
    void display()
    {
        ifstream file("distribution.txt");
        string line;
        bool found=false;
        while(getline(file,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            size_t p4=line.find("|",p3+1);
            size_t p5=line.find("|",p4+1);
            if(p5==string::npos)
            continue;
            cout<<"\nDistribution ID: "<<line.substr(0,p1);
            cout<<"\nHousehold ID: "<<line.substr(p1+1,p2-p1-1);
            cout<<"\nTank ID: "<<line.substr(p2+1,p3-p2-1);
            cout<<"\nDate: "<<line.substr(p3+1,p4-p3-1);
            cout<<"\nAllocated quantity: "<<line.substr(p4+1,p5-p4-1);
            cout<<"\nStatus: "<<line.substr(p5+1)<<"\n";
            found=true;
        }
        file.close();
        if(!found)
        cout<<"\nNo distribution records found";
    }
    void menu()
    {
        int choice;
        do
        {
            cout<<"\n1.Allocate Water";
            cout<<"\n2.Display Distribution";
            cout<<"\n3.Exit";
            cout<<"\nEnter your choice: ";
            cin>>choice;
            cin.ignore(10000,'\n');
            switch(choice)
            {
                case 1:allocate();break;
                case 2:display();break;
                case 3:cout<<"Exiting";break;
                default:cout<<"Invalid choice";
            }
        }while(choice!=3);
    }
};
class Waterconsumption
{
public:
    bool exists(string id)
    {
        ifstream file("consumption.txt");
        string line;
        while(getline(file,line))
        {
            if(line.substr(0,line.find("|"))==id)
                return true;
        }
        return false;
    }
    void record()
    {
        string cid,did,hid,date,line;
        int allocated=0,consumed,remaining;
        bool found=false;
        cout<<"Enter Consumption ID: ";
        getline(cin,cid);
        if(exists(cid))
        {
            cout<<"Duplicate consumption ID";
            return;
        }
        cout<<"Enter Distribution ID: ";
        getline(cin,did);
        ifstream df("distribution.txt");
        while(getline(df,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            size_t p4=line.find("|",p3+1);
            size_t p5=line.find("|",p4+1);
            if(p5!=string::npos&&line.substr(0,p1)==did)
            {
                hid=line.substr(p1+1,p2-p1-1);
                allocated=stoi(line.substr(p4+1,p5-p4-1));
                found=true;
                break;
            }
        }
        df.close();
        if(!found)
        {
            cout<<"Distribution ID not found";
            return;
        }
        ifstream cf("consumption.txt");
        while(getline(cf,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);

            if(p3!=string::npos&&line.substr(p2+1,p3-p2-1)==did)
            {
                cout<<"Consumption already recorded for this distribution";
                cf.close();
                return;
            }
        }
        cf.close();
        cout<<"Household ID: "<<hid;
        cout<<"\nAllocated Quantity: "<<allocated<<" litres";
        cout<<"\nEnter Date: ";
        getline(cin,date);
        cout<<"Enter Actual Consumed Quantity: ";
        cin>>consumed;
        cin.ignore(10000,'\n');
        if(consumed<=0||consumed>allocated)
        {
            cout<<"Invalid consumption quantity";
            return;
        }
        remaining=allocated-consumed;
        ofstream file("consumption.txt",ios::app);
        file<<cid<<"|"<<hid<<"|"<<did<<"|"<<date<<"|"
            <<allocated<<"|"<<consumed<<"|"<<remaining<<endl;
        file.close();
        cout<<"\nConsumption recorded successfully";
        cout<<"\nRemaining Quantity: "<<remaining<<" litres";
    }
    void display()
    {
        ifstream file("consumption.txt");
        string line;
        bool found=false;
        while(getline(file,line))
        {
            size_t p1=line.find("|");
            size_t p2=line.find("|",p1+1);
            size_t p3=line.find("|",p2+1);
            size_t p4=line.find("|",p3+1);
            size_t p5=line.find("|",p4+1);
            size_t p6=line.find("|",p5+1);
            if(p6==string::npos)
                continue;
            cout<<"\nConsumption ID: "<<line.substr(0,p1);
            cout<<"\nHousehold ID: "<<line.substr(p1+1,p2-p1-1);
            cout<<"\nDistribution ID: "<<line.substr(p2+1,p3-p2-1);
            cout<<"\nDate: "<<line.substr(p3+1,p4-p3-1);
            cout<<"\nAllocated quantity: "<<line.substr(p4+1,p5-p4-1);
            cout<<"\nActual consumed: "<<line.substr(p5+1,p6-p5-1);
            cout<<"\nRemaining quantity: "<<line.substr(p6+1)<<" litres\n";
            found=true;
        }
        file.close();
        if(!found)
            cout<<"No consumption records found";
    }
    void menu()
    {
        int choice;
        do
        {
            cout<<"\n1.Record consumption";
            cout<<"\n2.Display consumption";
            cout<<"\n3.Exit";
            cout<<"\nEnter your choice: ";
            cin>>choice;
            cin.ignore(10000,'\n');
            switch(choice)
            {
                case 1:record();break;
                case 2:display();break;
                case 3:cout<<"Exiting";break;
                default:cout<<"Invalid choice";
            }
        }while(choice!=3);
    }
};
int main()
{
    household h;
    Tank t;
    WaterDistribution w;
    Waterconsumption c;
    int choice;
    do
    {
        cout<<"\n------ SMART WATER MANAGEMENT ------";
        cout<<"\n1.Household Management";
        cout<<"\n2.Tank Management";
        cout<<"\n3.Water distribution";
        cout<<"\n4.Water consumption";
        cout<<"\n5.Exit.......";
        cout<<"\nEnter choice: ";
        cin>>choice;
        cin.ignore(10000,'\n');
        switch(choice)
        {
            case 1:h.menu();break;
            case 2:t.menu();break;
            case 3:w.menu();break;
            case 4:c.menu();break;
            case 5:cout<<"Exiting...\n";break;
            default:cout<<"Invalid choice\n";
        }
    }while(choice!=5);
    return 0;
}
