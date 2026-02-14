#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

// Forward declarations
class DonorMaxHeap;

// ==================== UTILITY FUNCTIONS ====================
string getCurrentDate()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm);
    return string(buffer);
}

void displayHeader(string title)
{
    system("cls");
    cout << "\n" << string(70, '=') << "\n";
    cout << "       " << title << "\n";
    cout << string(70, '=') << "\n\n";
}

// ==================== HASH TABLE FOR USER AUTHENTICATION ====================
class User
{
public:
    string username;
    string password;
    string role; // Admin, Staff, Volunteer, Donor, Beneficiary
    string fullName;
    string email;
    string phone;
    bool isActive;
    string registrationDate;
    int donorID; // For donor users (also used for beneficiary ID)
    
    User() : isActive(true), donorID(-1) {}
    
    User(string u, string p, string r, string fn, string e, string ph, string date, int dId = -1)
        : username(u), password(p), role(r), fullName(fn), email(e), phone(ph), 
          isActive(true), registrationDate(date), donorID(dId) {}
};class HashTable
{
private:
    static const int TABLE_SIZE = 100;
    vector<vector<User>> table;
    const string filename = "users.txt";
    
    int hashFunction(string key)
    {
        int hash = 0;
        for (int i = 0; i < key.length(); i++)
        {
            hash = (hash * 31 + key[i]) % TABLE_SIZE;
        }
        return hash;
    }
    
    void saveToFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error saving users.\n";
            return;
        }
        
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            for (int j = 0; j < table[i].size(); j++)
            {
                User &u = table[i][j];
                file << u.username << "," << u.password << "," << u.role << ","
                     << u.fullName << "," << u.email << "," << u.phone << ","
                     << u.isActive << "," << u.registrationDate << "," << u.donorID << "\n";
            }
        }
        file.close();
    }void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            // Create default admin if no file exists
            addUser("admin", "admin123", "Admin", "System Administrator", 
                   "admin@welfare.org", "0000000000", getCurrentDate(), -1);
            cout << "Default admin created (username: admin, password: admin123)\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            string username, password, role, fullName, email, phone, date;
            bool isActive;
            int donorID;
            
            if (getline(ss, username, ',') && getline(ss, password, ',') &&
                getline(ss, role, ',') && getline(ss, fullName, ',') &&
                getline(ss, email, ',') && getline(ss, phone, ',') &&
                ss >> isActive && ss.ignore() && getline(ss, date, ',') && ss >> donorID)
            {
                User newUser(username, password, role, fullName, email, phone, date, donorID);
                newUser.isActive = isActive;
                int index = hashFunction(username);
                table[index].push_back(newUser);
            }
        }
        file.close();
        cout << "Users loaded successfully.\n";
    }public:
    HashTable()
    {
        table.resize(TABLE_SIZE);
        loadFromFile();
    }
    
    ~HashTable()
    {
        saveToFile();
    }
    
    bool addUser(string username, string password, string role, string fullName,
                string email, string phone, string date, int donorID = -1)
    {
        int index = hashFunction(username);
        
        // Check if username already exists
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username)
            {
                cout << "Error: Username already exists.\n";
                return false;
            }
        }
        
        User newUser(username, password, role, fullName, email, phone, date, donorID);
        table[index].push_back(newUser);
        cout << "User '" << username << "' registered successfully.\n";
        saveToFile();
        return true;
    }
    
    User* authenticateUser(string username, string password)
    {
        int index = hashFunction(username);
        
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username && 
                table[index][i].password == password &&
                table[index][i].isActive)
            {
                return &table[index][i];
            }
        }
        return NULL;
    }bool changePassword(string username, string oldPassword, string newPassword)
    {
        int index = hashFunction(username);
        
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username && 
                table[index][i].password == oldPassword)
            {
                table[index][i].password = newPassword;
                saveToFile();
                cout << "Password changed successfully.\n";
                return true;
            }
        }
        cout << "Error: Invalid username or old password.\n";
        return false;
    }
    
    void displayAllUsers()
    {
        cout << "\n===== REGISTERED USERS =====\n";
        cout << setw(15) << "Username" << setw(25) << "Full Name" << setw(15) 
             << "Role" << setw(10) << "Status" << "\n";
        cout << string(65, '-') << "\n";
        
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            for (int j = 0; j < table[i].size(); j++)
            {
                User &u = table[i][j];
                cout << setw(15) << u.username << setw(25) << u.fullName 
                     << setw(15) << u.role << setw(10) 
                     << (u.isActive ? "Active" : "Inactive") << "\n";
            }
        }
    }bool deleteUser(string username)
    {
        int index = hashFunction(username);
        
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username)
            {
                table[index].erase(table[index].begin() + i);
                saveToFile();
                cout << "User '" << username << "' deleted successfully.\n";
                return true;
            }
        }
        cout << "User not found.\n";
        return false;
    }
    
    void displayUserProfile(string username)
    {
        int index = hashFunction(username);
        
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username)
            {
                User &u = table[index][i];
                cout << "\n===== USER PROFILE =====\n";
                cout << "Username: " << u.username << "\n";
                cout << "Full Name: " << u.fullName << "\n";
                cout << "Role: " << u.role << "\n";
                cout << "Email: " << u.email << "\n";
                cout << "Phone: " << u.phone << "\n";
                cout << "Status: " << (u.isActive ? "Active" : "Inactive") << "\n";
                cout << "Registration Date: " << u.registrationDate << "\n";
                if (u.donorID != -1)
                {
                    cout << "Linked ID: " << u.donorID << "\n";
                }
                return;
            }
        }
        cout << "User not found.\n";
    }User* getUserByUsername(string username)
    {
        int index = hashFunction(username);
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username)
            {
                return &table[index][i];
            }
        }
        return NULL;
    }
    
    void updateDonorID(string username, int donorID)
    {
        int index = hashFunction(username);
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username)
            {
                table[index][i].donorID = donorID;
                saveToFile();
                return;
            }
        }
    }
    
    void updateBeneficiaryID(string username, int beneficiaryID)
    {
        int index = hashFunction(username);
        for (int i = 0; i < table[index].size(); i++)
        {
            if (table[index][i].username == username)
            {
                table[index][i].donorID = beneficiaryID;
                saveToFile();
                return;
            }
        }
    }
};// ==================== MAX HEAP FOR DONOR MANAGEMENT ====================
class DonorHeap
{
public:
    int id;
    string name;
    string contact;
    string email;
    string address;
    string donorType;
    double totalDonated;
    string username;
    
    DonorHeap() : id(0), totalDonated(0), username("") {}
    
    DonorHeap(int dId, string dName, string dContact, string dEmail,
             string dAddress, string dType, double total, string uname = "")
        : id(dId), name(dName), contact(dContact), email(dEmail),
          address(dAddress), donorType(dType), totalDonated(total), username(uname) {}
    
    void display()
    {
        cout << "Donor ID: " << id << "\n";
        cout << "Name: " << name << "\n";
        cout << "Contact: " << contact << "\n";
        cout << "Email: " << email << "\n";
        cout << "Address: " << address << "\n";
        cout << "Donor Type: " << donorType << "\n";
        cout << "Total Donated: Rs. " << totalDonated << "\n";
        if (username != "")
            cout << "Portal Username: " << username << "\n";
        cout << "\n";
    }
};class DonorMaxHeap
{
private:
    vector<DonorHeap> heap;
    const string filename = "donors_heap.txt";
    
    void heapifyUp(int index)
    {
        if (index == 0) return;
        
        int parent = (index - 1) / 2;
        if (heap[index].totalDonated > heap[parent].totalDonated)
        {
            swap(heap[index], heap[parent]);
            heapifyUp(parent);
        }
    }
    
    void heapifyDown(int index)
    {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        
        if (left < heap.size() && heap[left].totalDonated > heap[largest].totalDonated)
            largest = left;
            
        if (right < heap.size() && heap[right].totalDonated > heap[largest].totalDonated)
            largest = right;
            
        if (largest != index)
        {
            swap(heap[index], heap[largest]);
            heapifyDown(largest);
        }
    }void saveToFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error saving donors.\n";
            return;
        }
        
        for (int i = 0; i < heap.size(); i++)
        {
            file << heap[i].id << "," << heap[i].name << "," << heap[i].contact << ","
                 << heap[i].email << "," << heap[i].address << "," << heap[i].donorType << ","
                 << heap[i].totalDonated << "," << heap[i].username << "\n";
        }
        file.close();
    }
    
    void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing donor data found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id;
            string name, contact, email, address, donorType, username;
            double totalDonated;
            
            if (ss >> id && ss.ignore() && getline(ss, name, ',') &&
                getline(ss, contact, ',') && getline(ss, email, ',') &&
                getline(ss, address, ',') && getline(ss, donorType, ',') &&
                ss >> totalDonated && ss.ignore() && getline(ss, username))
            {
                DonorHeap donor(id, name, contact, email, address, donorType, totalDonated, username);
                heap.push_back(donor);
            }
        }
        
        for (int i = heap.size() / 2 - 1; i >= 0; i--)
        {
            heapifyDown(i);
        }
        
        file.close();
        cout << "Donors loaded successfully.\n";
    }public:
    DonorMaxHeap()
    {
        loadFromFile();
    }
    
    ~DonorMaxHeap()
    {
        saveToFile();
    }
    
    int getNextID()
    {
        int maxID = 0;
        for (int i = 0; i < heap.size(); i++)
        {
            if (heap[i].id > maxID)
                maxID = heap[i].id;
        }
        return maxID + 1;
    }
    
    void addDonor(int id, string name, string contact, string email,
                 string address, string donorType, string username = "")
    {
        for (int i = 0; i < heap.size(); i++)
        {
            if (heap[i].id == id)
            {
                cout << "Error: Donor with ID " << id << " already exists.\n";
                return;
            }
        }
        
        DonorHeap newDonor(id, name, contact, email, address, donorType, 0, username);
        heap.push_back(newDonor);
        heapifyUp(heap.size() - 1);
        cout << "Donor '" << name << "' with ID " << id << " added successfully.\n";
        saveToFile();
    }void updateDonation(int id, double amount)
    {
        for (int i = 0; i < heap.size(); i++)
        {
            if (heap[i].id == id)
            {
                heap[i].totalDonated += amount;
                heapifyUp(i);
                heapifyDown(i);
                saveToFile();
                return;
            }
        }
    }
    
    void displayTopDonors(int count)
    {
        cout << "\n===== TOP " << count << " DONORS (by Total Donation) =====\n";
        int limit = min(count, (int)heap.size());
        
        for (int i = 0; i < limit; i++)
        {
            cout << i + 1 << ". ";
            heap[i].display();
        }
    }
    
    void displayAllDonors()
    {
        if (heap.empty())
        {
            cout << "No donors available.\n";
            return;
        }
        
        cout << "\n===== ALL DONORS (sorted by donation amount) =====\n";
        for (int i = 0; i < heap.size(); i++)
        {
            heap[i].display();
        }
    }DonorHeap* searchDonorByID(int id)
    {
        for (int i = 0; i < heap.size(); i++)
        {
            if (heap[i].id == id)
            {
                return &heap[i];
            }
        }
        return NULL;
    }
    
    DonorHeap* searchDonorByUsername(string username)
    {
        for (int i = 0; i < heap.size(); i++)
        {
            if (heap[i].username == username)
            {
                return &heap[i];
            }
        }
        return NULL;
    }
    
    void deleteDonor(int id)
    {
        for (int i = 0; i < heap.size(); i++)
        {
            if (heap[i].id == id)
            {
                heap[i] = heap[heap.size() - 1];
                heap.pop_back();
                if (i < heap.size())
                {
                    heapifyDown(i);
                    heapifyUp(i);
                }
                saveToFile();
                cout << "Donor with ID " << id << " deleted successfully.\n";
                return;
            }
        }
        cout << "Donor not found.\n";
    }
    
    double getTotalDonations()
    {
        double total = 0;
        for (int i = 0; i < heap.size(); i++)
        {
            total += heap[i].totalDonated;
        }
        return total;
    }
    
    int getDonorCount()
    {
        return heap.size();
    }
};// ==================== DONATION MANAGEMENT (LINKED LIST) ====================
class DonationNode
{
public:
    int donationID;
    int donorID;
    string donorName;
    double amount;
    string donationType;
    string date;
    string purpose;
    DonationNode *next;

    DonationNode(int id, int dId, string name, double amt, string type, string dt, string prp)
        : donationID(id), donorID(dId), donorName(name), amount(amt), 
          donationType(type), date(dt), purpose(prp), next(NULL) {}

    void display()
    {
        cout << "Donation ID: " << donationID << "\n";
        cout << "Donor ID: " << donorID << "\n";
        cout << "Donor Name: " << donorName << "\n";
        cout << "Amount: Rs. " << amount << "\n";
        cout << "Type: " << donationType << "\n";
        cout << "Date: " << date << "\n";
        cout << "Purpose: " << purpose << "\n\n";
    }
};

class DonationList
{
private:
    DonationNode *head;
    int nextID;
    const string filename = "donations.txt";void saveToFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error opening file for saving donations.\n";
            return;
        }
        
        DonationNode *current = head;
        while (current)
        {
            file << current->donationID << "," << current->donorID << "," 
                 << current->donorName << "," << current->amount << ","
                 << current->donationType << "," << current->date << ","
                 << current->purpose << "\n";
            current = current->next;
        }
        file.close();
    }

    void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing donation data found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id, donorID;
            string name, type, date, purpose;
            double amount;

            if (ss >> id && ss.ignore() && ss >> donorID && ss.ignore() &&
                getline(ss, name, ',') && ss >> amount && ss.ignore() &&
                getline(ss, type, ',') && getline(ss, date, ',') &&
                getline(ss, purpose))
            {
                addDonation(id, donorID, name, amount, type, date, purpose, false);
                if (id >= nextID) nextID = id + 1;
            }
        }
        file.close();
        cout << "Donations loaded successfully.\n";
    }public:
    DonationList() : head(NULL), nextID(1)
    {
        loadFromFile();
    }

    ~DonationList()
    {
        saveToFile();
    }

    void addDonation(int id, int donorID, string name, double amount, 
                    string type, string date, string purpose, bool save = true)
    {
        DonationNode *newDonation = new DonationNode(id, donorID, name, amount, type, date, purpose);
        
        if (!head)
        {
            head = newDonation;
        }
        else
        {
            DonationNode *current = head;
            while (current->next)
            {
                current = current->next;
            }
            current->next = newDonation;
        }
        
        cout << "Donation from '" << name << "' recorded successfully with ID " << id << ".\n";
        if (save) saveToFile();
    }

    void addDonation(int donorID, string name, double amount, string type, string date, string purpose)
    {
        addDonation(nextID++, donorID, name, amount, type, date, purpose);
    }void displayAllDonations()
    {
        if (!head)
        {
            cout << "No donations recorded.\n";
            return;
        }
        
        cout << "Donation List:\n";
        DonationNode *current = head;
        double total = 0;
        while (current)
        {
            current->display();
            total += current->amount;
            current = current->next;
        }
        cout << "Total Donations Received: Rs. " << total << "\n";
    }
    
    void displayDonationsByDonorID(int donorID)
    {
        if (!head)
        {
            cout << "No donations recorded.\n";
            return;
        }
        
        cout << "\n===== DONATION HISTORY =====\n";
        DonationNode *current = head;
        double total = 0;
        int count = 0;
        
        while (current)
        {
            if (current->donorID == donorID)
            {
                current->display();
                total += current->amount;
                count++;
            }
            current = current->next;
        }
        
        if (count == 0)
        {
            cout << "No donations found for this donor.\n";
        }
        else
        {
            cout << "Total Donations by this Donor: Rs. " << total << "\n";
            cout << "Number of Donations: " << count << "\n";
        }
    }

    double getTotalDonations()
    {
        double total = 0;
        DonationNode *current = head;
        while (current)
        {
            total += current->amount;
            current = current->next;
        }
        return total;
    }
};// ==================== BENEFICIARY MANAGEMENT (BST) ====================

class Beneficiary
{
public:
    int id;
    string name;
    int age;
    string cnic;
    string familyStatus;
    int familyMembers;
    string phone;
    string address;
    double assistanceAmount;
    string assistanceType;
    
    Beneficiary *left;
    Beneficiary *right;

    void setDetails(int bId, string bName, int bAge, string bCnic, string fStatus, 
                    int fMembers, string bPhone, string bAddress, double amount, string aType)
    {
        id = bId;
        name = bName;
        age = bAge;
        cnic = bCnic;
        familyStatus = fStatus;
        familyMembers = fMembers;
        phone = bPhone;
        address = bAddress;
        assistanceAmount = amount;
        assistanceType = aType;
        left = NULL;
        right = NULL;
    }

    void display()
    {
        cout << "Beneficiary ID: " << id << "\n";
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "CNIC: " << cnic << "\n";
        cout << "Family Status: " << familyStatus << "\n";
        cout << "Family Members: " << familyMembers << "\n";
        cout << "Phone: " << phone << "\n";
        cout << "Address: " << address << "\n";
        cout << "Assistance Amount: Rs. " << assistanceAmount << "\n";
        cout << "Assistance Type: " << assistanceType << "\n\n";
    }
};

class BeneficiaryTree
{
private:
    Beneficiary *root;
    const string filename = "beneficiaries.txt";
    int totalBeneficiaries;
    
    void findMaxID(Beneficiary *node, int &maxID)
    {
        if (node == NULL) return;
        if (node->id > maxID) maxID = node->id;
        findMaxID(node->left, maxID);
        findMaxID(node->right, maxID);
    }
    Beneficiary *insertBeneficiary(Beneficiary *node, Beneficiary *newBeneficiary)
    {
        if (node == NULL)
        {
            return newBeneficiary;
        }
        if (newBeneficiary->id < node->id)
        {
            node->left = insertBeneficiary(node->left, newBeneficiary);
        }
        else if (newBeneficiary->id > node->id)
        {
            node->right = insertBeneficiary(node->right, newBeneficiary);
        }
        return node;
    }

    void inOrderTraversal(Beneficiary *node)
    {
        if (node == NULL) return;
        inOrderTraversal(node->left);
        node->display();
        inOrderTraversal(node->right);
    }

    Beneficiary *findMin(Beneficiary *node)
    {
        while (node != NULL && node->left != NULL)
        {
            node = node->left;
        }
        return node;
    }

    Beneficiary *deleteBeneficiary(Beneficiary *node, int id)
    {
        if (node == NULL) return node;
        
        if (id < node->id)
        {
            node->left = deleteBeneficiary(node->left, id);
        }
        else if (id > node->id)
        {
            node->right = deleteBeneficiary(node->right, id);
        }
        else
        {
            if (node->left == NULL)
            {
                Beneficiary *temp = node->right;
                delete node;
                totalBeneficiaries--;
                return temp;
            }
            else if (node->right == NULL)
            {
                Beneficiary *temp = node->left;
                delete node;
                totalBeneficiaries--;
                return temp;
            }

            Beneficiary *temp = findMin(node->right);
            node->setDetails(temp->id, temp->name, temp->age, temp->cnic, temp->familyStatus,
                           temp->familyMembers, temp->phone, temp->address, 
                           temp->assistanceAmount, temp->assistanceType);
            node->right = deleteBeneficiary(node->right, temp->id);
        }
        return node;
    }

    Beneficiary *searchBeneficiary(Beneficiary *node, int id)
    {
        if (node == NULL || node->id == id)
        {
            return node;
        }
        if (id < node->id)
        {
            return searchBeneficiary(node->left, id);
        }
        return searchBeneficiary(node->right, id);
    }

    void saveToFile(Beneficiary *node, ofstream &file)
    {
        if (node == NULL) return;
        saveToFile(node->left, file);
        file << node->id << "," << node->name << "," << node->age << "," << node->cnic << ","
             << node->familyStatus << "," << node->familyMembers << "," << node->phone << ","
             << node->address << "," << node->assistanceAmount << "," << node->assistanceType << "\n";
        saveToFile(node->right, file);
    }

    void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing beneficiary data found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id, age, familyMembers;
            string name, cnic, familyStatus, phone, address, assistanceType;
            double assistanceAmount;

            if (ss >> id && ss.ignore() && getline(ss, name, ',') &&
                ss >> age && ss.ignore() && getline(ss, cnic, ',') &&
                getline(ss, familyStatus, ',') && ss >> familyMembers && ss.ignore() &&
                getline(ss, phone, ',') && getline(ss, address, ',') &&
                ss >> assistanceAmount && ss.ignore() && getline(ss, assistanceType))
            {
                Beneficiary *newBeneficiary = new Beneficiary();
                newBeneficiary->setDetails(id, name, age, cnic, familyStatus, familyMembers,
                phone, address, assistanceAmount, assistanceType);
                root = insertBeneficiary(root, newBeneficiary);
                totalBeneficiaries++;
            }
        }
        file.close();
        cout << "Beneficiaries loaded successfully.\n";
    }

public:
    BeneficiaryTree() : root(NULL), totalBeneficiaries(0)
    {
        loadFromFile();
    }
    
     int getNextID()
    {
        int maxID = 0;
        findMaxID(root, maxID);
        return maxID + 1;
    }

    ~BeneficiaryTree()
    {
        ofstream file(filename);
        if (file)
        {
            saveToFile(root, file);
            file.close();
        }
    }

    // NEW PUBLIC METHOD - Returns pointer to Beneficiary
    Beneficiary* getBeneficiaryByID(int id)
    {
        return searchBeneficiary(root, id);
    }

  void addBeneficiary(int id, string name, int age, string cnic, string familyStatus,
                   int familyMembers, string phone, string address, 
                   double assistanceAmount, string assistanceType)
{
    if (searchBeneficiary(root, id) != NULL)
    {
        cout << "Error: Beneficiary with ID " << id << " already exists.\n";
        return;
    }
    
    Beneficiary *newBeneficiary = new Beneficiary();
    newBeneficiary->setDetails(id, name, age, cnic, familyStatus, familyMembers,
                             phone, address, assistanceAmount, assistanceType);
    root = insertBeneficiary(root, newBeneficiary);
    totalBeneficiaries++;
    cout << "Beneficiary '" << name << "' with ID " << id << " added successfully.\n";
    
    
    ofstream file(filename);
    if (file)
    {
        saveToFile(root, file);
        file.close();
    }
}
    void deleteBeneficiaryByID(int id)
    {
        if (searchBeneficiary(root, id) == NULL)
        {
            cout << "Error: Beneficiary with ID " << id << " does not exist.\n";
            return;
        }
        root = deleteBeneficiary(root, id);
        cout << "Beneficiary with ID " << id << " deleted successfully.\n";
    }

    void searchBeneficiaryByID(int id)
    {
        Beneficiary *result = searchBeneficiary(root, id);
        if (result != NULL)
        {
            cout << "Beneficiary Found:\n";
            result->display();
        }
        else
        {
            cout << "Beneficiary with ID " << id << " not found.\n";
        }
    }

    void displayAllBeneficiaries()
    {
        if (root == NULL)
        {
            cout << "No beneficiaries available.\n";
            return;
        }
        cout << "Beneficiary List:\n";
        inOrderTraversal(root);
    }
    
    int getTotalCount()
    {
        return totalBeneficiaries;
    }
    
    Beneficiary* getRoot()
    {
        return root;
    }
};
// ==================== VOLUNTEER MANAGEMENT (BST) ====================
class Volunteer
{
public:
    int id;
    string name;
    int age;
    string cnic;
    string phone;
    string email;
    string skills;
    int hoursContributed;
    string availability;
    
    Volunteer *left;
    Volunteer *right;

    void setDetails(int vId, string vName, int vAge, string vCnic, string vPhone,
                   string vEmail, string vSkills, string avail)
    {
        id = vId;
        name = vName;
        age = vAge;
        cnic = vCnic;
        phone = vPhone;
        email = vEmail;
        skills = vSkills;
        hoursContributed = 0;
        availability = avail;
        left = NULL;
        right = NULL;
    }

    void display()
    {
        cout << "Volunteer ID: " << id << "\n";
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "CNIC: " << cnic << "\n";
        cout << "Phone: " << phone << "\n";
        cout << "Email: " << email << "\n";
        cout << "Skills: " << skills << "\n";
        cout << "Hours Contributed: " << hoursContributed << "\n";
        cout << "Availability: " << availability << "\n\n";
    }
};

class VolunteerTree
{
private:
    Volunteer *root;
    const string filename = "volunteers.txt";

    Volunteer *insertVolunteer(Volunteer *node, Volunteer *newVolunteer)
    {
        if (node == NULL)
        {
            return newVolunteer;
        }
        if (newVolunteer->id < node->id)
        {
            node->left = insertVolunteer(node->left, newVolunteer);
        }
        else if (newVolunteer->id > node->id)
        {
            node->right = insertVolunteer(node->right, newVolunteer);
        }
        return node;
    }

    void inOrderTraversal(Volunteer *node)
    {
        if (node == NULL) return;
        inOrderTraversal(node->left);
        node->display();
        inOrderTraversal(node->right);
    }

    Volunteer *findMin(Volunteer *node)
    {
        while (node != NULL && node->left != NULL)
        {
            node = node->left;
        }
        return node;
    }

    Volunteer *deleteVolunteer(Volunteer *node, int id)
    {
        if (node == NULL) return node;
        
        if (id < node->id)
        {
            node->left = deleteVolunteer(node->left, id);
        }
        else if (id > node->id)
        {
            node->right = deleteVolunteer(node->right, id);
        }
        else
        {
            if (node->left == NULL)
            {
                Volunteer *temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == NULL)
            {
                Volunteer *temp = node->left;
                delete node;
                return temp;
            }

            Volunteer *temp = findMin(node->right);
            node->setDetails(temp->id, temp->name, temp->age, temp->cnic, temp->phone,
                           temp->email, temp->skills, temp->availability);
            node->hoursContributed = temp->hoursContributed;
            node->right = deleteVolunteer(node->right, temp->id);
        }
        return node;
    }

    Volunteer *searchVolunteer(Volunteer *node, int id)
    {
        if (node == NULL || node->id == id)
        {
            return node;
        }
        if (id < node->id)
        {
            return searchVolunteer(node->left, id);
        }
        return searchVolunteer(node->right, id);
    }

    void saveToFile(Volunteer *node, ofstream &file)
    {
        if (node == NULL) return;
        saveToFile(node->left, file);
        file << node->id << "," << node->name << "," << node->age << "," 
             << node->cnic << "," << node->phone << "," << node->email << ","
             << node->skills << "," << node->hoursContributed << ","
             << node->availability << "\n";
        saveToFile(node->right, file);
    }

    void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing volunteer data found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id, age, hours;
            string name, cnic, phone, email, skills, availability;

            if (ss >> id && ss.ignore() && getline(ss, name, ',') &&
                ss >> age && ss.ignore() && getline(ss, cnic, ',') &&
                getline(ss, phone, ',') && getline(ss, email, ',') &&
                getline(ss, skills, ',') && ss >> hours && ss.ignore() &&
                getline(ss, availability))
            {
                Volunteer *newVolunteer = new Volunteer();
                newVolunteer->setDetails(id, name, age, cnic, phone, email, skills, availability);
                newVolunteer->hoursContributed = hours;
                root = insertVolunteer(root, newVolunteer);
            }
        }
        file.close();
        cout << "Volunteers loaded successfully.\n";
    }

public:
    VolunteerTree() : root(NULL)
    {
        loadFromFile();
    }

    ~VolunteerTree()
    {
        ofstream file(filename);
        if (file)
        {
            saveToFile(root, file);
            file.close();
        }
    }

    void addVolunteer(int id, string name, int age, string cnic, string phone,
                     string email, string skills, string availability)
    {
        if (searchVolunteer(root, id) != NULL)
        {
            cout << "Error: Volunteer with ID " << id << " already exists.\n";
            return;
        }
        
        Volunteer *newVolunteer = new Volunteer();
        newVolunteer->setDetails(id, name, age, cnic, phone, email, skills, availability);
        root = insertVolunteer(root, newVolunteer);
        cout << "Volunteer '" << name << "' with ID " << id << " added successfully.\n";
    }

    void updateVolunteerHours(int id, int hours)
    {
        Volunteer *volunteer = searchVolunteer(root, id);
        if (volunteer != NULL)
        {
            volunteer->hoursContributed += hours;
            cout << "Updated hours for volunteer ID " << id << ".\n";
        }
        else
        {
            cout << "Volunteer with ID " << id << " not found.\n";
        }
    }

    void deleteVolunteerByID(int id)
    {
        if (searchVolunteer(root, id) == NULL)
        {
            cout << "Error: Volunteer with ID " << id << " does not exist.\n";
            return;
        }
        root = deleteVolunteer(root, id);
        cout << "Volunteer with ID " << id << " deleted successfully.\n";
    }

    void searchVolunteerByID(int id)
    {
        Volunteer *result = searchVolunteer(root, id);
        if (result != NULL)
        {
            cout << "Volunteer Found:\n";
            result->display();
        }
        else
        {
            cout << "Volunteer with ID " << id << " not found.\n";
        }
    }

    void displayAllVolunteers()
    {
        if (root == NULL)
        {
            cout << "No volunteers available.\n";
            return;
        }
        cout << "Volunteer List:\n";
        inOrderTraversal(root);
    }
};
// ==================== WARD MANAGEMENT (DOUBLY LINKED LIST) ====================
class Ward
{
public:
    int wardID;
    string wardName;
    string location;
    int population;
    string needsCategory;
    int activeProgramsCount;
    int beneficiariesCount;
    
    Ward *prev;
    Ward *next;

    void setDetails(int id, string name, string loc, int pop, string needs)
    {
        wardID = id;
        wardName = name;
        location = loc;
        population = pop;
        needsCategory = needs;
        activeProgramsCount = 0;
        beneficiariesCount = 0;
        prev = NULL;
        next = NULL;
    }

    void display()
    {
        cout << "Ward ID: " << wardID << "\n";
        cout << "Ward Name: " << wardName << "\n";
        cout << "Location: " << location << "\n";
        cout << "Population: " << population << "\n";
        cout << "Needs Category: " << needsCategory << "\n";
        cout << "Active Programs: " << activeProgramsCount << "\n";
        cout << "Beneficiaries: " << beneficiariesCount << "\n\n";
    }
}; class WardList
{
private:
    Ward *head;
    Ward *tail;
    const string filename = "wards.txt";

    void saveToFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error opening file for saving wards.\n";
            return;
        }
        
        Ward *current = head;
        while (current)
        {
            file << current->wardID << "," << current->wardName << ","
                 << current->location << "," << current->population << ","
                 << current->needsCategory << "," << current->activeProgramsCount << ","
                 << current->beneficiariesCount << "\n";
            current = current->next;
        }
        file.close();
    }

    void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing ward data found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id, pop, activePrograms, beneficiaries;
            string name, loc, needs;

            if (ss >> id && ss.ignore() && getline(ss, name, ',') &&
                getline(ss, loc, ',') && ss >> pop && ss.ignore() &&
                getline(ss, needs, ',') && ss >> activePrograms && ss.ignore() &&
                ss >> beneficiaries)
            {
                insertWard(id, name, loc, pop, needs, false);
                Ward *current = tail;
                if (current)
                {
                    current->activeProgramsCount = activePrograms;
                    current->beneficiariesCount = beneficiaries;
                }
            }
        }
        file.close();
        cout << "Wards loaded successfully.\n";
    }public:
    WardList() : head(NULL), tail(NULL)
    {
        loadFromFile();
    }

    ~WardList()
    {
        saveToFile();
    }

    void insertWard(int id, string name, string loc, int pop, string needs, bool save = true)
    {
        Ward *newWard = new Ward();
        newWard->setDetails(id, name, loc, pop, needs);
        
        if (!head)
        {
            head = tail = newWard;
        }
        else
        {
            tail->next = newWard;
            newWard->prev = tail;
            tail = newWard;
        }
        
        cout << "Ward '" << name << "' with ID " << id << " added successfully.\n";
        if (save) saveToFile();
    }

    void deleteWard(int id)
    {
        Ward *current = head;
        while (current)
        {
            if (current->wardID == id)
            {
                if (current == head && current == tail)
                {
                    head = tail = NULL;
                }
                else if (current == head)
                {
                    head = head->next;
                    head->prev = NULL;
                }
                else if (current == tail)
                {
                    tail = tail->prev;
                    tail->next = NULL;
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                }
                delete current;
                cout << "Ward with ID " << id << " deleted successfully.\n";
                saveToFile();
                return;
            }
            current = current->next;
        }
        cout << "Ward with ID " << id << " not found.\n";
    }void searchWardByID(int id)
    {
        Ward *current = head;
        while (current)
        {
            if (current->wardID == id)
            {
                cout << "Ward Found:\n";
                current->display();
                return;
            }
            current = current->next;
        }
        cout << "Ward with ID " << id << " not found.\n";
    }

    void displayAllWards()
    {
        if (!head)
        {
            cout << "No wards available.\n";
            return;
        }
        
        cout << "Ward List:\n";
        Ward *current = head;
        while (current)
        {
            current->display();
            current = current->next;
        }
    }
};// ==================== WELFARE PROGRAM MANAGEMENT (DOUBLY LINKED LIST) ====================
class WelfareProgram
{
public:
    int programID;
    string programName;
    string category;
    int wardID;
    string description;
    double budget;
    double spent;
    int beneficiariesCount;
    string startDate;
    string endDate;
    string status;
    
    WelfareProgram *prev;
    WelfareProgram *next;

    void setDetails(int id, string name, string cat, int wId, string desc, 
                   double bdgt, string start, string end, string stat)
    {
        programID = id;
        programName = name;
        category = cat;
        wardID = wId;
        description = desc;
        budget = bdgt;
        spent = 0;
        beneficiariesCount = 0;
        startDate = start;
        endDate = end;
        status = stat;
        prev = NULL;
        next = NULL;
    }

    void display()
    {
        cout << "Program ID: " << programID << "\n";
        cout << "Program Name: " << programName << "\n";
        cout << "Category: " << category << "\n";
        cout << "Ward ID: " << wardID << "\n";
        cout << "Description: " << description << "\n";
        cout << "Budget: Rs. " << budget << "\n";
        cout << "Spent: Rs. " << spent << "\n";
        cout << "Remaining: Rs. " << (budget - spent) << "\n";
        cout << "Beneficiaries Served: " << beneficiariesCount << "\n";
        cout << "Start Date: " << startDate << "\n";
        cout << "End Date: " << endDate << "\n";
        cout << "Status: " << status << "\n\n";
    }
};class WelfareProgramList
{
private:
    WelfareProgram *head;
    WelfareProgram *tail;
    const string filename = "welfare_programs.txt";

    void saveToFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error opening file for saving programs.\n";
            return;
        }
        
        WelfareProgram *current = head;
        while (current)
        {
            file << current->programID << "," << current->programName << ","
                 << current->category << "," << current->wardID << ","
                 << current->description << "," << current->budget << ","
                 << current->spent << "," << current->beneficiariesCount << ","
                 << current->startDate << "," << current->endDate << ","
                 << current->status << "\n";
            current = current->next;
        }
        file.close();
    }void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing welfare program data found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id, wardID, beneficiariesCount;
            string name, category, desc, start, end, status;
            double budget, spent;

            if (ss >> id && ss.ignore() && getline(ss, name, ',') &&
                getline(ss, category, ',') && ss >> wardID && ss.ignore() &&
                getline(ss, desc, ',') && ss >> budget && ss.ignore() &&
                ss >> spent && ss.ignore() && ss >> beneficiariesCount && ss.ignore() &&
                getline(ss, start, ',') && getline(ss, end, ',') &&
                getline(ss, status))
            {
                insertProgram(id, name, category, wardID, desc, budget, start, end, status, false);
                WelfareProgram *current = tail;
                if (current)
                {
                    current->spent = spent;
                    current->beneficiariesCount = beneficiariesCount;
                }
            }
        }
        file.close();
        cout << "Welfare programs loaded successfully.\n";
    }public:
    WelfareProgramList() : head(NULL), tail(NULL)
    {
        loadFromFile();
    }

    ~WelfareProgramList()
    {
        saveToFile();
    }

    void insertProgram(int id, string name, string category, int wardID, string desc, 
                      double budget, string start, string end, string status, bool save = true)
    {
        WelfareProgram *newProgram = new WelfareProgram();
        newProgram->setDetails(id, name, category, wardID, desc, budget, start, end, status);
        
        if (!head)
        {
            head = tail = newProgram;
        }
        else
        {
            tail->next = newProgram;
            newProgram->prev = tail;
            tail = newProgram;
        }
        
        cout << "Welfare Program '" << name << "' added with ID " << id << ".\n";
        if (save) saveToFile();
    }

    void deleteProgram(int id)
    {
        WelfareProgram *current = head;
        while (current)
        {
            if (current->programID == id)
            {
                if (current == head && current == tail)
                {
                    head = tail = NULL;
                }
                else if (current == head)
                {
                    head = head->next;
                    head->prev = NULL;
                }
                else if (current == tail)
                {
                    tail = tail->prev;
                    tail->next = NULL;
                }
                else
                {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                }
                delete current;
                cout << "Program with ID " << id << " deleted successfully.\n";
                saveToFile();
                return;
            }
            current = current->next;
        }
        cout << "Program with ID " << id << " not found.\n";
    }void updateProgramExpense(int id, double expense, int beneficiaries = 1)
    {
        WelfareProgram *current = head;
        while (current)
        {
            if (current->programID == id)
            {
                if (current->spent + expense <= current->budget)
                {
                    current->spent += expense;
                    current->beneficiariesCount += beneficiaries;
                    cout << "Expense of Rs. " << expense << " added to program.\n";
                    saveToFile();
                    return;
                }
                else
                {
                    cout << "Error: Expense exceeds program budget.\n";
                    return;
                }
            }
            current = current->next;
        }
        cout << "Program with ID " << id << " not found.\n";
    }

    void displayAllPrograms()
    {
        if (!head)
        {
            cout << "No welfare programs available.\n";
            return;
        }
        
        cout << "Welfare Programs List:\n";
        WelfareProgram *current = head;
        while (current)
        {
            current->display();
            current = current->next;
        }
    }

    void searchProgramByID(int id)
    {
        WelfareProgram *current = head;
        while (current)
        {
            if (current->programID == id)
            {
                cout << "Program Found:\n";
                current->display();
                return;
            }
            current = current->next;
        }
        cout << "Program with ID " << id << " not found.\n";
    }
};// ==================== ASSISTANCE REQUEST QUEUE (PRIORITY QUEUE) ====================
class AssistanceRequest
{
public:
    int requestID;
    string applicantName;
    string cnic;
    string phone;
    string requestType;
    string urgency;
    string description;
    string date;
    AssistanceRequest *next;

    AssistanceRequest(int id, string name, string cn, string ph, string type,
                     string urg, string desc, string dt)
        : requestID(id), applicantName(name), cnic(cn), phone(ph),
          requestType(type), urgency(urg), description(desc), date(dt), next(NULL) {}

    void display()
    {
        cout << "Request ID: " << requestID << "\n";
        cout << "Applicant: " << applicantName << "\n";
        cout << "CNIC: " << cnic << "\n";
        cout << "Phone: " << phone << "\n";
        cout << "Type: " << requestType << "\n";
        cout << "Urgency: " << urgency << "\n";
        cout << "Description: " << description << "\n";
        cout << "Date: " << date << "\n\n";
    }
};class AssistanceQueue
{
private:
    AssistanceRequest *criticalHead;
    AssistanceRequest *highHead;
    AssistanceRequest *mediumHead;
    AssistanceRequest *lowHead;
    int nextID;
    const string filename = "assistance_requests.txt";

    void saveToFile()
    {
        ofstream file(filename);
        if (!file) return;

        AssistanceRequest *queues[] = {criticalHead, highHead, mediumHead, lowHead};
        for (int i = 0; i < 4; i++)
        {
            AssistanceRequest *current = queues[i];
            while (current)
            {
                file << current->requestID << "," << current->applicantName << ","
                     << current->cnic << "," << current->phone << ","
                     << current->requestType << "," << current->urgency << ","
                     << current->description << "," << current->date << "\n";
                current = current->next;
            }
        }
        file.close();
    }void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing assistance requests found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id;
            string name, cnic, phone, type, urgency, desc, date;

            if (ss >> id && ss.ignore() && getline(ss, name, ',') &&
                getline(ss, cnic, ',') && getline(ss, phone, ',') &&
                getline(ss, type, ',') && getline(ss, urgency, ',') &&
                getline(ss, desc, ',') && getline(ss, date))
            {
                addRequest(id, name, cnic, phone, type, urgency, desc, date, false);
                if (id >= nextID) nextID = id + 1;
            }
        }
        file.close();
        cout << "Assistance requests loaded successfully.\n";
    }

public:
    AssistanceQueue() : criticalHead(NULL), highHead(NULL), mediumHead(NULL), lowHead(NULL), nextID(1)
    {
        loadFromFile();
    }

    ~AssistanceQueue()
    {
        saveToFile();
    }void addRequest(int id, string name, string cnic, string phone, string type,
                   string urgency, string desc, string date, bool save = true)
    {
        AssistanceRequest *newRequest = new AssistanceRequest(id, name, cnic, phone, type, urgency, desc, date);

        if (urgency == "Critical")
        {
            newRequest->next = criticalHead;
            criticalHead = newRequest;
        }
        else if (urgency == "High")
        {
            newRequest->next = highHead;
            highHead = newRequest;
        }
        else if (urgency == "Medium")
        {
            newRequest->next = mediumHead;
            mediumHead = newRequest;
        }
        else
        {
            newRequest->next = lowHead;
            lowHead = newRequest;
        }

        cout << "Assistance request from '" << name << "' added with ID " << id << ".\n";
        if (save) saveToFile();
    }

    void addRequest(string name, string cnic, string phone, string type,
                   string urgency, string desc, string date)
    {
        addRequest(nextID++, name, cnic, phone, type, urgency, desc, date);
    }AssistanceRequest* processNextRequest()
    {
        if (criticalHead)
        {
            AssistanceRequest *temp = criticalHead;
            criticalHead = criticalHead->next;
            cout << "Processing Critical Request:\n";
            temp->display();
            saveToFile();
            return temp;
        }
        else if (highHead)
        {
            AssistanceRequest *temp = highHead;
            highHead = highHead->next;
            cout << "Processing High Priority Request:\n";
            temp->display();
            saveToFile();
            return temp;
        }
        else if (mediumHead)
        {
            AssistanceRequest *temp = mediumHead;
            mediumHead = mediumHead->next;
            cout << "Processing Medium Priority Request:\n";
            temp->display();
            saveToFile();
            return temp;
        }
        else if (lowHead)
        {
            AssistanceRequest *temp = lowHead;
            lowHead = lowHead->next;
            cout << "Processing Low Priority Request:\n";
            temp->display();
            saveToFile();
            return temp;
        }
        else
        {
            cout << "No requests to process.\n";
            return NULL;
        }
    }void displayAllRequests()
    {
        cout << "\n========== Critical Requests ==========\n";
        AssistanceRequest *current = criticalHead;
        if (!current) cout << "No critical requests.\n";
        while (current)
        {
            current->display();
            current = current->next;
        }

        cout << "\n========== High Priority Requests ==========\n";
        current = highHead;
        if (!current) cout << "No high priority requests.\n";
        while (current)
        {
            current->display();
            current = current->next;
        }

        cout << "\n========== Medium Priority Requests ==========\n";
        current = mediumHead;
        if (!current) cout << "No medium priority requests.\n";
        while (current)
        {
            current->display();
            current = current->next;
        }

        cout << "\n========== Low Priority Requests ==========\n";
        current = lowHead;
        if (!current) cout << "No low priority requests.\n";
        while (current)
        {
            current->display();
            current = current->next;
        }
    }
};// ==================== BENEFICIARY REQUEST MANAGEMENT ====================
class BeneficiaryRequest
{
public:
    int requestID;
    int beneficiaryID;
    string beneficiaryName;
    string requestType;
    double amountRequested;
    string description;
    string status;
    string requestDate;
    string reviewedBy;
    string reviewDate;
    string reviewComments;
    BeneficiaryRequest *next;

    BeneficiaryRequest(int id, int benId, string benName, string type, double amount,
                      string desc, string date)
        : requestID(id), beneficiaryID(benId), beneficiaryName(benName),
          requestType(type), amountRequested(amount), description(desc),
          status("Pending"), requestDate(date), reviewedBy(""), 
          reviewDate(""), reviewComments(""), next(NULL) {}

    void display()
    {
        cout << "Request ID: " << requestID << "\n";
        cout << "Beneficiary ID: " << beneficiaryID << "\n";
        cout << "Beneficiary Name: " << beneficiaryName << "\n";
        cout << "Request Type: " << requestType << "\n";
        cout << "Amount Requested: Rs. " << amountRequested << "\n";
        cout << "Description: " << description << "\n";
        cout << "Status: " << status << "\n";
        cout << "Request Date: " << requestDate << "\n";
        if (status != "Pending")
        {
            cout << "Reviewed By: " << reviewedBy << "\n";
            cout << "Review Date: " << reviewDate << "\n";
            cout << "Comments: " << reviewComments << "\n";
        }
        cout << "\n";
    }
};class BeneficiaryRequestList
{
private:
    BeneficiaryRequest *head;
    int nextID;
    const string filename = "beneficiary_requests.txt";

    void saveToFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error saving beneficiary requests.\n";
            return;
        }
        
        BeneficiaryRequest *current = head;
        while (current)
        {
            file << current->requestID << "," << current->beneficiaryID << ","
                 << current->beneficiaryName << "," << current->requestType << ","
                 << current->amountRequested << "," << current->description << ","
                 << current->status << "," << current->requestDate << ","
                 << current->reviewedBy << "," << current->reviewDate << ","
                 << current->reviewComments << "\n";
            current = current->next;
        }
        file.close();
    }void loadFromFile()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "No existing beneficiary requests found.\n";
            return;
        }
        
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            int id, benId;
            string benName, type, desc, status, reqDate, reviewedBy, reviewDate, comments;
            double amount;

            if (ss >> id && ss.ignore() && ss >> benId && ss.ignore() &&
                getline(ss, benName, ',') && getline(ss, type, ',') &&
                ss >> amount && ss.ignore() && getline(ss, desc, ',') &&
                getline(ss, status, ',') && getline(ss, reqDate, ',') &&
                getline(ss, reviewedBy, ',') && getline(ss, reviewDate, ',') &&
                getline(ss, comments))
            {
                BeneficiaryRequest *newReq = new BeneficiaryRequest(id, benId, benName, 
                                                                     type, amount, desc, reqDate);
                newReq->status = status;
                newReq->reviewedBy = reviewedBy;
                newReq->reviewDate = reviewDate;
                newReq->reviewComments = comments;
                
                if (!head)
                {
                    head = newReq;
                }
                else
                {
                    BeneficiaryRequest *temp = head;
                    while (temp->next)
                    {
                        temp = temp->next;
                    }
                    temp->next = newReq;
                }
                
                if (id >= nextID) nextID = id + 1;
            }
        }
        file.close();
        cout << "Beneficiary requests loaded successfully.\n";
    }public:
    BeneficiaryRequestList() : head(NULL), nextID(1)
    {
        loadFromFile();
    }

    ~BeneficiaryRequestList()
    {
        saveToFile();
    }

    void addRequest(int benId, string benName, string type, double amount, 
                   string desc, string date)
    {
        BeneficiaryRequest *newReq = new BeneficiaryRequest(nextID++, benId, benName,
                                                             type, amount, desc, date);
        
        if (!head)
        {
            head = newReq;
        }
        else
        {
            BeneficiaryRequest *current = head;
            while (current->next)
            {
                current = current->next;
            }
            current->next = newReq;
        }
        
        cout << "Request submitted successfully with ID " << newReq->requestID << ".\n";
        saveToFile();
    }void displayAllRequests()
    {
        if (!head)
        {
            cout << "No requests available.\n";
            return;
        }
        
        cout << "\n===== ALL BENEFICIARY REQUESTS =====\n";
        BeneficiaryRequest *current = head;
        while (current)
        {
            current->display();
            current = current->next;
        }
    }

    void displayPendingRequests()
    {
        if (!head)
        {
            cout << "No requests available.\n";
            return;
        }
        
        cout << "\n===== PENDING REQUESTS =====\n";
        BeneficiaryRequest *current = head;
        bool found = false;
        while (current)
        {
            if (current->status == "Pending")
            {
                current->display();
                found = true;
            }
            current = current->next;
        }
        
        if (!found)
        {
            cout << "No pending requests.\n";
        }
    }void displayRequestsByBeneficiary(int benId)
    {
        if (!head)
        {
            cout << "No requests found.\n";
            return;
        }
        
        cout << "\n===== MY REQUESTS =====\n";
        BeneficiaryRequest *current = head;
        bool found = false;
        while (current)
        {
            if (current->beneficiaryID == benId)
            {
                current->display();
                found = true;
            }
            current = current->next;
        }
        
        if (!found)
        {
            cout << "You have not submitted any requests yet.\n";
        }
    }

    void reviewRequest(int requestID, string reviewerName, string decision, string comments)
    {
        BeneficiaryRequest *current = head;
        while (current)
        {
            if (current->requestID == requestID)
            {
                if (current->status != "Pending")
                {
                    cout << "This request has already been reviewed.\n";
                    return;
                }
                
                current->status = decision;
                current->reviewedBy = reviewerName;
                current->reviewDate = getCurrentDate();
                current->reviewComments = comments;
                
                cout << "Request " << requestID << " has been " << decision << ".\n";
                saveToFile();
                return;
            }
            current = current->next;
        }
        cout << "Request not found.\n";
    }

    BeneficiaryRequest* getRequestByID(int requestID)
    {
        BeneficiaryRequest *current = head;
        while (current)
        {
            if (current->requestID == requestID)
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }
};
// ==================== PORTAL FUNCTIONS ====================

void adminMenu(HashTable &userTable, DonorMaxHeap &donorHeap, DonationList &donationList,
               BeneficiaryTree &beneficiaryTree, VolunteerTree &volunteerTree,
               WardList &wardList, WelfareProgramList &programList,
               AssistanceQueue &assistanceQueue, BeneficiaryRequestList &beneficiaryRequestList,
               User *currentUser)
{
    while (true)
    {
        displayHeader("ADMIN PORTAL");
        cout << "Welcome, " << currentUser->fullName << " (" << currentUser->role << ")\n\n";
        cout << "1. User Management\n";
        cout << "2. Donor Management\n";
        cout << "3. Beneficiary Management\n";
        cout << "4. Volunteer Management\n";
        cout << "5. Ward Management\n";
        cout << "6. Welfare Program Management\n";
        cout << "7. Donation Management\n";
        cout << "8. Assistance Requests\n";
        cout << "9. Beneficiary Requests\n";
        cout << "10. Reports & Analytics\n";
        cout << "11. My Profile\n";
        cout << "12. Change Password\n";
        cout << "13. Logout\n";
        cout << "\nEnter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 1) // User Management
        {
            displayHeader("USER MANAGEMENT");
            cout << "1. Register New User\n";
            cout << "2. View All Users\n";
            cout << "3. Delete User\n";
            cout << "4. View User Profile\n";
            cout << "5. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                string username, password, role, fullName, email, phone;
                cout << "\nEnter username: ";
                getline(cin, username);
                cout << "Enter password: ";
                getline(cin, password);
                cout << "Enter role (Admin/Staff/Volunteer/Donor/Beneficiary): ";
                getline(cin, role);
                cout << "Enter full name: ";
                getline(cin, fullName);
                cout << "Enter email: ";
                getline(cin, email);
                cout << "Enter phone: ";
                getline(cin, phone);
                
                userTable.addUser(username, password, role, fullName, email, phone, getCurrentDate());
            }
            else if (subChoice == 2)
            {
                userTable.displayAllUsers();
            }
            else if (subChoice == 3)
            {
                string username;
                cout << "\nEnter username to delete: ";
                getline(cin, username);
                userTable.deleteUser(username);
            }
            else if (subChoice == 4)
            {
                string username;
                cout << "\nEnter username: ";
                getline(cin, username);
                userTable.displayUserProfile(username);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 2) // Donor Management
        {
            displayHeader("DONOR MANAGEMENT");
            cout << "1. Add New Donor\n";
            cout << "2. View All Donors\n";
            cout << "3. View Top Donors\n";
            cout << "4. Search Donor by ID\n";
            cout << "5. Delete Donor\n";
            cout << "6. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                int id = donorHeap.getNextID();
                string name, contact, email, address, donorType;
                cout << "\nDonor ID will be: " << id << "\n";
                cout << "Enter donor name: ";
                getline(cin, name);
                cout << "Enter contact: ";
                getline(cin, contact);
                cout << "Enter email: ";
                getline(cin, email);
                cout << "Enter address: ";
                getline(cin, address);
                cout << "Enter donor type (Individual/Corporate/Organization): ";
                getline(cin, donorType);
                
                donorHeap.addDonor(id, name, contact, email, address, donorType);
            }
            else if (subChoice == 2)
            {
                donorHeap.displayAllDonors();
            }
            else if (subChoice == 3)
            {
                int count;
                cout << "\nHow many top donors to display? ";
                cin >> count;
                donorHeap.displayTopDonors(count);
            }
            else if (subChoice == 4)
            {
                int id;
                cout << "\nEnter donor ID: ";
                cin >> id;
                DonorHeap* donor = donorHeap.searchDonorByID(id);
                if (donor)
                {
                    donor->display();
                }
                else
                {
                    cout << "Donor not found.\n";
                }
            }
            else if (subChoice == 5)
            {
                int id;
                cout << "\nEnter donor ID to delete: ";
                cin >> id;
                donorHeap.deleteDonor(id);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }else if (choice == 3) // Beneficiary Management
        {
            displayHeader("BENEFICIARY MANAGEMENT");
            cout << "1. Add New Beneficiary\n";
            cout << "2. View All Beneficiaries\n";
            cout << "3. Search Beneficiary by ID\n";
            cout << "4. Delete Beneficiary\n";
            cout << "5. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                int id, age, familyMembers;
                string name, cnic, familyStatus, phone, address, assistanceType;
                double assistanceAmount;
                
                cout << "\nEnter beneficiary ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter name: ";
                getline(cin, name);
                cout << "Enter age: ";
                cin >> age;
                cin.ignore();
                cout << "Enter CNIC: ";
                getline(cin, cnic);
                cout << "Enter family status (Single/Married/Widow/Orphan): ";
                getline(cin, familyStatus);
                cout << "Enter number of family members: ";
                cin >> familyMembers;
                cin.ignore();
                cout << "Enter phone: ";
                getline(cin, phone);
                cout << "Enter address: ";
                getline(cin, address);
                cout << "Enter assistance amount: ";
                cin >> assistanceAmount;
                cin.ignore();
                cout << "Enter assistance type (Monthly/One-time/Emergency): ";
                getline(cin, assistanceType);
                
                beneficiaryTree.addBeneficiary(id, name, age, cnic, familyStatus, 
                                              familyMembers, phone, address, 
                                              assistanceAmount, assistanceType);
            }
            else if (subChoice == 2)
            {
                beneficiaryTree.displayAllBeneficiaries();
            }
            else if (subChoice == 3)
            {
                int id;
                cout << "\nEnter beneficiary ID: ";
                cin >> id;
                beneficiaryTree.searchBeneficiaryByID(id);
            }
            else if (subChoice == 4)
            {
                int id;
                cout << "\nEnter beneficiary ID to delete: ";
                cin >> id;
                beneficiaryTree.deleteBeneficiaryByID(id);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 4) // Volunteer Management
        {
            displayHeader("VOLUNTEER MANAGEMENT");
            cout << "1. Add New Volunteer\n";
            cout << "2. View All Volunteers\n";
            cout << "3. Search Volunteer by ID\n";
            cout << "4. Update Volunteer Hours\n";
            cout << "5. Delete Volunteer\n";
            cout << "6. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                int id, age;
                string name, cnic, phone, email, skills, availability;
                
                cout << "\nEnter volunteer ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter name: ";
                getline(cin, name);
                cout << "Enter age: ";
                cin >> age;
                cin.ignore();
                cout << "Enter CNIC: ";
                getline(cin, cnic);
                cout << "Enter phone: ";
                getline(cin, phone);
                cout << "Enter email: ";
                getline(cin, email);
                cout << "Enter skills: ";
                getline(cin, skills);
                cout << "Enter availability: ";
                getline(cin, availability);
                
                volunteerTree.addVolunteer(id, name, age, cnic, phone, email, skills, availability);
            }
            else if (subChoice == 2)
            {
                volunteerTree.displayAllVolunteers();
            }
            else if (subChoice == 3)
            {
                int id;
                cout << "\nEnter volunteer ID: ";
                cin >> id;
                volunteerTree.searchVolunteerByID(id);
            }
            else if (subChoice == 4)
            {
                int id, hours;
                cout << "\nEnter volunteer ID: ";
                cin >> id;
                cout << "Enter hours to add: ";
                cin >> hours;
                volunteerTree.updateVolunteerHours(id, hours);
            }
            else if (subChoice == 5)
            {
                int id;
                cout << "\nEnter volunteer ID to delete: ";
                cin >> id;
                volunteerTree.deleteVolunteerByID(id);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }else if (choice == 5) // Ward Management
        {
            displayHeader("WARD MANAGEMENT");
            cout << "1. Add New Ward\n";
            cout << "2. View All Wards\n";
            cout << "3. Search Ward by ID\n";
            cout << "4. Delete Ward\n";
            cout << "5. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                int id, population;
                string name, location, needsCategory;
                
                cout << "\nEnter ward ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter ward name: ";
                getline(cin, name);
                cout << "Enter location: ";
                getline(cin, location);
                cout << "Enter population: ";
                cin >> population;
                cin.ignore();
                cout << "Enter needs category: ";
                getline(cin, needsCategory);
                
                wardList.insertWard(id, name, location, population, needsCategory);
            }
            else if (subChoice == 2)
            {
                wardList.displayAllWards();
            }
            else if (subChoice == 3)
            {
                int id;
                cout << "\nEnter ward ID: ";
                cin >> id;
                wardList.searchWardByID(id);
            }
            else if (subChoice == 4)
            {
                int id;
                cout << "\nEnter ward ID to delete: ";
                cin >> id;
                wardList.deleteWard(id);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 6) // Welfare Program Management
        {
            displayHeader("WELFARE PROGRAM MANAGEMENT");
            cout << "1. Add New Program\n";
            cout << "2. View All Programs\n";
            cout << "3. Search Program by ID\n";
            cout << "4. Update Program Expense\n";
            cout << "5. Delete Program\n";
            cout << "6. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                int id, wardID;
                string name, category, description, startDate, endDate, status;
                double budget;
                
                cout << "\nEnter program ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter program name: ";
                getline(cin, name);
                cout << "Enter category: ";
                getline(cin, category);
                cout << "Enter ward ID: ";
                cin >> wardID;
                cin.ignore();
                cout << "Enter description: ";
                getline(cin, description);
                cout << "Enter budget: ";
                cin >> budget;
                cin.ignore();
                cout << "Enter start date (YYYY-MM-DD): ";
                getline(cin, startDate);
                cout << "Enter end date (YYYY-MM-DD): ";
                getline(cin, endDate);
                cout << "Enter status (Active/Completed/Planned): ";
                getline(cin, status);
                
                programList.insertProgram(id, name, category, wardID, description, 
                                         budget, startDate, endDate, status);
            }
            else if (subChoice == 2)
            {
                programList.displayAllPrograms();
            }
            else if (subChoice == 3)
            {
                int id;
                cout << "\nEnter program ID: ";
                cin >> id;
                programList.searchProgramByID(id);
            }
            else if (subChoice == 4)
            {
                int id, beneficiaries;
                double expense;
                cout << "\nEnter program ID: ";
                cin >> id;
                cout << "Enter expense amount: ";
                cin >> expense;
                cout << "Enter number of beneficiaries served: ";
                cin >> beneficiaries;
                programList.updateProgramExpense(id, expense, beneficiaries);
            }
            else if (subChoice == 5)
            {
                int id;
                cout << "\nEnter program ID to delete: ";
                cin >> id;
                programList.deleteProgram(id);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 7) // Donation Management
        {
            displayHeader("DONATION MANAGEMENT");
            cout << "1. Record New Donation\n";
            cout << "2. View All Donations\n";
            cout << "3. View Donations by Donor\n";
            cout << "4. Back\n";
            cout << "\nEnter choice: ";
            
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1)
            {
                int donorID;
                string donorName, donationType, purpose;
                double amount;
                
                cout << "\nEnter donor ID: ";
                cin >> donorID;
                cin.ignore();
                
                DonorHeap* donor = donorHeap.searchDonorByID(donorID);
                if (!donor)
                {
                    cout << "Donor not found!\n";
                }
                else
                {
                    donorName = donor->name;
                    cout << "Donor: " << donorName << "\n";
                    cout << "Enter donation amount: ";
                    cin >> amount;
                    cin.ignore();
                    cout << "Enter donation type (Cash/Check/Online/In-kind): ";
                    getline(cin, donationType);
                    cout << "Enter purpose: ";
                    getline(cin, purpose);
                    
                    donationList.addDonation(donorID, donorName, amount, donationType, 
                                            getCurrentDate(), purpose);
                    donorHeap.updateDonation(donorID, amount);
                }
            }
            else if (subChoice == 2)
            {
                donationList.displayAllDonations();
            }
            else if (subChoice == 3)
            {
                int donorID;
                cout << "\nEnter donor ID: ";
                cin >> donorID;
                donationList.displayDonationsByDonorID(donorID);
            }
            
            cout << "\nPress any key to continue...";
            _getch();
        }else if (choice == 8) // Assistance Requests
        {
            while (true)
            {
                displayHeader("ASSISTANCE REQUESTS (Priority Queue)");
                cout << "1. Add New Request\n";
                cout << "2. View All Requests by Priority\n";
                cout << "3. Process Next Request (Highest Priority)\n";
                cout << "4. Back to Main Menu\n";
                cout << "\nEnter choice: ";
                
                int subChoice;
                cin >> subChoice;
                cin.ignore();
                
                if (subChoice == 1)
                {
                    string name, cnic, phone, type, urgency, description;
                    
                    cout << "\nEnter applicant name: ";
                    getline(cin, name);
                    cout << "Enter CNIC: ";
                    getline(cin, cnic);
                    cout << "Enter phone: ";
                    getline(cin, phone);
                    cout << "Enter request type: ";
                    getline(cin, type);
                    cout << "Enter urgency (Critical/High/Medium/Low): ";
                    getline(cin, urgency);
                    cout << "Enter description: ";
                    getline(cin, description);
                    
                    assistanceQueue.addRequest(name, cnic, phone, type, urgency, 
                                              description, getCurrentDate());
                    
                    cout << "\nPress any key to continue...";
                    _getch();
                }
                else if (subChoice == 2)
                {
                    assistanceQueue.displayAllRequests();
                    cout << "\nPress any key to continue...";
                    _getch();
                }
                else if (subChoice == 3)
                {
                    AssistanceRequest* processed = assistanceQueue.processNextRequest();
                    if (processed)
                    {
                        cout << "\nRequest processed. Mark as completed? (y/n): ";
                        char confirm;
                        cin >> confirm;
                        cin.ignore();
                        if (confirm == 'y' || confirm == 'Y')
                        {
                            cout << "Request completed successfully.\n";
                            delete processed;
                        }
                    }
                    cout << "\nPress any key to continue...";
                    _getch();
                }
                else if (subChoice == 4)
                {
                    break;
                }
            }
        }
        else if (choice == 9) // Beneficiary Requests
        {
            while (true)
            {
                displayHeader("BENEFICIARY REQUESTS MANAGEMENT");
                cout << "1. View All Requests\n";
                cout << "2. View Pending Requests\n";
                cout << "3. Review Request (Approve/Reject)\n";
                cout << "4. Back to Main Menu\n";
                cout << "\nEnter choice: ";
                
                int subChoice;
                cin >> subChoice;
                cin.ignore();
                
                if (subChoice == 1)
                {
                    beneficiaryRequestList.displayAllRequests();
                    cout << "\nPress any key to continue...";
                    _getch();
                }
                else if (subChoice == 2)
                {
                    beneficiaryRequestList.displayPendingRequests();
                    cout << "\nPress any key to continue...";
                    _getch();
                }
                else if (subChoice == 3)
                {
                    beneficiaryRequestList.displayPendingRequests();
                    
                    int requestID;
                    string decision, comments;
                    
                    cout << "\nEnter request ID to review (0 to cancel): ";
                    cin >> requestID;
                    cin.ignore();
                    
                    if (requestID == 0)
                    {
                        continue;
                    }
                    
                    BeneficiaryRequest* req = beneficiaryRequestList.getRequestByID(requestID);
                    if (req == NULL)
                    {
                        cout << "Request not found!\n";
                    }
                    else if (req->status != "Pending")
                    {
                        cout << "This request has already been reviewed!\n";
                    }
                    else
                    {
                        cout << "\nReviewing Request ID: " << requestID << "\n";
                        req->display();
                        
                        cout << "\nEnter decision (Approved/Rejected): ";
                        getline(cin, decision);
                        cout << "Enter review comments: ";
                        getline(cin, comments);
                        
                        beneficiaryRequestList.reviewRequest(requestID, currentUser->fullName, 
                                                             decision, comments);
                    }
                    
                    cout << "\nPress any key to continue...";
                    _getch();
                }
                else if (subChoice == 4)
                {
                    break;
                }
            }
        }
        else if (choice == 10) // Reports & Analytics
        {
            displayHeader("REPORTS & ANALYTICS");
            cout << "Total Donors: " << donorHeap.getDonorCount() << "\n";
            cout << "Total Donations Received: Rs. " << donationList.getTotalDonations() << "\n";
            cout << "Total Beneficiaries: " << beneficiaryTree.getTotalCount() << "\n";
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 11) // My Profile
        {
            userTable.displayUserProfile(currentUser->username);
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 12) // Change Password
        {
            string oldPassword, newPassword;
            cout << "\nEnter old password: ";
            getline(cin, oldPassword);
            cout << "Enter new password: ";
            getline(cin, newPassword);
            
            userTable.changePassword(currentUser->username, oldPassword, newPassword);
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 13) // Logout
        {
            cout << "\nLogging out...\n";
            break;
        }
    }
}void donorMenu(HashTable &userTable, DonorMaxHeap &donorHeap, DonationList &donationList,
               User *currentUser)
{
    DonorHeap* donor = donorHeap.searchDonorByUsername(currentUser->username);
    if (!donor)
    {
        // Create donor profile if doesn't exist
        int newID = donorHeap.getNextID();
        donorHeap.addDonor(newID, currentUser->fullName, currentUser->phone, 
                          currentUser->email, "N/A", "Individual", currentUser->username);
        userTable.updateDonorID(currentUser->username, newID);
        currentUser->donorID = newID;
        donor = donorHeap.searchDonorByID(newID);
    }
    
    while (true)
    {
        displayHeader("DONOR PORTAL");
        cout << "Welcome, " << currentUser->fullName << "\n\n";
        
        cout << "===== YOUR DONATION SUMMARY =====\n";
        cout << "Donor ID: " << donor->id << "\n";
        cout << "Total Donated: Rs. " << donor->totalDonated << "\n\n";
        
        cout << "1. Make a Donation\n";
        cout << "2. View My Donation History\n";
        cout << "3. View My Profile\n";
        cout << "4. Change Password\n";
        cout << "5. Logout\n";
        cout << "\nEnter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 1) // Make Donation
        {
            double amount;
            string donationType, purpose;
            
            cout << "\nEnter donation amount: ";
            cin >> amount;
            cin.ignore();
            cout << "Enter donation type (Cash/Check/Online/In-kind): ";
            getline(cin, donationType);
            cout << "Enter purpose/notes: ";
            getline(cin, purpose);
            
            donationList.addDonation(donor->id, donor->name, amount, donationType, 
                                    getCurrentDate(), purpose);
            donorHeap.updateDonation(donor->id, amount);
            
            cout << "\nThank you for your generous donation!\n";
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 2) // View History
        {
            donationList.displayDonationsByDonorID(donor->id);
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 3) // View Profile
        {
            userTable.displayUserProfile(currentUser->username);
            donor->display();
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 4) // Change Password
        {
            string oldPassword, newPassword;
            cout << "\nEnter old password: ";
            getline(cin, oldPassword);
            cout << "Enter new password: ";
            getline(cin, newPassword);
            
            userTable.changePassword(currentUser->username, oldPassword, newPassword);
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 5) // Logout
        {
            cout << "\nLogging out...\n";
            break;
        }
    }
}
void beneficiaryMenu(HashTable &userTable, BeneficiaryTree &beneficiaryTree,
                     BeneficiaryRequestList &beneficiaryRequestList, User *currentUser)
{
    // DEBUG: Check user's donorID
    cout << "\n[DEBUG] Current User Info:\n";
    cout << "  Username: " << currentUser->username << "\n";
    cout << "  Full Name: " << currentUser->fullName << "\n";
    cout << "  Role: " << currentUser->role << "\n";
    cout << "  Donor/Beneficiary ID: " << currentUser->donorID << "\n";
    cout << "\nPress any key to continue...\n";
    _getch();
    
    // Check if user has a beneficiary ID
    if (currentUser->donorID == -1)
    {
        cout << "\nYour beneficiary profile is not set up yet.\n";
        cout << "Please contact the administrator to complete your registration.\n";
        cout << "\nPress any key to continue...";
        _getch();
        return;
    }
    
    // DEBUG: Show all beneficiaries in tree
    cout << "\n[DEBUG] All beneficiaries in system:\n";
    beneficiaryTree.displayAllBeneficiaries();
    cout << "\nPress any key to continue...\n";
    _getch();
    
    // Get beneficiary details
    Beneficiary* beneficiary = beneficiaryTree.getBeneficiaryByID(currentUser->donorID);
    
    // DEBUG: Check if beneficiary was found
    if (beneficiary)
    {
        cout << "\n SUCCESS! Beneficiary found:\n";
        cout << "  ID: " << beneficiary->id << "\n";
        cout << "  Name: " << beneficiary->name << "\n";
        cout << "\nPress any key to continue...\n";
        _getch();
    }
    else
    {
        cout << "\n Beneficiary NOT found for ID: " << currentUser->donorID << "\n";
        cout << "Total beneficiaries in tree: " << beneficiaryTree.getTotalCount() << "\n";
        cout << "\nPress any key to continue...\n";
        _getch();
        
        cout << "\nError: Beneficiary profile not found (ID: " << currentUser->donorID << ").\n";
        cout << "Please contact the administrator.\n";
        cout << "\nPress any key to continue...";
        _getch();
        return;
    }
    
    // Rest of the menu continues normally...
    while (true)
    {
        displayHeader("BENEFICIARY PORTAL");
        cout << "Welcome, " << currentUser->fullName << "\n\n";
        
        cout << "===== YOUR BENEFICIARY PROFILE =====\n";
        cout << "Beneficiary ID: " << beneficiary->id << "\n";
        cout << "Name: " << beneficiary->name << "\n";
        cout << "Family Members: " << beneficiary->familyMembers << "\n";
        cout << "Monthly Assistance: Rs. " << beneficiary->assistanceAmount << "\n";
        cout << "Assistance Type: " << beneficiary->assistanceType << "\n\n";
        
        cout << "MENU:\n";
        cout << "1. Submit New Assistance Request\n";
        cout << "2. View My Requests\n";
        cout << "3. View My Complete Profile\n";
        cout << "4. Change Password\n";
        cout << "5. Logout\n";
        cout << "\nEnter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 1) // Submit Request
        {
            displayHeader("SUBMIT ASSISTANCE REQUEST");
            string requestType, description;
            double amount;
            
            cout << "Available Request Types:\n";
            cout << "  1. Financial (cash assistance)\n";
            cout << "  2. Medical (healthcare support)\n";
            cout << "  3. Education (school fees, books)\n";
            cout << "  4. Food (groceries, meals)\n";
            cout << "  5. Housing (rent, repairs)\n";
            cout << "  6. Emergency (urgent needs)\n";
            cout << "  7. Other\n\n";
            
            cout << "Enter request type: ";
            getline(cin, requestType);
            cout << "Enter amount needed (Rs.): ";
            cin >> amount;
            cin.ignore();
            cout << "Enter detailed description of your need:\n";
            getline(cin, description);
            
            beneficiaryRequestList.addRequest(beneficiary->id, beneficiary->name,
                                             requestType, amount, description,
                                             getCurrentDate());
            
            cout << "\n" << string(60, '=') << "\n";
            cout << "SUCCESS! Your request has been submitted.\n";
            cout << "Request Details:\n";
            cout << "  - Type: " << requestType << "\n";
            cout << "  - Amount: Rs. " << amount << "\n";
            cout << "  - Status: Pending Review\n";
            cout << "\nAn administrator will review your request soon.\n";
            cout << string(60, '=') << "\n";
            
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 2) // View My Requests
        {
            displayHeader("MY ASSISTANCE REQUESTS");
            beneficiaryRequestList.displayRequestsByBeneficiary(beneficiary->id);
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 3) // View Profile
        {
            displayHeader("MY COMPLETE PROFILE");
            userTable.displayUserProfile(currentUser->username);
            cout << "\n===== BENEFICIARY DETAILS =====\n";
            beneficiary->display();
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 4) // Change Password
        {
            displayHeader("CHANGE PASSWORD");
            string oldPassword, newPassword;
            cout << "Enter old password: ";
            getline(cin, oldPassword);
            cout << "Enter new password: ";
            getline(cin, newPassword);
            
            userTable.changePassword(currentUser->username, oldPassword, newPassword);
            cout << "\nPress any key to continue...";
            _getch();
        }
        else if (choice == 5) // Logout
        {
            cout << "\nThank you for using the portal. Logging out...\n";
            cout << "Press any key to continue...";
            _getch();
            break;
        }
        else
        {
            cout << "\nInvalid choice. Please try again.\n";
            cout << "Press any key to continue...";
            _getch();
        }
    }
}
int main()
{
	system("Color 06");
    HashTable userTable;
    DonorMaxHeap donorHeap;
    DonationList donationList;
    BeneficiaryTree beneficiaryTree;
    VolunteerTree volunteerTree;
    WardList wardList;
    WelfareProgramList programList;
    AssistanceQueue assistanceQueue;
    BeneficiaryRequestList beneficiaryRequestList;
    
    while (true)
    {
        displayHeader("WELFARE ORGANIZATION MANAGEMENT SYSTEM");
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Exit\n";
        cout << "\nEnter choice: ";
        
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 1) // Login
        {
            string username;
            cout << "\nEnter username: ";
            getline(cin, username);
            cout << "Enter password: ";
                    char ch;
        string password = "";
        while (true)
        {
            ch = _getch(); // Get single character input
            if (ch == '\r') // Enter key pressed
            {
                cout << endl;
                break;
            }
            else if (ch == '\b') // Backspace key pressed
            {
                if (!password.empty())
                {
                    cout << "\b \b"; // Erase '*' from console
                    password.pop_back();
                }
            }
            else
            {
                cout << '*';
                password.push_back(ch);
            }
        }

            
            User* currentUser = userTable.authenticateUser(username, password);
            
            if (currentUser)
            {
                cout << "\nLogin successful! Welcome, " << currentUser->fullName << "\n";
                cout << "Press any key to continue...";
                _getch();
                
                if (currentUser->role == "Admin" || currentUser->role == "Staff")
                {
                    adminMenu(userTable, donorHeap, donationList, beneficiaryTree,
                             volunteerTree, wardList, programList, assistanceQueue,
                             beneficiaryRequestList, currentUser);
                }
                else if (currentUser->role == "Donor")
                {
                    donorMenu(userTable, donorHeap, donationList, currentUser);
                }
                else if (currentUser->role == "Beneficiary")
                {
                    beneficiaryMenu(userTable, beneficiaryTree, beneficiaryRequestList, 
                                   currentUser);
                }
                else if (currentUser->role == "Volunteer")
                {
                    cout << "\nVolunteer portal coming soon!\n";
                    cout << "Press any key to continue...";
                    _getch();
                }
            }
            else
            {
                cout << "\nInvalid credentials or account inactive.\n";
                cout << "Press any key to continue...";
                _getch();
            }
        }else if (choice == 2) // Register
{
    string username, password, role, fullName, email, phone;
    cout << "\n===== USER REGISTRATION =====\n";
    cout << "Enter username: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);
    cout << "Enter role (Donor/Beneficiary/Volunteer): ";
    getline(cin, role);
    cout << "Enter full name: ";
    getline(cin, fullName);
    cout << "Enter email: ";
    getline(cin, email);
    cout << "Enter phone: ";
    getline(cin, phone);
    
    int linkedID = -1; // Will store donor or beneficiary ID
    
    // If registering as Beneficiary, create beneficiary profile FIRST
    if (role == "Beneficiary")
    {
        int age, familyMembers;
        string cnic, familyStatus, address, assistanceType;
        double assistanceAmount;
        
        cout << "\n--- BENEFICIARY PROFILE SETUP ---\n";
        cout << "Enter age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter CNIC: ";
        getline(cin, cnic);
        cout << "Enter family status (Single/Married/Widow/Orphan): ";
        getline(cin, familyStatus);
        cout << "Enter number of family members: ";
        cin >> familyMembers;
        cin.ignore();
        cout << "Enter address: ";
        getline(cin, address);
        cout << "Enter monthly assistance needed (Rs.): ";
        cin >> assistanceAmount;
        cin.ignore();
        cout << "Enter assistance type (Monthly/One-time/Emergency): ";
        getline(cin, assistanceType);
        
        // Get next available beneficiary ID using the proper method
        linkedID = beneficiaryTree.getNextID();
        
        // Create beneficiary profile
        beneficiaryTree.addBeneficiary(linkedID, fullName, age, cnic, familyStatus,
                                      familyMembers, phone, address, assistanceAmount, assistanceType);
        
        cout << "\nBeneficiary profile created with ID: " << linkedID << "\n";
    }
    // If registering as Donor, create donor profile FIRST
    else if (role == "Donor")
    {
        string address, donorType;
        
        cout << "\n--- DONOR PROFILE SETUP ---\n";
        cout << "Enter address: ";
        getline(cin, address);
        cout << "Enter donor type (Individual/Corporate/Organization): ";
        getline(cin, donorType);
        
        linkedID = donorHeap.getNextID();
        donorHeap.addDonor(linkedID, fullName, phone, email, address, donorType, username);
        
        cout << "\nDonor profile created with ID: " << linkedID << "\n";
    }
    
    // Now create the user account WITH the linked ID already set
    bool userCreated = userTable.addUser(username, password, role, fullName, email, phone, getCurrentDate(), linkedID);
    
    if (userCreated)
    {
        cout << "\n" << string(60, '=') << "\n";
        cout << "REGISTRATION SUCCESSFUL!\n";
        cout << string(60, '=') << "\n";
        cout << "Username: " << username << "\n";
        cout << "Role: " << role << "\n";
        if (linkedID != -1)
        {
            cout << "Your ID: " << linkedID << "\n";
        }
        cout << "\nYou can now login with your credentials.\n";
        cout << string(60, '=') << "\n";
    }
    
    cout << "\nPress any key to continue...";
    _getch();
}
         
        else if (choice == 3) // Exit
        {
            cout << "\nThank you for using the system. Goodbye!\n";
            break;
        }
        else
        {cout << "\nInvalid choice. Please try again.\n";
        cout << "Press any key to continue...";
        _getch();
    }
}

return 0;
}