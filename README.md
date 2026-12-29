# Vehicle Rental Management System

A C++14 console application for renting cars and bikes. It tracks availability, estimates the cost at booking, and prints an itemized bill based on the actual rental period.

## Build and run

Use a C++14 or newer compiler. No external libraries or database are required.
Open a terminal in the directory containing `VehicleRental.cpp`.

**Windows PowerShell**

```powershell
g++ -std=c++14 -Wall -Wextra VehicleRental.cpp -o rental.exe
.\rental.exe
```

**Linux or macOS**

```bash
g++ -std=c++14 -Wall -Wextra VehicleRental.cpp -o rental
./rental
```

## Try a rental

1. Choose **1** to view all six vehicles or **2** to see only available vehicles.
2. Choose **4**, enter vehicle ID **1** (Maruti Swift), a sample name and **2** days. The estimated rent is Rs. 3,300.
3. Choose **3** and enter **1** to check that the car is rented.
4. Choose **5**, enter **1** and report **3** days of actual use. The bill should show Rs. 4,950 in rent and insurance plus Rs. 750 in late fees, for a total of **Rs. 5,700**.
5. Check availability again or choose **0** to exit.

## Pricing

| Vehicle | Base rate per day (INR) |
| --- | ---: |
| 1. Maruti Swift | 1,500 |
| 2. Hyundai Creta | 2,500 |
| 3. Toyota Innova | 3,500 |
| 4. Honda Activa | 500 |
| 5. Royal Enfield Classic 350 | 900 |
| 6. Yamaha R15 | 800 |

- Cars include a 10% insurance charge on top of the base rent.
- Bikes receive a 15% discount on the entire rental when used for at least seven days.
- Each day beyond the booking adds a late fee of 50% of the base daily rate. Regular rent still applies for those days.

## Design

`Vehicle` defines the abstract interface. `Car` and `Bike` override `calculateRent()` to apply their own pricing rules. `RentalSystem` owns the vehicles through a vector of `std::unique_ptr<Vehicle>` and tracks active rentals in a map keyed by vehicle ID.

## Limitations

The fleet is defined in the source code. Active bookings exist only in memory and are lost on exit. The program relies on the operator to enter the actual days used.
