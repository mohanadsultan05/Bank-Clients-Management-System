#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>

using namespace std;

const string Myfilename = "Myfile.txt";

void ShowMainMenue();

struct stClient
{
	string stAccountNumber;
	string stPinCode;
	string stName;
	string stPhone;
	double AccountBalance;
	bool MarkForDelete = false;
};

// Add new Client
stClient ReadClient()
{
	stClient Client;

	cout << "\nAccount Number :";
	cin >> Client.stAccountNumber;

	cout << "\nPin Code :";
	cin >> Client.stPinCode;

	cout << "\nName :";
	cin >> ws;
	getline(cin, Client.stName);

	cout << "\nPhone :";
	cin >> Client.stPhone;

	cout << "\nAccount Balance :";
	cin >> Client.AccountBalance;

	return Client;
}

string JoinClient(stClient Client, string delim = "#//#")
{
	string Word = "";

	Word  = Client.stAccountNumber + delim;
	Word += Client.stPinCode + delim;
	Word += Client.stName + delim;
	Word += Client.stPhone + delim;
	Word += to_string(Client.AccountBalance);

	return Word;
}

void  AddDataLineToFile(string fileName, string Client)
{
	fstream Myfile;

	Myfile.open(fileName, ios::out | ios::app);

	if (Myfile.is_open())
	{
		Myfile << Client << endl;

		Myfile.close();
	}
}

void addclient()
{
	stClient Client = ReadClient();
	AddDataLineToFile(Myfilename, JoinClient(Client));
}

void Printnewclient()
{
	cout << "\n-----------------------------------\n";  
	cout << "\tFind New Client";   
	cout << "\n-----------------------------------\n";


	char addnewclient = 'Y';

	do
	{
		system("cls");
		addclient();
		cout << "\nDo you want to add more Client? (Y)/(N) ";
		cin >> addnewclient;

	} while (toupper(addnewclient) == 'Y');
}

// Show all Client
vector <string> vSplitString(string S1, string  delim)
{
	vector <string> SplitString;
	short pos = 0;
	string Sword = "";

	while ((pos = S1.find(delim)) != std::string::npos)
	{
		Sword = S1.substr(0, pos);

		if (Sword != "")
			SplitString.push_back(Sword);
			
		S1.erase(0, pos + delim.length());
	}

	if (S1 != "")
		SplitString.push_back(S1);

	return SplitString;
}

stClient ConvertLinetoRecord(string Line, string delim = "#//#")
{
	stClient Client;

	vector <string> SplitString;
	SplitString = vSplitString(Line, delim);

	Client.stAccountNumber = SplitString[0];
	Client.stPinCode = SplitString[1];
	Client.stName = SplitString[2];
	Client.stPhone = SplitString[3];
	Client.AccountBalance = stod(SplitString[4]);

	return Client;

}

vector <stClient> loadtofile(string filename)
{
	vector <stClient> file;
	fstream Myfile;

	Myfile.open(filename, ios::in);

	if (Myfile.is_open())
	{
		string line;
		stClient Client;

		while (getline(Myfile, line))
		{
			Client = ConvertLinetoRecord(line );
			file.push_back(Client);
		}

		Myfile.close();
	}

	return file;
}

void ShowAlltheclient(stClient Client)
{
	cout << "|" << setw(15) << left << Client.stAccountNumber;
	cout << "|" << setw(12) << left << Client.stPinCode;
	cout << "|" << setw(40) << left << Client.stName;
	cout << "|" << setw(12) << left << Client.stPhone;
	cout << "|" << setw(12) << left << Client.AccountBalance;
}

void PrintLLTEXT()
{
	vector <stClient> vectorClient = loadtofile(Myfilename);

	cout << "\t\t\t\tClient List(" << vectorClient.size() << ")  Client(s).";
	cout << "\n--------------------------------------------------------------------------------------\n";
	cout << "|" << setw(15) << left << "stAccountNumber";
	cout << "|" << setw(12) << left << "Pin	Code";
	cout << "|" << setw(40) << left << "Name";
	cout << "|" << setw(12) << left << "Phone";
	cout << "|" << setw(12) << left << "Balance";
	cout << "\n--------------------------------------------------------------------------------------\n";

	for (stClient sClient : vectorClient)
	{
		ShowAlltheclient(sClient);
		cout << endl;
	}
	cout << "\n--------------------------------------------------------------------------------------\n";

	cout << "\nPress any key to return to the main menu...";
	system("pause");

}

// Find the Client
string ReadAccountNumber()
{
	string AccountNumber = "";

	cout << "Please Enter Account Number?  ";
	cin >> AccountNumber;

	return AccountNumber;
}

void PrinteachClient(stClient Client)
{
	cout << "\n\nThe folowing are the client details:\n";
	cout << "\nAccount Number: " << Client.stAccountNumber;
	cout << "\nPin Code      : " << Client.stPinCode;
	cout << "\nName          : " << Client.stName;
	cout << "\nPhone         : " << Client.stPhone;
	cout << "\nAccount Balance        : " << Client.AccountBalance;
}

bool CheckAccountNumber(string AccountNumber, stClient& Client)
{
	vector <stClient> VClient = loadtofile(Myfilename);

	for (stClient c : VClient)
	{
		if (c.stAccountNumber == AccountNumber)
		{
			Client = c;
			return true;
		}
	}
	return false;
}

void PrintthefindClient()
{

	cout << "\n-----------------------------------\n";
	cout << "\tFind the Client";
	cout << "\n-----------------------------------\n";

	string AccountNumber = ReadAccountNumber();
	stClient Client;
	if (CheckAccountNumber(AccountNumber, Client))
	{
		ShowAlltheclient(Client);
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
	}

	system("pause");
}

// Delete the Client
string ConvertRecordToLine(stClient Client, string delim = "#//#")
{
	string Word = "";

	Word = Client.stAccountNumber + delim;
	Word += Client.stPinCode + delim;
	Word += Client.stName + delim;
	Word += Client.stPhone + delim;
	Word += to_string(Client.AccountBalance);

	return Word;
}

bool FindClientByAccountNumber(string AccountNumber, vector <stClient>& vClient,
	stClient& Client)
{
	for (stClient& C : vClient)
	{
		if (C.stAccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

bool MarkClientdeleteByAccountNumber(string AccountNumber, vector <stClient>& vClient)
{
	for (stClient& C : vClient)
	{
		if (C.stAccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}

	return false;
}

vector <stClient> SaveCleintsDataToFileinClient(string FileName, vector<stClient> vClients)
{
	fstream Myfile;

	Myfile.open(FileName, ios::out);

	string Dataline;

	if (Myfile.is_open())
	{
		for (stClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				Dataline = ConvertRecordToLine(C);
				Myfile << Dataline << endl;
			}
		}
		Myfile.close();
	}

	return vClients;

}

bool DeleteClientByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
	stClient Client;
	char answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		ShowAlltheclient(Client);

		cout << "\nAre you sure you want to delete this client (y)or(Y)? ";
		cin >> answer;

		if (answer == 'y' || answer == 'Y')
		{
			MarkClientdeleteByAccountNumber(AccountNumber, vClients);
			SaveCleintsDataToFileinClient(Myfilename, vClients);
			vClients = loadtofile(Myfilename);

			cout << "\n\nClient Deleted Successfully.";
			return true;

		}
	}

	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

void PrinttheDeleteClient()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete the Client";
	cout << "\n-----------------------------------\n";

	vector <stClient> Client = loadtofile(Myfilename);

	string AccountNumber = ReadAccountNumber();

	DeleteClientByAccountNumber(AccountNumber, Client);

}

// Update the Client

stClient ChangeClientRecord(string AccountNumber)
{
	stClient Client;
	Client.stAccountNumber = AccountNumber;

	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.stPinCode);

	cout << "Enter Name? ";
	getline(cin, Client.stName);

	cout << "Enter Phone? ";
	getline(cin, Client.stPhone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
	stClient Client;
	char answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		ShowAlltheclient(Client);

		cout << "\nAre you sure you want to update this client (y)or(Y)";
		cin >> answer;

		if (answer == 'y' || answer == 'Y')
		{
			for (stClient& C : vClients)
			{
				if (C.stAccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveCleintsDataToFileinClient(Myfilename, vClients);

			cout << "\n\nClient Updated Successfully.";
			return true;

		}
	}

	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

void PrintTheUpdate()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate the Client";
	cout << "\n-----------------------------------\n";

	vector <stClient> Client = loadtofile(Myfilename);

	string AccountNumber = ReadAccountNumber();

	UpdateClientByAccountNumber(AccountNumber, Client);

	system("pause>0");
}

// Exet
void ShowEndScreen() 
{     
	cout <<"\n-----------------------------------\n";    
	cout <<"\tProgram Ends :-)";    
	cout <<"\n-----------------------------------\n";
} 
// Ask the user

short ReadMainMenueOptio()
{
	cout << "Choose what do you want to do? [1 to 6]? ";
	short Choice = 0;   
	cin >> Choice; 
	return Choice;

}

enum en6Choices {
	ShowClient = 1, AddNewClient = 2, DeleteClient = 3, UpdateClient = 4,
	FindClient = 5, Exit = 6
};

void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

void PerfromMainMenueOption(en6Choices choices)
{
	switch (choices)
	{
	case (en6Choices::ShowClient):
	{
		system("cls");
		PrintLLTEXT();
		ShowMainMenue();
		break;
	}

	case (en6Choices::AddNewClient):
	{
		system("cls");
		Printnewclient();
		ShowMainMenue();
		break;
	}

	case (en6Choices::DeleteClient):
	{
		system("cls");
		PrinttheDeleteClient();
		ShowMainMenue();
		break;
	}

	case (en6Choices::UpdateClient):
	{
		system("cls");
		PrintTheUpdate();
		ShowMainMenue();
		break;
	}

	case (en6Choices::FindClient):
	{
		system("cls");
		PrintthefindClient();
		ShowMainMenue();
		break;
	}

	case (en6Choices::Exit):
	{
		system("cls");
		ShowEndScreen();
		break;
	}
	}
}

void ShowMainMenue()
	{
		system("cls");    
		cout << "===========================================\n"; 
		cout << "\t\tMain Menue Screen\n";
		cout << "===========================================\n";  
		cout << "\t[1] Show Client List.\n";     
		cout << "\t[2] Add New Client.\n";   
		cout << "\t[3] Delete Client.\n";    
		cout << "\t[4] Update Client Info.\n";  
		cout << "\t[5] Find Client.\n";  
		cout << "\t[6] Exit.\n";    
		cout << "===========================================\n"; 
		PerfromMainMenueOption((en6Choices)ReadMainMenueOptio());
	}

int main()
{
		ShowMainMenue();
		system("pause>0");
}