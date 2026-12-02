#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <cmath>
#include <limits>

using namespace std;

// Start Global Rulse
const string ClaintsFileName = "myfile.txt";

enum enServTybe {
    ShowClaintList = 1,
    AddNewClaintOption = 2,
    DeletClaint = 3,
    UbdateClaintInfo = 4,
    FindClaint = 5,
    Transactions = 6,
    Exit = 7,
};

enum enTranTybe {
    Deposit = 1,
    Withdraw = 2,
    TotalBallance = 3,
    MainMenuScreenInTransactions = 4,
};

struct sClaint
{
    string AcountNumber;
    string fullName;
    string phoneNumber;
    string pinCode;
    double AcountBalance;
    bool MarkforDelet = false;
};

int ReadNumber() {

    int ServTybe;
    cout << "What do you want to do ? \n";
    cin >> ServTybe;

    return ServTybe; 
}

string ReadAcountNumber() {
    string AcountNumberEntered;
    cout << "Please Enter Account Number : ";
    getline(cin >> ws, AcountNumberEntered);
    return AcountNumberEntered;
}

vector <string> SplitString(string record, string dalim) {
    vector <string> vString;
    short pos = 0;
    string sWord;

    while ((pos = record.find(dalim)) != std::string::npos)
    {
        sWord = record.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        record.erase(0, pos + dalim.length());
    }

    if (record != "")
    {
        vString.push_back(record);
    }

    return vString;
}

sClaint ConvertLineToRecord(string line, string seperator = "#//#" ) {
    sClaint Claint;
    vector <string> vClaintData = SplitString(line, seperator);

    if (vClaintData.size() >= 5) {
        Claint.AcountNumber = vClaintData[0];
        Claint.fullName = vClaintData[1];
        Claint.phoneNumber = vClaintData[2];
        Claint.pinCode = vClaintData[3];
        Claint.AcountBalance = stod(vClaintData[4]);
    }

    return Claint;
}

string ConvertRecordToLine(sClaint Claint, string seperator = "#//#" ) {
    string stClaintRecord = "";

    stClaintRecord += Claint.AcountNumber + seperator;
    stClaintRecord += Claint.fullName + seperator;
    stClaintRecord += Claint.phoneNumber + seperator;
    stClaintRecord += Claint.pinCode + seperator;
    stClaintRecord += to_string(Claint.AcountBalance);

    return stClaintRecord;
}

vector <sClaint> LoadClaintsDataFromFile(string FileName) {
    vector <sClaint> vClaints;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sClaint claint;
        while (getline(MyFile, line))
        {
            if (line != "")
            {
                claint = ConvertLineToRecord(line);
                vClaints.push_back(claint);
            }
        }
        MyFile.close();
    }
    
    return vClaints;
}

bool FindClaintByAcountNumber(string AcountNumberEntered, sClaint &Claint) {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);

    for (sClaint c : vClaints)
    {
        if (c.AcountNumber == AcountNumberEntered)
        {
            Claint = c;
            return true;
        }
    }

    return false; 
}

void AddDataToFile(string FileName, string DataStrLine) {
    fstream MyFile;

    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << DataStrLine << endl;
        MyFile.close();
    }
}

vector <sClaint> SaveClaintsDataToFile(string filename, vector <sClaint> vClaints) {
    fstream MyFile;
    MyFile.open(filename, ios::out);

    string DataLine;
    if (MyFile.is_open())
    {
        for (sClaint c : vClaints)
        {
            DataLine = ConvertRecordToLine(c);
            MyFile << DataLine << endl;
        }
        
        MyFile.close();
    }
    
    return vClaints;
}

void PrintClaintData(sClaint claint) {
    cout << "The Following Is The Client Details :-- " << endl;
    cout << "\n Account Number : " << claint.AcountNumber;
    cout << "\n Full Name      : " << claint.fullName;
    cout << "\n Phone Number   : " << claint.phoneNumber;
    cout << "\n PIN Code       : " << claint.pinCode;
    cout << "\n Account Balance: " << claint.AcountBalance;
}
// End Global Rulse

// Start Print Claint With Same Acount Number Entered
void PrintClaintWithSameAcountNumber() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    char Choose = 'n';
    string AcountNumber = ReadAcountNumber();

    if (FindClaintByAcountNumber(AcountNumber, claint))
    {
        PrintClaintData(claint);
    } else {
        cout << "Client With Account Number Not Found .\n"; 
    }
}
// End Print Claint With Same Acount Number Entered

// Start Update Section 
void ReadNewClaintInfo(sClaint &Claint) {

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\n";

    cout << "Enter a new FallName : ";
    getline(cin, Claint.fullName);

    cout << endl;

    cout << "Enter a new Phone Number : ";
    getline(cin, Claint.phoneNumber); 

    cout << endl;

    cout << "Enter a new PIN Code : ";
    getline(cin, Claint.pinCode);

    cout << endl;

    cout << "Enter a new Acount Balance : ";
    cin >> Claint.AcountBalance;
}

bool UpdateClaintData() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    char Choose = 'n';
    string AcountNumber = ReadAcountNumber();

    if (FindClaintByAcountNumber(AcountNumber, claint))
    {
        PrintClaintData(claint);

        cout << "\nAre you sure you want to Update this client (Y / N) : ";
        cin >> Choose;

        if (Choose == 'y' || Choose == 'Y')
        {
            for (sClaint &c : vClaints)
            {
                if (c.AcountNumber == AcountNumber)
                {
                    ReadNewClaintInfo(c);
                    break;
                }
            }
            SaveClaintsDataToFile(ClaintsFileName, vClaints);
            cout << "\nThe client Data Updared Successfully\n";
            return true;
        }
        return false;
        
    } else {
        cout << "Client With Account Number Not Found .\n"; 
        return false;
    }
}

// End Update Section 

// start Delete Section
bool MarkClaintToDelet(string AcountNumberEntered, vector <sClaint> &vClaints) {
    // vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    for (sClaint &c : vClaints)
    {
        if (c.AcountNumber == AcountNumberEntered)
        {
            c.MarkforDelet = true;
            return true;
        }
    }
    return false;
}

vector <sClaint> SaveClaintsDataToFileAfterDelet(string filename, vector <sClaint> vClaints) {
    fstream MyFile;
    MyFile.open(filename, ios::out);

    string DataLine;
    if (MyFile.is_open())
    {
        for (sClaint c : vClaints)
        {
            if (c.MarkforDelet == false)
            {
                DataLine = ConvertRecordToLine(c);
                MyFile << DataLine << endl;
            }
        }
        
        MyFile.close();
    }
    return vClaints;
}

bool DeletClaintFromeFile() {

    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    char Choose = 'n';
    string AcountNumber = ReadAcountNumber();

    if (FindClaintByAcountNumber(AcountNumber, claint))
    {
        PrintClaintData(claint);

        cout << "Are you sure you want to delete this client (Y / N) : ";
        cin >> Choose;

        if (Choose == 'y' || Choose == 'Y')
        {
            MarkClaintToDelet(AcountNumber, vClaints);
            SaveClaintsDataToFileAfterDelet(ClaintsFileName, vClaints);
            vClaints = LoadClaintsDataFromFile(ClaintsFileName);
            cout << "\nThe client Deleted Successfully\n";
            return true;
        }
        return false;
        
    } else {
        cout << "Client With Account Number Was Not Found .\n"; 
        return false;
    }
    
}
// End Delete Section

// Start Add New Claint Screen
bool ClaintExitByAcountNumber(string filename, string AcountNumberEntered) {

    vector <sClaint> vClaints;
    fstream MyFile;
    MyFile.open(filename, ios::in);

    if (MyFile.is_open())
    {
        string line;
        sClaint Claint;
        while (getline(MyFile, line))
        {
            Claint = ConvertLineToRecord(line);
            if (Claint.AcountNumber == AcountNumberEntered)
            {
                MyFile.close();
                return true;
            }
            vClaints.push_back(Claint);
        }
        
        MyFile.close();
    }
    
    return false;
}

sClaint ReadNewClaint() {

    sClaint Claint;

    cout << "Enter Your Code : ";
    getline(cin >> ws, Claint.AcountNumber);

    while (ClaintExitByAcountNumber(ClaintsFileName, Claint.AcountNumber))
    {
        cout << "Claint With Acount Number ( " << Claint.AcountNumber << " ) is already exists , Enter another Acount nNumber ?" << endl;
        getline(cin >> ws, Claint.AcountNumber);
    }

    cout << "Enter Your Name : ";
    getline(cin, Claint.fullName);

    cout << "Enter Your Phone Number : ";
    getline(cin, Claint.phoneNumber);

    cout << "Enter Your PIN code : ";
    getline(cin, Claint.pinCode);

    cout << "Enter Your Acount Ballance : ";
    cin >> Claint.AcountBalance;

    return Claint;
}

void AddNewClaint() {
    sClaint Claint;
    Claint = ReadNewClaint();
    AddDataToFile(ClaintsFileName, ConvertRecordToLine(Claint));
}

void AddClaints() {

    char Answer = 'n';

    do
    {
        system("cls");

        cout << "Adding a new claint ? \n\n";
        AddNewClaint();
        cout << "\nClaint Add done Successfully\n";

        cout << "Do you want add more claints ? \n";
        cin >> Answer;

        // تنظيف الـ Buffer لمنع مشاكل القراءة المباشرة بعدها
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (Answer == 'Y' || Answer == 'y');
    
}
// End Add New Claint Screen

// Start Print Claint Screen
void PtintClaint(sClaint Claint) {
    cout << "|" << setw(15) << Claint.AcountNumber;
    cout << "|" << setw(40) << Claint.fullName;
    cout << "|" << setw(12) << Claint.phoneNumber;
    cout << "|" << setw(10) << Claint.pinCode;
    cout << "|" << setw(12) << Claint.AcountBalance;
}

bool PrintAllClaint() {

    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);

    if (!vClaints.empty())
    {
        cout << "\n\t\t\t\t\t Claints List ( " << vClaints.size() << " ) Claint(s) .";
    cout << "\n---------------------------------------------------------------------------------------";
    cout << "\n---------------------------------------------------------------------------------------\n" << endl;
    
    cout << "|" << left << setw(15) << "Acount Number";
    cout << "|" << left << setw(40) << "Fall Name";
    cout << "|" << left << setw(12) << "Phone Number";
    cout << "|" << left << setw(10) << "PIN Code";
    cout << "|" << left << setw(12) << "Acount Balance";
    
    cout << "\n---------------------------------------------------------------------------------------";
    cout << "\n---------------------------------------------------------------------------------------\n";

    for (sClaint c : vClaints)
    {
        PtintClaint(c);
        cout << endl;
    }

    cout << "\n-----------------------------------------------------------------";
    cout << "\n-----------------------------------------------------------------\n" << endl;
    return true;
    } else
    {
        cout << "\n------------------------FILE IS EMPTY-----------------------\n";
        return false;
    }

}
// End Print Claint Screen

// Start Show Main Menu Screen
void ShowMainMenu() {
    cout << "\n======================================================================\n";
    cout << "                            MAIN MENU SCREEN                            ";
    cout << "\n======================================================================\n";

    cout << "--  Show Claint List : (1)\n";
    cout << "--  Add New Claint : (2)\n";
    cout << "--  Delet Claint : (3)\n";
    cout << "--  Update Claint Info : (4)\n";
    cout << "--  Find Claint : (5)\n";
    cout << "--  Tranactions : (6)\n";
    cout << "--  Exit : (7)\n";

    cout << "\n======================================================================\n";
    cout << "                            MAIN MENU SCREEN                            ";
    cout << "\n======================================================================\n";
}
// End Show Main Menu Screen

// Start End Screen
void ShowEndScreen() {
    cout << "\n======================================================================\n";
    cout << "                          THE END OF PROGRAM :-)                         ";
    cout << "\n======================================================================\n";
}
// End End Screen

// Start Transaction Screen
void GoBackToTransactionsMenu() {
    cout << "\n\nPress any key to go back to Transactions Menu... \n";
    system("pause");
}

void ShowTransactionScreen() {
    system("cls");
    cout << "\n======================================================================\n";
    cout << "                          MAIN TRANACTION SCREEN                        ";
    cout << "\n======================================================================\n";

    cout << "[1]-- Deposit. \n";
    cout << "[2]-- Withdraw. \n";
    cout << "[3]-- Total Ballance. \n";
    cout << "[4]-- Main Menu. \n";

    cout << "\n======================================================================\n";
    cout << "                          MAIN TRANACTION SCREEN                        ";
    cout << "\n======================================================================\n";
}

bool DepositSection() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    double amount = 0;
    string AcountNumber = ReadAcountNumber();

    for (sClaint &c : vClaints)
    {
        if (c.AcountNumber == AcountNumber)
        {
            PrintClaintData(c);

            cout << "\n\nHow much do you want to deposit? ";
            cin >> amount;

            c.AcountBalance += amount;

            SaveClaintsDataToFile(ClaintsFileName, vClaints);

            cout << "\nDeposit done successfully. Your Balance now: " << c.AcountBalance << endl;
            return true;
        }
    }

    cout << "Client With Account Number Was Not Found .\n"; 
    return false;
}

bool WithdrawSection() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    double amount = 0;
    string AcountNumber = ReadAcountNumber();

    for (sClaint &c : vClaints)
    {
        if (c.AcountNumber == AcountNumber)
        {
            PrintClaintData(c);

            cout << "\n\nHow much do you want to withdraw? ";
            cin >> amount;
            
            while (amount > c.AcountBalance)
            {
                cout << "\nAmount Exceeds Balance, you can't withdraw up to : " << c.AcountBalance;
                cout << "\nPlease Enter Another Amount: ";
                cin >> amount;
            }

            c.AcountBalance -= amount;

            SaveClaintsDataToFile(ClaintsFileName, vClaints);

            cout << "\nWithdraw done successfully. Your Balance now: " << c.AcountBalance << endl;
            return true;
        }
    }

    cout << "Client With Account Number Was Not Found .\n"; 
    return false;
}

void TotalBallanceSection() {
    vector <sClaint> vClaints = LoadClaintsDataFromFile(ClaintsFileName);
    sClaint claint;
    double TotalAmount = 0;

    for (sClaint &c : vClaints)
    {
        TotalAmount += c.AcountBalance;
    }

    PrintAllClaint();
    cout << endl;

    cout << "                           Total Balance = " << TotalAmount << endl;
    cout << "=======================================================================\n";
}

void MainTransationsScreen() {
    enTranTybe TransTybe;

    do
    {
        system("cls");
        ShowTransactionScreen();
        TransTybe = (enTranTybe)ReadNumber();

        switch (TransTybe)
        {
        case enTranTybe::Deposit:
            system("cls");
            DepositSection();
            GoBackToTransactionsMenu();
            break;
        
        case enTranTybe::Withdraw:
            system("cls");
            WithdrawSection();
            GoBackToTransactionsMenu();
            break;

        case enTranTybe::TotalBallance:
            system("cls");
            TotalBallanceSection();
            GoBackToTransactionsMenu();
            break;
        
        case enTranTybe::MainMenuScreenInTransactions:
            ShowMainMenu();
            break;
        
        }

    } while (TransTybe != enTranTybe::MainMenuScreenInTransactions);
    
}
// End Transaction Screen

// Start Go Again Function
void GoAgain() {
    cout << "\n\n Press any key to go back to Main Menu... \n";
    system("pause");
}
// End Go Again Function

void MainMenu() {

    enServTybe ServTybe;

    do
    {
        system("cls");
        ShowMainMenu();
        ServTybe = (enServTybe)ReadNumber();

        switch (ServTybe)
        {
        case enServTybe::ShowClaintList:
            PrintAllClaint();
            GoAgain();
            break;

        case enServTybe::AddNewClaintOption:
            AddClaints();
            GoAgain();
            break;

        case enServTybe::DeletClaint:
            DeletClaintFromeFile();
            GoAgain();
            break;

        case enServTybe::UbdateClaintInfo:
            UpdateClaintData();
            GoAgain();
            break;

        case enServTybe::FindClaint:
            PrintClaintWithSameAcountNumber();
            GoAgain();
            break;

        case enServTybe::Transactions:
            MainTransationsScreen();
            GoAgain();
            break;

        case enServTybe::Exit:
            ShowEndScreen();
            break;
        }

    } while (ServTybe != enServTybe::Exit);
}


int main() {

    MainMenu();

    return 0;
}