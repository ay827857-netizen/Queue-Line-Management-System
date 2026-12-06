#include <iostream>
#include "clsQueueLine.h"
using namespace std;

int main()
{
    clsQueueLine PayBillsQueue("A0", 10);
    clsQueueLine SubscriptionsQueue("B0", 5);

    for (short i = 0; i < 5; i++)
        PayBillsQueue.IsuueTicket();



    cout << "\nPay Bill Queue Info: \n";

    PayBillsQueue.PrintInfo();

    PayBillsQueue.PrintTicketsLineRTL();
    PayBillsQueue.PrintTicketsLineLTR();

    PayBillsQueue.PrintAllTickets();

    PayBillsQueue.ServeNextClient();

    cout << "\nQueue after serve clinet:\n\n";

    PayBillsQueue.PrintInfo();

    for (short i = 0; i < 4; i++)
        SubscriptionsQueue.IsuueTicket();


    cout << "\nSubscriptions Queue Info: \n";
    SubscriptionsQueue.PrintInfo();


    SubscriptionsQueue.PrintAllTickets();

    SubscriptionsQueue.ServeNextClient();

    cout << "\nSubscriptions Queue after serve clinet:\n\n";

    SubscriptionsQueue.PrintInfo();


}


