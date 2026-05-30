#include <iostream>
#include "clsShowLogInScreen.h"

using namespace std;

int main()
{
   while (true)
    {
        if(!clsLogIn::LogInScreen())
        {
            break;
        }
    }
    
    cout << "\nPress any key to end this project \n";
    system("pause>0");
    return 0;
}