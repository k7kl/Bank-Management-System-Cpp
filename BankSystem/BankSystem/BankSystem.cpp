#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
string const FileName = "Clients.txt";
string const Delimiter = "##//##";

struct stClient {
	string AccountNumber;
	string PinCode;
	string ClientName;
	string Phone;
	double Balance;
	bool isDeleted = false;
};

enum enChoices {
	eShowClientList = 1, eAddNewClient, eDeleteClient,
	eUpdateClient, eFindClient, eTransaction, eExit
};

enum enTransactions{eDeposit=1,eWithdraw,eTotalBalances,eMainMenue};

stClient ChangeClientRecord(const string& AccountNumber) {
	stClient client;
	client.AccountNumber = AccountNumber;
	cout << "Please enter the client PinCode: " << endl;
	cin >> client.PinCode;
	cout << "Please enter the client name: " << endl;
	getline(cin >> ws, client.ClientName);
	cout << "Please enter the client Phone: " << endl;
	cin >> client.Phone;
	cout << "Please enter the client Balance: " << endl;
	cin >> client.Balance;
	return client;
}

int ReadChoice(string meassage,int from, int to) {
	int choice;
	cout << meassage << " ";
	cin >> choice;
	while (cin.fail()  || choice < from || choice >to) {
		cin.clear();
		cin.ignore(10000,'\n');
		cout << "please enter valid number: ";
		cin >> choice;
	}
	return choice;
}

string ConvertClientDataToOneLine(const stClient& Client) {
	string Line;
	Line += Client.AccountNumber + Delimiter;
	Line += Client.PinCode + Delimiter;
	Line += Client.ClientName + Delimiter;
	Line += Client.Phone + Delimiter;
	Line += to_string(Client.Balance);
	return Line;
}

void AddClientToFile(const stClient& Client) {
	fstream file;

	file.open(FileName, ios::out | ios::app);

	if (file.is_open()) {
		string line = ConvertClientDataToOneLine(Client);
		file << line << endl;
		cout << "Line is added successfully\n";
		file.close();
	}
	else {
		cout << "\nFile is not open!!\n\n";
	}
}

void PrintMainMenue() {
	cout << "==================================" << endl;
	cout << "\tMain Menu Screen" << endl;
	cout << "==================================" << endl;
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Exit.\n";
	cout << "==================================" << endl;
}

vector <string> SplitLine(string line, const string& delimiter) {
	vector <string> vLine;
	int pos;
	string word;
	while ((pos = line.find(delimiter)) != string::npos) {
		word = line.substr(0, pos);

		if (word != "") {
			vLine.push_back(word);
		}
		line.erase(0, pos + delimiter.length());
	}
	if (line != "") {
		vLine.push_back(line);
	}
	return vLine;
}

stClient LoadClientFromLine(const vector <string>& vLine) {
	stClient Client;

	Client.AccountNumber = vLine[0];
	Client.PinCode = vLine[1];
	Client.ClientName = vLine[2];
	Client.Phone = vLine[3];
	Client.Balance = stod(vLine[4]);
	return Client;
}

vector <stClient> ConvertClientFromFileToVector(const string& FileName) {
	fstream file;
	vector <stClient> vClients;

	file.open(FileName, ios::in);

	if (file.is_open()) {
		string line;
		string word;
		while (getline(file, line)) {
			if (line != "") {
				vector <string> vLine = SplitLine(line, Delimiter);
				stClient client = LoadClientFromLine(vLine);
				vClients.push_back(client);
			}
		}
		file.close();
	}
	else {
		cout << "\nfile is not open!\n";
	}
	return vClients;
}

void PrintClientData(const stClient& Client) {
	cout << endl << "Account Number:  " << Client.AccountNumber << endl;
	cout << "Client Name:     " << Client.ClientName << endl;
	cout << "Account Phone:   " << Client.Phone << endl;
	cout << "Account Pincode: " << Client.PinCode << endl;
	cout << "Account Balance: " << Client.Balance << endl;
}

void FindClient(const vector <stClient>& vClients) {
	string AccountNumber;
	cout << "Please enter the Account Number?"; cin >> AccountNumber;
	for (const stClient& c : vClients) {
		if (c.AccountNumber == AccountNumber) {
			PrintClientData(c);
			return;
		}
	}
	cout << "\nClietn Not Found\n";
}

void PrintAllTheClients(const vector <stClient>& vClients) {
	for (const stClient& c : vClients) {
		cout << "|" << left << setw(15) << c.AccountNumber << "|" << setw(15) << c.PinCode << "|" << setw(25) << c.ClientName << "|" << setw(15) << c.Phone << "|" << setw(15) << c.Balance << endl;
	}
}

void ClientListPage(const vector <stClient>& vClients) {
	system("cls");
	if (vClients.size() != 0) {
		cout << "\t\t\t\t" << "Clietn list (" << vClients.size() << ")\n";
		cout << "==================================================================================\n";
		cout << "|" << left << setw(15) << "Account Number" << "|" << setw(15) << "Pin Code" << "|" << setw(25) << "Client Name" << "|" << setw(15) << "Phone" << "|" << setw(15) << "Balance" << endl;
		cout << "==================================================================================\n";
		PrintAllTheClients(vClients);
		cout << "==================================================================================\n";
	}
	else {
		cout << "\nClient is empty!!\n";
	}
}

bool MarkRecordAsDeleted(vector <stClient>& vClients) {
	cout << "Please enter the account number? ";
	string AccountNumber;
	cin >> AccountNumber;
	char agree = 'n';

	for (stClient& c : vClients) {
		if (AccountNumber == c.AccountNumber) {
			PrintClientData(c);

			cout << "\nAre you sure that you want to delete this client? [y or n]?"; cin >> agree;
			if (agree == 'y' || agree == 'Y') {
				c.isDeleted = true;
				return true;
			}
			else
				return false;
		}
	}
	cout << "\nClient Not Found!\n";
	return false;
}

void SaveClientsToFile(const vector <stClient>& vClients) {
	fstream file;

	file.open(FileName, ios::out);

	if (file.is_open()) {
		for (const stClient& c : vClients) {
			if (!c.isDeleted) {
				file << ConvertClientDataToOneLine(c) << endl;
			}
		}
		file.close();
	}
	else {
		cout << "\nfile is not open!!\n";
	}
}

void DeleteRecord(vector <stClient>& vClients) {
	if (MarkRecordAsDeleted(vClients)) {
		SaveClientsToFile(vClients);
		cout << "\nClient Deleted!\n";
		vClients = ConvertClientFromFileToVector(FileName);
	}
}

void EditRecord(vector <stClient>& vClients) {
	cout << "Please enter the account number? ";
	string AccountNumber;
	cin >> AccountNumber;
	char agree = 'n';

	for (stClient& c : vClients) {
		if (AccountNumber == c.AccountNumber) {
			PrintClientData(c);

			cout << "\nAre you sure that you want to edit this client? [y or n]?"; cin >> agree;
			if (agree == 'y' || agree == 'Y') {
				c = ChangeClientRecord(c.AccountNumber);
				SaveClientsToFile(vClients);
				cout << "\nClient Edited!\n";
			}
			return;
		}
	}
	cout << "\nClient Not Found!\n";
}

bool CheckIfClientExist(const string& AccountNumber, const vector <stClient>& vClients) {
	for (const stClient& c : vClients) {
		if (AccountNumber == c.AccountNumber) {
			return true;
		}
	}
	return false;
}

void AddNewClient(vector <stClient>& vClients) {
	string AccountNumber;
	cout << "Please enter the account number? "; cin >> AccountNumber;

	while (CheckIfClientExist(AccountNumber, vClients)) {
		cout << "account number is exist please add another unique number? "; cin >> AccountNumber;
	}
	stClient Client = ChangeClientRecord(AccountNumber);
	AddClientToFile(Client);
	vClients.push_back(Client);
}

void PrintTransctionsMenue() {
	cout << "==================================" << endl;
	cout << "\tTransactions Menue Screen" << endl;
	cout << "==================================" << endl;
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "==================================" << endl;
}

int FindClientByAccountNumber(const string &AccountNumber,const vector <stClient> & vClients) {
	for (int i = 0; i < vClients.size(); i++) {
		if (vClients[i].AccountNumber == AccountNumber) {
			return i;
		}
	}
	return -1;
}

double ReadPositiveNumber(string message) {
	double number;
	cout << message << " ";
	cin >> number;
	while (cin.fail() ||number <= 0) {
		cin.clear();
		cin.ignore(10000,'\n');
		cout << "Please enter a valid number greater than 0: ";;
		cin >> number;
	}
	return number;
}

void NotiAfterOperationCompleted(const double &money,const stClient& client,string message) {
	cout <<endl<< money << " has been successfully "<< message << " to " << client.AccountNumber << " Account number\n";
	cout << "The balance after the " <<message <<  " is " << client.Balance<< endl;
}

int CheckIfAccountNubmerExist(const vector <stClient> &vClients) {
	string AccountNumber;
	cout << "Please enter the account number? "; cin >> AccountNumber;
	int AccountIndex = FindClientByAccountNumber(AccountNumber, vClients);

	while (AccountIndex == -1) {
		char Keep = 'y';
		cout << "\nAccount number not found\n\n";
		cout << "do you want to search for another account number? y/n ";
		cin >> Keep;
		if (tolower(Keep) != 'y') {
			return -1;
		}
		cout << "Please enter the account number? "; cin >> AccountNumber;
		AccountIndex = FindClientByAccountNumber(AccountNumber, vClients);
	}
	return AccountIndex;
}

void PrintDepositScreen() {
	system("cls");
	cout << "==================================" << endl;
	cout << "\tDeposit Screen" << endl;
	cout << "==================================" << endl;
}
void PrintWithdrawScreen() {
	system("cls");
	cout << "==================================" << endl;
	cout << "\tWithdraw Screen" << endl;
	cout << "==================================" << endl;
}


void Deposit(vector <stClient> &vClients) {
	if (vClients.empty()) {
		cout << "\nThere is no client. (you cannot deposit without client)\n";
		return;
	}
	PrintDepositScreen();
	int AccountIndex = CheckIfAccountNubmerExist(vClients);

	if (AccountIndex == -1) {
		return;
	}

	PrintClientData(vClients[AccountIndex]);
	double money = ReadPositiveNumber("How much money do you want to deposit?");
	char confirm = 'n';

	cout << "Are you sure you want to perform this transaction? y/n ";
	cin >> confirm;
	if (tolower(confirm) == 'y') {
		vClients[AccountIndex].Balance += money;
		SaveClientsToFile(vClients);
		NotiAfterOperationCompleted(money, vClients[AccountIndex],"Deposit");
	}
}

void Withdraw(vector <stClient>& vClients) {
	if (vClients.empty()) {
		cout << "\nThere is no client. (you cannot Withdraw without client)\n";
		return;
	}
	PrintWithdrawScreen();
	int AccountIndex = CheckIfAccountNubmerExist(vClients);

	if (AccountIndex == -1) {
		return;
	}

	PrintClientData(vClients[AccountIndex]);
	double money = ReadPositiveNumber("How much money do you want to Withdraw?");
	
	if (money > vClients[AccountIndex].Balance) {
		cout << "\nYou don't have enough money!\n";
		return;
	}
	else {
		char confirm = 'n';
		cout << "Are you sure you want to perform this transaction? y/n ";
		cin >> confirm;
		if (tolower(confirm) == 'y') {
			vClients[AccountIndex].Balance -= money;
			SaveClientsToFile(vClients);
			NotiAfterOperationCompleted(money, vClients[AccountIndex],"Withdraw");
		}
	}
}

void PrintTotalBalance(const vector <stClient> &vClients) {
	double TotalBalance =0;
	for (const stClient& client : vClients) {
		TotalBalance += client.Balance;
	}
	cout << "\nThe total balance is " << TotalBalance << endl;
}

bool TransctionChoices(vector <stClient>& vClients) {
	int choice = ReadChoice("Choose What do you what to do? [1 to 4]?",1,4);
	enTransactions option = (enTransactions)choice;

	switch (option) {
	case enTransactions::eDeposit: {
		Deposit(vClients);
		system("pause");
		return false;
	}
	case enTransactions::eWithdraw: {
		Withdraw(vClients);
		system("pause");
		return false;
	}
	case enTransactions::eTotalBalances: {
		ClientListPage(vClients);
		PrintTotalBalance(vClients);
		system("pause");
		return false;
	}
	case enTransactions::eMainMenue: {
		return true;
	}
	default:
		cout << "\n\nInvalid choice!\n\n";
		system("pause");
		return false;
	}
}


bool Choices(vector <stClient>& vClients) {
	PrintMainMenue();
	int choice = ReadChoice("Choose What do you what to do? [1 to 7]?", 1, 7);
	enChoices option = (enChoices)choice;

	switch (option) {
	case enChoices::eShowClientList: {
		ClientListPage(vClients);
		system("pause");
		return true;
	}
	case enChoices::eAddNewClient: {
		AddNewClient(vClients);
		system("pause");
		return true;
	}
	case enChoices::eDeleteClient: {
		DeleteRecord(vClients);
		system("pause");
		return true;
	}
	case enChoices::eUpdateClient: {
		EditRecord(vClients);
		system("pause");
		return true;
	}
	case enChoices::eFindClient: {
		FindClient(vClients);
		system("pause");
		return true;
	}
	case enChoices::eTransaction: {
		bool MainMenue = false;
		while (!MainMenue) {
			system("cls");
			PrintTransctionsMenue();
			MainMenue = TransctionChoices(vClients);
		}
		return true;
	}
	case enChoices::eExit: {
		return false;
	}
	default:
		cout << "\n\nInvalid choice!\n\n";
		system("pause");
		return false;
	}
	return true;
}	

void Start(vector <stClient>& vClients) {
	while (Choices(vClients)) {
		system("cls");
	}
}

int main()
{
	vector <stClient> vClients = ConvertClientFromFileToVector(FileName);
	Start(vClients);
}