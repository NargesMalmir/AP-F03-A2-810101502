#include <iostream>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;


namespace consts
{
    const string CSV_CARS = "cars.csv";
    const string CSV_PARKINGLOT = "parkinglot.csv";
    const string CSV_PRICE = "price.csv";
} 

struct Car 
{
    string name;
    int size;
};

enum class ParkingType 
{
    normal,
    covered,
    CCTV,
};

struct Parkinglot
{
    int size;
    int id;
    ParkingType type;
    bool isOccupied = false;
    int daysOccupied = 0;

};

struct Price
{
    int size;
    int price_per_hour;
    int static_price;
};

std::vector<std::string> split_string(const std::string& str, char delimiter) 
{
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream sstr(str);
    while (std::getline(sstr, token, delimiter)) {
        tokens.push_back(std::move(token));
    }
    return tokens;
}

Car parse_car(const string&line , unordered_map<string , int>& carSizeMap)
{
    Car car;
    vector<string> parsed_line = split_string (line , ',');
    car.name = parsed_line [0];
    car.size = stoi (parsed_line[1]);

    carSizeMap[car.name]= car.size;

    return car;
}

vector<Car> read_cars(const string& cars_file_path , unordered_map<string , int>&carSizeMap)
{
    ifstream cars_file(cars_file_path);
    vector<Car> cars;
    string line;
    getline(cars_file,line);
    while (getline(cars_file,line ))
    {
        cars.push_back(parse_car(line , carSizeMap));
    }
    return cars;
}

Parkinglot parse_parkinglots(const string&line)
{
    static const unordered_map < string , ParkingType > typeMap
    {
        {"normal", ParkingType::normal},
        {"covered", ParkingType::covered},
        {"CCTV", ParkingType::CCTV},
    };
    Parkinglot parking;
    vector<string> parsed_line = split_string (line , ',');
    parking.type = typeMap.find(parsed_line[2])->second;
    parking.id = stoi (parsed_line[0]);
    parking.size = stoi (parsed_line[1]);
    return parking;

}

vector<Parkinglot> read_parkinglots (const string& parkings_file_path)
{
    ifstream parkings_file(parkings_file_path);
    
    vector<Parkinglot> parkinglots;
    string line;
    getline(parkings_file,line);
    while (getline(parkings_file,line ))
    {
        parkinglots.push_back(parse_parkinglots(line));
    }
    return parkinglots;
}

Price parse_prices(const string&line)
{
    
    Price price;
    vector<string> parsed_line = split_string (line , ',');
    price.size = stoi (parsed_line[0]);
    price.static_price = stoi (parsed_line[1]);
    price.price_per_hour = stoi (parsed_line[2]);
    return price;

}

vector<Price> read_prices (const string& prices_file_path)
{
    ifstream prices_file(prices_file_path);
    
    vector<Price> prices;
    string line;
    getline(prices_file,line);
    while (getline(prices_file,line ))
    {
        prices.push_back(parse_prices(line));
    }
    return prices;
}

string typeToString (ParkingType type)
{
    switch (type)
    {
        case ParkingType::normal: return "Normal";
        case ParkingType::covered: return "Covered";
        case ParkingType::CCTV: return "CCTV";
        default: return "Unknown";
    }
}

vector <Parkinglot> findSuitableLot(const vector<Parkinglot> parkinglots , int size)
{
    vector <Parkinglot> suitableLots;
    for (const auto& parking : parkinglots)
    {
        if (parking.size == size)
        {
            suitableLots.push_back(parking);
        }
    }
    return suitableLots;
}

bool compareId (const Parkinglot& a ,  const Parkinglot& b)
{
    return a.id < b.id ;
}

void assignSpot (const string&request ,vector<Parkinglot>& parkinglots,  vector<int>& occupiedLots)
{
    size_t spacePos = request.find(' ');
    int spotId = stoi(request.substr(spacePos +1));

    for (auto& lot : parkinglots)
    {
        if (lot.id == spotId)
        {
            lot.isOccupied = true;
            lot.daysOccupied = 0;
            cout << "Spot " << spotId << " is occupied now. " << endl;
            occupiedLots.push_back(spotId);
        }
   
    }
}



void passTime (const string&request ,  vector<Parkinglot>& parkinglots)
{
    size_t spacePos = request.find(' ');
    int days_passed = stoi(request.substr(spacePos + 1));
    for (auto& lot : parkinglots)
    {
        if (lot.isOccupied)
        {
            lot.daysOccupied += days_passed;  
        }
    }
  
}

void pricePerType (const Parkinglot &parkinglots ,const Price&prices, double& staticPrice, double& pricePerDay)
{

    switch (parkinglots.type)
    {
        case ParkingType::covered:
        staticPrice = prices.static_price + 50;
        pricePerDay= prices.price_per_hour + 30;
        break;

        case ParkingType :: CCTV :
        staticPrice = prices.static_price + 80;
        pricePerDay = prices.price_per_hour + 60;
        break;

        case ParkingType :: normal :
        staticPrice = prices.static_price;
        pricePerDay = prices.price_per_hour;
        break;
    }
    
}

double totalPrice (const Parkinglot& parkinglots , const Price&prices)
{
    double staticPrice = 0;
    double pricePerDay = 0;

    pricePerType(parkinglots, prices, staticPrice, pricePerDay);

    double total = staticPrice + (parkinglots.daysOccupied * pricePerDay);
    return total;
}


void checkOutSpot (const string&request , vector<Parkinglot>& parkinglots, const vector<Price>& prices )
{
    size_t spacePos = request.find(' ');
    int spotId = stoi(request.substr(spacePos + 1));

    for (auto& lot : parkinglots) {
        if (lot.id == spotId && lot.isOccupied)
        {
            for (const auto&price : prices)
            {
                if (lot.size == price.size) 
                {
                    double total_price = totalPrice(lot, price);
                    cout << "Spot " << spotId << " is free now." << endl;
                    cout << "Total cost " << ": " << total_price << endl;
                    break;
                }
            }
            lot.isOccupied = false;
            lot.daysOccupied = 0;
            
        }
    }
}

void handleRequest (const string& request, unordered_map<string, int>&carSizeMap , const vector<Parkinglot>parkinglots, const vector<Price>& prices)
{
    size_t spacePos = request.find(' ');
    string carname = request.substr(spacePos +1);
    auto it = carSizeMap.find(carname);
    if ( it!= carSizeMap.end())
    {
        int carSize = it ->second;
    
        vector<Parkinglot> suitableLots = findSuitableLot (parkinglots ,carSize);
        sort(suitableLots.begin(), suitableLots.end(), compareId);
        for (const auto& lot : suitableLots) 
        {
            double staticPrice = 0;
            double pricePerDay = 0;

            
            for (const auto& price : prices) 
            {
                if (lot.size == price.size) 
                {
                    pricePerType(lot, price, staticPrice, pricePerDay);
                    break;  
                }
            } 

            cout << lot.id << " : " << typeToString(lot.type) << "  " << staticPrice << "  " << pricePerDay << endl;
        }
    }
}

void run (const string& cars_file_path, const string& parkings_file_path , const string& prices_file_path)
{
    unordered_map<string, int>carSizeMap;
    vector<int> occupiedLots; 
    vector<Car> cars = read_cars(cars_file_path , carSizeMap);
    vector<Parkinglot> parkings =  read_parkinglots(parkings_file_path);
    vector<Price> prices = read_prices(prices_file_path);
    const size_t LAST_INDEX_REQUEST = 12;
    const size_t LAST_INDEX_ASSIGN = 11;
    const size_t LAST_INDEX_CHECKOUT = 8;
    const size_t LAST_INDEX_PASSTIME = 9;
    int current_day = 0;


    string input;
    while(getline(cin,input))
    {
        if(input.substr(0,LAST_INDEX_REQUEST) == "request_spot")
        {
            handleRequest(input , carSizeMap , parkings, prices);
        }
         if(input.substr(0,LAST_INDEX_ASSIGN) == "assign_spot")
        {
            assignSpot(input ,parkings, occupiedLots);
        }
         if(input.substr(0,LAST_INDEX_CHECKOUT) == "checkout")
        {
            checkOutSpot(input ,parkings, prices);
        }
        if(input.substr(0,LAST_INDEX_PASSTIME) == "pass_time")
        {
            passTime(input , parkings);
        }

    }
}

int main (int argc, char* argv[])
{
    if (argc<4)
    return 1;
    string cars_file_path = argv[1];
    string parkings_file_path = argv[2];
    string prices_file_path = argv[3];
    run (cars_file_path , parkings_file_path , prices_file_path);
    const size_t LAST_INDEX_REQUEST = 12;
    
    return 0;
}