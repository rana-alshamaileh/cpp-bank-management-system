using namespace std;
#include <iostream>
#include <cstdlib>
#include<ctime>
#include<iomanip>
#include "clsUtility.h"
#include"clsInputValidate.h"
#include "clsBankClient.h"

#include"clsLoginScreen.h"

#include "clsMainScreen.h"

int main()
{
    
    //MainScreen.ShowMainMenue();

    while (true)
    {
       if (!clsLoginScreen::ShowLoginScreen())
       {
           break;
       }
    }

    system("pause>0");

    return 0;

}

