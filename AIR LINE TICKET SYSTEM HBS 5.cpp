#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <ctime>
#include <cctype>
#include <limits>
#include <conio.h>
#include <iomanip>

using namespace std;

class SeatNode
{
public:
    int seatNumber;
    string passengerName;
    string paymentStatus;
    string bookingTime;
    string category;
    int pricePaid;
    SeatNode* next;
    SeatNode* prev;

    SeatNode(int num, string name = "", string payment = "Unpaid",
             string time = "", string cat = "", int price = 0)
    {
        seatNumber = num;
        passengerName = name;
        paymentStatus = payment;
        bookingTime = time;
        category = cat;
        pricePaid = price;
        next = nullptr;
        prev = nullptr;
    }
};

class StackNode
{
public:
    int seat;
    string name;
    StackNode* next;

    StackNode(int s, string n)
    {
        seat = s;
        name = n;
        next = nullptr;
    }
};

class LinkedListStack
{
private:
    StackNode* topNode;

public:
    LinkedListStack()
    {
        topNode = nullptr;
    }

    bool isEmpty()
    {
        return topNode == nullptr;
    }

    void push(int seat, string name)
    {
        StackNode* newNode = new StackNode(seat, name);
        newNode->next = topNode;
        topNode = newNode;
    }

    pair<int, string> top()
    {
        if (isEmpty())
            return { -1, "" };
        return { topNode->seat, topNode->name };
    }

    void pop()
    {
        if (isEmpty())
            return;
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
};

class QueueNode
{
public:
    int seat;
    string name;
    QueueNode* next;

    QueueNode(int s, string n)
    {
        seat = s;
        name = n;
        next = nullptr;
    }
};

class LinkedListQueue
{
private:
    QueueNode* frontNode;
    QueueNode* backNode;

public:
    LinkedListQueue()
    {
        frontNode = backNode = nullptr;
    }

    bool isEmpty()
    {
        return frontNode == nullptr;
    }

    void push(int seat, string name)
    {
        QueueNode* newNode = new QueueNode(seat, name);

        if (isEmpty())
        {
            frontNode = backNode = newNode;
        }
        else
        {
            backNode->next = newNode;
            backNode = newNode;
        }
    }

    pair<int, string> front()
    {
        if (isEmpty())
            return { -1, "" };
        return { frontNode->seat, frontNode->name };
    }

    void pop()
    {
        if (isEmpty())
            return;
        QueueNode* temp = frontNode;
        frontNode = frontNode->next;

        if (!frontNode)
            backNode = nullptr;

        delete temp;
    }

    LinkedListQueue copyQueue()
    {
        LinkedListQueue q;
        QueueNode* temp = frontNode;

        while (temp)
        {
            q.push(temp->seat, temp->name);
            temp = temp->next;
        }

        return q;
    }
};

SeatNode* availableUpper = nullptr;
SeatNode* availableLower = nullptr;
SeatNode* bookedSeats = nullptr;

stack<pair<int, string>> paymentStackSTL;
stack<pair<int, string>> cancellationStackSTL;
queue<pair<int, string>> waitingQueueSTL;

LinkedListStack paymentStackLL;
LinkedListStack cancellationStackLL;
LinkedListQueue waitingQueueLL;

class BSTNode
{
public:
    int seatNumber;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int num)
    {
        seatNumber = num;
        left = nullptr;
        right = nullptr;
    }
};

BSTNode* seatBST = nullptr;

class AVLNode
{
public:
    int seatNumber;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int num)
    {
        seatNumber = num;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

AVLNode* seatAVL = nullptr;

vector<int> maxHeap;

string getCurrentTime()
{
    time_t now = time(0);
    char* dt = ctime(&now);
    string s(dt);
    s.pop_back();
    return s;
}

void addAvailableSeat(SeatNode*& head, int seat)
{
    SeatNode* newNode = new SeatNode(seat);

    if (!head)
    {
        head = newNode;
        return;
    }

    SeatNode* temp = head;

    while (temp->next)
        temp = temp->next;

    temp->next = newNode;
}

void removeAvailableSeat(SeatNode*& head, int seat)
{
    SeatNode* temp = head;
    SeatNode* prev = nullptr;

    while (temp)
    {
        if (temp->seatNumber == seat)
        {
            if (prev)
                prev->next = temp->next;
            else
                head = temp->next;

            delete temp;
            return;
        }

        prev = temp;
        temp = temp->next;
    }
}

void addBookedSeat(SeatNode*& head, int seat, string name, string payment,
                   string time, string category, int price)
{
    SeatNode* newNode = new SeatNode(seat, name, payment, time, category, price);

    if (!head)
    {
        head = newNode;
        return;
    }

    SeatNode* temp = head;

    while (temp->next)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

BSTNode* insertBST(BSTNode* root, int seat)
{
    if (!root)
        return new BSTNode(seat);

    if (seat < root->seatNumber)
        root->left = insertBST(root->left, seat);
    else
        root->right = insertBST(root->right, seat);

    return root;
}

int height(AVLNode* node)
{
    return node ? node->height : 0;
}

int getBalance(AVLNode* node)
{
    return node ? height(node->left) - height(node->right) : 0;
}

AVLNode* rightRotate(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

AVLNode* leftRotate(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

AVLNode* insertAVL(AVLNode* node, int seat)
{
    if (!node)
        return new AVLNode(seat);

    if (seat < node->seatNumber)
        node->left = insertAVL(node->left, seat);
    else
        node->right = insertAVL(node->right, seat);

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && seat < node->left->seatNumber)
        return rightRotate(node);

    if (balance < -1 && seat > node->right->seatNumber)
        return leftRotate(node);

    if (balance > 1 && seat > node->left->seatNumber)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && seat < node->right->seatNumber)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void heapify(int i)
{
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < maxHeap.size() && maxHeap[l] > maxHeap[largest])
        largest = l;

    if (r < maxHeap.size() && maxHeap[r] > maxHeap[largest])
        largest = r;

    if (largest != i)
    {
        swap(maxHeap[i], maxHeap[largest]);
        heapify(largest);
    }
}

void buildHeap()
{
    for (int i = (int)maxHeap.size() / 2 - 1; i >= 0; i--)
        heapify(i);
}

bool isSeatBooked(int seat)
{
    SeatNode* temp = bookedSeats;

    while (temp)
    {
        if (temp->seatNumber == seat)
            return true;

        temp = temp->next;
    }

    return false;
}

bool isSeatAvailableInCategory(SeatNode* head, int seat)
{
    SeatNode* temp = head;
    while (temp)
    {
        if (temp->seatNumber == seat)
            return true;
        temp = temp->next;
    }
    return false;
}

int readInt()
{
    int x;
    while (true)
    {
        if (cin >> x)
            return x;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number: ";
    }
}

void bookSeat(int autoSeat = -1, string autoName = "")
{
    int category;
    int seat;
    int price;
    string name;
    string payment;

    if (autoSeat != -1 && !autoName.empty())
    {
        seat = autoSeat;
        name = autoName;
        category = (seat <= 10) ? 1 : 2;
        price = (category == 1) ? 5000 : 2000;
        payment = "Paid"; 

        cout << "Automatically assigning seat " << seat << " to waiting passenger " << name << endl;
    }
    else
    {
        cout << "Enter your name: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, name);

        if (!name.empty())
        {
            name[0] = toupper(name[0]);
            for (int i = 1; i < (int)name.size(); i++)
                name[i] = tolower(name[i]);
        }

        cout << "Select Category (1. Upper Class  2. Lower Class): ";
        category = readInt();

        while (category != 1 && category != 2)
        {
            cout << "Invalid category. Please enter 1 for Upper Class or 2 for Lower Class: ";
            category = readInt();
        }

        SeatNode* available = (category == 1) ? availableUpper : availableLower;

        price = (category == 1) ? 5000 : 2000;

        if (!available)
        {
            cout << "No seats in this category. Added to waiting queue.\n";
            cout << "Enter preferred seat number: ";
            seat = readInt();

            waitingQueueSTL.push({ seat, name });
            waitingQueueLL.push(seat, name);
            return;
        }

        cout << "Available seats: ";
        SeatNode* temp = available;

        while (temp)
        {
            cout << temp->seatNumber << " ";
            temp = temp->next;
        }
        cout << endl;

        while (true)
        {
            cout << "Enter seat number to book: ";
            seat = readInt();

            if (!isSeatAvailableInCategory(available, seat))
            {
                cout << "\n? This seat number does NOT exist in "
                     << ((category == 1) ? "UPPER CLASS." : "LOWER CLASS.") << endl;
                cout << "Please enter a VALID seat number.\n";
                continue;
            }

            if (isSeatBooked(seat))
            {
                cout << "Seat already booked. Added to waiting queue.\n";
                waitingQueueSTL.push({ seat, name });
                waitingQueueLL.push(seat, name);
                return;
            }

            break;
        }

        cout << "Choose payment option (1. Pay Now  2. Pay Later): ";
        int payChoice = readInt();
        while (payChoice != 1 && payChoice != 2)
        {
            cout << "Invalid choice. Choose 1 (Pay Now) or 2 (Pay Later): ";
            payChoice = readInt();
        }
        payment = (payChoice == 1) ? "Paid" : "Unpaid";
    }

    string time = getCurrentTime();
    string categoryName = (seat <= 10) ? "Upper" : "Lower";
    price = (seat <= 10) ? 5000 : 2000;

    cout << "Seat booked successfully! Ticket price: " << price << " Time: " << time << endl;

    if (payment == "Paid")
    {
        paymentStackSTL.push({ seat, name });
        paymentStackLL.push(seat, name);
    }

    addBookedSeat(bookedSeats, seat, name, payment, time, categoryName, price);

    if (seat <= 10)
        removeAvailableSeat(availableUpper, seat);
    else
        removeAvailableSeat(availableLower, seat);

    seatBST = insertBST(seatBST, seat);
    seatAVL = insertAVL(seatAVL, seat);

    if (seat <= 10)
    {
        maxHeap.push_back(seat);
        buildHeap();
    }
}

void cancelSeat()
{
    if (!bookedSeats)
    {
        cout << "No bookings to cancel.\n";
        return;
    }

    string name;
    cout << "Enter passenger name to cancel: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    if (!name.empty())
    {
        name[0] = toupper(name[0]);
        for (int i = 1; i < (int)name.size(); i++)
            name[i] = tolower(name[i]);
    }

    SeatNode* temp = bookedSeats;
    SeatNode* prev = nullptr;

    while (temp)
    {
        if (temp->passengerName == name)
        {
            int seat = temp->seatNumber;

            cout << "Cancelled seat " << seat << " of passenger " << name << endl;

            cancellationStackSTL.push({ seat, name });
            cancellationStackLL.push(seat, name);

            if (prev)
                prev->next = temp->next;
            else
                bookedSeats = temp->next;

            if (seat <= 10)
            {
                addAvailableSeat(availableUpper, seat);
                maxHeap.push_back(seat);
                buildHeap();
            }
            else
            {
                addAvailableSeat(availableLower, seat);
            }

            LinkedListQueue newQueue;
            bool assigned = false;

            while (!waitingQueueLL.isEmpty())
            {
                auto w = waitingQueueLL.front();
                waitingQueueLL.pop();

                if (!assigned && w.first == seat)
                {
                    bookSeat(w.first, w.second);
                    assigned = true;
                }
                else
                {
                    newQueue.push(w.first, w.second);
                }
            }

            waitingQueueLL = newQueue;

            SeatNode* del = temp;
            temp = bookedSeats;
            delete del;
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Passenger name not found.\n";
}

void displayAvailableSeats()
{
    cout << "Upper Class Available Seats:\n";

    SeatNode* t = availableUpper;
    int count = 0;

    while (t)
    {
        cout << left << setw(5) << t->seatNumber;
        count++;
        if (count % 10 == 0)
            cout << endl;
        t = t->next;
    }
    if (count % 10 != 0) cout << endl;

    cout << "\nLower Class Available Seats:\n";

    t = availableLower;
    count = 0;

    while (t)
    {
        cout << left << setw(5) << t->seatNumber;
        count++;
        if (count % 10 == 0)
            cout << endl;
        t = t->next;
    }
    if (count % 10 != 0) cout << endl;
}

void displayBookedSeats()
{
    cout << "========================================================================================\n";
    cout << left << setw(10) << "Seat No"
         << left << setw(20) << "Passenger Name"
         << left << setw(10) << "Category"
         << left << setw(10) << "Payment"
         << left << setw(8)  << "Amount"
         << left << setw(25) << "Date & Time" << endl;
    cout << "========================================================================================\n";

    if (!bookedSeats)
    {
        cout << "No booked seats.\n";
        return;
    }

    SeatNode* t = bookedSeats;

    while (t)
    {
        cout << left << setw(10) << t->seatNumber
             << left << setw(20) << t->passengerName
             << left << setw(10) << t->category
             << left << setw(10) << t->paymentStatus
             << left << setw(8)  << t->pricePaid
             << left << setw(25) << t->bookingTime << endl;

        t = t->next;
    }
}

void displayWaitingQueue()
{
    cout << "Waiting Queue (STL) - Seat | Name\n";
    cout << "-----------------------------\n";

    queue<pair<int, string>> tempSTL = waitingQueueSTL;

    if (tempSTL.empty())
    {
        cout << "None\n";
    }
    else
    {
        while (!tempSTL.empty())
        {
            auto p = tempSTL.front();
            tempSTL.pop();
            cout << left << setw(10) << p.first << setw(20) << p.second << endl;
        }
    }

    cout << "\nWaiting Queue (Linked List) - Seat | Name\n";
    cout << "-----------------------------\n";

    LinkedListQueue tempLL = waitingQueueLL.copyQueue();

    if (tempLL.isEmpty())
    {
        cout << "None\n";
    }
    else
    {
        while (!tempLL.isEmpty())
        {
            auto p = tempLL.front();
            tempLL.pop();
            cout << left << setw(10) << p.first << setw(20) << p.second << endl;
        }
    }
}

void planeLeaving()
{
    cout << "Plane is leaving!\n";

    SeatNode* temp = bookedSeats;
    SeatNode* prev = nullptr;

    while (temp)
    {
        if (temp->paymentStatus == "Unpaid")
        {
            cout << "Passenger " << temp->passengerName << " not paid. Dropping seat " << temp->seatNumber << endl;

            if (temp->seatNumber <= 10)
            {
                addAvailableSeat(availableUpper, temp->seatNumber);
                maxHeap.push_back(temp->seatNumber);
                buildHeap();
            }
            else
            {
                addAvailableSeat(availableLower, temp->seatNumber);
            }

            SeatNode* del = temp;
            temp = temp->next;

            if (prev)
                prev->next = temp;
            else
                bookedSeats = temp;

            delete del;
            continue;
        }

        prev = temp;
        temp = temp->next;
    }

    maxHeap.clear();
    seatBST = nullptr;
    seatAVL = nullptr;

    while (!waitingQueueSTL.empty())
        waitingQueueSTL.pop();

    while (!waitingQueueLL.isEmpty())
        waitingQueueLL.pop();

    while (availableUpper)
    {
        SeatNode* t = availableUpper;
        availableUpper = availableUpper->next;
        delete t;
    }

    while (availableLower)
    {
        SeatNode* t = availableLower;
        availableLower = availableLower->next;
        delete t;
    }

    for (int i = 1; i <= 10; i++)
        addAvailableSeat(availableUpper, i);

    for (int i = 11; i <= 30; i++)
        addAvailableSeat(availableLower, i);

    cout << "Plane left. Menu reset for new customers.\n";
}

void showMenu()
{
    cout << "====================================\n";
    cout << "BHS Airline Ticket System\n";
    cout << "1. Book a Seat\n";
    cout << "2. Cancel a Seat\n";
    cout << "3. View Available Seats\n";
    cout << "4. View Booked Seats\n";
    cout << "5. View Waiting Queue\n";
    cout << "6. Plane Leaving / Reset\n";
    cout << "7. Exit\n";
    cout << "Enter choice: ";
}

int main()
{
    cout << "Welcome to BHS Airline Professional Ticket Booking System!\n";

    for (int i = 1; i <= 10; i++)
        addAvailableSeat(availableUpper, i);

    for (int i = 11; i <= 30; i++)
        addAvailableSeat(availableLower, i);

    int choice;

    while (true)
    {
        system("cls");
        showMenu();
        cin >> choice;

        switch (choice)
        {
            case 1:
                bookSeat();
                cout << "Press Enter to continue" << endl;
                getch();
                break;

            case 2:
                cancelSeat();
                cout << "Press Enter to continue" << endl;
                getch();
                break;

            case 3:
                displayAvailableSeats();
                cout << "Press Enter to continue" << endl;
                getch();
                break;

            case 4:
                displayBookedSeats();
                cout << "Press Enter to continue" << endl;
                getch();
                break;

            case 5:
                displayWaitingQueue();
                cout << "Press Enter to continue" << endl;
                getch();
                break;

            case 6:
                planeLeaving();
                cout << "Press Enter to continue" << endl;
                getch();
                break;

            case 7:
                cout << "Exiting system. Thank you!\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
                cout << "Press Enter to continue" << endl;
                getch();
        }

        cout << endl;
    }

    return 0;
}
