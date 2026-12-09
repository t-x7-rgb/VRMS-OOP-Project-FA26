class Rental{
private:
    int rentalID;
    int customerID;
    int vehicleID;
    int rentalDays;
    double totalAmount;
    double discountAmount;
    double finalAmount;
    string customerMembership;
    string rentalStatus;
public:
    void returnVehicle();
    void updateVehicleAvailable(string vehicleFile);
    void lateReturnFine();
    void saveReturn(int customerID, int vehicleID, int returnID);
    Rental(){
        rentalID = 0;
        customerID = 0;
        vehicleID = 0;

        rentalDays = 0;

        totalAmount = 0;
        discountAmount = 0;
        finalAmount = 0;

        customerMembership = "";
        rentalStatus = "Active";
    }
    void rentalHistory();

    void rentVehicle()
    {
        static int id = 1;

        rentalID = id++;


        cout << "\nEnter Customer ID: ";
        cin >> customerID;
        customerMembership = "";

        string customerFile =
            "vehicle rental management system details\\customer management\\add customer\\Customer file No "
            + to_string(customerID) + ".txt";


        ifstream cFile(customerFile);


        if (!cFile)
        {
            cout << "Customer not found!" << endl;
            return;
        }


        string line;


        cout << "\n========== Customer Information ==========\n";


        while (getline(cFile, line))
        {
            cout << line << endl;


            if (line.find("Membership") != string::npos)
            {
                customerMembership =
                    line.substr(line.find(":") + 2);
            }
        }


        cFile.close();



        int choice;


        cout << "\nSelect Vehicle Type:\n";
        cout << "1. Car\n";
        cout << "2. Bike\n";
        cout << "3. Bus\n";
        cout << "4. Van/Coaster\n";

        cout << "Enter choice: ";
        cin >> choice;



        string folderName;


        switch (choice)
        {
        case 1:
            folderName = "add car";
            break;

        case 2:
            folderName = "add bike";
            break;

        case 3:
            folderName = "add bus";
            break;

        case 4:
            folderName = "add van or coaster";
            break;

        default:
            cout << "Invalid choice!" << endl;
            return;
        }



        string vehicleFile;


        selectVehicle(folderName, vehicleFile);



        if (vehicleFile.empty())
        {
            cout << "Vehicle selection failed!" << endl;
            return;
        }



        ifstream vFile(vehicleFile);


        cout << "\n========== Vehicle Information ==========\n";


        double rentPerDay = 0;



        while (getline(vFile, line))
        {
            cout << line << endl;


            if (line.find("Rent Per Day") != string::npos)
            {
                rentPerDay =
                    stod(line.substr(line.find(":") + 2));
            }
        }


        vFile.close();



        cout << "\nEnter Rental Days: ";
        cin >> rentalDays;



        totalAmount =
            rentPerDay * rentalDays;



        if (customerMembership == "Bronze")
        {
            discountAmount = totalAmount * 0.05;
        }

        else if (customerMembership == "Silver")
        {
            discountAmount = totalAmount * 0.10;
        }

        else if (customerMembership == "Gold")
        {
            discountAmount = totalAmount * 0.15;
        }

        else if (customerMembership == "Diamond")
        {
            discountAmount = totalAmount * 0.25;
        }

        else
        {
            discountAmount = 0;
        }



        finalAmount =
            totalAmount - discountAmount;



        updateVehicleStatus(vehicleFile);


        saveRental();



        cout << "\nRental Completed Successfully!";
        cout << "\nFinal Amount: " << finalAmount << endl;

    }
    void selectVehicle(string folderName, string& vehicleFile)
    {
        string path =
            "vehicle rental management system details\\vehicle management\\add vehicle\\"
            + folderName;


        vector<string> files;


        if (!fs::exists(path))
        {
            cout << "Vehicle category not found!" << endl;
            vehicleFile = "";
            return;
        }



        for (const auto& entry : fs::directory_iterator(path))
        {
            if (entry.is_regular_file())
            {
                files.push_back(entry.path().string());
            }
        }



        if (files.empty())
        {
            cout << "No vehicles available in this category!" << endl;
            vehicleFile = "";
            return;
        }




        cout << "\n========== Available Vehicles ==========\n";



        for (int i = 0; i < files.size(); i++)
        {
            cout << "\nVehicle Option " << i + 1 << endl;

            ifstream file(files[i]);


            string line;


            while (getline(file, line))
            {
                cout << line << endl;
            }


            file.close();


            cout << "----------------------------------------\n";
        }




        int selectedVehicle;


        cout << "\nSelect Vehicle Number: ";
        cin >> selectedVehicle;



        if (selectedVehicle < 1 || selectedVehicle > files.size())
        {
            cout << "Invalid selection!" << endl;
            vehicleFile = "";
            return;
        }



        vehicleFile = files[selectedVehicle - 1];
        bool statusAvailable = false;

        ifstream statusFile(vehicleFile);

        string line;

        while (getline(statusFile, line))
        {
            if (line.find("Status") != string::npos &&
                line.find("Available") != string::npos) {
                statusAvailable = true;
                break;
            }
        }

        statusFile.close();


        ifstream checkStatus(vehicleFile);

        bool rentedOrAvailable = false;

        while (getline(checkStatus, line))
        {
            if (line.find("Status") != string::npos)
            {
                rentedOrAvailable = true;

                if (line.find("Available") != string::npos)
                {
                    cout << "\nThis vehicle is available for rent!" << endl;
                }
                else
                {
                    cout << "\nThis vehicle is not available for rent!" << endl;
                    return;
                }

                break;
            }
        }

        checkStatus.close();


        if (!rentedOrAvailable)
        {
            cout << "\n Vehicle is available for rent!" << endl;
        }
        ifstream selectedFile(vehicleFile);


        while (getline(selectedFile, line))
        {
            if (line.find("Vehicle ID") != string::npos)
            {
                string idPart = line.substr(line.find(":") + 1);

                vehicleID = stoi(idPart);

                break;
            }
        }


        selectedFile.close();

    }
    void saveRental()
    {
        string folder =
            "vehicle rental management system details\\rental management\\rent vehicle";


        fs::create_directories(folder);



        string fileName =
            folder + "\\Rental ID " + to_string(rentalID) + ".txt";



        ofstream file(fileName);



        file << "Rental ID: " << rentalID << endl;
        file << "Customer ID: " << customerID << endl;
        file << "Vehicle ID: " << vehicleID << endl;
        file << "Rental Days: " << rentalDays << endl;
        file << "Total Amount: " << totalAmount << endl;
        file << "Discount: " << discountAmount << endl;
        file << "Final Amount: " << finalAmount << endl;
        file << "Status: " << rentalStatus << endl;


        file.close();


        cout << "Rental record saved successfully!" << endl;
    }

    void updateVehicleStatus(string vehicleFile)
    {
        ifstream file(vehicleFile);


        if (!file)
        {
            cout << "Vehicle file not found!" << endl;
            return;
        }



        string line;

        vector<string> lines;


        bool statusFound = false;



        while (getline(file, line))
        {
            if (line.find("Status") != string::npos)
            {
                line = "Status: Rented";
                statusFound = true;
            }


            lines.push_back(line);
        }



        file.close();



        if (!statusFound)
        {
            lines.push_back("Status: Rented");
        }



        ofstream updateFile(vehicleFile);



        for (string l : lines)
        {
            updateFile << l << endl;
        }



        updateFile.close();



        cout << "Vehicle status changed to Rented!" << endl;
    }

};
