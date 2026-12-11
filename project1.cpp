#include<iostream>
using namespace std;
class Disaster{
    public:
    int water=100,food=100,dress=100,num;
        void affect(){
            string name;
            cout<<"enter the area name:";
            cin>>name;
        }
        void available(){
                cout<<"Availabe water:"<<water;
                cout<<endl<<"Availabe Food:"<<food;
                cout<<endl<<"Availabe Dress:"<<dress<<endl;
        }
        void family(){
            cout<<"Enter the Family Totel Members:";
            cin>>num;
        }
        void need(){
            int water1,food1,dress1;
            cout<<"Enter the number of Water quantity;";
            cin>>water1;
            while(water<water1){
                cout<<"Availabe Stack:"<<water<<endl;
                cout<<"Enter the number of Water quantity;";
                cin>>water1;
            }
            water-=water1;
            cout<<"\nEnter the number of food Quantity:";
            cin>>food1;
            while(food<food1){
                cout<<"Availabe Stack:"<<food<<endl;
                cout<<"Enter the number of food quantity;";
                cin>>food1;
            }
            food-=food1;
            cout<<"\nEnter the number of Dress Quantity:";
            cin>>dress1;
            while(dress<dress1){
                cout<<"Availabe Stack:"<<dress<<endl;
                cout<<"Enter the number of dress quantity;";
                cin>>dress1;
            }
            dress-=dress1;
            cout<<"Ordered Successfully!\n";
        }
};
int main(){
    int n;
    Disaster d;
    do{
        cout<<"\t\t----------------------------------\n";
        cout<<"\t\tDisaster Relief Management System\n";
        cout<<"\t\t----------------------------------\n";
        cout<<"1.Affected Area\n";
        cout<<"2.available foods\n";
        cout<<"3.Family Details:\n";
        cout<<"4.Need Assess\n";
        cout<<"5.Exit\n";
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
                cout<<"Thank you!";
                break;
            default:
                cout<<"Enter the correct number!\n";
        }
    }
    while(n!=5);  
}