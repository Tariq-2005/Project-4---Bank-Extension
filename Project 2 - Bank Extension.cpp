// Project 2 - Bank Extension 

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;
const string ClientsFileName = "Clients.txt";

void ShowMainMenue();
void ShowTransactionsScreen();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

vector<string> SplitString(string S1, string Delim)
{
	vector<string>vString;
	string sWord;
	short Pos = 0;

	while ((Pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, Pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, Pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

sClient ConnvertLineToRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string>vClientData;

	vClientData = SplitString(Line, Seperator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector<sClient>vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConnvertLineToRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClient.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

sClient ReadeNewClient()
{
	sClient Client;

	cout << "Enter Account Numbe? :";
	getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "Client With [" << Client.AccountNumber << "] Already Exists ,Please Enter Another Acoount Number ";
		getline(cin >> ws, Client.AccountNumber);

	}

	cout << "Enter PIN Code? :";
	getline(cin, Client.PinCode);

	cout << "Enter Name? :";
	getline(cin, Client.Name);

	cout << "Enter Phone? :";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance? :";
	cin >> Client.AccountBalance;

	return Client;
}

vector<sClient>LoadClientsDataFromFile(string FileName)
{
	vector<sClient>vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sClient Clients;

		while (getline(MyFile, Line))
		{
			Clients = (ConnvertLineToRecord(Line));
			vClients.push_back(Clients);
		}
		MyFile.close();
	}
	return vClients;
}

void PrintClintRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintClientRecordBalanceLine(sClient Client)
{

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;

}

void ShowAllClientsScreen()
{
	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tClint List(" << vClients.size() << ")Clint/s.";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Client.AccountNumber";
	cout << "| " << left << setw(10) << "Client.PinCode";
	cout << "| " << left << setw(40) << "Client.Name";
	cout << "| " << left << setw(12) << "Client.Phone";
	cout << "| " << left << setw(12) << "Client.AccountBalance";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vClients.size() == 0)
	{
		cout << "\t\t\tNo Clients Available In The System!";
		cout << endl;
	}

	else

		for (sClient Client : vClients)
		{
			PrintClintRecordLine(Client);
			cout << endl;
		}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void ShowTotalBalance()
{
	vector<sClient>vClient = LoadClientsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tBalance List (" << vClient.size() << ") Client(s).";
	cout << "\n_____________________________________________________";
	cout << "______________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_____________________________________________________";
	cout << "______________________________________\n" << endl;

	double TotalBalance = 0;

	if (vClient.size() == 0)
	
	cout << "\t\t\t\tNo Client Available In The System!";
	else 

		for (sClient Client : vClient)
		{
			PrintClientRecordBalanceLine(Client);
			TotalBalance += Client.AccountBalance;
			cout << endl;
		}
	cout << "\n_____________________________________________________";
	cout << "______________________________________\n" << endl;
	cout << "\t\t\t\t\t    Total Balances = " << TotalBalance;


}

void PrintClintCard(sClient Client)
{
	cout << "\nThe Following is The Extracted Clint Record :\n";
	cout << "\nAccount Number  :" << Client.AccountNumber;
	cout << "\nPIN Code        :" << Client.PinCode;
	cout << "\nName            :" << Client.Name;
	cout << "\nPhone           :" << Client.Phone;
	cout << "\nAccount Balance :" << Client.AccountBalance;
}

bool FindClientFromAccountNumber(string AccountNumber, vector<sClient>vClient, sClient& Client)
{

	for (sClient C : vClient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter PINcode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Account Balance? ";
	cin >> Client.AccountBalance;

	return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{
	for (sClient& C : vClient)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

vector<sClient>SaveClientsToFile(string FileName, vector<sClient>vClients)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{

			if (C.MarkForDelete == false)
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}

		}
		MyFile.close();
	}
	return vClients;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;
	Client = ReadeNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewClients()
{
	char AddMore = 'Y';

	do
	{
		system("cls");
		cout << "Adding New Clients :\n\n";
		AddNewClient();
		cout << "Client Added Seccssfuly, Do You Want To Add More Clients?:Y or N ";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClintCard(Client);

		cout << "\n\nAre You Sure You Want To Delete This Account ? y/n ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveClientsToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile(ClientsFileName);

			cout << "Client Deleted Successfully.";
			return true;
		}

		else
		{
			cout << "Client With Account Number : " << AccountNumber << "Is Not Found!";
			return false;
		}

	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClintCard(Client);

		cout << "\n\nAre You Sure You Want To Update This Account ? y/n ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}


			SaveClientsToFile(ClientsFileName, vClients);

			cout << "Client Updated Successfully.";
			return true;
		}

		else
		{
			cout << "Client With Account Number : " << AccountNumber << "Is Not Found!";
			return false;
		}

	}
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector<sClient>vClients)
{
	char Answer = 'n';

	cout << "\n\nAre You Sure You Want Prefrmm This Transaction ? y/n? ";
	cin >> Answer;

	if (Answer == 'Y' || Answer == 'y')
	{

		for (sClient& C : vClients)
		{

			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New Balance Is: " << C.AccountBalance;

				return true;
			}

		}
		return false;
	}
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";

	cout << "\nPlease Enter Account Number ? ";
	cin >> AccountNumber;
	return AccountNumber;
}

void ShowClientDeleteScreen()
{

	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClient = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClient);
}

void ShowUpdateClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClient = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowAddNewClientsScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";

	AddNewClients();
}

void ShowFindClientScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind Clients Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	if (FindClientFromAccountNumber(AccountNumber, vClients, Client))
		PrintClintCard(Client);

	else
		cout << "Client With Account Number [" << AccountNumber << "] Is Not Found";
}

void ShowTotalBalanceScreen()
{
	ShowTotalBalance();
}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";
}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "Client With [" << AccountNumber << "] Does Not Exist.";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClintCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter Deposit Amount? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);
}

void ShowWithDrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithdraw Screen";
	cout << "\n-----------------------------------\n";

	vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientFromAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "Client With [" << AccountNumber << "] Does Not Exist.";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClintCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter Withdraw Amount? ";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds The Balance, You Can Withdraw Up To: [" << Client.AccountBalance << "]";
		cout << "Please Enter Another Amount ?";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);
}

enum enTransactiosMenueOptions
{
	eDeposit = 1, eWithDrew = 2, eShowTotalBalance = 3, eShowMainMenue = 4
};
enum enMainMenueOptions
{
	eListClient = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eTransactions = 6, eExit = 7
};


void GoBackToMainMenue()
{
	cout << "\n\nPress Any Key To Go Back To Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

void GoBackToTransActionsMenue()
{
	cout << "\n\nPress Any Key To GO Back To Transacions Menue...";
	system("Pause>0");
	ShowTransactionsScreen();
}

short ReadMainMenueOption()
{
	cout << "Choose Waht Do You Want to do? [1 to 7]";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

short ReadTransactionsMenueOption()
{
	cout << "Choose Waht Do You Want to do? [1 to 4]";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}


void PerfoemMainMenueOptions(enMainMenueOptions MainMenueOptions)
{
	switch (MainMenueOptions)
	{
	case enMainMenueOptions::eListClient:
	{
		system("Cls");
		ShowAllClientsScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eAddNewClient:
	{
		system("Cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eDeleteClient:
	{
		system("Cls");
		ShowClientDeleteScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eUpdateClient:
	{
		system("Cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eFindClient:
	{
		system("Cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eTransactions:
	{
		system("Cls");
		ShowTransactionsScreen();
		GoBackToMainMenue();
		break;
	}

	case enMainMenueOptions::eExit:
	{
		system("Cls");
		ShowEndScreen();
		break;
	}


	}
}

void PerfoemTransactiosMenueOptions(enTransactiosMenueOptions TransactionsMenueOptions)
{
	switch (TransactionsMenueOptions)
	{
	case enTransactiosMenueOptions::eDeposit:
	{
		system("Cls");
		ShowDepositScreen();
		GoBackToTransActionsMenue();
		break;
	}

	case enTransactiosMenueOptions::eWithDrew:
	{
		system("Cls");
		ShowWithDrawScreen();
		GoBackToTransActionsMenue();	
		break;
	}

	case enTransactiosMenueOptions::eShowTotalBalance:
	{
		system("Cls");
		ShowTotalBalanceScreen();
		GoBackToTransActionsMenue();
		break;
	}

	case enTransactiosMenueOptions::eShowMainMenue:
	{
		ShowMainMenue();
	}

	}
}

void ShowTransactionsScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransActions Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balance.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "===========================================\n";
	PerfoemTransactiosMenueOptions((enTransactiosMenueOptions)ReadTransactionsMenueOption());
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
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Exit.\n";
	cout << "===========================================\n";
	PerfoemMainMenueOptions((enMainMenueOptions)ReadMainMenueOption());
}

int main()
{
	ShowMainMenue();
	system("pause>0");
	return 0;
}

