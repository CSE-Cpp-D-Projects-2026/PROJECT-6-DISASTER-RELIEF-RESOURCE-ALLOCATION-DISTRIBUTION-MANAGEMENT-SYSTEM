#include<iostream>
using namespace std;
class Disaster{
    public:
    int water=100,food=100,dress=100;
    int id[100],members[100];
    string name[100];
    int count=0;
    void affect(){
        int newID;
        cout<<"Enter the Area ID:";
        cin>>newID;
        for(int i=0;i<count;i++){
            if(id[i]==newID){
                cout<<"Duplicate ID! Record Rejected!\n";
                return;
            }
        }
        id[count]=newID;
        cout<<"Enter the Area Name:";
        cin>>name[count];
        cout<<"Enter the Family Total Members:";
        cin>>members[count];
        count++;
        cout<<"\nRecord Saved Successfully!\n";
    }
    void available(){
        cout<<"Available Water:"<<water;
        cout<<endl<<"Available Food:"<<food;
        cout<<endl<<"Available Dress:"<<dress<<endl;
    }
    void family(){
        int searchID;
        cout<<"Enter the Area ID:";
        cin>>searchID;

        for(int i=0;i<count;i++){

            if(id[i]==searchID){
                cout<<"Area Name:"<<name[i]<<endl;
                cout<<"Family Members:"<<members[i]<<endl;
                return;
            }
        }

        cout<<"Area ID Not Found!\n";
    }

    void display(){

        if(count==0){
            cout<<"No Records Available!\n";
            return;
        }

        for(int i=0;i<count;i++){

            cout<<"\nArea ID:"<<id[i];
            cout<<"\nArea Name:"<<name[i];
            cout<<"\nFamily Members:"<<members[i]<<endl;
        }
    }

    void need(){

        int water1,food1,dress1;

        cout<<"Enter the number of Water quantity:";
        cin>>water1;

        while(water<water1 || water1<0){
            cout<<"Available Stock:"<<water<<endl;
            cout<<"Enter the number of Water quantity:";
            cin>>water1;
        }

        water-=water1;

        cout<<"\nEnter the number of Food Quantity:";
        cin>>food1;

        while(food<food1 || food1<0){
            cout<<"Available Stock:"<<food<<endl;
            cout<<"Enter the number of Food quantity:";
            cin>>food1;
        }

        food-=food1;

        cout<<"\nEnter the number of Dress Quantity:";
        cin>>dress1;

        while(dress<dress1 || dress1<0){
            cout<<"Available Stock:"<<dress<<endl;
            cout<<"Enter the number of Dress quantity:";
            cin>>dress1;
        }

        dress-=dress1;

        cout<<"\nResources Allocated Successfully!\n";
    }
};

int main(){

    int n;
    Disaster d;

    do{

        cout<<"\t\t----------------------------------\n";
        cout<<"\t\tDisaster Relief Management System\n";
        cout<<"\t\t----------------------------------\n";

        cout<<"1. Affected Area\n";
        cout<<"2. Available Foods\n";
        cout<<"3. Family Details\n";
        cout<<"4. Need Assess\n";
        cout<<"5. Exit\n";
        cout<<"6. Display Records\n";

        cout<<"Enter the number:";
        cin>>n;

        switch(n){

            case 1:
                d.affect();
                break;

            case 2:
                d.available();
                break;

            case 3:
                d.family();
                break;

            case 4:
                d.need();
                break;

            case 5:
                cout<<"Thank You!";
                break;

            case 6:
                d.display();
                break;

            default:
                cout<<"Enter the correct number!\n";
        }

    }
    while(n!=5);

    return 0;
}