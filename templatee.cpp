#include<iostream>
#include<iomanip>
using namespace std;

template <typename A>/*typename வந்து A ஒரு datatype-ஐ
குறிக்கிற பெயர்னு Compiler-க்கு சொல்லும்.*/
A add(A x,A y){
    return x + y;
}

int main ()
{
    cout<< add (10 , 20) ;

    cout<<endl<<fixed<<setprecision(1)<< add ( 3.5f , 4.5f ) ;

    cout<<endl<< add (2.5,2.5);

    return 0;
}