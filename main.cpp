# include "Node_List.hpp"
#include <fstream>

using namespace std;

int main()
{
    system("chcp 65001 > nul");

    List list;
    Circle arr[10] = 
    {
        Circle (3.0,4.0,2.0),
        Circle (4,5,2),
        Circle (31,5,5),
        Circle (1),
        Circle (5),
        Circle (8),
        Circle (32),
        Circle (1),
        Circle (3,4,2),
        Circle (7),
    };

    


    for (int i = 0; i<5; i++)
    {
        list.push_back(arr[i]);
    }

    for (int i = 0; i<5; i++)
    {
        list.push_front(arr[i]);
    }

    /*
    list.delete_search(Circle(5));
    list.delete_search_all(Circle(3,4,2) );
    */
    

    cout<<list; //Вывод на консоль


    cout<<"Enter Output File Name  - " ; // Запись названия
	char ar[80];
	cin>>ar;

    list.sort();
    
	ofstream fout(ar); // Вывод в созданный файл
	fout<<list<<endl;
	fout.close();


    ifstream finput(ar);
    finput >> list;
    finput.close();

    cout << "Прочитанный список: " <<endl;
    cout << list;


    return 0;
}