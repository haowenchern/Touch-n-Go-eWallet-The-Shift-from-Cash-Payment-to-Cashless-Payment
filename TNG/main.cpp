#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

int main() {

    double balance = 30.00; 
    int choice;
    double amount = 0.00;
    double cashback = 0.00;
    double timeSaved = 0.00; 

    string history = "";
    int transactionCount = 0; 

    do {
       
        system("cls"); 

        cout << "==================================================" << endl;
        cout << "       Welcome to Touch 'n Go eWallet App         " << endl;
        cout << "   Theme: Shift from Cash to Cashless Payment     " << endl;
        cout << "==================================================" << endl;
        
        cout << "Balance: RM " << fixed << setprecision(2) << balance << endl;
        
        cout << "--------------------------------------------------" << endl;
        cout << "Please select a cashless transaction:" << endl;
        cout << "1. Reload eWallet Balance" << endl;
        cout << "2. Pay Toll / Transit Fare (RFID / PayDirect)" << endl;
        cout << "3. Transfer Money (DuitNow)" << endl;
        cout << "4. View Transaction History "<< endl; 
        cout << "5. Exit" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "Enter your choice (1-5): ";
        
        if (!(cin >> choice)) {
            cout << "\n\n Error: Invalid input type! Please enter a number (1-5)." << endl;
            cin.clear();            
            cin.ignore(10000, '\n'); 
            cout << "\nPress Enter to continue...";
            cin.get();
            continue;               
        }

        switch (choice) {
            case 1:  
                system("cls");
                cout << "==================================================" << endl;
                cout << "            --- [1] RELOAD EWALLET ---            " << endl;
                cout << "==================================================" << endl;
                while (true) {
                    cout << "Enter reload amount (RM): ";
                    if (cin >> amount && amount > 0) {
                        break; 
                    }
					cout<< endl; 
                    cout << "Invalid Input!! Amount must be greater than RM 0. Please try again." << endl;
                    cout<< endl; 
					cin.clear();
                    cin.ignore(10000, '\n'); 
                }
                
                balance += amount;
                timeSaved = 5.0; 

                transactionCount++;
                history += "[" + to_string(transactionCount) + "] Reloaded: +RM " + to_string(amount).substr(0, to_string(amount).find(".")+3) + "\n"; 

                cout << "\n--------------------------------------------------" << endl;
                cout << ">>> TRANSACTION SUCCESSFUL <<<" << endl;
                cout << "Successfully reloaded: RM " << amount << endl;
                cout << "Cashless Benefit: You saved " << timeSaved << " minutes by not queuing at an ATM/Counter!" << endl;
                cout << "--------------------------------------------------" << endl;
                
                cout << "\nPress Enter to return to main menu...";
                cin.ignore(10000, '\n');
                cin.get();
                break;

            case 2: 
                system("cls"); 
                cout << "==================================================" << endl;
                cout << "         --- [2] PAY TOLL / TRANSIT FARE ---      " << endl;
                cout << "==================================================" << endl;
                
                bool tollWantsToReturn;
                tollWantsToReturn = false; 

                while (true) {
                    cout << "Current Balance: RM " << fixed << setprecision(2) << balance << endl;
                    cout << "Enter toll/fare amount (RM): ";
                    
                    if (cin >> amount) {
                        if (amount > 0) {
                            if (amount <= balance) {
                                break;
                            } else {
                              
                                cout << "\nTransaction Failed : Insufficient balance! Your current balance is RM " << balance << endl;
                                cout << "Try to reload your balances !!" << endl;
                                
                                char retry;
                                while (true) {
                                    cout << "Would you like to try a different amount? (Y/N): ";
                                    cin >> retry;
                                    if (retry == 'Y' || retry == 'y' || retry == 'N' || retry == 'n') {
                                        break;
                                    }
                                    cout << " Invalid Input : Please enter 'Y' for Yes or 'N' for No." << endl;
                                }

                                if (retry == 'N' || retry == 'n') {
                                    tollWantsToReturn = true;
                                    break; 
                                }
                                cout << endl; 
                            }
                        } else {
                            cout << "Invalid Input : Amount must be greater than RM 0.\n" << endl;
                        }
                    } else {
                        cout << "Invalid Input : Please enter a valid number.\n" << endl;
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                }

                if (tollWantsToReturn) {
                    break; 
                }

                if (amount >= 10.0) {
                    cashback = amount * 0.05;
                } else {
                    cashback = 0.00; 
                }
                
                balance = balance - amount + cashback;
                timeSaved = 3.5; 

                transactionCount++;
                history += "[" + to_string(transactionCount) + "] Toll Paid: -RM " + to_string(amount).substr(0, to_string(amount).find(".")+3); 
                if (cashback > 0) {
                    history += " (Earned Cashback: +RM " + to_string(cashback).substr(0, to_string(cashback).find(".")+3) + ")"; 
                }
                history += "\n";

                cout << "\n--------------------------------------------------" << endl;
                cout << ">>> TRANSACTION SUCCESSFUL <<<" << endl;
                cout << "Fare Paid: RM " << amount << endl;
                if (cashback > 0) {
                    cout << "Cashless Campaign Reward: 5% Cashback Received! (+RM " << cashback << ")" << endl;
                }
                cout << "Cashless Benefit: RFID/PayDirect saved you " << timeSaved << " minutes at the toll booth!" << endl;
                cout << "--------------------------------------------------" << endl;
                
                cout << "\nPress Enter to return to main menu...";
                cin.ignore(10000, '\n');
                cin.get(); 
                break;

            case 3: 
                { 
                    system("cls"); 
                    cout << "==================================================" << endl;
                    cout << "         --- [3] TRANSFER VIA DUITNOW ---         " << endl;
                    cout << "==================================================" << endl;
                    
                    string phone;
                    cout << "Enter recipient's phone number / DuitNow ID: ";
                    cin >> phone;
                    
                    bool transferWantsToReturn;
                    transferWantsToReturn = false; 

                    while (true) {
                        cout << "Current Balance: RM " << fixed << setprecision(2) << balance << endl;
                        cout << "Enter transfer amount (RM): ";
                        
                        if (cin >> amount) {
                            if (amount > 0) {
                                if (amount <= balance) {
                                    break;
                                } else {
                                    
                                    cout << "\n Transaction Failed : Insufficient balance! Your current balance is RM " << balance << endl;
                                    
                                    char retry;
                                    while (true) {
                                        cout << "Would you like to try a different amount? (Y/N): ";
                                        cin >> retry;
                                        if (retry == 'Y' || retry == 'y' || retry == 'N' || retry == 'n') {
                                            break;
                                        }
                                        cout << "Invalid Input : Please enter 'Y' for Yes or 'N' for No." << endl;
                                    }

                                    if (retry == 'N' || retry == 'n') {
                                        transferWantsToReturn = true;
                                        break; 
                                    }
                                    cout << endl; 
                                }
                            } else {
                                cout << " Invalid Input : Amount must be greater than RM 0.\n" << endl;
                            }
                        } else {
                            cout << " Invalid Input : Please enter a valid number.\n" << endl;
                            cin.clear();
                            cin.ignore(10000, '\n');
                        }
                    }     

                    if (transferWantsToReturn) {
                        break; 
                    }  

                    balance -= amount;
                    timeSaved = 10.0; 

                    transactionCount++;
                    history += "[" + to_string(transactionCount) + "] DuitNow Transfer to (" + phone + "): -RM " + to_string(amount).substr(0, to_string(amount).find(".")+3) + "\n"; 

                    cout << "\n--------------------------------------------------" << endl; 
                    cout << ">>> TRANSACTION SUCCESSFUL <<<" << endl; 
                    cout << "Successfully transferred RM " << amount << " via DuitNow to " << phone << "." << endl;
                    cout << "Cashless Benefit: Instant transfer completed! Saved " << timeSaved << " minutes of physical transit." << endl;
                    cout << "--------------------------------------------------" << endl;
                          
                    cout << "\nPress Enter to return to main menu...";
                    cin.ignore(10000, '\n');
                    cin.get();
                }     
                break;

            case 4:  
                system("cls");
                cout << "------------------ TRANSACTION HISTORY ------------------" << endl;
                if (transactionCount == 0) {
                    cout << "   No transactions made yet !!  " << endl;
                } else {
                    cout << history;  
                }
                cout << "---------------------------------------------------------" << endl;
                                
                cout << "\nPress Enter to return to main menu...";
                cin.ignore(10000, '\n');
                cin.get(); 
                break;
  
            case 5: 
                system("cls"); 
                cout << "\n=================================================="<< endl;
                cout << "     Thank you for choosing                         "<< endl;
                cout << " Touch 'n Go eWallet! Goodbye!                      "<< endl;
                cout << "===================================================="<< endl;
                break;

            default:
                cout << "\n\n Invalid Choice : Please enter a number between 1 and 5." << endl;
                cout << "\nPress Enter to return to main menu...";
                cin.ignore(10000, '\n');
                cin.get();
                break;
        } 
        
    } while (choice != 5); 
   
    return 0;
}
