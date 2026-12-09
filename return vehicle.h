void Rental::returnVehicle(){
    static int returnID = 1;
    int vehicleType;
    cout << "\nEnter Customer ID: ";
    cin >> customerID;


    cout << "\nSelect Vehicle Type:\n";
    cout << "1. Car\n";
    cout << "2. Bike\n";
    cout << "3. Bus\n";
    cout << "4. Van/Coaster\n";

    cout << "Enter choice: ";
    cin >> vehicleType;



    string folderName;


    switch (vehicleType)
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
        cout << "Invalid choice!";
        return;
    }



    cout << "Enter Vehicle ID: ";
    cin >> vehicleID;



    string vehicleFile =
        "vehicle rental management system details\\vehicle management\\add vehicle\\"
        + folderName +
        "\\Vehicle file No "
        + to_string(vehicleID)
        + ".txt";



    if (!fs::exists(vehicleFile))
    {
        cout << "Vehicle not found!";
        return;
    }



    updateVehicleAvailable(vehicleFile);


    saveReturn(customerID, vehicleID, returnID);


    cout << "\nVehicle returned successfully!";

    returnID++;
}
void Rental::updateVehicleAvailable(string vehicleFile)
{
    ifstream file(vehicleFile);


    string line;
    vector<string> lines;



    while (getline(file, line))
    {
        if (line.find("Status") != string::npos)
        {
            line = "Status: Available";
        }

        lines.push_back(line);
    }


    file.close();



    ofstream updateFile(vehicleFile);



    for (string l : lines)
    {
        updateFile << l << endl;
    }


    updateFile.close();


    cout << "Vehicle status changed to Available!" << endl;
}
void Rental::saveReturn(int customerID, int vehicleID, int returnID)
{
    string folder =
        "vehicle rental management system details\\rental management\\return vehicle";

    fs::create_directories(folder);
    string fileName =
        folder + "\\Return ID "
        + to_string(returnID)
        + ".txt";
    ofstream file(fileName);
    file << "Return ID: " << returnID << endl;
    file << "Customer ID: " << customerID << endl;
    file << "Vehicle ID: " << vehicleID << endl;
    file << "Status: Returned" << endl;
    file.close();


    cout << "Return record saved successfully!" << endl;
}
