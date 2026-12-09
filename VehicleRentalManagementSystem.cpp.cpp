#include <filesystem>  // it is for handling folders,creating directories and accessing files in the system
#include <fstream>     // it is foo writing and reading files ( e.g .txt files )
#include <string>      // it is for storing multiple characters
#include <iostream>    // it is for taking input from users and to display output on screen ( e.g cin and cout )
#include<vector>       // it is like an array but its size can grow and shrink automatically
#include<limits>       // it is for clearing invalid user inputs and clear input buffer ( e.g cin.ignore() etc )

namespace fs = std::filesystem;   // std::filesystem is a long name to type repeatidly so we assign it to something shorter like fs or abc or something else to keeps things easy and simple
using namespace std;              // it is used so we can write cin or cout instead of std::cout or std::cin

#include"add customer.h"        // Different header files for different fearures of rental management system to keep code manageable and clean
#include"view customer.h"        
#include"search customer.h"
#include"update customer.h"
#include"delete customer.h"

#include"add vehicle.h"
#include"view vehicle.h"
#include"search vehicle.h"
#include"update vehicle status.h"
#include"remove vehicle.h"
#include"filter vehicle.h"

#include"rent vehicle.h"
#include"return vehicle.h"
#include"rental history.h"
#include"late return fine.h"

int main()
{
    Customer customer; // customer object of class Customer
    Vehicle* vehiclePtr = nullptr; 
    Membership membership;
    Rental rental;

    int VehicleRentalManagementSystemOption; // int variable to choose 4 options from vehicle rental management system
    int CustomerManagementOption; // int variable to choose options from customer management
    int VehicleManagementOption; // int variable to choose options from vehicle management
    int RentalManagementOption; // int variable to choose options from rental management
    int PaymentManagementOption; // int variable to choose options from payment management

    fs::create_directories("vehicle rental management system details/admin"); // it is being used to create folder to store admin information

    string ownerName; // string variable to store owner name
    string ownerPassword; // string to store owner password

    bool accountExists = false; // it is being used check that wether admin folder exists or not

    ifstream checkFile("vehicle rental management system details/admin/admin.txt"); // it is to being used to open admin .txt file for reading admin information
    if (checkFile.is_open())  // check if file is open or not
    {
        string temporarilyStoreAdminInformation; // it is being used to store one line content of admin information inisde .txt file

        if (getline(checkFile, temporarilyStoreAdminInformation)) // getline reads first line of .txt file and store it in string variable
        {
            accountExists = true;  // if the file is there on system it will become true otherwise it will remain false
        }

        checkFile.close(); // close the file
    }

    if (accountExists == false) // if it is false then the below message will be shown on console screen
    {
        cout << "==========================================\n"
             << "         ADMIN REGISTRATION               \n"
             << "==========================================\n";

        cout << endl << endl;
        cout << "Enter Owner Name: "; // asking for admin name 
        getline(cin, ownerName); // getting owner name with spaces 

        cout << "Create Password: "; // asking for admin password 
        cin >> ownerPassword; // taking onwer password without spaces

        ofstream adminFile("vehicle rental management system details/admin/admin.txt"); // it is being used to write admin information inside admin.txt file

        adminFile << ownerName << endl;  // writing admin name in file
        adminFile << ownerPassword << endl; // writing admin password in file

        adminFile.close(); // closing the file

        cout << "\nOwner account created successfully!\n";
    }

    while (true) // while (true) means keep asking until admin information inside the admin.txt file matches with entered information by admin
    {
        string enteredName; // string variable to get name for registration
        string enteredPassword; // string variable to get pasword for registration

        string savedName; // string variable to read admin name from .txt file
        string savedPassword; // string variable to read admin password from .txt file

        ifstream adminFile("vehicle rental management system details/admin/admin.txt"); // again to read admin information

        getline(adminFile, savedName); // read a line and save it into savedName
        getline(adminFile, savedPassword); // read next line and save it into svaedPassword

        adminFile.close(); // clsoing file

        cout << "==========================================\n"
             << "             ADMIN LOGIN                  \n"
             << "==========================================\n";

        cout << endl << endl;
        cout << "Owner Name: "; // asking admin name for login
        getline(cin, enteredName); // taking admin with spaces

        cout << "Password: "; // asking for admin password for login
        cin >> enteredPassword; // taking admin password without spaces
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignores a very large number of characters until enter key is reached

        if (enteredName == savedName && enteredPassword == savedPassword) { // condition to check is login name,password equal to .txt file content or not 

            cout << "\nLogin Successful!\n";
            break;
        }
        else{ // not matches show below message

            cout << "\nInvalid Owner Name or Password!\n";
        }
    }

    while (1){ // condition to run infinite loop until break executes

        cout << endl << endl;

        cout << "========================================================\n"
            << "        VEHICLE RENTAL MANAGEMENT SYSTEM                \n"
            << "========================================================\n"
            << "                                                        \n"
            << "1. Customer Management                                  \n"
            << "2. Vehicle Management                                   \n"
            << "3. Rental Management                                    \n"
            << "4. Exit                                                 \n"
            << "                                                        \n"
            << "Select an option:                                      \n";
        cin >> VehicleRentalManagementSystemOption; // asking for options

        if (VehicleRentalManagementSystemOption == 1){ 

            while (1){

                cout << endl << endl;
                cout << "================ CUSTOMER MANAGEMENT ================\n"
                     << "                                                     \n"
                     << "1. Add Customer                                      \n"
                     << "2. View Customers                                    \n"
                     << "3. Search Customer                                   \n"
                     << "4. Update Customer                                   \n"
                     << "5. Delete Customer                                   \n"
                     << "6. Membership for Existing Customers                 \n"
                     << "7. Back to Main Menu                                 \n"
                     << "                                                     \n"
                     << "Select an option:                                    \n";
                cin >> CustomerManagementOption; // asking to select any option from customer management

                if (CustomerManagementOption == 1){

                    customer.addCustomer(); // call member function of class Customer using its object customer

                    customer.displayCustomer();
                }

                else if (CustomerManagementOption == 2){

                    customer.viewCustomer();
                }

                else if (CustomerManagementOption == 3){

                    customer.searchCustomer();
                }

                else if (CustomerManagementOption == 4){

                    customer.updateCustomer();
                }

                else if (CustomerManagementOption == 5){

                    customer.deleteCustomer();
                }

                else if (CustomerManagementOption == 6){

                    customer.updateExistingCustomerMembership();
                }

                else if (CustomerManagementOption == 7){

                    break;
                }

                else{

                    cout << "Invalid option!" << endl;
                }
            }
        }

        else if (VehicleRentalManagementSystemOption == 2){

            while (1){

                cout << endl << endl;
                cout << "============== VEHICLE MANAGEMENT ==============\n"
                    << "                                                \n"
                    << "1. Add Vehicle                                  \n"
                    << "2. View Vehicles                                \n"
                    << "3. Search Vehicle                               \n"
                    << "4. Update Vehicle Status                        \n"
                    << "5. Remove Vehicle                               \n"
                    << "6. Filter Vehicles                              \n"
                    << "7. Back to Main Menu                            \n"
                    << "                                                \n"
                    << "Select an option:                               \n";
                cin >> VehicleManagementOption;

                if (VehicleManagementOption == 1){

                    cout << endl << endl;

                    vehiclePtr = createVehicle();

                    if (vehiclePtr != nullptr){

                        vehiclePtr->addVehicle();
                        vehiclePtr->displayVehicle();
                        vehiclePtr->displaySpecificDetails();
                        delete vehiclePtr;
                        vehiclePtr = nullptr;
                    }
                }

                else if (VehicleManagementOption == 2){

                    vehiclePtr->viewVehicles();
                }

                else if (VehicleManagementOption == 3){

                    vehiclePtr->searchVehicle();
                }

                else if (VehicleManagementOption == 4){

                    vehiclePtr->updateVehicleStatus();
                }

                else if (VehicleManagementOption == 5){

                    vehiclePtr->removeVehicle();
                }

                else if (VehicleManagementOption == 6){

                    vehiclePtr->filterVehicles();
                }

                else if (VehicleManagementOption == 7){

                    break;
                }

                else{

                    cout << "Invalid option!" << endl;
                }

            }
        }

        else if (VehicleRentalManagementSystemOption == 3){
            
            while (1){
                cout << endl << endl;
                cout << "============== = RENTAL MANAGEMENT ============== =\n"
                    << "                                                   \n"
                    << "1. Rent Vehicle                                    \n"
                    << "2. Return Vehicle                                  \n"
                    << "3. Rental History                                  \n"
                    << "4. Late Return Fine                                \n"
                    << "5. Extend Rental                                   \n"
                    << "6. Back to Main Menu                               \n"
                    << "                                                   \n"
                    << "Select an option:                                  \n";
                cin >> RentalManagementOption; 

                if (RentalManagementOption == 1){
                    rental.rentVehicle();
                }

                else if (RentalManagementOption == 2){
                    rental.returnVehicle();
                }

                else if (RentalManagementOption == 3){
                    rental.rentalHistory();
                }

                else if (RentalManagementOption == 4){
                    rental.lateReturnFine();
                }

                else if (RentalManagementOption == 5){

                    // Late return fine function will be added her
                }

                else if (RentalManagementOption == 6){

                    break;
                }

                else{

                    cout << "Invalid option!" << endl;
                }

            }
}
        else if (VehicleRentalManagementSystemOption == 4)
        {

            cout << "Exiting system..." << endl;

            break;

            }



        else
        {

            cout << "Invalid option!" << endl;

            }


}



return 0;

}
