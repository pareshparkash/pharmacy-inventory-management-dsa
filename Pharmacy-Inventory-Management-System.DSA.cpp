#include <iostream>
using namespace std;

const int MAX = 100;

struct Medicine {
    int id;
    string name;
    float price;
    int qty;
    string expiry;
};

Medicine med[MAX];
int n = 0;

struct Stack {
    Medicine data[MAX];
    int top;

    Stack() {
        top = -1;
    }

    void push(Medicine m) {
        if(top < MAX-1)
            data[++top] = m;
    }

    Medicine pop() {
        return data[top--];
    }

    bool empty() {
        return top == -1;
    }
} undoStack;

struct Queue {
    int front, rear;
    int items[MAX];

    Queue() {
        front = -1;
        rear = -1;
    }

    void enqueue(int x) {
        if(rear == MAX-1) return;
        if(front == -1) front = 0;
        items[++rear] = x;
    }

    int dequeue() {
        return items[front++];
    }

    bool empty() {
        return front == -1 || front > rear;
    }
} billQueue;

struct Supplier {
    int id;
    string name;
    Supplier* next;
};

Supplier* head = NULL;

void addSupplier() {
    Supplier* s = new Supplier;
    cout << "Supplier ID: ";
    cin >> s->id;
    cout << "Supplier Name: ";
    cin >> s->name;
    s->next = NULL;

    if(head == NULL)
        head = s;
    else {
        Supplier* temp = head;
        while(temp->next != NULL)
            temp = temp->next;
        temp->next = s;
    }

    cout << "Supplier Added\n";
}

void showSupplier() {
    Supplier* temp = head;
    while(temp != NULL) {
        cout << temp->id << " " << temp->name << endl;
        temp = temp->next;
    }
}

void addMedicine() {
    Medicine m;
    cout << "ID: ";
    cin >> m.id;
    cout << "Name: ";
    cin >> m.name;
    cout << "Price: ";
    cin >> m.price;
    cout << "Qty: ";
    cin >> m.qty;
    cout << "Expiry: ";
    cin >> m.expiry;

    med[n++] = m;
    cout << "Added\n";
}

void showMedicine() {
    for(int i=0;i<n;i++) {
        cout << med[i].id << " "
             << med[i].name << " "
             << med[i].price << " "
             << med[i].qty << " "
             << med[i].expiry << endl;
    }
}

void linearSearch() {
    string name;
    cout << "Enter name: ";
    cin >> name;

    for(int i=0;i<n;i++) {
        if(med[i].name == name) {
            cout << "Found: " << med[i].id << endl;
            return;
        }
    }
    cout << "Not found\n";
}

void sortByID() {
    for(int i=0;i<n;i++)
        for(int j=0;j<n-1;j++)
            if(med[j].id > med[j+1].id)
                swap(med[j], med[j+1]);
}

void binarySearch() {
    sortByID();
    int id;
    cout << "Enter ID: ";
    cin >> id;

    int l=0, r=n-1;

    while(l<=r) {
        int mid = (l+r)/2;

        if(med[mid].id == id) {
            cout << "Found: " << med[mid].name << endl;
            return;
        }
        else if(med[mid].id < id)
            l = mid+1;
        else
            r = mid-1;
    }

    cout << "Not found\n";
}

void sortByName() {
    for(int i=0;i<n;i++)
        for(int j=0;j<n-1;j++)
            if(med[j].name > med[j+1].name)
                swap(med[j], med[j+1]);
}

void updateMedicine() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for(int i=0;i<n;i++) {
        if(med[i].id == id) {
            undoStack.push(med[i]);

            cout << "New Price: ";
            cin >> med[i].price;

            cout << "New Qty: ";
            cin >> med[i].qty;

            cout << "Updated\n";
            return;
        }
    }
}

void undo() {
    if(undoStack.empty()) {
        cout << "Nothing to undo\n";
        return;
    }

    Medicine m = undoStack.pop();

    for(int i=0;i<n;i++) {
        if(med[i].id == m.id) {
            med[i] = m;
            cout << "Undo done\n";
            return;
        }
    }
}

void addBill(int id) {
    billQueue.enqueue(id);
}

void processBill() {
    if(billQueue.empty()) {
        cout << "No bills\n";
        return;
    }

    int id = billQueue.dequeue();

    for(int i=0;i<n;i++) {
        if(med[i].id == id) {
            if(med[i].qty > 0)
                med[i].qty--;

            cout << "Billed: " << med[i].name << endl;
            return;
        }
    }
}

struct Node {
    Medicine m;
    Node* left;
    Node* right;
};

Node* root = NULL;

Node* insert(Node* r, Medicine m) {
    if(r == NULL) {
        Node* t = new Node;
        t->m = m;
        t->left = t->right = NULL;
        return t;
    }

    if(m.id < r->m.id)
        r->left = insert(r->left, m);
    else
        r->right = insert(r->right, m);

    return r;
}

void buildTree() {
    root = NULL;

    for(int i=0;i<n;i++)
        root = insert(root, med[i]);

    cout << "Tree Built\n";
}

void inorder(Node* r) {
    if(r == NULL) return;

    inorder(r->left);
    cout << r->m.id << " " << r->m.name << endl;
    inorder(r->right);
}

int main() {
    int ch;

    do {
        cout << "\n--- PHARMACY SYSTEM ---\n";
        cout << "1 Add Medicine\n";
        cout << "2 Show Medicine\n";
        cout << "3 Search Name\n";
        cout << "4 Binary Search ID\n";
        cout << "5 Sort Name\n";
        cout << "6 Update\n";
        cout << "7 Undo\n";
        cout << "8 Add Supplier\n";
        cout << "9 Show Supplier\n";
        cout << "10 Process Bill\n";
        cout << "11 Build Tree\n";
        cout << "12 Show Tree\n";
        cout << "0 Exit\n";
        cout << "Enter: ";
        cin >> ch;

        switch(ch) {
            case 1: addMedicine(); break;
            case 2: showMedicine(); break;
            case 3: linearSearch(); break;
            case 4: binarySearch(); break;
            case 5: sortByName(); break;
            case 6: updateMedicine(); break;
            case 7: undo(); break;
            case 8: addSupplier(); break;
            case 9: showSupplier(); break;
            case 10: {
                int id;
                cout << "Enter bill ID: ";
                cin >> id;
                addBill(id);
                processBill();
                break;
            }
            case 11: buildTree(); break;
            case 12: inorder(root); break;
        }

    } while(ch != 0);

    return 0;
}
