#include <iostream>
using namespace std;

// Function to handle item purchasing
void buyItem(string codes[], string items[], double prices[], int stock[], int size){
    double totalCost=0;  // Total cost of selected items
    int chosen[10]; // Indices of selected items
    int count = 0; // Number of items selected
    int selectedStock[10]={0}; // Track selected item quantities

      cout<<"Products available: "<<endl;
      // Display drinks
      cout<<"Drinks: "<<endl;
      for(int i=0;i<size;i++){
        if(codes[i][0]=='A'){ // Drinks have codes starting with 'A'
            cout<<codes[i]<<": "<<items[i]<<" - £"<<prices[i]<<" ("<<stock[i]<<" in stock)"<<endl;
        }
      }
      cout<<endl;
      // Display snacks
      cout<<"Snacks: "<<endl;
      for(int i=0;i<size;i++){
        if(codes[i][0]=='B'){ // Snacks have codes starting with 'B'
            cout<<codes[i]<<": "<<items[i]<<" - £"<<prices[i]<<" ("<<stock[i]<<" in stock)"<<endl;
        }
      }
      cout<<endl;

    // Item selection loop
    while(true){
    string code;
    cout<<"Enter item code to add: ";
    cin>>code;

    // Find index of item code
    int idx = -1;
    for (int i = 0; i < size; i++) {
        if (codes[i] == code) idx = i;
    }

    // Validate item code
    if (idx == -1) {
        cout << "Invalid code."<<endl;
        cout<<endl;
        continue;
    }

    // Check if enough stock is available
    if (selectedStock[idx]>= stock[idx]) {
        cout << "Not enough stock for " << items[idx] << "."<< endl;
        cout<<endl;
        continue;
    }

    // Add item to cart
    chosen[count++] = idx;
    selectedStock[idx]++;
    totalCost += prices[idx];
    cout<< items[idx]<<" added to your cart. Total cost: £"<<totalCost<<endl;
    cout<<endl;

    string more;
        cout << "Do you want to add another item? (yes/no): "; // Ask user if they want to continue shopping
        cin >> more;
        if (more == "no" || more == "NO") break;
    }

    // No items selected → exit
    if(count == 0){
        cout<<"No items selected."<<endl;
        cout<<endl;
        return;
    }

    // Show total cost and request payment
    cout<<"Total cost: £"<<totalCost<<endl;
    double money;
    cout<<"Insert money:";
    cin>>money;
    cout<<endl;

    // Verify sufficient payment
    double paid = money;
    if(paid < totalCost) {
        cout<<"Not enough money inserted. Transaction cancelled."<<endl;
        cout<<endl;
        return;
    }

    // Dispense purchased items (reduce stock)
    for(int i=0;i<count;i++){
        stock[chosen[i]]--; // Deduct one item from stock
        cout<<"Vending: "<<items[chosen[i]]<<"."<<endl;
    }
    
    // Return change if applicable
    double change = paid - totalCost;
    if(change > 0){
        cout<<"Returning change: £"<<change<<endl;
        cout<<endl;
    }
}


int main(){
    // Item setup (codes, names, prices, and stock)
    string codes[] = {"A1","A2","A3","B1","B2","B3"}; 
    string names[] = {"Coke","Water","Red Bull","Crisps","Snickers","Cashews"};
    double prices[] = {1.5,1.0,2.0,1.0,1.2,2.0};
    int stock[] = {5,5,5,5,5,5};

    cout<<"Welcome to Stefans Vending Machine!"<<endl; // Welcome message
    cout<<endl;
    cout<<"What would you like today?"<<endl;
    cout<<endl;

    while(true){ // Main menu loop
        cout << "Main menu: "<<endl;
        cout << "1. Buy items"<<endl;
        cout << "2. Exit"<<endl;
        cout << "Select: "<<endl;
        cout<<endl;
        int choice;
        cin >> choice;

        if (choice == 2) break; // Exit program
    
        if (choice == 1) {
            buyItem(codes,names,prices,stock,6); // Call buy function
        } else {
            cout << "Invalid category.\n";
            cout<<endl;
        }

    }

    cout<<"Thank you for using Stefans Vending Machine!"<<endl; // Exit message
    return 0;
}
