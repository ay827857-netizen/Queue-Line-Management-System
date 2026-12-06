#pragma once
#include <iostream>
#include <queue>
#include <stack>
#include <cstring>
#include "clsDate.h"

class clsQueueLine
{
private:
	string _Prefix;
	short _TotalTickets = 0;
	short _AvgServeTime;


	class clsTicket
	{
	private:
		string _Date;
		string _prefix;
		short _AvgServeTime = 0;
		short _WaitingClients = 0;
		short _TicketNumber = 0;

	public:

		clsTicket(string prefix, short ticketNum, short WaitingClients, short AvgServeTime)
		{
			_Date = clsDate::GetSystemDateTimeString();
			_prefix = prefix;
			_WaitingClients = WaitingClients;
			_AvgServeTime = AvgServeTime;
			_TicketNumber = ticketNum;
		}

		void PrintTicket()
		{
			cout << "\n\t\t\t\t      _______________________\n";
			cout << "\n\t\t\t\t\t\t " << Prefix() << endl;
			cout << "\n\t\t\t\t\t " << _Date << endl;
			cout << "\n\t\t\t\t\t " << "Waiting Clients = " << _WaitingClients << endl;
			cout << "\n\t\t\t\t\t " << "Serve time in";
			cout << "\n\t\t\t\t\t " << ExpectedServeTime() << " Minutes.";
			cout << "\n\t\t\t\t      _______________________\n";

		}

		string Prefix() { return _prefix + to_string(_TicketNumber); }

		short TicketNumber() { return _TicketNumber; }

		short WaitingClients() { return _WaitingClients; }

		short ExpectedServeTime() { return _AvgServeTime * WaitingClients(); }


	};

	queue<clsTicket> _MyQueue;

public:
	clsQueueLine(string prefix, short AvgServeTime)
	{
		if (AvgServeTime < 0)
			AvgServeTime = 0;

		_Prefix = prefix;
		_AvgServeTime = AvgServeTime;

	}




	void IsuueTicket()
	{
		_TotalTickets++;
		clsTicket ticket(_Prefix, _TotalTickets, WaitingClients(), _AvgServeTime);
		_MyQueue.push(ticket);
	}


	void PrintInfo()
	{
		cout << "\n\n\t\t\t\t      _______________________";
		cout << "\n\n\t\t\t\t          Queue Info";
		cout << "\n\t\t\t\t      _______________________\n";

		cout << "\n\t\t\t\t\tPrefix           = " << _Prefix << endl;
		cout << "\t\t\t\t\tTotal Tickets    = " << _TotalTickets << endl;
		cout << "\t\t\t\t\tServed Client    = " << ServedClients() << endl;
		cout << "\t\t\t\t\tWaiting Client   = " << WaitingClients();
		cout << "\n\t\t\t\t      _______________________\n";

	}


	short ServedClients()
	{
		return _TotalTickets - WaitingClients();
	}


	short WaitingClients()
	{
		return _MyQueue.size();
	}


	void PrintTicketsLineRTL()
	{
		if (_MyQueue.empty())
		{
			cout << "\n\tNo available tickets in the queue.\n";
			return;
		}
		cout << "\n\n\t     Tickets:  ";
		queue<clsTicket> TempQueue = _MyQueue;
		while (!TempQueue.empty())
		{
			cout << TempQueue.front().Prefix() << " <-- ";
			TempQueue.pop();
		}
		cout << endl;
	}


	void PrintTicketsLineLTR()
	{
		if (_MyQueue.empty())
		{
			cout << "\n\tNo available tickets in the queue.\n";
			return;
		}

		queue<clsTicket> TempQueue = _MyQueue;
		stack<clsTicket> TempStack;
		cout << "\n\n\t     Tickets:  ";
		while (!TempQueue.empty())
		{
			TempStack.push(TempQueue.front());
			TempQueue.pop();
		}

		while (!TempStack.empty())
		{
			cout << TempStack.top().Prefix() << " --> ";
			TempStack.pop();
		}
		cout << endl;
	}


	void PrintAllTickets()
	{
		if (_MyQueue.empty())
		{
			cout << "\n\tNo available tickets in the queue.\n";
			return;
		}
		cout << "\n\n\t\t\t\t\t    ---Tickets---\n";
		queue<clsTicket> TempQueue = _MyQueue;
		while (!TempQueue.empty())
		{
			TempQueue.front().PrintTicket();
			TempQueue.pop();
		}
		cout << endl;
	}


	bool ServeNextClient()
	{
		if (!_MyQueue.empty())
		{
			_MyQueue.pop();
			return true;
		}
		return false;
	}
};
