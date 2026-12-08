
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include <stdexcept>
#include <ctime>
#include <sstream>
#include <cmath>

using namespace std;

// ============================================
//              TRANSACTION CLASS
// ============================================

class Transaction {
private:
    string type;
    double amount;
    string date;

public:
    Transaction(string t, double a, string d) {
        type = t;
        amount = a;
        date = d;
    }

    string getType() const {
        return type;
    }

    double getAmount() const {
        return amount;
    }

    string getDate() const {
        return date;
    }

    void display() const {
        cout << left << setw(20) << type
             << setw(15) << fixed << setprecision(2)
             << amount
             << setw(20) << date << endl;
    }
};

// ============================================
//                  CARD CLASS
// ============================================

class Card {
private:
    string holderName;
    long long cardNumber;
    double creditLimit;
    double outstanding;
    int rewardPoints;

    vector<Transaction> transactions;

    // Static member
    static double totalOutstanding;

public:

    // Constructor
    Card(string name, long long number,
         double limit, double initialAmount = 0) {

        if (name.empty())
            throw invalid_argument("Name cannot be empty.");

        if (number <= 0)
            throw invalid_argument("Invalid card number.");

        if (!isfinite(limit) || limit <= 0)
            throw invalid_argument("Invalid credit limit.");

        if (!isfinite(initialAmount) ||
            initialAmount < 0 ||
            initialAmount > limit)
            throw invalid_argument("Invalid opening balance.");

        holderName = name;
        cardNumber = number;
        creditLimit = limit;
        outstanding = initialAmount;
        rewardPoints = 0;

        totalOutstanding += outstanding;

        if (initialAmount > 0) {
            transactions.emplace_back(
                "Opening Balance",
                initialAmount,
                getCurrentDate()
            );
        }
    }

    // Prevent copying
    Card(const Card&) = delete;
    Card& operator=(const Card&) = delete;

    // Destructor
    ~Card() {
        totalOutstanding -= outstanding;
    }

    // Get current date
    static string getCurrentDate() {

        time_t now = time(nullptr);
        tm* localTime = localtime(&now);

        stringstream ss;

        ss << put_time(localTime, "%d-%m-%Y");

        return ss.str();
    }

    // Operator += : Add transaction
    Card& operator+=(double amount) {

        if (!isfinite(amount) || amount <= 0)
            throw invalid_argument("Invalid transaction amount.");

        if (outstanding + amount > creditLimit)
            throw runtime_error("Credit limit exceeded!");

        outstanding += amount;
        totalOutstanding += amount;

        transactions.emplace_back(
            "Purchase",
            amount,
            getCurrentDate()
        );

        return *this;
    }

    // Operator -= : Make payment
    Card& operator-=(double amount) {

        if (!isfinite(amount) || amount <= 0)
            throw invalid_argument("Invalid payment amount.");

        if (amount > outstanding)
            throw runtime_error("Payment exceeds outstanding.");

        outstanding -= amount;
        totalOutstanding -= amount;

        transactions.emplace_back(
            "Payment",
            amount,
            getCurrentDate()
        );

        return *this;
    }

    // Prefix ++ : Award reward point
    Card& operator++() {

        rewardPoints++;

        return *this;
    }

    // Postfix ++ : Award reward point
    int operator++(int) {

        int oldPoints = rewardPoints;

        rewardPoints++;

        return oldPoints;
    }

    // Getter functions
    string getHolderName() const {
        return holderName;
    }

    long long getCardNumber() const {
        return cardNumber;
    }

    double getCreditLimit() const {
        return creditLimit;
    }

    double getOutstanding() const {
        return outstanding;
    }

    int getRewardPoints() const {
        return rewardPoints;
    }

    double getAvailableLimit() const {
        return creditLimit - outstanding;
    }

    // Calculate minimum due
    double calculateMinimumDue() const {
        return outstanding * 0.05;
    }

    // Calculate illustrative interest
    double calculateInterest() const {
        return outstanding * 0.03;
    }

    // Static function
    static double getTotalOutstanding() {
        return totalOutstanding;
    }

    // Display card details
    void displayCard() const {

        cout << "\n====================================\n";
        cout << "          CREDIT CARD DETAILS\n";
        cout << "====================================\n";

        cout << "Holder Name     : " << holderName << endl;
        cout << "Card Number     : " << cardNumber << endl;

        cout << fixed << setprecision(2);

        cout << "Credit Limit    : Rs. " << creditLimit << endl;
        cout << "Outstanding     : Rs. " << outstanding << endl;
        cout << "Available Limit : Rs. " << getAvailableLimit() << endl;
        cout << "Reward Points   : " << rewardPoints << endl;

        cout << "====================================\n";
    }

    // Display transaction history
    void displayTransactions() const {

        cout << "\n========== TRANSACTION HISTORY ==========\n";

        if (transactions.empty()) {
            cout << "No transactions found.\n";
            return;
        }

        cout << left << setw(20) << "Type"
             << setw(15) << "Amount"
             << setw(20) << "Date" << endl;

        cout << "------------------------------------------\n";

        for (const auto& t : transactions) {
            t.display();
        }

        cout << "------------------------------------------\n";
    }

    const vector<Transaction>& getTransactions() const {
        return transactions;
    }
};

// Initialize static member
double Card::totalOutstanding = 0.0;


// ============================================
//               STATEMENT CLASS
// ============================================

class Statement {
private:

    static const string FILE_NAME;

public:

    // Generate monthly statement
    static void generate(const Card& card, const string& month) {

        if (month.empty())
            throw invalid_argument("Month cannot be empty.");

        ofstream file(FILE_NAME, ios::app);

        if (!file.is_open())
            throw runtime_error("Unable to open statement file.");

        file << fixed << setprecision(2);

        file << "\n";
        file << "============================================\n";
        file << "        CREDIT CARD MONTHLY STATEMENT\n";
        file << "============================================\n";

        file << "Statement Month : " << month << endl;

        file << "Generated Date  : "
             << Card::getCurrentDate() << endl;

        file << "Card Holder     : "
             << card.getHolderName() << endl;

        file << "Card Number     : "
             << card.getCardNumber() << endl;

        file << "Credit Limit    : Rs. "
             << card.getCreditLimit() << endl;

        file << "Outstanding     : Rs. "
             << card.getOutstanding() << endl;

        file << "Available Limit : Rs. "
             << card.getAvailableLimit() << endl;

        file << "Minimum Due     : Rs. "
             << card.calculateMinimumDue() << endl;

        file << "Interest (3%)   : Rs. "
             << card.calculateInterest() << endl;

        file << "Reward Points   : "
             << card.getRewardPoints() << endl;

        file << "\nTRANSACTION DETAILS\n";

        file << "--------------------------------------------\n";

        for (const auto& t : card.getTransactions()) {

            file << t.getType()
                 << " | Rs. " << t.getAmount()
                 << " | " << t.getDate() << endl;
        }

        file << "============================================\n";

        file.close();

        cout << "\nStatement generated successfully!\n";
        cout << "Saved in statement.txt\n";
    }

    // Read statement from file
    static void readStatement() {

        ifstream file(FILE_NAME);

        if (!file.is_open())
            throw runtime_error("Statement file not found.");

        cout << "\n========== SAVED MONTHLY STATEMENTS ==========\n";

        string line;
        bool found = false;

        while (getline(file, line)) {

            cout << line << endl;
            found = true;
        }

        if (!found)
            cout << "No statement available.\n";

        file.close();
    }

    // Check statement file
    static void checkFile() {

        ifstream file(FILE_NAME);

        if (file.good())
            cout << "\nStatement file exists.\n";
        else
            cout << "\nStatement file does not exist.\n";

        file.close();
    }
};

// Initialize statement filename
const string Statement::FILE_NAME = "statement.txt";


// ============================================
//               CARD ISSUER CLASS
// ============================================

class CardIssuer {
private:

    vector<unique_ptr<Card>> cards;

    long long nextCardNumber;

public:

    // Constructor
    CardIssuer() {
        nextCardNumber = 1001;
    }

    // Find card
    Card* findCard(long long number) {

        for (auto& card : cards) {

            if (card->getCardNumber() == number)
                return card.get();
        }

        return nullptr;
    }

    // Create new card
    void createCard() {

        string name;
        double limit;
        double initialAmount;

        cout << "\n========== CREATE NEW CARD ==========\n";

        cout << "Enter holder name: ";
        getline(cin >> ws, name);

        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        limit = readAmount("Enter credit limit: Rs. ");

        cout << "Enter opening outstanding (0 allowed): ";

        if (!(cin >> initialAmount) ||
            !isfinite(initialAmount) ||
            initialAmount < 0 ||
            initialAmount > limit) {

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid opening amount.\n";
            return;
        }

        try {

            auto newCard = make_unique<Card>(
                name,
                nextCardNumber,
                limit,
                initialAmount
            );

            cards.push_back(move(newCard));

            cout << "\nCard created successfully!\n";
            cout << "Your Card Number: " << nextCardNumber << endl;

            nextCardNumber++;
        }
        catch (const exception& e) {

            cout << "\nError: " << e.what() << endl;
        }
    }

    // Display all cards
    void displayAllCards() const {

        if (cards.empty()) {
            cout << "\nNo cards available.\n";
            return;
        }

        for (const auto& card : cards) {
            card->displayCard();
        }
    }

    // Select card
    Card* selectCard() {

        if (cards.empty()) {
            cout << "\nCreate a card first.\n";
            return nullptr;
        }

        long long number;

        cout << "Enter card number: ";

        if (!(cin >> number)) {

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid card number.\n";
            return nullptr;
        }

        Card* card = findCard(number);

        if (card == nullptr)
            cout << "Card not found!\n";

        return card;
    }

    // Read valid amount
    static double readAmount(const string& message) {

        double amount;

        while (true) {

            cout << message;

            if (cin >> amount &&
                isfinite(amount) &&
                amount > 0) {

                return amount;
            }

            cout << "Enter a valid positive amount.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }
    }

    // Add purchase
    void addTransaction() {

        Card* card = selectCard();

        if (card == nullptr)
            return;

        try {

            double amount = readAmount("Enter purchase amount: Rs. ");

            *card += amount;

            cout << "\nPurchase successful!\n";

            cout << "Updated Outstanding: Rs. "
                 << card->getOutstanding() << endl;
        }
        catch (const exception& e) {

            cout << "\nError: " << e.what() << endl;
        }
    }

    // Make payment
    void makePayment() {

        Card* card = selectCard();

        if (card == nullptr)
            return;

        try {

            double amount = readAmount("Enter payment amount: Rs. ");

            *card -= amount;

            cout << "\nPayment successful!\n";

            cout << "Remaining Outstanding: Rs. "
                 << card->getOutstanding() << endl;
        }
        catch (const exception& e) {

            cout << "\nError: " << e.what() << endl;
        }
    }

    // Add reward point
    void addRewardPoint() {

        Card* card = selectCard();

        if (card == nullptr)
            return;

        ++(*card);

        cout << "\nReward point added successfully!\n";

        cout << "Total Reward Points: "
             << card->getRewardPoints() << endl;
    }

    // Display transaction history
    void showTransactions() {

        Card* card = selectCard();

        if (card == nullptr)
            return;

        card->displayTransactions();
    }

    // Generate statement
    void generateStatement() {

        Card* card = selectCard();

        if (card == nullptr)
            return;

        string month;

        cout << "Enter statement month: ";
        getline(cin >> ws, month);

        try {

            Statement::generate(*card, month);
        }
        catch (const exception& e) {

            cout << "\nError: " << e.what() << endl;
        }
    }

    // Display total outstanding
    void showTotalOutstanding() const {

        cout << "\n====================================\n";
        cout << "         BANKING SUMMARY\n";
        cout << "====================================\n";

        cout << "Total Cards: " << cards.size() << endl;

        cout << fixed << setprecision(2);

        cout << "Total Outstanding: Rs. "
             << Card::getTotalOutstanding() << endl;

        cout << "====================================\n";
    }

    // Main menu
    void showMenu() {

        int choice;

        do {

            cout << "\n\n";
            cout << "============================================\n";
            cout << "       CREDIT CARD BANKING APPLICATION\n";
            cout << "============================================\n";

            cout << "1. Create New Credit Card\n";
            cout << "2. Display All Cards\n";
            cout << "3. Add Purchase Transaction (+)\n";
            cout << "4. Make Payment (-)\n";
            cout << "5. Add Reward Point (++)\n";
            cout << "6. View Transaction History\n";
            cout << "7. Generate Monthly Statement\n";
            cout << "8. Read Saved Statements\n";
            cout << "9. Show Total Outstanding\n";
            cout << "10. Check Statement File\n";
            cout << "0. Exit Application\n";

            cout << "============================================\n";

            cout << "Enter your choice: ";

            if (!(cin >> choice)) {

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "Invalid input! Enter a number.\n";

                continue;
            }

            switch (choice) {

                case 1:
                    createCard();
                    break;

                case 2:
                    displayAllCards();
                    break;

                case 3:
                    addTransaction();
                    break;

                case 4:
                    makePayment();
                    break;

                case 5:
                    addRewardPoint();
                    break;

                case 6:
                    showTransactions();
                    break;

                case 7:
                    generateStatement();
                    break;

                case 8:

                    try {
                        Statement::readStatement();
                    }
                    catch (const exception& e) {
                        cout << "\nError: " << e.what() << endl;
                    }

                    break;

                case 9:
                    showTotalOutstanding();
                    break;

                case 10:
                    Statement::checkFile();
                    break;

                case 0:
                    cout << "\nThank you for using our application!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Try again.\n";
            }

        } while (choice != 0);
    }
};


// ============================================
//                  MAIN FUNCTION
// ============================================

int main() {

    cout << "\n";
    cout << "********************************************\n";
    cout << "*                                          *\n";
    cout << "*       CREDIT CARD BANKING SYSTEM         *\n";
    cout << "*                                          *\n";
    cout << "*          OOP LAB PROJECT                 *\n";
    cout << "*                                          *\n";
    cout << "********************************************\n";

    try {

        CardIssuer issuer;

        issuer.showMenu();
    }
    catch (const exception& e) {

        cout << "\nApplication Error: "
             << e.what() << endl;
    }

    return 0;
}
