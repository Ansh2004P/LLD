#include<bits/stdc++.h>
using namespace std;

// class ShippingCostCalculatorNaive {
// public:
//     double calculateShippingCost(const Order& order, const string& strategyType) {
//         double cost = 0.0;
        
//         if (strategyType == "FLAT_RATE") {
//             cout << "Calculating with Flat Rate strategy." << endl;
//             cost = 10.0;
//         }
//         else if (strategyType == "WEIGHT_BASED") {
//             cout << "Calculating with Weight-Based strategy." << endl;
//             cost = order.getTotalWeight() * 2.5;
//         }
//         else if (strategyType == "DISTANCE_BASED") {
//             cout << "Calculating with Distance-Based strategy." << endl;
//             if (order.getDestinationZone() == "ZoneA") {
//                 cost = 5.0;
//             } else if (order.getDestinationZone() == "ZoneB") {
//                 cost = 12.0;
//             } else {
//                 cost = 20.0; // fallback
//             }
//         }
//         else if (strategyType == "THIRD_PARTY_API") {
//             cout << "Calculating with Third-Party API strategy." << endl;
//             // Simulated external call
//             cost = 7.5 + (order.getOrderValue() * 0.02);
//         }
//         else {
//             throw invalid_argument("Unknown shipping strategy: " + strategyType);
//         }
        
//         cout << "Calculated Shipping Cost: $" << cost << endl;
//         return cost;
//     }
// };

// void ecommerceAppV1() {
//     ShippingCostCalculatorNaive calculator;
//     Order order1;
    
//     cout << "--- Order 1 ---" << endl;
//     calculator.calculateShippingCost(order1, "FLAT_RATE");
//     calculator.calculateShippingCost(order1, "WEIGHT_BASED");
//     calculator.calculateShippingCost(order1, "DISTANCE_BASED");
//     calculator.calculateShippingCost(order1, "THIRD_PARTY_API");
    
//     // What if we want to try a new "PremiumZone" strategy?
//     // We have to go modify this calculator class again...
// }

// int main() {
//     cout << "=== Naive Approach ===" << endl;
//     ecommerceAppV1();
        
//     return 0;
// }

class ShippingStrategy {
    public:
        virtual ~ShippingStrategy() {}
        virtual double calculateCost(const Order& order) =0;
};

class FlatRateShipping : public ShippingStrategy {
    private:
        double rate;
    public:
        FlatRateShipping(double r) : rate(r) {}

        double calculateCost(const Order& order) override {
            cout<<"Calculating with Flat rate strategy ($" << rate << ")" <<endl;
            return rate;
        }
};

class WeightBasedShipping : public ShippingStrategy {
private:
    double ratePerKg;

public:
    WeightBasedShipping(double rateKg) : ratePerKg(rateKg) {}
    
    double calculateCost(const Order& order) override {
        cout << "Calculating with Weight-Based strategy ($" << ratePerKg << "/kg)" << endl;
        return order.getTotalWeight() * ratePerKg;
    }
};

class DistanceBasedShipping : public ShippingStrategy {
private:
    double ratePerKm;

public:
    DistanceBasedShipping(double rateKm) : ratePerKm(rateKm) {}
    
    double calculateCost(const Order& order) override {
        cout << "Calculating with Distance-Based strategy for zone: " << order.getDestinationZone() << endl;
        
        if (order.getDestinationZone() == "ZoneA") {
            return ratePerKm * 5.0;
        } else if (order.getDestinationZone() == "ZoneB") {
            return ratePerKm * 7.0;
        } else {
            return ratePerKm * 10.0;
        }
    }
};

class ThirdPartyApiShipping : public ShippingStrategy {
private:
    double baseFee;
    double percentageFee;

public:
    ThirdPartyApiShipping(double base, double percentage) 
        : baseFee(base), percentageFee(percentage) {}
    
    double calculateCost(const Order& order) override {
        cout << "Calculating with Third-Party API strategy." << endl;
        // Simulate API call
        return baseFee + (order.getOrderValue() * percentageFee);
    }
};

class ShippingCostService {
private:
    ShippingStrategy* strategy;

public:
    ShippingCostService(ShippingStrategy* s) : strategy(s) {}
    
    void setStrategy(ShippingStrategy* s) {
        cout << "ShippingCostService: Strategy changed" << endl;
        strategy = s;
    }
    
    double calculateShippingCost(const Order& order) {
        if (strategy == nullptr) {
            throw invalid_argument("Shipping strategy not set.");
        }
        
        double cost = strategy->calculateCost(order);
        cout << "ShippingCostService: Final Calculated Shipping Cost: $" << cost << endl;
        return cost;
    }
};

void ecommerceAppV2() {
    Order order1;
    
    // Create different strategy instances
    FlatRateShipping flatRate(10.0);
    WeightBasedShipping weightBased(2.5);
    DistanceBasedShipping distanceBased(5.0);
    ThirdPartyApiShipping thirdParty(7.5, 0.02);
    
    // Create context with an initial strategy
    ShippingCostService shippingService(&flatRate);
    
    cout << "--- Order 1: Using Flat Rate (initial) ---" << endl;
    shippingService.calculateShippingCost(order1);
    
    cout << "\n--- Order 1: Changing to Weight-Based ---" << endl;
    shippingService.setStrategy(&weightBased);
    shippingService.calculateShippingCost(order1);
    
    cout << "\n--- Order 1: Changing to Distance-Based ---" << endl;
    shippingService.setStrategy(&distanceBased);
    shippingService.calculateShippingCost(order1);
    
    cout << "\n--- Order 1: Changing to Third-Party API ---" << endl;
    shippingService.setStrategy(&thirdParty);
    shippingService.calculateShippingCost(order1);
    
    // Adding a NEW strategy is easy:
    // 1. Create a new class implementing ShippingStrategy (e.g., FreeShippingStrategy)
    // 2. Client can then instantiate and use it:
    //    FreeShippingStrategy freeShipping;
    //    shippingService.setStrategy(&freeShipping);
    //    shippingService.calculateShippingCost(primeMemberOrder);
    // No modification to ShippingCostService is needed!
}

int main() {
    cout << "\n\n=== Strategy Pattern Approach ===" << endl;
    ecommerceAppV2();
    return 0;
}