class Vehicle {
protected:
    int vehicleID;
    string company;
    string model;
    string registrationNumber;
    string color;
    double rentPerDay;
    double mileage;
    string fuelType;
    string vehicleType;
    string status;

public:
    Vehicle()
        : vehicleID(0),
        company(""),
        model(""),
        registrationNumber(""),
        color(""),
        rentPerDay(0.0),
        mileage(0.0),
        fuelType(""),
        vehicleType(""),
        status("Available")
    {
    }

   virtual void addVehicle();
   virtual string getFolderName() = 0;
    virtual void saveSpecificDetails(ofstream& file) =0;

    virtual void displaySpecificDetails() const =0;

    void displayVehicle()const;
    virtual ~Vehicle() {} 

    void viewVehicles();
    void searchVehicle();
    void updateVehicleStatus();
    void removeVehicle();
    void filterVehicles();

    int getVehicleID();
    string getVehicleType();
    double getRentPerDay();
    string getStatus();
    void setStatus(string);
};

void Vehicle::addVehicle()
{
    while (true)
    {
        cout << endl << endl;
        cout << "Enter Vehicle ID: ";
        cin >> vehicleID;

        if (cin.fail())
        {
            cout << "Invalid input! Please enter numbers only.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n');


        string basePath =
            "vehicle rental management system details\\vehicle management\\add vehicle\\";


        vector<string> folders = {
            "add car",
            "add bike",
            "add bus",
            "add van or coaster"
        };


        bool idExists = false;


        for (string folder : folders)
        {
            string checkVehicleFile =
                basePath + folder +
                "\\Vehicle file No " +
                to_string(vehicleID) + ".txt";


            ifstream checkFile(checkVehicleFile);


            if (checkFile.is_open())
            {
                idExists = true;
                checkFile.close();
                break;
            }
        }


        if (idExists)
        {
            cout << "This Vehicle ID already exists in another vehicle category!\n";
            cout << "Please enter a unique Vehicle ID.\n";
        }
        else
        {
            break;
        }
    }
    cout << "Enter Company: ";
    getline(cin, company);

    cout << "Enter Model: ";
    getline(cin, model);

    cout << "Enter Registration Number: ";
    getline(cin, registrationNumber);

    cout << "Enter Color: ";
    getline(cin, color);

    cout << "Enter Rent Per Day: ";
    cin >> rentPerDay;

    cout << "Enter Mileage: ";
    cin >> mileage;

    cout << "Enter Fuel Type (Petrol/Diesel/Electric): ";
    cin >> fuelType;

    string folderPath =
        "vehicle rental management system details\\vehicle management\\add vehicle\\"
        + getFolderName();

    fs::create_directories(folderPath);
    string addVehicleFile ="vehicle rental management system details\\vehicle management\\add vehicle\\"+getFolderName()+"\\";

    addVehicleFile += "Vehicle file No " + to_string(vehicleID) + ".txt";

    ofstream file(addVehicleFile);

    cout << endl;

    if (file.is_open())
    {
        file << "Vehicle ID: " << vehicleID << endl;
        file << "Company: " << company << endl;
        file << "Model: " << model << endl;
        file << "Registration Number: " << registrationNumber << endl;
        file << "Color: " << color << endl;
        file << "Rent Per Day: " << rentPerDay << endl;
        file << "Mileage: " << mileage << endl;
        file << "Fuel Type: " << fuelType << endl;
        file.close();

        cout << "Vehicle saved successfully!" << endl;
    }
    else
    {
        cout << "File could not be created." << endl;
    }
}

void Vehicle::displayVehicle() const
{
    cout << "\n========== Vehicle Details ==========" << endl;
    cout << "Vehicle ID          : " << vehicleID << endl;
    cout << "Company             : " << company << endl;
    cout << "Model               : " << model << endl;
    cout << "Registration No     : " << registrationNumber << endl;
    cout << "Color               : " << color << endl;
    cout << "Rent Per Day        : PKR" << rentPerDay << endl;
    cout << "Mileage             : " << mileage << " km/l" << endl;
    cout << "Fuel Type           : " << fuelType << endl;
    cout << "======================================" << endl;
}
class car : public Vehicle
{
private:
    int numberOfDoors;
    string carType;
    string transmission;
    int seatingCapacity;
    double engineCC;
    string driveType;

public:
    car()
        : numberOfDoors(0),
        carType(""),
        transmission(""),
        seatingCapacity(0),
        engineCC(0.0),
        driveType("")
    {
        vehicleType = "Car";
    }

    string getFolderName()override {
        return "add car";
    }
    void addVehicle() override;
    void saveSpecificDetails(ofstream& file) override;
    void displaySpecificDetails () const override;
    void displayVehicle()const;
};


void car::addVehicle()
{
    Vehicle::addVehicle();

    cout << "Enter Number of Doors: ";
    cin >> numberOfDoors;

    cout << "Enter Car Type: ";
    cin.ignore();
    getline(cin, carType);

    cout << "Enter Transmission: ";
    getline(cin, transmission);

    cout << "Enter Seating Capacity: ";
    cin >> seatingCapacity;

    cout << "Enter Engine CC: ";
    cin >> engineCC;

    cout << "Enter Drive Type: ";
    cin.ignore();
    getline(cin, driveType);

    string fileName = "vehicle rental management system details\\vehicle management\\add vehicle\\"+ getFolderName() + "\\Vehicle file No " + to_string(vehicleID) + ".txt";

    ofstream file(fileName, ios::app);

    saveSpecificDetails(file);

    file.close();
}

void car::saveSpecificDetails(ofstream& file)
{
    file << "Number of Doors: " << numberOfDoors << endl;
    file << "Car Type: " << carType << endl;
    file << "Transmission: " << transmission << endl;
    file << "Seating Capacity: " << seatingCapacity << endl;
    file << "Engine CC: " << engineCC << endl;
    file << "Drive Type: " << driveType << endl;
}

void car::displaySpecificDetails() const
{
    cout << "Number of Doors    : " << numberOfDoors << endl;
    cout << "Car Type           : " << carType << endl;
    cout << "Transmission       : " << transmission << endl;
    cout << "Seating Capacity   : " << seatingCapacity << endl;
    cout << "Engine CC          : " << engineCC << endl;
    cout << "Drive Type         : " << driveType << endl;
}

void car::displayVehicle () const
{
    Vehicle::displayVehicle();
    displaySpecificDetails();
}

class bike : public Vehicle
{
private:
    string bikeType;
    double engineCC;
    string transmission;
    string startingType;

public:
    bike()
        : bikeType(""),
        engineCC(0.0),
        transmission(""),
        startingType("")
    {
        vehicleType = "Bike";

    }
    string getFolderName()override {
        return "add bike";
    }
    void addVehicle() override;
    void saveSpecificDetails(ofstream& file) override;
    void displaySpecificDetails() const override;
    void displayVehicle()const;
};

void bike::addVehicle()
{
    Vehicle::addVehicle();

    cout << "Enter Bike Type: ";
    cin.ignore();
    getline(cin, bikeType);

    cout << "Enter Engine CC: ";
    cin >> engineCC;

    cout << "Enter Transmission: ";
    cin.ignore();
    getline(cin, transmission);

    cout << "Enter Starting Type: ";
    getline(cin, startingType);

    string fileName = "vehicle rental management system details\\vehicle management\\add vehicle\\" + getFolderName() + "\\Vehicle file No " + to_string(vehicleID) + ".txt";

    ofstream file(fileName, ios::app);

    saveSpecificDetails(file);

    file.close();
}

void bike::saveSpecificDetails(ofstream& file)
{
    file << "Bike Type: " << bikeType << endl;
    file << "Engine CC: " << engineCC << endl;
    file << "Transmission: " << transmission << endl;
    file << "Starting Type: " << startingType << endl;
}

void bike::displaySpecificDetails() const
{
    cout << "Bike Type          : " << bikeType << endl;
    cout << "Engine CC          : " << engineCC << endl;
    cout << "Transmission       : " << transmission << endl;
    cout << "Starting Type      : " << startingType << endl;
}

void bike::displayVehicle() const
{
    Vehicle::displayVehicle();
    displaySpecificDetails();
}
class bus : public Vehicle
{
private:
    int seatingCapacity;
    int numberOfDoors;
    string busType;
    double engineCC;

public:
    bus()
        : seatingCapacity(0),
        numberOfDoors(0),
        busType(""),
        engineCC(0.0)
    {
        vehicleType = "Bus";
    }
    string getFolderName()override {
        return "add bus";
    }
    void addVehicle() override;
    void saveSpecificDetails(ofstream& file) override;
    void displaySpecificDetails() const override;
    void displayVehicle()const;
};


void bus::addVehicle()
{
    Vehicle::addVehicle();

    cout << "Enter Seating Capacity: ";
    cin >> seatingCapacity;

    cout << "Enter Number of Doors: ";
    cin >> numberOfDoors;

    cout << "Enter Bus Type: ";
    cin.ignore();
    getline(cin, busType);

    cout << "Enter Engine CC: ";
    cin >> engineCC;

    string fileName = "vehicle rental management system details\\vehicle management\\add vehicle\\"+ getFolderName() + "\\Vehicle file No " + to_string(vehicleID) + ".txt";

    ofstream file(fileName, ios::app);

    saveSpecificDetails(file);

    file.close();
}


void bus::saveSpecificDetails(ofstream& file)
{
    file << "Seating Capacity: " << seatingCapacity << endl;
    file << "Number of Doors: " << numberOfDoors << endl;
    file << "Bus Type: " << busType << endl;
    file << "Engine CC: " << engineCC << endl;
}


void bus::displaySpecificDetails() const
{
    cout << "Seating Capacity   : " << seatingCapacity << endl;
    cout << "Number of Doors    : " << numberOfDoors << endl;
    cout << "Bus Type           : " << busType << endl;
    cout << "Engine CC          : " << engineCC << endl;
}


void bus::displayVehicle() const
{
    Vehicle::displayVehicle();
    displaySpecificDetails();
}
class van : public Vehicle
{
private:
    string vanType;
    int seatingCapacity;
    double engineCC;
    string transmission;

public:
    van()
        : vanType(""),
        seatingCapacity(0),
        engineCC(0.0),
        transmission("")
    {
        vehicleType = "Van/Coaster";
    }
    string getFolderName()override {
        return "add van or coaster";
    }
    void addVehicle() override;
    void saveSpecificDetails(ofstream& file) override;
    void displaySpecificDetails() const override;
    void displayVehicle()const;
};


void van::addVehicle()
{
    Vehicle::addVehicle();

    cout << "Enter Van Type: ";
    cin.ignore();
    getline(cin, vanType);

    cout << "Enter Seating Capacity: ";
    cin >> seatingCapacity;

    cout << "Enter Engine CC: ";
    cin >> engineCC;

    cout << "Enter Transmission: ";
    cin.ignore();
    getline(cin, transmission);

    string fileName = "vehicle rental management system details\\vehicle management\\add vehicle\\"+ getFolderName() + "\\Vehicle file No "+ to_string(vehicleID) + ".txt";

    ofstream file(fileName, ios::app);

    saveSpecificDetails(file);

    file.close();
}


void van::saveSpecificDetails(ofstream& file)
{
    file << "Van Type: " << vanType << endl;
    file << "Seating Capacity: " << seatingCapacity << endl;
    file << "Engine CC: " << engineCC << endl;
    file << "Transmission: " << transmission << endl;
}


void van::displaySpecificDetails() const
{
    cout << "Van Type           : " << vanType << endl;
    cout << "Seating Capacity   : " << seatingCapacity << endl;
    cout << "Engine CC          : " << engineCC << endl;
    cout << "Transmission       : " << transmission << endl;
}


void van::displayVehicle() const
{
    Vehicle::displayVehicle();
    displaySpecificDetails();
}

Vehicle* createVehicle()  //run time polymorphism is happening in here 
{
    int vehicleType;

    cout << "Enter Vehicle Type:" << endl;
    cout << "1. Car" << endl;
    cout << "2. Bike" << endl;
    cout << "3. Bus" << endl;
    cout << "4. Van/coaster" << endl;

    cout << "Enter your choice: "<<endl;
    cin >> vehicleType;

    if (vehicleType == 1) {
        return new car();
    }

    else if (vehicleType == 2) {
        return new bike();
    }

    else if (vehicleType == 3) {
        return new bus();
    }

    else if (vehicleType == 4) {
        return new van();
    }

    else {
        cout << "Invalid vehicle type!" << endl;
        return nullptr;
    }
}

int Vehicle::getVehicleID() {
    return vehicleID;
}

string Vehicle::getVehicleType() { 
    return vehicleType;
}

double Vehicle::getRentPerDay() {
    return rentPerDay;
}

string Vehicle::getStatus() {
    return status;
}

void Vehicle::setStatus(string newStatus) {
    status = newStatus;
}
