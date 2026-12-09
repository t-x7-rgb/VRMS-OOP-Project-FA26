void Vehicle::filterVehicles()
{
    int vehicleType;

    cout << "\n========== FILTER VEHICLES ==========\n";
    cout << "1. Car\n";
    cout << "2. Bike\n";
    cout << "3. Bus\n";
    cout << "4. Van / Coaster\n";

    cout << "Select vehicle type: "<<endl;
    cin >> vehicleType;


    string folderPath;


    switch (vehicleType)
    {
    case 1:
        folderPath = "add car";
        break;

    case 2:
        folderPath = "add bike";
        break;

    case 3:
        folderPath = "add bus";
        break;

    case 4:
        folderPath = "add van or coaster";
        break;

    default:
        cout << "Invalid choice!";
        return;
    }



    cin.ignore();


    string availability;
    string company;
    string transmission;

    double maxRent;
    int minSeats;

    cout << endl << endl;
    cout << "\nEnter Availability (Available/Rented/Under Maintenance/Reserved): ";
    getline(cin, availability);

    cout << endl << endl;
    cout << "Enter Company (Enter skip if not required): ";
    getline(cin, company);

    cout << endl << endl;
    cout << "Enter Maximum Rent Per Day (0 for skip): ";
    cin >> maxRent;

    cout << endl << endl;
    cout << "Enter Minimum Seating Capacity (0 for skip): ";
    cin >> minSeats;


    cin.ignore();

    cout << endl << endl;
    cout << "Enter Transmission (Enter skip if not required): ";
    getline(cin, transmission);



    string path =
        "vehicle rental management system details\\vehicle management\\add vehicle\\"
        + folderPath;



    bool foundVehicle = false;



    for (const auto& file : fs::directory_iterator(path))
    {

        ifstream vehicleFile(file.path());


        if (!vehicleFile.is_open())
            continue;



        vector<string> details;

        string line;


        string tempCompany = "";
        string tempAvailability = "";
        string tempTransmission = "";
        string tempSeating = "";
        string tempRent = "";



        while (getline(vehicleFile, line))
        {
            details.push_back(line);


            if (line.find("Company:") == 0)
            {
                tempCompany = line.substr(9);
            }


            else if (line.find("Availability:") == 0)
            {
                tempAvailability = line.substr(14);
            }


            else if (line.find("Rent Per Day:") == 0)
            {
                tempRent = line.substr(14);
            }


            else if (line.find("Transmission:") == 0)
            {
                tempTransmission = line.substr(14);
            }


            else if (line.find("Seating Capacity:") == 0)
            {
                tempSeating = line.substr(18);
            }

        }


        vehicleFile.close();



        bool match = true;



        // Availability check

        if (availability != "skip" && availability != "")
        {
            if (tempAvailability != availability)
            {
                match = false;
            }
        }



        // Company check

        if (company != "skip" && company != "")
        {
            if (tempCompany != company)
            {
                match = false;
            }
        }



        // Rent check

        if (maxRent != 0 && tempRent != "")
        {
            double rent = stod(tempRent);

            if (rent > maxRent)
            {
                match = false;
            }
        }



        // Transmission check

        if (transmission != "skip" && transmission != "")
        {
            if (tempTransmission != transmission)
            {
                match = false;
            }
        }



        // Seating check

        if (minSeats != 0 && tempSeating != "")
        {
            int seats = stoi(tempSeating);

            if (seats < minSeats)
            {
                match = false;
            }
        }



        if (match)
        {
            foundVehicle = true;


            cout << "\n========== Vehicle Found ==========\n";


            for (string data : details)
            {
                cout << data << endl;
            }


            cout << "===================================\n";
        }

    }



    if (foundVehicle == false)
    {
        cout << "\nNo matching vehicles found!\n";
    }

}
